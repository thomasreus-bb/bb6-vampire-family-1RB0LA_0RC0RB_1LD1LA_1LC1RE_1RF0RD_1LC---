import subprocess,itertools,collections
A='100'; D=['1010','0','1110','1']
halts=[]; tot=0
for dL,dR,n in itertools.product(D,D,range(30,54)):
    tape='10'+A*60+'1010'+A*60+dL+A*n+dR+A*60+'110'
    out=subprocess.run(['./walls',tape,'20000000','D',str(len(tape)-2)],capture_output=True,text=True).stdout
    tot+=1
    if 'HALT' in out: halts.append((dL,dR,n,out.split('\n')[0]))
print('runs',tot,'halts',len(halts))
for h in halts[:30]: print(h)
