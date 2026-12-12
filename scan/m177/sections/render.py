import sys,struct,numpy as np
from PIL import Image,ImageDraw,ImageFont
F=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',14); FB=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',16)
def render(k,crop_frac=1.0,out=None,title=None,src=None):
    b=open(src or f'zoom{k}.bin','rb').read()
    rows,bins=struct.unpack('ii',b[:8]); xa,xb,t0=struct.unpack('qqq',b[8:32]); o=32
    img=np.frombuffer(b[o:o+800*1000],np.uint8).reshape(800,1000)[:rows,:bins]; o+=800*1000
    hb=np.frombuffer(b[o:o+4*800],np.int32)[:rows]; o+=4*800
    stp=np.frombuffer(b[o:o+8*800],np.int64)[:rows]
    te=t0+int(0.12*t0)+400; R=int(((stp<=te)&(np.arange(rows)<rows)).sum()); R=max(2,min(R,int(rows*crop_frac))); img=img[:R]; stp=stp[:R]
    f=img.astype(float)/255
    rgb=np.stack([255+0*f, 255-90*f, 255-255*f],-1).astype(np.uint8)   # white -> orange (255,165,0)
    im=Image.fromarray(rgb).resize((1000, max(R,1)*(1 if R>=400 else max(1,400//R))),Image.NEAREST)
    if bins<1000: im=im.resize((1000,im.height),Image.NEAREST)
    W,H=im.size; L,T,Rm,Bm=95,40,20,40
    can=Image.new('RGB',(W+L+Rm,H+T+Bm),'white'); can.paste(im,(L,T)); d=ImageDraw.Draw(can)
    d.rectangle([L-1,T-1,L+W,T+H],outline='black')
    d.text((L,8),title or f'no. 177, section {k}: gap of the turn at step {t0:,}',fill='black',font=FB)
    for j in range(6):   # x ticks: cells
        x=L+int(j*(W-1)/5); cell=xa+round(j*(xb-xa)/5); d.line([x,T+H,x,T+H+5],fill='black'); d.text((x-20,T+H+8),f'{cell:,}',fill='black',font=F)
    for j in range(6):   # y ticks: steps
        y=T+int(j*(H-1)/5); s=int(stp[min(R-1,int(j*(R-1)/5))]); d.line([L-5,y,L,y],fill='black'); d.text((2,y-8),f'{s:,}',fill='black',font=F)
    can.save(out or f'section{k}.png')
render(int(sys.argv[1]),1.0,None,None,sys.argv[2] if len(sys.argv)>2 else None)
