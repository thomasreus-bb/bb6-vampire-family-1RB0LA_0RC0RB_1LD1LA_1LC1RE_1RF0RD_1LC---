import glob,re
runs=to=halt=0; dec={}
for f in sorted(glob.glob('trip_[0-9]*.txt')):
    for l in open(f):
        if l.startswith('run'): runs+=1; halt+='halt' in l; continue
        if l.startswith('timeout'): to+=1; continue
        d,a,b,c=map(int,l.split(' ;')[0].split()); q=dec.setdefault(d,[0,0,0,0,0]); q[0]+=1
        s3=0<=b and b*b<10**d; s4=0<=c and c*c<10**d; q[1]+=s3; q[2]+=0<=b<1000; q[3]+=s4; q[4]+=0<=c<1000
        if (0<=b<1000) or s4: print('close:',l.strip()[:150])
print('runs',runs,'timeouts',to,'halts',halt)
for d in sorted(dec): print('decade 10^%d: cases %d ; three fronts closer than sqrt(T) %d, closer than 1000 %d ; four: %d, %d'%(d,*dec[d]))
t=[sum(v[i] for v in dec.values()) for i in range(5)]; print('all: cases %d ; three %d / %d ; four %d / %d'%tuple(t))
