"""Lay back the unmodified audio stream after rendering the complete picture."""
from pathlib import Path
import subprocess as sp
import json, hashlib, sys

def stream_digest(path, stream):
    return sp.check_output(['ffmpeg','-nostdin','-v','error','-i',str(path),'-map',stream,'-c','copy','-f','hash','-hash','sha256','-']).decode().strip()

def tracks(path):
    return json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-of','json',str(path)]))['streams']

def layback(picture, reference, out, title='Parkour · C++ reconstruction', note='Picture rendered in C++.'):
    picture,reference,out = map(Path,(picture,reference,out))
    assert reference.resolve()!=out.resolve()
    check = [t for t in tracks(reference) if t['codec_type']=='audio'][0]
    assert check['codec_name']=='aac' and abs(float(check['duration'])-554*1001/30000)<.006
    out.parent.mkdir(parents=True,exist_ok=True)
    tmp=out.with_suffix('.layback.mp4')
    sp.run(['ffmpeg','-v','error','-nostdin','-y','-i',str(picture),'-i',str(reference),'-map','0:v:0','-map','1:a:0','-map_metadata','-1','-map_chapters','-1','-c','copy','-video_track_timescale','30000','-movflags','+faststart','-metadata','title='+title,'-metadata','comment='+note+' Original unmodified soundtrack from the supplied keynote clip.','-metadata:s:a:0','handler_name=Original soundtrack',str(tmp)],check=True)
    v,a=tracks(tmp)
    assert v['nb_frames']=='554' and v['r_frame_rate']=='30000/1001' and float(v['start_time'])==0.
    assert [a[k] for k in ('codec_name','sample_rate','channels','nb_frames','start_time','time_base')]==[check[k] for k in ('codec_name','sample_rate','channels','nb_frames','start_time','time_base')]
    assert abs(float(a['duration'])-float(check['duration']))<.0011
    assert stream_digest(tmp,'0:v:0')==stream_digest(picture,'0:v:0')
    sig=stream_digest(tmp,'0:a:0')
    assert sig==stream_digest(reference,'0:a:0')
    tmp.replace(out)
    print(out, v['nb_frames'], 'unchanged picture frames,',a['nb_frames'],'original AAC packets,',sig,flush=True)

if __name__=='__main__':
    layback(*sys.argv[1:])
