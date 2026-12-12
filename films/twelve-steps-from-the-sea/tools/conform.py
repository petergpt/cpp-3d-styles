#!/usr/bin/env python3
"""Join the native V3 negative to the stereo mix, make a screening copy and check both."""
import argparse, importlib, json, os, subprocess as sp, sys
from pathlib import Path
from types import SimpleNamespace
from seek import index_video

film = importlib.import_module("print")
ROOT = film.ROOT
OPTIONS = SimpleNamespace(width=3840,codec='hevc',crf=16.,preset='medium',vthreads=2)
PREFIX = film.CUT["title"] + " - V3 - "
PRINT = ROOT/"work/prints"
OUT = ROOT/"screening"
CHECKS = ROOT/"work/checks"
MASTER = OUT/(PREFIX+"4K.mp4")
COPY = OUT/(PREFIX+"2160x1080.mp4")
SAMPLES = 48000*film.COUNT//film.FPS
LOCKED_SOUND = 'ecc7e3acbcb772c916032bd7687fbc9c677457a665df3f488464973fc5b97702'

def save(p,value):
    temp = p.with_suffix('.json.tmp')
    temp.write_text(json.dumps(value,indent=2,ensure_ascii=False)+'\n')
    temp.replace(p)

def audio_hash(p):
    args = ['ffmpeg','-nostdin','-v','error','-xerror','-i',p,'-map','0:a:0','-c:a','copy','-f','hash','-hash','sha256','-']
    return sp.check_output(args,text=True).strip().split('=')[-1]

def config(p):
    fields = ('codec_name,codec_tag_string,profile,level,extradata_hash,width,height,'
              'time_base,avg_frame_rate,pix_fmt,color_range,color_space,color_primaries,color_transfer')
    cmd = ['ffprobe','-v','error','-select_streams','v:0','-show_entries','stream='+fields,
           '-show_data_hash','sha256','-of','json',p]
    return json.loads(sp.check_output(cmd))['streams'][0]

def packets(p,n):
    cmd = ['ffprobe','-v','error','-select_streams','v:0','-show_entries',
           'packet=pts,dts,duration,pos,size,flags,data_hash','-show_data_hash','sha256','-of','json',p]
    data = json.loads(sp.check_output(cmd))['packets']
    assert len(data)==n and 'K' in data[0]['flags'] and data[0]['pts']==0,p
    assert sorted(q['pts'] for q in data)==list(range(0,n*1000,1000)),p
    assert all(q['duration']==1000 and q['dts']==(i-2)*1000 for i,q in enumerate(data)),p
    return data

def rename_after_checks(temp,path,width,mix):
    video,sound = film.check(temp,width,film.COUNT,True)
    assert float(video['start_time'])==float(sound['start_time'])==0.
    assert round(float(sound['duration'])*48000)==SAMPLES
    fmt = config(temp)
    assert fmt['time_base']=='1/24000' and fmt['color_range']=='tv'
    assert all(fmt[k]=='bt709' for k in ('color_space','color_primaries','color_transfer'))
    assert (fmt['codec_tag_string'],fmt['pix_fmt'])==(('hvc1','yuv420p10le') if width==3840 else ('avc1','yuv420p'))
    assert audio_hash(temp)==mix
    temp.replace(path)
    film.report('Checked',path.name,round(path.stat().st_size/2**20,1),'MiB')
    return dict(name=path.name,sha256=film.digest(path),bytes=path.stat().st_size,
                frames=film.COUNT,fps=film.FPS,codec=fmt,sample_pairs=SAMPLES,sha256_audio_packets=mix)

def conform(sound, *, retained=None):
    """Join fresh prints and, when supplied, verified prints of unchanged shots.

    The standalone build renders from this source tree. A production assembly
    can supply independently checked receipts from a previous edition. Keep
    those receipts intact, including the original renderer fingerprints.
    """
    retained = {} if retained is None else retained
    assert set(retained).issubset(s['id'] for s in film.SHOTS)
    assert film.FPS==24 and film.COUNT==2946 and len(film.SHOTS)==20
    mix = audio_hash(sound)
    timeline = ['ffconcat version 1.0']
    source = []
    manifest = []
    standard = None
    off = 0
    for s in film.SHOTS:
        p = PRINT/(s['id']+'-'+s['shot']+'.mp4')
        record = json.loads(p.with_suffix('.json').read_text())
        n = s['frames']
        current = film.recipe_for(s,OPTIONS)
        if s['id'] in retained:
            approved = retained[s['id']]
            assert record==approved['receipt'] and approved['sha256']==record['hash'], p
            assert {k:v for k,v in current.items() if k!='sources'}=={k:v for k,v in record['build'].items() if k!='sources'}, p
            assert current['sources'].keys()==record['build']['sources'].keys(), p
        else:
            assert current==record['build'],f'Stale shot {p.name}'
        assert record['hash']==film.digest(p),p
        film.check(p,3840,n)
        fmt = config(p)
        if not standard:
            standard = fmt
        assert fmt==standard,p
        data = packets(p,n)
        source.extend((q['pts']+off*1000,q['dts']+off*1000,q['data_hash']) for q in data)
        manifest.append(dict(id=s['id'],name=p.name,first_frame=off,frames=n,sha256=record['hash']))
        if s['id'] in retained:
            manifest[-1]['original_master'] = retained[s['id']]['master_sha256']
        timeline.extend(["file '"+p.name+"'",f"duration {n/film.FPS:.9f}"])
        film.report(s['id'],s['shot'],off,'to',off+n-1)
        off += n
    assert off==film.COUNT
    edit = PRINT/'timeline.ffconcat'
    edit.write_text('\n'.join(timeline)+'\n')
    temp = MASTER.with_suffix('.writing.mp4')
    args = ['ffmpeg','-nostdin','-v','warning','-xerror','-y','-f','concat','-safe','0',
            '-i',edit,'-i',sound,'-map','0:v:0','-map','1:a:0','-map_metadata','-1','-map_chapters','-1',
            '-c','copy','-tag:v','hvc1','-metadata','title='+film.CUT['title']+' (V3, 4K)',
            '-metadata','comment=An original short film set in Hong Kong',
            '-metadata:s:a:0','language=und','-movflags','+faststart','-video_track_timescale','24000',temp]
    sp.run(args,check=True)
    assert config(temp)==standard
    before = packets(temp,off)
    access = index_video(temp,before,[m['first_frame'] for m in manifest])
    data = packets(temp,off)
    assert config(temp)==standard
    assert access['seek_frames']==[i for i,q in enumerate(data) if 'K' in q['flags']]
    assert [(q['pos'],q['size']) for q in before]==[(q['pos'],q['size']) for q in data]
    assert source==[(q['pts'],q['dts'],q['data_hash']) for q in data]
    result = rename_after_checks(temp,MASTER,3840,mix)
    save(CHECKS/'master.json',dict(**result,segments=manifest,**access))
    film.report(len(access['seek_frames']),'clean seek points, including every cut.')
    film.report('All picture packets and the stereo mix match the source.')

