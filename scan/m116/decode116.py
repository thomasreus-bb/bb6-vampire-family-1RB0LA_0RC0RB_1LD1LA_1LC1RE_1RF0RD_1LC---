import re,sys
K=int(sys.argv[2]) if len(sys.argv)>2 else 20
def tape_of(line):
    body=line.split('|',1)[1]
    left,right=body.split('||')
    parts=[]
    for tok in left.split()+right.split():
        w,n=tok.split('^'); parts.append(format(int(w,16),'0%db'%K)*int(n))
    return ''.join(parts).strip('0')
TOK=[('X','1111001100110'+'0'),('Y','111100111100'),('B','1111111100')]
def enc(tape):
    out=[];i=0;n=len(tape)
    while i<n:
        if tape.startswith('11110011110',i) and i+11==n: out.append('E'); i=n; break
        for name,w in TOK:
            if tape.startswith(w,i): out.append(name); i+=len(w); break
        else:
            j=i
            # raw chunk until next token start
            while j<n and not any(tape.startswith(w,j) for _,w in TOK) and not (tape.startswith('11110011110',j) and j+11==n): j+=1
            out.append('['+tape[i:j]+']'); i=j
    res=[];j=0
    while j<len(out):
        if out[j]=='B':
            k=j
            while k<len(out) and out[k]=='B': k+=1
            res.append('B^%d'%(k-j) if k-j>1 else 'B'); j=k
        else: res.append(out[j]); j+=1
    return ' '.join(res)
for line in open(sys.argv[1]):
    if not line.startswith('BELL'): continue
    f=line.split()
    t=tape_of(line)
    print('Bell %s %s width %d: %s'%(f[1],f[2],len(t),enc(t)))
