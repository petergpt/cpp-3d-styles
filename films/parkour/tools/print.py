"""Schedules native, deterministic C++ print units. No Python picture synthesis.
FFmpeg transports the raw image stream. Sound is attached only after picture lock.
Run sh build.sh, then python3 tools/print.py Movie.mp4 --width 3840 --jobs 4.
"""
from pathlib import Path
import hashlib,os,argparse,subprocess as sp,shutil,concurrent.futures as ft,time,json
root=Path(__file__).resolve().parent.parent
os.chdir(root)
shots = [('atrium',0,107),('descent',107,257),('crossing',257,335),
         ('return',335,465),('stage',465,554)]
p=argparse.ArgumentParser(description="Render all or part of the silent Parkour print.")
p.add_argument('movie', type=Path, nargs='?', help="output MP4 relative to the film directory")
p.add_argument('--list',action='store_true',help="list the five shots without compiling")
p.add_argument('--special',action='store_true',help='Material study with the locked film camera')
p.add_argument('--width',type=int,default=1920)
p.add_argument('--jobs',type=int,default=3)
p.add_argument('--block',type=int,default=32)
p.add_argument('--crf',type=int,default=13)
p.add_argument('--first',type=int,default=0)
p.add_argument('--end',type=int,default=554,help='exclusive')
p.add_argument('--preset',default='veryfast',choices='ultrafast superfast veryfast faster fast medium slow slower veryslow placebo'.split())
p.add_argument('--no-audio',action='store_true',help=argparse.SUPPRESS)
p.add_argument('--cache',type=Path,default=None)
p.add_argument('--rebuild',action='store_true')
opt=p.parse_args()
if opt.list:
 for unit,first,end in shots:
  print(f'{first:3d} {end:3d}  units/{unit}')
 p.exit()
if not opt.movie or opt.movie.suffix.lower() != '.mp4':
 p.error("Supply an output .mp4 file or use --list.")
if not (32 <= opt.width <= 7680 and opt.width % 32 == 0):
 p.error("Width must be a multiple of 32 between 32 and 7680.")
if not (opt.jobs > 0 and opt.block > 0 and 0 <= opt.first < opt.end <= 554 and 0 <= opt.crf <= 51):
 p.error("Use positive jobs and block sizes, 0 <= first < end <= 554 and a CRF from 0 to 51.")
if not Path('bin/print').is_file() or any(not (Path('units')/u/'render').is_file() for u,_,_ in shots):
 p.error("Run sh build.sh in the film directory first.")
if opt.special and not Path('bin/reveal/film').is_file():
 p.error("Run sh reveal/build.sh before using --special.")
W=opt.width; H=W*9//16; fps='30000/1001';dst=opt.movie.resolve()
dst.parent.mkdir(exist_ok=True,parents=True)
cache=opt.cache or dst.parent/f'.{dst.stem}-blocks'
cache.mkdir(parents=True,exist_ok=True)
def execute(*args):return sp.check_output(list(map(str,args))).decode().strip()
def probe(path):
 return json.loads(execute('ffprobe','-v','error','-select_streams','v:0','-show_entries','stream=width,height,r_frame_rate,nb_frames,start_time,duration','-of','json',path))['streams'][0]
def digest(seq):
 h=hashlib.sha256()
 for x in seq:
  h.update(Path(x).read_bytes())
 return h.hexdigest()[:14]
def engine(i,j):
 # Carry only unaltered groups of pictures from the ordinary print.
 if opt.special and any(i<b and j>a for a,b in [(13,86),(131,251),(260,333),(384,455)]):
  return 'bin/reveal/film'
 return 'bin/print'
def signature(unit,hands,render):
 seq=[render]
 units=[unit,'finale' if unit=='atrium' else 'actionhead']
 if hands:units.append('hands')
 if unit=='stage':units.append('finale')
 for n in units:seq.append(Path('units')/n/'render')
 return digest(seq)
ranges=[]
for unit,a,b in shots:
 a=max(a,opt.first); b=min(b,opt.end)
 if a>=b:continue
 for i in range(a,b,opt.block):
  j=min(i+opt.block,b)
  sig=signature(unit,a<107 or b>521,engine(i,j))
  path=cache/f'{i:04d}-{j:04d}_{W}_{opt.crf}_{opt.preset}_{sig}.h264'
  ranges.append((i,j,unit,path))
def printblock(job):
 i,j,unit,path=job
 if not opt.rebuild and path.is_file() and path.stat().st_size>100:return
 start=time.time()
 partial=path.with_suffix('.writing')
 p1=sp.Popen([str(root/engine(i,j)),str(W),str(H),str(i),str(j-i)],stdout=sp.PIPE)
 try:
  cmd=['ffmpeg','-hide_banner','-loglevel','error','-nostdin','-y','-filter_threads','1',
   '-f','rawvideo','-pix_fmt','rgb24','-s',f'{W}x{H}','-r',fps,'-i','pipe:0',
   '-vf','scale=in_range=full:out_range=tv:out_color_matrix=bt709:flags=lanczos+accurate_rnd,format=yuv420p,setparams=range=tv:color_primaries=bt709:color_trc=bt709:colorspace=bt709',
   '-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-fps_mode','passthrough',
   '-c:v','libx264','-threads','2','-crf',str(opt.crf),'-preset',opt.preset,
   '-x264-params','bframes=0:scenecut=0:open-gop=0:repeat-headers=1','-f','h264',str(partial)]
  enc=sp.Popen(cmd,stdin=p1.stdout);p1.stdout.close();result=enc.wait()
  if p1.wait()!=0 or result!=0:raise RuntimeError(f'failed block {i}–{j}')
  frames=int(execute('ffprobe','-v','error','-count_packets','-select_streams','v:0','-show_entries','stream=nb_read_packets','-of','csv=p=0',partial))
  if frames!=j-i:raise ValueError(f'block {i}–{j} got {frames} frames')
  partial.replace(path)
  print(f'{unit:<9} {i:03d}–{j-1:03d} {time.time()-start:.2f} s',flush=True)
 finally:
  if p1.poll() is None:p1.kill();p1.wait()
t0=time.time()
with ft.ThreadPoolExecutor(max_workers=opt.jobs) as pool:
 for future in ft.as_completed([pool.submit(printblock,j) for j in ranges]):future.result()
tmp=dst.with_suffix('.assembling.mp4')
args=['ffmpeg','-nostdin','-loglevel','error','-y','-fflags','+genpts','-r',fps,'-f','h264','-i','pipe:0']
args+=['-map','0:v:0','-an']
args+=['-c:v','copy','-video_track_timescale','30000','-movflags','+faststart','-metadata','title=Parkour · '+('Special cut' if opt.special else 'C++ reconstruction'),'-metadata','comment=Silent image master rendered in C++. Performance and framing studied against a supplied reference.',str(tmp)]
enc=sp.Popen(args,stdin=sp.PIPE)
for _,__,___,path in ranges:
 with path.open('rb') as f:shutil.copyfileobj(f,enc.stdin)
enc.stdin.close()
if enc.wait()!=0:raise RuntimeError('Mux failed')
info=probe(tmp)
assert (info['width'],info['height'],int(info['nb_frames']),info['r_frame_rate'])==(W,H,opt.end-opt.first,fps),info
tmp.replace(dst)
print(f'{dst} {info}, {time.time()-t0:.2f} s total',flush=True)
