import re,sys
g3={l.split()[0] for l in open('g3.txt')}
def rd(f):
    o=[]
    for l in open(f):
        i=l.split()[0];tm=l.split()[1]
        for m in re.finditer(r'\| ([LR]) ext (\d+) exp ([-\d.]+) bells (\d+) pauses (\d+) ratio ([\d.]+) sd ([\d.]+):([^|]*)',l):
            o.append((i,tm,m[1],int(m[2]),float(m[3]),int(m[4]),int(m[5]),float(m[6]),float(m[7]),m[8].strip()))
    return o
if __name__=='__main__':
    r=rd(sys.argv[1]); B=[x for x in r if x[5]>=5 and x[3]>300]
    B.sort(key=lambda x:x[8]/max(.05,__import__('math').log(x[7]+1e-9)))
    seen=set(); print(len({x[0] for x in r}),'machines',len({x[0] for x in B}),'with >=5 bells')
    for x in B: print(x[0],'*' if x[0] in g3 else ' ',x[1],x[2],'ext',x[3],'exp',x[4],'bells',x[5],'/',x[6],'ratio',x[7],'sd',x[8],'|',x[9][-60:])
