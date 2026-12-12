#!/usr/bin/env python3
"""Audit a decoded screening file against cut.json. No intermediate frames on disk."""
from pathlib import Path
from importlib import import_module
import argparse, json, os, re, statistics as stats, subprocess as sp,sys
from fractions import Fraction
from collections import Counter
film=import_module('print')
def execute(cmd,**kw):return sp.run(cmd,check=True,**kw)
def probe(p):
 return json.loads(sp.check_output(['ffprobe','-v','error','-show_entries','stream=codec_name,pix_fmt,width,height,color_range,sample_rate,channels,start_time,duration,avg_frame_rate,nb_frames,color_space,codec_tag_string,time_base:format=size,format_name,format_long_name,duration','-of','json',p]))
def main():
 ap=argparse.ArgumentParser()
 ap.add_argument('path',type=Path);ap.add_argument('--out',type=Path)
 o=ap.parse_args();p=o.path
 media=probe(p);v,a=media['streams']
 rate=Fraction(v['avg_frame_rate'])
 assert int(v['nb_frames'])==film.COUNT and int(a['channels'])==2
 assert rate==film.FPS and int(a['sample_rate'])==48000
 assert (v['codec_name'],v['codec_tag_string']) in [('h264','avc1'),('hevc','hvc1')]
 assert v['width']==2*v['height'] and v['color_space']=='bt709' and v['color_range']=='tv'
 assert float(v['start_time'])==float(a['start_time'])==0
 assert abs(float(v['duration'])-film.COUNT/film.FPS)<.0001 and abs(float(a['duration'])-film.COUNT/film.FPS)<.001
 times=sorted(int(q) for q in sp.check_output(['ffprobe','-v','error','-select_streams','v:0','-show_entries','packet=pts','-of','csv=p=0',p]).decode().splitlines() if q.strip())
 assert len(times)==film.COUNT
 tick=Fraction(v['time_base'])*rate
 assert all(tick*q==i for i,q in enumerate(times)),'frame time discontinuity'
 film.report('Verified all',len(times),'picture timestamps at',float(rate),'fps.')
 audio=execute(['ffmpeg','-hide_banner','-nostats','-v','info','-xerror','-i',p,'-vn','-af','ebur128=peak=true','-f','null','-'],stderr=sp.PIPE).stderr.decode().split('Summary:')[-1]
 def num(regex):return float(re.search(regex,audio).group(1))
 sound={'LUFS':num(r'I:\s*([-\d.]+) LUFS'),'range_lu':num(r'LRA:\s*([-\d.]+) LU'),'true_peak_dBTP':num(r'Peak:\s*([-\d.]+) dBFS')}
 assert -32<sound['LUFS']<-13 and sound['true_peak_dBTP']<-.5
 film.report(sound)
 # Low-frequency frame difference is a diagnostic. Authored cuts, fades and passing objects may have large deltas.
 W=128;H=64;nb=W*H
 cmd=['ffmpeg','-nostdin','-v','error','-xerror','-threads','3','-i',p,'-map','0:v:0','-filter_threads','1','-vf',f'scale={W}:{H}:flags=area,format=gray','-fps_mode','passthrough','-f','rawvideo','pipe:1']
 rows=[];previous=None;offset=0;initial=[]
 with sp.Popen(cmd,stdout=sp.PIPE) as vid:
  for scene in film.SHOTS:
   luminance=[];motion=[];still=streak=0;blanks=[]
   for k in range(scene['frames']):
    plane=vid.stdout.read(nb)
    assert len(plane)==nb,(scene['id'],k)
    mean=sum(plane)/nb;luminance.append(mean)
    if offset==0 and k<24:initial.append(mean)
    if max(plane)<6:blanks.append(k)
    if previous is not None:
     val=sum(abs(i-j) for i,j in zip(plane,previous))/nb
     if k:motion.append(val)
     else:cut=val
     streak=streak+1 if k and val<.01 else 0
     still=max(still,streak)
    else:cut=None
    previous=plane
   row=dict(id=scene['id'],name=scene['shot'],first_frame=offset,frames=scene['frames'],mean_luma=round(stats.mean(luminance),2),first_delta=round(cut,2) if cut is not None else None,
         typical_delta=round(stats.median(motion),3),peak_delta=round(max(motion),3),peak_sec=round((offset+motion.index(max(motion))+1)/film.FPS,3),black_frames=blanks,still_intervals=still)
   film.report(row['id'],row['name'],'motion',row['typical_delta'],'max',row['peak_delta'],'@',row['peak_sec'],'black',len(blanks),'held',still)
   rows.append(row);offset+=scene['frames']
  assert not vid.stdout.read(1) and vid.wait()==0
 assert offset==film.COUNT
 assert initial[0]>40 and min(initial)>.72*stats.median(initial[16:24]),'Opening is underexposed or fades from black.'
 film.report('Opening mean luma at frame zero',round(initial[0],2),'first second',round(min(initial),2),'to',round(max(initial),2))
 assert not any(r['black_frames'] or r['still_intervals']>1 for r in rows[:-2])
 result=dict(file=p.name,sha256=film.digest(p),media=media,checked_picture_timestamps=len(times),audio=sound,opening_luma=[round(i,3) for i in initial],shots=rows)
 if o.out:o.out.write_text(json.dumps(result,indent=2,ensure_ascii=False)+'\n')
 film.report("Verified picture, timing and sound.")
if __name__=='__main__':main()