def reduce(videotoolbox=False):
    meta = json.loads((CHECKS/'master.json').read_text())
    assert film.digest(MASTER)==meta['sha256']
    temp = COPY.with_suffix('.writing.mp4')
    scale = ('scale=2160:1080:flags=lanczos+accurate_rnd+full_chroma_int:'
             'in_color_matrix=bt709:out_color_matrix=bt709:in_range=tv:out_range=tv,format=yuv420p,setparams=range=tv:color_primaries=bt709:color_trc=bt709:colorspace=bt709')
    args = ['ffmpeg','-nostdin','-v','warning','-xerror','-y','-threads','4']
    if videotoolbox:
        args += ['-hwaccel','videotoolbox']
    args += ['-i',MASTER,'-map','0:v:0','-map','0:a:0','-map_metadata','-1','-map_chapters','-1',
             '-filter_threads','2','-vf',scale,'-color_range','tv','-colorspace','bt709',
             '-color_primaries','bt709','-color_trc','bt709','-c:v','libx264','-crf','15',
             '-preset','medium','-threads','5','-profile:v','high','-x264-params',
             'keyint=48:min-keyint=12:aq-mode=3:aq-strength=0.8:rc-lookahead=22','-c:a','copy',
             '-metadata','title='+film.CUT['title']+' (V3)','-metadata:s:a:0','language=und',
             '-movflags','+faststart','-video_track_timescale','24000',temp]
    sp.run(args,check=True)
    result = rename_after_checks(temp,COPY,2160,meta['sha256_audio_packets'])
    save(CHECKS/'screen.json',dict(**result,source_sha256=meta['sha256']))

def audit(which):
    name = 'master' if which==MASTER else 'screen'
    p = CHECKS/(name+'-audit.json')
    sp.run([sys.executable,'-u',ROOT/'tools/check_print.py',which,'--out',p],check=True)
    rec = json.loads((CHECKS/(name+'.json')).read_text())
    audit = json.loads(p.read_text())
    assert audit['sha256']==rec['sha256']==film.digest(which)
    assert audio_hash(which)==rec['sha256_audio_packets']
    if rec['sha256_audio_packets']==LOCKED_SOUND:
        assert audit['audio']==dict(LUFS=-21.6,range_lu=21.6,true_peak_dBTP=-3.9)
    assert [(r['id'],r['frames']) for r in audit['shots']]==[(s['id'],s['frames']) for s in film.SHOTS]

if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--sound',type=Path,help="Use the AAC in an existing screening copy or approved M4A")
    ap.add_argument('--videotoolbox',action='store_true',help='Use hardware decoding for the downsample')
    ap.add_argument('--force',action='store_true',help='Replace an existing V3 movie after checking its successor')
    ap.add_argument('actions',nargs='*',help='Select master, screen, check-master, check-screen. Default runs all four.')
    arg=ap.parse_args()
    CHECKS.mkdir(exist_ok=True,parents=True)
    OUT.mkdir(exist_ok=True,parents=True)
    for action in (arg.actions or ['master','screen','check-master','check-screen']):
        if action in ('master','screen'):
            dest=MASTER if action=='master' else COPY
            if dest.exists() and not arg.force:raise FileExistsError(dest)
        if action=='master':
            sound = arg.sound
            if sound is None:
                sp.run(['sh','audition.sh'],cwd=ROOT/'score',check=True)
                sound = ROOT/'score/Twelve Steps - clean mix.m4a'
            elif audio_hash(sound)!=LOCKED_SOUND:
                raise ValueError('The provided AAC does not match the approved mix.')
            conform(sound)
        elif action=='screen':reduce(arg.videotoolbox)
        elif action=='check-master':audit(MASTER)
        elif action=='check-screen':audit(COPY)
        else:ap.error('Unknown action '+action)
