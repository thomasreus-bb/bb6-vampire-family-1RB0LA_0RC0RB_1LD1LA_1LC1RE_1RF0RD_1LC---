import subprocess,re,random,sys
sys.path.insert(0,'.'); from word124 import full
def exp(s):
    s=re.sub(r'\((\d+)(?:x(\d+))?\)',lambda m:('['+m.group(1)+']|')*int(m.group(2) or 1),s)
    o=[]
    for t in re.findall(r'\[\d+\]|\|\{\d+\}|\||\d+',s):
        if t[0]=='[': o+= [1,3]*int(t[1:-1])
        elif t[0]=='|': o+=[1,4]*(int(t[2:-1]) if len(t)>1 else 1)
        else: o.append(int(t))
    while o and o[-1]==0:o.pop()
    return o
ts=sorted(set(list(range(1,200))+[random.randrange(200,40000) for _ in range(100)]))
out=subprocess.run(['./grp124','words']+list(map(str,ts)),capture_output=True,text=True).stdout.split('\n')
d={int(l.split(' ',1)[0]):exp(l.split(' ',1)[1]) for l in out if l.strip()}
c,M=2,[1,3]; ok=bad=0
for t in range(1,ts[-1]+1):
    c,M=full(c,M)
    if t in d:
        if d[t]==[c]+M: ok+=1
        else: bad+=1; print('DIFF',t) if bad<4 else 0
print('blank run: equal',ok,'different',bad)
# random words
random.seed(int(sys.argv[1]) if len(sys.argv)>1 else 1); ok=bad=h=0
for _ in range(1500):
    w=[random.choice([1,2,4,5])]; 
    for _ in range(random.randrange(2,9)): w+= [1,3]*random.choice([0,1,2,5,20,33,60])+random.choice([[1,4],[1,4],[3],[1],[1,1],[3,1],[2],[4],[0]])
    w+=[1,4]*random.randrange(0,30)+[1,3]
    if any(w[i]==0 and w[i+1]==0 for i in range(len(w)-1)): continue
    n=random.randrange(1,900); r=(w[0],w[1:])
    for t in range(n):
        r=full(*r)
        if r is None: break
    o=subprocess.run(['./grp124','from',str(n),''.join(map(str,w))],capture_output=True,text=True).stdout
    if r is None: good='HALT' in o; h+=1
    else: good='HALT' not in o and exp(o.strip().split('\n')[-1])==[r[0]]+r[1]
    if good: ok+=1
    else: bad+=1; print('DIFF',n,''.join(map(str,w)),o[-200:]) if bad<4 else 0
print('random words: equal',ok,'different',bad,'(halting',h,')')
