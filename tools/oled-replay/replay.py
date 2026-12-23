"""Run once per clip, using the original V1.5 C menu and light controller."""
import argparse, csv, ctypes as C, json
from pathlib import Path
from fractions import Fraction
from PIL import Image

p=argparse.ArgumentParser()
p.add_argument("timeline",type=Path)
p.add_argument("out",type=Path)
a=p.parse_args()
cfg=json.loads(a.timeline.read_text(encoding="utf-8-sig"))
fps=Fraction(str(cfg["fps"]))
end=int(cfg["duration_ms"])
pre=int(cfg.get("preroll_ms",0))
assert pre>=0
tick=int(cfg.get("tick_ms",16))
assert 0<fps<=240 and 1<=tick<=100 and end>0
adc=cfg["adc"]
assert adc and adc[0][0]==0 and all(-1<=v<=4095 for t,v in adc)
assert all(x[0]<y[0] for x,y in zip(adc,adc[1:]))
bits={"KEY1":2,"KEY2":1,"KEY3":4}
keys=[(t,t+d,bits[k]) for t,k,d in cfg["keys"]]
assert all(0<=t<u for t,u,b in keys)
a.out.mkdir(parents=True,exist_ok=False)
dll=C.CDLL(str(Path(__file__).resolve().with_name("oled.dll")))
dll.start.restype=dll.step.restype=None
dll.step.argtypes=[C.c_uint32,C.c_int,C.c_int,C.POINTER(C.c_ubyte),C.POINTER(C.c_int)]
fb=(C.c_ubyte*1024)()
state=(C.c_int*12)()
dll.start()
t=i=n=0
with (a.out/"states.csv").open("w",newline="",encoding="utf-8") as f:
 w=csv.writer(f)
 w.writerow("frame,time_ms,tick_ms,adc,auto,lamp1,lamp2,lamp3,limit,brightness,invert,sleep_s,motion,darkness,power,contrast".split(","))
 while (ms:=n*1000/fps)<end:
  while t<=ms+pre:
   while i+1<len(adc) and adc[i+1][0]<=t:i+=1
   mask=0
   for start,stop,b in keys:
    if start<=t<stop:mask|=b
   dll.step(t,mask,adc[i][1],fb,state)
   t+=tick
  level=state[11] if state[10] else 0
  pixels=bytes(level if fb[(y//8)*128+x] & (1<<(y%8)) else 0 for y in range(64) for x in range(128))
  Image.frombytes("L",(128,64),pixels).save(a.out/f"{n:06}.png")
  w.writerow([n,round(float(ms),3),t-tick,adc[i][1],*state])
  n+=1
print(n,"frames",a.out)
