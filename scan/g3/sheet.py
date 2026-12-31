import sys
from PIL import Image,ImageDraw
def sheet(items,out,cols=4,w=400,h=320):
    rows=(len(items)+cols-1)//cols; S=Image.new('RGB',(cols*(w+8),rows*(h+22)),'white'); d=ImageDraw.Draw(S)
    for i,(p,lab) in enumerate(items):
        x=(i%cols)*(w+8);y=(i//cols)*(h+22); im=Image.open(p).convert('RGB').resize((w,h),Image.BOX); S.paste(im,(x,y+18)); d.text((x+3,y+3),lab,fill='black'); d.rectangle((x,y+18,x+w,y+18+h),outline='gray')
    S.save(out)
if __name__=='__main__':
    ids=[l.split()[0] for l in open(sys.argv[1])]; n=int(sys.argv[3])
    for k in range(0,len(ids),n): sheet([('png/%s.ppm'%i,i) for i in ids[k:k+n]],'%s_%d.png'%(sys.argv[2],k//n))
