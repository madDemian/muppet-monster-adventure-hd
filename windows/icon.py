"""Own artwork: a spooky castle under the moon."""
from PIL import Image,ImageDraw,ImageFilter
import random
N=1024;random.seed(4)
g=Image.new('RGB',(1,N))
for y in range(N):
    t=y/N;g.putpixel((0,y),(int(38+90*t),int(18+30*t),int(84+60*t)))
im=g.resize((N,N)).convert('RGBA')
glow=Image.new('RGBA',(N,N));d=ImageDraw.Draw(glow);d.ellipse((330,90,930,690),fill=(255,236,150,150));im.alpha_composite(glow.filter(ImageFilter.GaussianBlur(70)))
d=ImageDraw.Draw(im)
for _ in range(40):
    x,y,r=random.randrange(N),random.randrange(480),random.choice((2,3,5));d.ellipse((x-r,y-r,x+r,y+r),fill=(255,255,240,210))
d.ellipse((420,180,840,600),fill=(255,240,176))
for x,y,r in((540,300,40),(700,420,58),(590,480,26),(720,270,22)):d.ellipse((x-r,y-r,x+r,y+r),fill=(240,218,140))
c=(24,14,44)
d.ellipse((-200,770,1224,1500),fill=(34,92,50));d.ellipse((-300,850,900,1500),fill=(24,70,40))
def tower(x,w,top,base=830):
    d.rectangle((x,top,x+w,base),fill=c);d.polygon(((x-26,top),(x+w/2,top-w*1.25),(x+w+26,top)),fill=(92,32,96))
    cx=x+w/2;d.rounded_rectangle((cx-20,top+46,cx+20,top+120),20,fill=(140,255,90))
d.rectangle((250,600,780,860),fill=c)
for x in range(250,780,76):d.rectangle((x,560,x+42,610),fill=c)
tower(190,130,500);tower(430,170,380);tower(710,130,470)
d.pieslice((440,690,590,1010),180,360,fill=(255,170,40));d.rectangle((440,840,590,860),fill=(255,170,40))
def bat(x,y,s):
    d.polygon([(x+a*s,y+b*s) for a,b in((0,0),(10,-10),(30,-18),(60,-4),(44,0),(36,12),(22,4),(10,18),(0,10),(-10,18),(-22,4),(-36,12),(-44,0),(-60,-4),(-30,-18),(-10,-10))],fill=c)
bat(300,230,1.7);bat(860,170,1.2);bat(170,380,1)
m=Image.new('L',(N,N));ImageDraw.Draw(m).rounded_rectangle((0,0,N-1,N-1),225,fill=255);im.putalpha(m)
im.save('icon.png');im.save('icon.ico',sizes=[(n,n) for n in(16,24,32,48,64,128,256)])
p=Image.new('RGBA',(N,N));p.alpha_composite(im.resize((824,824),Image.LANCZOS),(100,100));p.save('icon-mac.png');p.save('icon.icns')
