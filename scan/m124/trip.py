# distances between 3 / 4 neighbouring fronts in runs from start words like the real ones (first run changed)
import subprocess,random,sys,time,re
seed=int(sys.argv[1]); end=time.time()+60*float(sys.argv[2]); random.seed(seed); base=[l.replace(' ','').strip() for l in open('base2.txt')]
f=open(f'trip_{seed}.txt','w')
while time.time()<end:
    b=random.choice(base); m=re.search(r'\d+',b[1:]); r=int(m.group())*1; r2=random.randrange(r//2,2*r)
    w=b[0]+b[1:].replace(str(r),str(r2),1)
    try: o=subprocess.run(['./sp124','spans',w,'1'+'0'*17],capture_output=True,text=True,timeout=20).stdout
    except subprocess.TimeoutExpired: f.write('timeout\n'); f.flush(); continue
    for l in o.split('\n'):
        m=re.match(r'10\^(\d+): (-?\d+) / (-?\d+) / (-?\d+) ;(.*)',l)
        if m and 9<=int(m.group(1))<17: f.write(' '.join(m.groups()[:4])+' ;'+m.group(5)[:110]+'\n')
    f.write('run %s\n'%('halt' if 'this word halts' in o else 'ok')); f.flush()
