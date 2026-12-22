def mk(M):
    T={}
    for i,x in enumerate(M.split('_')):
        for b in (0,1):
            y=x[3*b:3*b+3]; T[(i,b)]=None if y[0]=='-' else (int(y[0]),1 if y[1]=='R' else -1,ord(y[2])-65)
    return T
def recs(M,N):
    # sequence of tapes at new left records (span of nonzero cells), as strings
    T=mk(M);t={};p=s=0;lo=0;o=[]
    for n in range(N):
        w,m,q=T[(s,t.get(p,0))]; t[p]=w;p+=m;s=q
        if p<lo: lo=p; o.append((n+1,'ABCDEF'[s],''.join(str(t.get(i,0)) for i in range(min(t),max(t)+1)).strip('0')))
    return o
a=recs('1RB1RF_1LC1LF_---1LD_1LE0RA_1RE1LB_1RD0LD',400000); b=recs('1RB1RF_1LC1LF_---1LD_1LE0RA_1LF1LB_1RD0LD',400000)
print(len(a),len(b)); ta=[x[1:] for x in a]; tb=[x[1:] for x in b]
print('identical sequence of (state,tape) at left records:',ta[:min(len(a),len(b))]==tb[:min(len(a),len(b))]); sa=set(ta); print('common',sum(x in sa for x in tb)); print(a[-1][:2],b[-1][:2],a[:4],b[:4])
print('lags',[y[0]-x[0] for x,y in zip(a,b)][:12],[y[0]-x[0] for x,y in zip(a,b)][-4:])
