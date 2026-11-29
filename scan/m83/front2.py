import sys,time,itertools; sys.path.insert(0,'/tmp/an83')
from halt83c import prob
D=int(sys.argv[1]); tail=(24,6,32,6)
res=[]
for f in list(range(4,16))+[54,55]:
  for r in (1,3):
    for mid in [(2,11,5,11,5,6),(2,11,5,6),(1,8),(1,11,5,6),(1,6),(1,5),(2,17,5,6),(1,12)]:
      S=(f,)+mid+tail
      p=prob(r,1,S,D)
      if p>0: res.append((p,r,S)); print('%.4g'%p,r,S,flush=True)
print('done',len(res))
