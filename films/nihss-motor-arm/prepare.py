from pathlib import Path
import shutil
base=Path(__file__).resolve().parent
src=base.parent/"sora-in-cpp"/"shots"/"paris"
if not src.is_dir(): raise SystemExit(f"Missing Paris sources in {src}")
out=base/"build"
out.mkdir(exist_ok=True)
for f in src.glob("*.h"):shutil.copyfile(f,out/f.name)
def edit(name,pairs):
 p=out/name
 s=p.read_text(encoding="utf8")
 for a,b in pairs:
  if a not in s:raise ValueError(a)
  s=s.replace(a,b)
 p.write_text(s,encoding="utf8")
edit("atelier.h",[
 ("h(width*9/16),mag(width/960.f)","h(width),mag(width/1050.f)"),
 ("p.x*mag-.5f,p.y*mag-.5f","(p.x+102)*mag-.5f,(p.y+380)*mag-.5f"),
 ("vector<float> zz;","vector<float> zz,alpha;"),
 ("zz(w*h)","zz(w*h),alpha(w*h)"),
 ("void reset(){","void reset(){std::fill(rgb.begin(),rgb.end(),V());std::fill(alpha.begin(),alpha.end(),0.f);"),
 ("zz[n]=z;rgb[n]","zz[n]=z;alpha[n]=1;rgb[n]"),
 ("rgb[n]=mix(rgb[n],col,sat(k));","this->alpha[n]+=sat(k)*(1-this->alpha[n]);rgb[n]=mix(rgb[n],col,sat(k));"),
 ("  relax();","""  relax();
  x=y=0;scale=1;pitch=-1.5f*d2r;roll=.15f*d2r;yaw=(2+1.65f*staging)*d2r;
  pitch+=staging*.82f*d2r;roll+=staging*.61f*d2r;
  eyeX=.6f-.62f*staging;eyeY=-.4f-.27f*staging;smile=.13f;part=0;lipPush=.04f;lift=.45f;lower=-1.4f;
  napeLag=templeLag=beardLag=flyLag=cuffLag=V();
  """)])

# Extend the original portrait's cut-off crown for the wider framing.
edit("beret.h",[(" return p;\n}\ninline V felt",""" float phi=(u-.5f)*pi;
 float zt=sat((v-.12f)/.88f);
 V rim=hem(u);
 float xx=423+275*sinf(phi)-15*cosf(phi);
 float yy=5-204*cosf(phi)-56*sinf(phi);
 p.x+=zt*(xx-rim.x-a*134+b*87);
 p.y+=zt*(yy-rim.y+256);
 p.z-=54*zt*zt;
 return p;
}
inline V felt""")])
