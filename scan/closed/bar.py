# which entries of the rest act as a barrier?  many starts, beam search; print the first entries that are never eaten
import subprocess,sys,math,random,time
from collections import Counter
TM,A,q,M,al,start,T,W=sys.argv[1:9]; M=int(M);al=int(al);T=float(T);W=int(W);u='10'; g=math.gcd(M,al); rd=random.Random(int(sys.argv[9]))
p=subprocess.Popen(['./srv4',TM,'0','0',q,A or '-',u],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True,bufsize=1)
cache={}
def ask(B,rr):
    if (B,rr) not in cache:
        n=(200+2*len(B))//2+4; n+=(rr-n)%M; p.stdin.write(f'{n} 0 {B or "-"}\n'); st,m,C=p.stdout.readline().split(); cache[B,rr]=(int(st),int(m),('' if C=='-' else C))
    return cache[B,rr]
E=lambda B:[len(x)-1 for x in B.rstrip('0').split('0')]
t0=time.time(); stat=Counter()
while time.time()-t0<T:
    cache.clear(); B,r=start,0;ok=True
    for _ in range(rd.randint(12,30)):
        rr=rd.choice(range(r%g,M,g)); x,m,C=ask(B,rr)
        if x!=1: ok=False;break
        B,r=C,m%g
    if not ok: continue
    B0=B
    def key(B):
        k=0;m=min(len(B0),len(B))
        while k<m and B[-1-k]==B0[-1-k]: k+=1
        return k
    beam=[(B,r)]; best=key(B0); since=0
    while since<14:
        new=set(); h=False
        for B,r in beam:
            for rr in range(r%g,M,g):
                x,m,C=ask(B,rr)
                if x==0: h=True
                elif x==1 and len(C)<1200: new.add((C,m%g))
        if h: best=0; break
        beam=sorted(new,key=lambda x:(key(x[0]),len(x[0])))[:W]; k=key(beam[0][0]); since=0 if k<best else since+1; best=min(best,k)
    e=E(B0); left=E(B0[len(B0)-best:]) if best else []
    print('entries',len(e),'rest',e[:22],'| kept',len(left),'top of kept',left[:6],'before it',e[len(e)-len(left)-4:len(e)-len(left)],flush=True)
