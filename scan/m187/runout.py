import subprocess,re,itertools,collections
A='100'
D=['1010','0','1110','1']
std=re.compile(r'^(0|1|1110|(1010)+|(1010)*1000|1110(1010)*|1110(1010)*1000)$')
odd=collections.Counter(); halts=[]; runs=0
for dL,dR,n in itertools.product(D,D,range(0,25)):
    tape='10'+A*40+'1010'+A*40+dL+A*n+dR+A*40+'110'
    out=subprocess.run(['./walls',tape,'30000000','D',str(len(tape)-2)],capture_output=True,text=True).stdout
    runs+=1
    if 'HALT' in out: halts.append((dL,dR,n,out.split('\n')[0])); continue
    for line in out.split('\n')[1:]:
        f=line.split()
        if len(f)==2 and not f[1].startswith('LEFT') and not std.match(f[1]): odd[f[1]]+=1
        if len(f)==2 and f[1].startswith('LEFT'): odd[f[1]]+=0
print('runs',runs,'halts',len(halts)); print(halts[:10])
print('non-standard walls:',[(w,c) for w,c in odd.items() if not w.startswith('LEFT')][:40])
print('left-end shapes:',sorted(w for w in odd if w.startswith('LEFT'))[:40])
