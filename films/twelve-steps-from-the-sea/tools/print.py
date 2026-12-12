#!/usr/bin/env python3
"""Render each shot from C++, apply the optical finish and encode directly from pipes."""
from pathlib import Path
import argparse, collections, concurrent.futures, contextlib, hashlib, json, os, shutil, subprocess as sp, sys, threading, time
from fractions import Fraction
ROOT=Path(__file__).resolve().parents[1]
CUT=json.loads((ROOT/"cut.json").read_text())
FPS=CUT["fps"];SHOTS=CUT["scenes"];COUNT=sum(x["frames"] for x in SHOTS)
WIDTH=CUT["width"]
# Keep the original edit and clocks. These shots have specialised renderers.
SPECIAL={"02":"rainfall","07":"watch"}
LOCK=threading.Lock()
def report(*args):
 with LOCK: print(time.strftime('%H:%M:%S'),*args,flush=True)
def build():
 for unit in sorted(set([s["unit"] for s in SHOTS]+["passenger","score","shells"]) | set(SPECIAL.values())):
  report("build",unit)
  sp.run(["sh","build.sh"],cwd=ROOT/unit,check=True)
def digest(path):
 with open(path,"rb") as f:return hashlib.file_digest(f,"sha256").hexdigest()
def invoke(cmd,cwd=None,**kws):
 return sp.run(cmd,cwd=cwd,check=True,**kws)
def info(p):
 return json.loads(sp.check_output(["ffprobe","-v","error","-count_packets","-show_entries","stream=index,codec_type,codec_name,width,height,avg_frame_rate,nb_read_packets,start_time,duration,sample_rate,channels,color_space,color_range","-of","json",p]))
def check(p,w,n,sound=False):
 r=info(p)["streams"];v=next(a for a in r if a["codec_type"]=="video")
 assert v["width"]==w and v["height"]==w//2 and v["codec_name"] in ("h264","hevc") and Fraction(v["avg_frame_rate"])==FPS and int(v['nb_read_packets'])==n and abs(float(v["duration"])-n/FPS)<.001 and v["color_space"]=="bt709",v
 if sound:
  a=next(a for a in r if a["codec_type"]=="audio")
  assert a["codec_name"]=="aac" and int(a["sample_rate"])==48000 and int(a["channels"])==2 and abs(float(a["duration"])-n/FPS)<.024,(a,v)
 return r
def stream(cmds,cwd):
 children=[];prev=sp.DEVNULL
 try:
  for i,(where,c) in enumerate(cmds):
   p=sp.Popen(list(map(str,c)),cwd=ROOT/where,stdin=prev,stdout=sp.PIPE if i<len(cmds)-1 else sp.DEVNULL,stderr=cwd)
   if children:prev.close()
   children.append(p);prev=p.stdout
  err=[(p.wait(),p.args[:8]) for p in children[::-1]]
  if any(x[0] for x in err):raise RuntimeError(str(err))
 finally:
  for p in children:
   if p.poll() is None:p.terminate()
  for p in children:p.wait()
def names(s):
 return [SPECIAL.get(s['id'],s['unit'])]+([s['finish']] if s.get('finish') else [])+(['finish'] if s['unit']!='finish' else [])
