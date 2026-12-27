import subprocess,random,sys,shutil,os
from walk import *; from finish import fate,known; from fin import last
sys.set_int_max_str_digits(0)
for f0 in (100000,101234,102345,103456,104567,105678,106789,107890,110000,112000):
    shutil.rmtree('dy',ignore_errors=True); os.mkdir('dy'); subprocess.run(['./drv','dy',str(f0),'150','15','6','15000','3000'],capture_output=True)
    R,s,f,n,p,V=last('dy'); a=known(s,n,p,f,103352228709,V)
    s2,n2,p2,g=0,F0,0,f0
    while g>=4 or (s2,)==(9,): s2,n2,p2,l=rnd(s2,n2,p2); g-=l
    b=fate("k3 k4 k6 k7 a b".split()[s2],n2,p2,g,103352228709)[:2]; print(f0,a,b,"ok" if a==b else "DIFFERENT")
