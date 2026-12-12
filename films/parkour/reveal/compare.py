"""Stack two existing prints with fresh title bands. Only the local reference supplies sound."""

import argparse
from fractions import Fraction
import json
from pathlib import Path
import subprocess as sp
import sys
import tempfile


FPS = Fraction(30000, 1001)
COUNT = 554
CUTS = (107, 257, 335, 465)
WIDTHS = (1920, 3072, 3840)


def tracks(path):
    data = sp.check_output(["ffprobe", "-v", "error", "-show_streams", "-of", "json", path])
    streams = json.loads(data)["streams"]
    video = next((s for s in streams if s["codec_type"] == "video"), None)
    audio = next((s for s in streams if s["codec_type"] == "audio"), None)
    if video is None:
        raise ValueError(f"{path.name} needs a video track")
    return video, audio


def check_clock(path, video):
    packets = sp.check_output([
        "ffprobe", "-v", "error", "-select_streams", "v:0", "-show_packets",
        "-show_entries", "packet=pts", "-of", "json", path,
    ])
    times = sorted(int(p["pts"]) for p in json.loads(packets)["packets"])
    tick = Fraction(video["time_base"])
    if (len(times) != COUNT or Fraction(video["r_frame_rate"]) != FPS
            or any(abs(t * tick - i / FPS) > tick / 2 for i, t in enumerate(times))):
        raise ValueError(f"{path.name} needs all {COUNT} frames at {FPS} fps starting at zero")


def audio_signature(path):
    packets = sp.check_output([
        "ffprobe", "-v", "error", "-select_streams", "a:0", "-show_packets",
        "-show_data_hash", "sha256", "-show_entries", "packet=pts,duration,data_hash",
        "-of", "json", path,
    ])
    return json.loads(packets)["packets"]


def validate_input(path, width, reference=False):
    if not path.is_file():
        raise ValueError(f"Missing input file {path}")
    video, audio = tracks(path)
    if (video["width"] < width or video["width"] * 9 != video["height"] * 16
            or video.get("sample_aspect_ratio", "1:1") not in ("1:1", "N/A")):
        raise ValueError(f"{path.name} needs a 16:9 picture at least {width} pixels wide")
    check_clock(path, video)
    if reference and (not audio or audio["codec_name"] != "aac"
                      or abs(float(audio.get("start_time", -1))) > 0.001
                      or abs(float(audio.get("duration", 0)) - COUNT / FPS) > 0.025):
        raise ValueError("The local reference needs a matching AAC track starting at zero")


def filters(width, pix):
    height, band = width * 9 // 16, width // 16
    base = f"format={pix},setsar=1,setpts=PTS-STARTPTS"
    panels = [
        f"[{i}:v]scale={width}:{height}:flags=lanczos+accurate_rnd:"
        f"in_color_matrix=bt709:out_color_matrix=bt709:in_range=tv:out_range=tv,{base}[p{i}]"
        for i in range(2)
    ]
    return ";".join(panels + [
        f"[2:v]scale={width}:{2*band}:out_color_matrix=bt709:out_range=tv,{base},split=2[t][b]",
        f"[t]crop={width}:{band}:0:0[top]",
        f"[b]crop={width}:{band}:0:{band}[middle]",
        "[top][p0][middle][p1]vstack=inputs=4:shortest=1,"
        "setparams=range=tv:color_primaries=bt709:color_trc=bt709:colorspace=bt709[pair]",
    ])


def encoder(width, draft):
    if width == 3840:
        return [
            "-c:v", "libx265", "-tag:v", "hvc1", "-profile:v", "main10",
            "-preset", "ultrafast" if draft else "medium", "-forced-idr", "1",
            "-x265-params", "pools=8:frame-threads=3:rc-lookahead=20:keyint=30:"
            "min-keyint=1:open-gop=0:repeat-headers=0:aq-mode=3:log-level=warning",
        ]
    flags = ["-c:v", "libx264", "-profile:v", "high", "-threads", "6"]
    if width == 3072:
        # Smaller slices and a single reference keep the tall frame decodable on macOS.
        return flags + [
            "-level:v", "6.0", "-preset", "veryfast",
            "-x264-params", "slices=12:ref=1:bframes=0:weightp=0:rc-lookahead=12:"
            "keyint=30:min-keyint=1:vbv-maxrate=95000:vbv-bufsize=135000:"
            "colorprim=bt709:transfer=bt709:colormatrix=bt709",
        ]
    return flags + ["-level:v", "5.1", "-preset", "veryfast" if draft else "medium", "-g", "30"]


