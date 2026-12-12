#!/usr/bin/env python3
# run from shot folder. python3 ../tools/still.py SHOT OUT.jpg [WIDTH=960] [T=0.5] [TOTAL=144]
import sys,subprocess as s,time,os
shot,p=sys.argv[1:3];w=int(sys.argv[3]) if len(sys.argv)>3 else 960;h=w//2
t=float(sys.argv[4]) if len(sys.argv)>4 else .5;n=int(sys.argv[5]) if len(sys.argv)>5 else 144
z=time.monotonic();a=s.Popen(['./render',shot,str(w),str(h),str(n),str(round((n-1)*t)),'1'],stdout=s.PIPE)
b=s.run(['ffmpeg','-loglevel','error','-nostdin','-y','-f','rawvideo','-vcodec','rawvideo','-s',f'{w}x{h}','-pix_fmt','rgb24','-i','-','-frames:v','1','-threads','1','-q:v','2',p],stdin=a.stdout)
a.stdout.close();assert b.returncode==a.wait()==0 and os.path.exists(p)
print(p,'%.2f s'%(time.monotonic()-z))
