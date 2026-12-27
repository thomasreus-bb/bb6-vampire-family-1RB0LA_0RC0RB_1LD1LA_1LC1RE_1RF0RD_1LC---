import re
def cells(s):
    n=0
    for a,k,b,c in re.findall(r'\((\d+)(?:x(\d+))?\)|\[(\d+)\]|(\d+)',s):
        if a: n+= (6*int(a)+7)*int(k or 1)
        elif b: n+=6*int(b)
        else: n+=int(c)+1
    return n
for l in open('full.txt'):
    h,w=l.split(' : ',1); t=int(h.split()[3]); W=cells(w)
    nf=len(re.findall(r'\d (?=[\(\[])|\d $',w.replace('(','(')))
    fr=len(re.findall(r'(?:\d )+',w))-1
    walls=sum(int(k or 1) for a,k in re.findall(r'\((\d+)(?:x(\d+))?\)',w))
    print(h.split()[1],'trips %.3g width %.4g width/trips %.4f walls %.3g fronts %d'%(t,W,W/t,walls,fr))
