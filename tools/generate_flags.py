from PIL import Image, ImageDraw
from pathlib import Path
import math
out=Path(__file__).resolve().parents[1]/'src/flags'
out.mkdir(exist_ok=True)
S=4;W=30*S;H=20*S
for i in range(9):
 im=Image.new('RGB',(W,H),'white');d=ImageDraw.Draw(im)
 def rect(box,color):d.rectangle(tuple(int(v*S) for v in box),fill=color)
 def star(x,y,r,color):
  pts=[((x+math.sin(n*math.pi/5)*r*(1 if n%2==0 else .4))*S,(y-math.cos(n*math.pi/5)*r*(1 if n%2==0 else .4))*S) for n in range(10)];d.polygon(pts,fill=color)
 if i==0:
  rect((0,0,30,20),'#009b3a');d.polygon([(15*S,2*S),(28*S,10*S),(15*S,18*S),(2*S,10*S)],fill='#ffdf00');d.ellipse((9*S,4*S,21*S,16*S),fill='#002776');d.line((10*S,8*S,20*S,11*S),fill='white',width=2*S)
 elif i==1:
  rect((0,0,30,20),'#012169');d.line((0,0,W,H),fill='white',width=5*S);d.line((W,0,0,H),fill='white',width=5*S);d.line((0,0,W,H),fill='#c8102e',width=2*S);d.line((W,0,0,H),fill='#c8102e',width=2*S);rect((12,0,18,20),'white');rect((0,7,30,13),'white');rect((13,0,17,20),'#c8102e');rect((0,8,30,12),'#c8102e')
 elif i==2:
  rect((0,0,30,5),'#aa151b');rect((0,5,30,15),'#f1bf00');rect((0,15,30,20),'#aa151b');rect((7,8,10,12),'#aa151b');rect((6,8,6.5,13),'white');rect((10.5,8,11,13),'white')
 elif i in (3,5):
  rect((0,0,10,20),'#009246' if i==3 else '#002395');rect((20,0,30,20),'#ce2b37' if i==3 else '#ed2939')
 elif i==4:
  rect((0,0,30,20/3),'black');rect((0,20/3,30,40/3),'#dd0000');rect((0,40/3,30,20),'#ffce00')
 elif i==6:
  rect((0,20/3,30,40/3),'#0039a6');rect((0,40/3,30,20),'#d52b1e')
 elif i==7:
  rect((0,0,30,20),'#de2910');star(5,5,3,'#ffde00')
  for x,y in [(10,2),(12,4),(12,7),(10,9)]:star(x,y,1,'#ffde00')
 else:
  rect((0,0,30,20/3),'#ff9933');rect((0,40/3,30,20),'#138808');d.ellipse((12*S,7*S,18*S,13*S),outline='#000080',width=S)
  for n in range(24):
   a=n*math.pi/12;d.line((15*S,10*S,(15+3*math.sin(a))*S,(10+3*math.cos(a))*S),fill='#000080',width=1)
 im.resize((30,20),Image.Resampling.LANCZOS).save(out/f'{i}.bmp')
