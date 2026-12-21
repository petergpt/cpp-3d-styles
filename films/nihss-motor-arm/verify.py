"""Run from a render output directory with Python 3.9+."""
from pathlib import Path
import csv, math, struct

def boxes(raw):
    while len(raw) >= 8:
        size, tag = struct.unpack(">I4s", raw[:8])
        assert 8 <= size <= len(raw), tag
        yield tag.decode("ascii"), raw[8:size]
        raw = raw[size:]

def verify(path, count, w, h):
    data = Path(path).read_bytes()
    moov = dict(boxes(data))["moov"]
    assert sum(k=="trak" for k,_ in boxes(moov)) == 1
    mdia = dict(boxes(dict(boxes(moov))["trak"]))["mdia"]
    info = dict(boxes(mdia))
    assert info["hdlr"][8:12] == b"vide"
    stbl = dict(boxes(dict(boxes(info["minf"]))["stbl"]))
    assert stbl["stsd"][12:16] == b"avc1"
    assert struct.unpack(">HH",stbl["stsd"][40:44]) == (w,h)
    assert int.from_bytes(stbl["stsz"][8:12],"big") == count
    ticks = sum(n*d for n,d in struct.iter_unpack(">II",stbl["stts"][8:]))
    mdhd=info["mdhd"]
    scale=struct.unpack_from(">I",mdhd,20 if mdhd[0] else 12)[0]
    assert abs(ticks/scale-count/30) < .003
    print(path, w,h,count,"frames",round(ticks/scale,5),"s")

verify("NIHSS_Motor_Arm.mp4",600,1920,1080)
with open("NIHSS_Motor_Arm.csv",newline="") as f:
    data=list(csv.DictReader(f))
assert len(data)==1800
for j in range(2):
    ys=[]
    for i in range(300):
        n=j*300+i
        pts={}
        for r in data[3*n:3*n+3]:
            assert int(r["frame"])==n and r["item"]==["5a","5b"][j]
            assert abs(float(r["t_s"])-i/30)<1e-6
            pts[r["joint"]]=tuple(float(r[k+"_m"]) for k in "xyz")
            assert 0<float(r["x_px"])<1920 and 0<float(r["y_px"])<1080
        assert abs(math.dist(pts["shoulder"],pts["elbow"])-0.2612443)<1e-6
        assert abs(math.dist(pts["elbow"],pts["wrist"])-0.2614196)<1e-6
        ys.append(pts["wrist"][1])
    drops=[(ys[0]-y)*100 for y in ys]
    assert max(abs(a-b) for a,b in zip(ys,ys[1:]))<.006
    if j: assert 18<drops[-1]<22
    else: assert max(map(abs,drops))<1.2
    print("Final wrist drop (cm)",round(drops[-1],3))
