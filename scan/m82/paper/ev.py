import re,sys
TM='1LB0LE_0RC1RE_0LD1RD_1LA1RF_1RC0LA_0RB---'
T={}
for q in range(6):
    for b in range(2):
        x=TM[q*7+3*b:q*7+3*b+3]; T[q,b]=None if x[0]=='-' else (int(x[0]),1 if x[1]=='R' else -1,ord(x[2])-65)
N=int(sys.argv[1]); t=bytearray(2000000); p=1000000; s=0; lo=hi=p; out=[]
for k in range(N):
    r=T[s,t[p]]
    if r is None: print('HALT'); break
    t[p]=r[0]; p+=r[1]; s=r[2]
    if p<lo:
        lo=p
        if s==1:
            w=''.join('01'[c] for c in t[p+1:hi+2]).rstrip('0')
            m=re.match(r'^10((?:001)*)',w)
            if m: n=len(m[1])//3; out.append((k+1,n,w[2+3*n:]))
            else: out.append((k+1,-1,w[:60]))
    hi=max(hi,p)
for x in out: print(*x)
print('cells',hi-lo+1)
