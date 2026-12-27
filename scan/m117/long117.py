# long runs with a log of the dangerous words at the first cursor
import sys,time
from cur117 import *
name=sys.argv[1]; sec=float(sys.argv[2]); k,x,n=start(name); S=Sim(k,items(x)); t0=time.time(); f=open(f'long_{name}.txt','w',buffering=1); nx=1; ev={}; live=set()
def danger(S):
    q=S.Q[-7:][::-1]; r=set()
    for i in range(len(q)):
        if q[i:i+3]==['1','1','1']: r.add('1111')
        if q[i:i+3]==['1','1','0'] and i+3<len(q) and q[i+3]==0: r.add('110|')
    return r
births=0; pl=None
try:
    while time.time()-t0<sec:
        S.step(); d=danger(S)
        for e in d-live:
            c=ev[e]=ev.get(e,0)+1
            if c<=40 or c%100==0: f.write('event %s no. %d at round 10^%.1f : %r %r\n'%(e,c,S.rounds.bit_length()*.30103,S.P[-2:],S.Q[-9:][::-1]))
        live=d
        if S.rounds.bit_length()>nx: nx=S.rounds.bit_length()+33; f.write('rounds 10^%.1f ops %d items %d events %r %.0fs\n'%(S.rounds.bit_length()*.30103,S.ops,len(S.P)+len(S.Q),ev,time.time()-t0))
        if S.ops%200000==0 and len(memo[k])>400000: memo[k].clear()
except Halt: f.write('HALT\n')
except Odd as e: f.write('STOP '+str(e)[:1500]+'\n')
R=str(S.rounds); f.write('END %s table %d: rounds %s.%se%d ops %d items %d events %r memo %d\n'%(name,k,R[0],R[1:4],len(R)-1,S.ops,len(S.P)+len(S.Q),ev,len(memo[k]))); f.write(str(S.list())[:3000]+'\n')