def processes(s,w):
 n=s['frames'];id=s['id']
 cmds=[]
 for q in names(s):
  if q=='finish' and s['unit']!='finish':
   cmds.append((q,['./render',id,w,w//2,n,0,n]))
  else:
   cmds.append((q,['./render',s['shot'],w,w//2,s.get('total',n),s.get('start',0),n]))
 return cmds
def colour_pipe(s,o):
 return "rgb48le" if o.codec=="hevc" and s['unit']!='finish' else "rgb24"
def recipe_for(s,o):
 inputs={a:digest(ROOT/a/"render") for a in names(s)}
 if s['id']=='02':
  for name in ('common','cloth','water','photograph'):
   src='rainfall/'+name+'.metal'
   inputs[src]=digest(ROOT/src)
 if s['id']=='07':inputs['watch/reflection.metal']=digest(ROOT/"watch/reflection.metal")
 if s['id'] in ('16','17'):inputs['shells/light.bin']=digest(ROOT/"shells/light.bin")
 return dict(shot=s,width=o.width,codec=o.codec,quality=o.crf,preset=o.preset,
             input_format=colour_pipe(s,o),workers=o.vthreads,colour="BT.709 limited 1-1-1",
             samples={key:os.getenv(key) for key in ("SHUTTER","SKYSAMPLES","PACE_SAMPLES")},
             sources=inputs)
def await_capacity(d,id):
 # Optional, for independent batches sharing a work directory.
 limit_file=d/".max-parallel"
 announced=False
 while limit_file.is_file():
  limit=int(limit_file.read_text().strip())
  free=shutil.disk_usage(d).free//1048576
  active=len(list(d.glob("*.writing.mp4")))
  if active < limit and free > 340:return
  if not announced:
   report(id,"waiting for headroom,",active,"running,",free,"MiB free")
   announced=True
  time.sleep(18+sum(map(ord,id))%13)
def render(s,d,o):
 w=o.width;n=s["frames"];id=s['id'];base=d/(id+"-"+s['shot'])
 path=base.with_suffix(".mp4");part=base.with_suffix(".writing.mp4");record=base.with_suffix(".json")
 recipe=recipe_for(s,o)
 if not o.force and record.exists() and path.exists():
  result=json.loads(record.read_text())
  if result["build"]==recipe and result["hash"]==digest(path):
   check(path,w,n);report(id,"reusing verified",path.name);return path
 await_capacity(d,id)
 if shutil.disk_usage(d).free<105*1024*1024:raise RuntimeError("Not enough free space for "+str(path))
 cmds=processes(s,w)
 pix=colour_pipe(s,o)
 if pix=="rgb48le":cmds[-1][1].append("--rgb48")
 preset=o.preset
 if o.codec=="hevc":
  fmt="yuv420p10le"
  codec=["-c:v","libx265","-tag:v","hvc1","-preset",preset,"-crf",o.crf,"-threads",o.vthreads,"-x265-params",f"pools={o.vthreads}:frame-threads=2:keyint=48:min-keyint=12:log-level=error:aq-mode=3:aq-strength=0.8:rc-lookahead=24:repeat-headers=0"]
 else:
  fmt="yuv420p"
  codec=["-c:v","libx264","-preset",preset,"-threads",o.vthreads,"-profile:v","high","-crf",o.crf,"-x264-params","keyint=48:min-keyint=12:aq-mode=3:aq-strength=0.8:rc-lookahead=22"]
 cmds.append((".",["ffmpeg","-nostdin","-y","-loglevel","error","-f","rawvideo","-framerate",FPS,"-s",f"{w}x{w//2}","-pixel_format",pix,"-i","pipe:0",
  "-an","-filter_threads","1","-vf","scale=out_color_matrix=bt709:in_range=full:out_range=tv:flags=lanczos+accurate_rnd+full_chroma_int,format="+fmt+",setparams=range=tv:color_primaries=bt709:color_trc=bt709:colorspace=bt709",
  "-color_range","tv","-colorspace","bt709","-color_primaries","bt709","-color_trc","bt709",
  *codec,"-video_track_timescale","24000",part]))
 report(id,"exposing",n,"frames",path.name)
 start=time.monotonic()
 with base.with_suffix(".log").open("wb") as log:stream(cmds,log)
 check(part,w,n)
 part.replace(path);sec=time.monotonic()-start
 stamp={"build":recipe,"hash":digest(path),"render_s":round(sec,3),"bytes":path.stat().st_size}
 record.write_text(json.dumps(stamp,ensure_ascii=False,indent=2))
 report(id,"ok",round(sec,1),"s",round(path.stat().st_size/1048576,2),"MiB",round(shutil.disk_usage(d).free/1048576),"MiB free")
 return path
def join(d,o):
 paths=[d/(s["id"]+"-"+s["shot"]+".mp4") for s in SHOTS]
 report("verifying the cut")
 for s,p in zip(SHOTS,paths):
  rec=json.loads(p.with_suffix(".json").read_text())
  if rec["hash"]!=digest(p) or rec["build"]!=recipe_for(s,o):
   raise RuntimeError(f"Stale or modified shot {p.name}. Rebuild it before joining.")
  check(p,o.width,s["frames"])
 if os.getenv("SCORE_STEM"):raise RuntimeError("Unset SCORE_STEM before printing the full film.")
 f=d/"timeline.ffconcat";f.write_text("ffconcat version 1.0\n"+"".join("file '"+p.name+"'\nduration %.9f\n"%(s["frames"]/FPS) for s,p in zip(SHOTS,paths)))
 root=ROOT/"screening";root.mkdir(exist_ok=True)
 out=(root/o.join).with_suffix(".mp4")
 tmp=out.with_name(out.stem+".writing.mp4")
 if out.exists() and not o.force:raise FileExistsError(out)
 if shutil.disk_usage(root).free < sum(p.stat().st_size for p in paths)+100*1024*1024:raise RuntimeError("Insufficient disk space for mux")
 cmds=[("score",["./render",COUNT/FPS]),(".",
  ["ffmpeg","-nostdin","-loglevel","warning","-y","-f","concat","-auto_convert","0","-safe","0","-i",f,"-f","f32le","-ar",48000,"-ac",2,"-i","pipe:0",
   "-map","0:v:0","-map","1:a:0","-c:v","copy",*(["-tag:v","hvc1"] if o.codec=="hevc" else []),"-c:a","aac","-b:a","256k","-af",f"volume={o.gain}dB","-movflags","+faststart","-video_track_timescale",24000,"-metadata","title="+CUT["title"],"-metadata","comment=An original, offline-rendered short film","-metadata:s:a:0","language=und",tmp])]
 with (d/"mux.log").open("wb") as log:stream(cmds,log)
 clips=check(tmp,o.width,COUNT,True)
 invoke(["ffmpeg","-nostdin","-v","error","-xerror","-threads","3","-i",tmp,"-map","0:v","-map","0:a","-f","null","-"])
 tmp.replace(out)
 stats=dict(movie=out.name,sha256=digest(out),bytes=out.stat().st_size,frames=COUNT,duration=COUNT/FPS,streams=clips,units=[p.name for p in paths],sound_source=digest(ROOT/"score/render"),gain_db=o.gain)
 (d/"print.json").write_text(json.dumps(stats,ensure_ascii=False,indent=2))
 report("verified",out.name,round(out.stat().st_size/1048576,1),"MiB",COUNT,"frames",COUNT/FPS,"s")
def main():
 ap=argparse.ArgumentParser()
 ap.add_argument("--width",type=int,default=WIDTH);ap.add_argument("--crf",type=float,default=16)
 ap.add_argument("--jobs",type=int,default=3);ap.add_argument("--vthreads",type=int,default=2)
 ap.add_argument("--preset",default="medium");ap.add_argument("--tag");ap.add_argument("--select")
 ap.add_argument("--force",action="store_true");ap.add_argument("--build",action="store_true")
 ap.add_argument("--join",nargs="?",const=CUT["title"]);ap.add_argument("--join-only",action="store_true")
 ap.add_argument("--codec",choices=("h264","hevc"),default="h264")
 ap.add_argument("--gain",type=float,default=1.5)
 o=ap.parse_args()
 assert o.width%4==0 and o.width>=192 and o.width<=6144
 if o.build:build()
 d=ROOT/"work"/(o.tag or str(o.width));d.mkdir(parents=True,exist_ok=True)
 work={s["id"]:s for s in SHOTS}
 tasks=[work[i.zfill(2)] for i in o.select.split(",")] if o.select else list(work.values())
 if not o.join_only:
  with concurrent.futures.ThreadPoolExecutor(max_workers=o.jobs) as pool:
   calls=[pool.submit(render,s,d,o) for s in tasks]
   for call in concurrent.futures.as_completed(calls):call.result()
 if o.join:join(d,o)
if __name__=="__main__":main()
