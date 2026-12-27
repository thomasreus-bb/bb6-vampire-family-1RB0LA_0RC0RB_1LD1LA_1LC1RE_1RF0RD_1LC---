import subprocess,random
from evmap import *
def strip(l):
    while l and l[-1]==0: l=l[:-1]
    return l
def visits(rs,N): 
    o=subprocess.run(['./raw','1'],input=f"{N} "+" ".join(map(str,rs))+"\n",capture_output=True,text=True).stdout.split("\n"); return [strip(list(map(int,l.split()[1:]))) for l in o if l.startswith("V")],[l for l in o if l[:1] in "HOE"][0]
def match(evs,vis):
    i=0
    for e in evs:
        r=strip(runs(e))
        while i<len(vis) and vis[i]!=r: i+=1
        if i==len(vis): return False
    return True
# blank run
v,end=visits([],3*10**7); print("blank:",len(v),"visits",end)
e=S0=None
from evmap import ev as EV
s=None
for x in v:
    if x==[3]+[2]*3+[3]*6+[2,3,3,0,4,3,1]: s=('k0',0,0,0,0,0)
print("event at step 1096 found:",s is not None); evs=[s]
while len(evs)<60 and max(evs[-1][1:])<3000: evs.append(nxt(evs[-1]))
k=0
while k<len(evs) and match(evs[:k+1],v): k+=1
print("events of the blank run found in order:",k)
random.seed(5); ok=bad=halts=0
for _ in range(400):
    f=random.randint(1,4); st=EV(random.choice(['k3','k4','k6','k7']),random.randint(9,60),random.randint(3,40),f,random.randint(1,9)); es=[st]; h=False
    while max(es[-1][1:])<150 and len(es)<200:
        q=nxt(es[-1]); 
        if q is None: h=True;break
        es.append(q)
    v,end=visits(runs(st),4*10**7 if h else 3*10**6)
    if h: g=end.startswith("HALT") and match(es[1:],v); halts+=1
    else: # as far as it was run
        k=0
        while k<len(es)-1 and match(es[1:k+2],v): k+=1
        g=k>=2 and not end.startswith("HALT") or k==len(es)-1
    ok+=g;bad+=not g
print("random starts: agree",ok,"differ",bad,"halting ones among them",halts)
