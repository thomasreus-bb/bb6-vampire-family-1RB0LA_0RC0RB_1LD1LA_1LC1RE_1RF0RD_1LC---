import sys
from drain140 import *
for name in ('140','118','129'):
    L=rle(START[name]); n=0
    for e in range(4200): n+=era(L)
    A=digits(L); log=[]
    predict(A,None,log,int(sys.argv[1]))
    nb=[(min(x[2]),x[1],x[0]) for x in log if x[2]]; nb.sort()
    print('no.',name,'state after 4200 eras: about 10^%d steps, %d digits'%(2*n.bit_length()*0.30103,len(A)),'; collapses ahead computed',len(log),'up to period %.3g'%log[-1][0],'(1 period = about 0.24 decades of steps)')
    print('   smallest digit within two places of an empty digit:',nb[:4])
    print('   first collapses (period, place, neighbours):',[(round(x[0]),x[1],x[2]) for x in log[:3]],flush=True)