def stack(reference, picture, output, width, crf, draft):
    if output in (reference, picture) or reference == picture:
        raise ValueError("Please choose separate files for both inputs and the output")
    if output.suffix.lower() != ".mp4":
        raise ValueError("Choose an .mp4 output file")
    validate_input(reference, width, reference=True)
    validate_input(picture, width)
    if sys.platform != "darwin":
        raise ValueError("The comparison labels use CoreText on macOS")
    pix = "yuv420p10le" if width == 3840 else "yuv420p"
    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix=".comparison-", dir=output.parent) as tmp:
        exe, slate, movie = (Path(tmp) / name for name in ("slate", "slate.rgb", "movie.mp4"))
        sp.run([
            "clang++", "-std=c++20", "-O2", "-framework", "CoreText", "-framework",
            "CoreGraphics", "-framework", "CoreFoundation", Path(__file__).with_name("slate.cpp"),
            "-o", exe,
        ], check=True)
        with slate.open("wb") as raw:
            sp.run([exe, str(width)], stdout=raw, check=True)
        if slate.stat().st_size != width * (width // 8) * 3:
            raise ValueError("Incomplete title bands")
        sp.run([
            "ffmpeg", "-nostdin", "-hide_banner", "-v", "error", "-stats",
            "-threads", "4", "-i", reference, "-threads", "3", "-i", picture,
            "-stream_loop", "-1", "-f", "rawvideo", "-video_size", f"{width}x{width // 8}",
            "-pixel_format", "rgb24", "-framerate", str(FPS), "-i", slate,
            "-filter_complex_threads", "3", "-filter_complex", filters(width, pix),
            "-map", "[pair]", "-map", "0:a:0", "-map_metadata", "-1", "-map_chapters", "-1",
            "-c:a", "copy", *encoder(width, draft), "-crf", str(crf), "-pix_fmt", pix,
            "-color_range", "tv", "-colorspace", "bt709", "-color_trc", "bt709",
            "-color_primaries", "bt709", "-fps_mode", "passthrough",
            "-force_key_frames", "expr:" + "+".join(f"eq(n,{f})" for f in CUTS),
            "-video_track_timescale", "30000",
            "-metadata", "title=Parkour · Original and GPT-6.3-Astra & C++ Render",
            "-metadata", "comment=Original keynote excerpt above. Custom C++ reconstruction below. Original keynote audio.",
            "-movflags", "+faststart+write_colr", movie,
        ], check=True)
        video, audio = tracks(movie)
        check_clock(movie, video)
        if ((video["width"], video["height"]) != (width, width * 5 // 4)
                or video["pix_fmt"] != pix
                or any(video.get(k) != "bt709" for k in ("color_space", "color_transfer", "color_primaries"))):
            raise ValueError("The comparison dimensions or colour metadata changed")
        if not audio or audio_signature(movie) != audio_signature(reference):
            raise ValueError("The AAC packets or their timing changed")
        movie.replace(output)
    print(f"{output} — {width} × {width * 5 // 4}, {COUNT} frames, source AAC verified")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("picture", type=Path, help="complete silent or finished render")
    parser.add_argument("output", type=Path, help="output .mp4")
    parser.add_argument("--reference", type=Path, required=True, help="local 554-frame clip with AAC")
    parser.add_argument("--width", type=int, default=1920, choices=WIDTHS, help="width of each panel")
    parser.add_argument("--crf", type=int, help="quality control (default 13 for 4K, 15 for HD)")
    parser.add_argument("--check", action="store_true", help="use a faster draft preset")
    args = parser.parse_args()
    if args.crf is not None and not 0 <= args.crf <= 51:
        parser.error("Use a CRF between 0 and 51")
    crf = args.crf if args.crf is not None else (15 if args.width == 1920 else 13)
    try:
        stack(args.reference.resolve(), args.picture.resolve(), args.output.resolve(), args.width, crf, args.check)
    except (ValueError, OSError, sp.CalledProcessError) as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()
