import re
TM='1RB0LB_1RC0LA_1RD---_0RE1LD_1LF0RF_1LA1RB'
def parse_tm(s):
    d={}
    for i,g in enumerate(s.split('_')):
        for b in (0,1):
            x=g[3*b:3*b+3]
            d[('ABCDEF'[i],b)]=None if x=='---' else (int(x[0]),1 if x[1]=='R' else -1,x[2])
    return d
T=parse_tm(TM)
B='1111111100'
def wbits(w):
    out=''
    for tok in re.findall(r'\d+|[._]+',w):
        if tok.isdigit(): out+='1'*int(tok)
        elif tok=='.': out+='00'
        else: out+='00'*len(tok)
    return out
def wname(bits):
    runs=[(m.start(),len(m.group())) for m in re.finditer(r'1+',bits)]
    s=str(runs[0][1])
    for (a,la),(b,lb) in zip(runs,runs[1:]):
        g=b-(a+la); s+=('.' if g==2 else '_'*(g//2) if g%2==0 else '?%d?'%g)+str(lb)
    return s
def clusters(tape):
    runs=[(m.start(),len(m.group())) for m in re.finditer(r'1+',tape)]
    out=[];cur=None
    for s,L in runs:
        if L!=8:
            if cur and s-cur[1]<=4: cur[1]=s+L
            else: cur=[s,s+L]; out.append(cur)
    return out
def local(w,mode,K=4):
    """mode 'N': normal sweep (right neighbour turns), 'R': right end reached after w."""
    left='1111100'
    wb=wbits(w)
    if mode=='N': right=B*3+'1111000011110'+'0'+B*2+'1111001111'
    else: right=B*3+'111111111111'
    tape='0'+left+B*K+wb+'00'+right
    pad=200
    cells=[0]*pad+[int(c) for c in tape]+[0]*pad
    h=pad; st='D'; steps=0
    while True:
        tr=T[(st,cells[h])]
        if tr is None: return ('HALT',)
        cells[h]=tr[0]; h+=tr[1]; st=tr[2]; steps+=1
        if h==pad-1: break
        if steps>10**6: return ('LONG',)
    out=''.join(map(str,cells[pad-1:])).rstrip('0')
    # word start position originally
    w0=1+len(left)+10*K+1  # +1 because out starts at pad-1
    cl=clusters(out)
    # clusters: those starting after left region
    mid=[c for c in cl if c[0]>=8]
    # identify right turner: last clusters belong to right part
    rstart=w0+len(wb)+2+30
    inner=[c for c in mid if c[0]<rstart-4]
    rpart=out[rstart-2:]
    passed = rpart.rstrip('0')!=('0'+'0'+ (right)).rstrip('0')[0:0] or True
    words=[(c[0]-w0,wname(out[c[0]:c[1]])) for c in inner]
    rw=[(c[0]-rstart,wname(out[c[0]:c[1]])) for c in mid if c[0]>=rstart-4]
    return st,steps,words,rw
if __name__=='__main__':
    for w in ['4.4','12','4__4','4','16','4.12','20','4.2.2','10.2','6']:
        print(w,'N',local(w,'N'))
        print(w,'R',local(w,'R'))
