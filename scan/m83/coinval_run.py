import sys; sys.path.insert(0,'/tmp/an83')
from coinval import chain
from collections import Counter
from multiprocessing import Pool
L = [l.split() for l in open('/tmp/an83/orb83.txt') if l.split()[0].isdigit()]
S0 = ''.join(x[0] * int(x[1:]) for x in L[-1][4:]); r0 = int(L[-1][3])
with Pool(2) as p: res = p.starmap(chain, [(s+100, int(sys.argv[2]), S0, r0) for s in range(int(sys.argv[1]))])
st=Counter()
for a,b in res: st+=a
for k,v in sorted(st.items(), key=lambda kv:-kv[1]):
    if isinstance(k,tuple) and k[0]=='BAD': print(v,k)
print({k:v for k,v in st.items() if not isinstance(k,tuple)})
