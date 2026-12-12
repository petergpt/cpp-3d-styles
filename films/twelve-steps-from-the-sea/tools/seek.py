"""Select clean video seek points for this film's fast-start HEVC MP4."""
import struct


def _read(file, where, count):
    file.seek(where)
    data = file.read(count)
    if len(data) != count:
        raise ValueError('Truncated MP4 table')
    return data


def _child(file, begin, end, target):
    while begin + 8 <= end:
        size, kind = struct.unpack('>I4s', _read(file, begin, 8))
        if kind == target and 8 <= size <= end - begin:
            return begin + 8, begin + size
        if size < 8 or size > end - begin:
            break
        begin += size
    raise ValueError(f'Missing or unsupported {target!r} box')


def index_video(movie, packets, cuts):
    """Edit only the sync table of the temporary file produced by conform.py.

    Some x265 access points are followed in decode order by pictures displayed
    *before* that point. Starting there can lose those pictures on an exact seek.
    At a safe boundary, all earlier presentation frames have already been sent
    to the decoder. The input PTS permutation has been checked by packets().
    """
    original, keep, leading = [], [], []
    highest = -1
    for i, frame in enumerate(packets):
        shown = frame['pts'] // 1000
        if 'K' in frame['flags']:
            original.append(i + 1)  # stss uses one-based sample numbers
            if shown == i and highest < shown:
                keep.append(i + 1)
            else:
                leading.extend(p['pts'] // 1000 for p in packets[i+1:] if p['pts'] < frame['pts'])
        highest = max(shown, highest)
    safe = [i - 1 for i in keep]
    if not keep or keep[0] != 1 or not set(cuts).issubset(safe):
        raise ValueError('A shot starts without a clean access point')

    with movie.open('r+b') as file:
        begin, end = 0, movie.stat().st_size
        # The mux maps video first. Only accept the ordinary boxes of this print.
        for kind in (b'moov', b'trak', b'mdia'):
            begin, end = _child(file, begin, end, kind)
        handler, _ = _child(file, begin, end, b'hdlr')
        if _read(file, handler + 8, 4) != b'vide':
            raise ValueError('First MP4 track must be video')
        for kind in (b'minf', b'stbl', b'stss'):
            begin, end = _child(file, begin, end, kind)
        values = struct.pack(f'>II{len(original)}I', 0, len(original), *original)
        if end - begin != len(values) or _read(file, begin, len(values)) != values:
            raise ValueError('The sync table does not match the video samples')

        # A free box occupies the old entries. No chunk offset or media byte moves.
        space = 4 * (len(original) - len(keep))
        if space:
            if space < 8:
                raise ValueError('Too little room for an MP4 free box')
            table = struct.pack(f'>I4sII{len(keep)}I', 16 + 4 * len(keep), b'stss', 0, len(keep), *keep)
            padding = struct.pack('>I4s', space, b'free') + bytes(space - 8)
            assert len(table) + len(padding) == end - begin + 8
            file.seek(begin - 8)
            file.write(table + padding)
    return dict(seek_frames=safe, leading_frames=sorted(set(leading)))
