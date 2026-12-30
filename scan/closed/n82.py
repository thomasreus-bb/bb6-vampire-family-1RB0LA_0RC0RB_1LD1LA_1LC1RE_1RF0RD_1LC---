import subprocess,re,sys
TM='1RB0RE_0LC1LE_0RD1LD_1RA1LF_1LC0RA_0LB---'
p=subprocess.Popen(['./srv',TM,'1','B','10','001'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True,bufsize=1)
cache={}
def step(B,res):  # res mod 4
    k=(B,res)
    if k not in cache:
        n=90+(4*len(B)+3)//3; n+=(res-n)%4
        p.stdin.write(f'{n} {B}\n'); st,m,C=p.stdout.readline().split(); m=int(m)
        cache[k]=(int(st),m%2,C)
    return cache[k]
I=re.compile(r'^(0001001|000100001)(0{9,})(1[01]*|)$')
def reload(B,r):
    """all possible next inner starts"""
    todo={(B,r)};seen=set();out=set();first=True;cnt=0
    while todo:
        new=set()
        for B1,r1 in todo:
            for res in (r1,r1+2):
                st,r2,C=step(B1,res); cnt+=1
                if st!=1: out.add(('HALT' if st==0 else 'FAIL',res,B1)); continue
                m=I.match(C)
                if m: out.add((m[1],len(m[2]),m[3],r2))
                elif (C,r2) not in seen: seen.add((C,r2)); new.add((C,r2))
        todo=new
        if cnt>1200: out.add(('MANY',)); break
    return out
if __name__=='__main__':
    for E in ('1','10001','101001'):
        for v in ('0001001','000100001'):
            for b in range(30,38): print(E,v,b,sorted(reload(v+'0'*b+E,1),key=str),flush=True)
