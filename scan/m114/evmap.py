# event map `next` of busy-beaver-explorer (lean/EvState.lean, proved there), translated line by line to Python
import re,sys
import os
SRC=os.environ.get("EVSTATE","/home/claude/ext/bbe/holdouts/1RB1RF_1LC1LB_1RD1LD_1RE0RA_---0LB_0LF0RC/lean/EvState.lean") # file of the explorer
def load(path=SRC):
    t=open(path).read(); t=t[t.index("def next : S"):t.index("def Rel")]; out=["def nxt(ev):"," K=ev[0]"]
    for L in t.split("\n")[1:]:
        ind=len(L)-len(L.lstrip()); x=L.strip()
        if not x: continue
        m=re.match(r"\| \.(k\d+) (.*) =>$",x)
        if m: v=m.group(2).split(); out.append(" "*1+f"if K=='{m.group(1)}':"); out.append(" "*2+(",".join(v)+",=ev[1:]")); continue
        x=x.replace("/","//"); b=" "*(ind-2)
        if x.startswith("if "): out.append(b+re.sub(r"(?<![<>=!])=(?!=)","==",x[:-5])+":")
        elif x=="else": out.append(b+"else:")
        elif x=="none": out.append(b+"return None")
        else:
            m=re.match(r"some \(\.(k\d+) (.*)\)$",x); a=m.group(2); parts=[];d=0;c=""
            for ch in a:
                if ch=="(": d+=1
                if ch==")": d-=1
                if ch==" " and d==0: parts.append(c);c=""
                else: c+=ch
            parts.append(c); out.append(b+f"return ('{m.group(1)}',"+",".join(parts)+",)")
    src="\n".join(l if i==0 else l for i,l in enumerate(out)); g={}; exec(src,g); return g['nxt']
nxt=load()
S0=('k0',0,0,0,0,0)
def runs(ev): # run list of an event
    k,*v=ev; r=lambda x,c:[x]*c
    n=v[0]; 
    return {'k0':lambda n,p,b,c,d:[3]+r(2,n+3)+r(3,p+6)+[2]+r(3,b+2)+[0]+r(3,c)+[4]+r(3,d+1)+[1],
     'k1':lambda n,p,b:[3]+r(2,n+12)+r(3,p+10)+[1,0]+r(3,b)+[1],'k2':lambda n,p,a:[3]+r(2,n+1)+r(3,p+3)+[0]+r(3,a)+[1],
     'k3':lambda n,p,a,b:[3]+r(2,n+1)+r(3,p+3)+[0]+r(3,a)+[4]+r(3,b+1)+[1],'k4':lambda n,p,a,b:[3]+r(2,n+5)+r(3,p+5)+[0]+r(3,a+1)+[0]+r(3,b+1)+[1],
     'k5':lambda n,a,b,c:[3]+r(2,n+4)+r(3,3)+[0]+r(3,a+4)+[4]+r(3,b)+[4]+r(3,c+1)+[1],'k6':lambda n,p,b,c:[3]+r(2,n+2)+r(3,p+6)+[2]+r(3,b+1)+[0]+r(3,c+1)+[1],
     'k7':lambda n,p,b,c:[3]+r(2,n+12)+r(3,p+10)+[1,0]+r(3,b)+[4]+r(3,c+1)+[1],'k8':lambda n,p,a,b,c:[3]+r(2,n+8)+r(3,p+9)+[0]+r(3,a+4)+[0]+r(3,b)+[4]+r(3,c+1)+[1],
     'k9':lambda n,p:[3]+r(2,n+29)+r(3,p+24)+[1],'k10':lambda p,a:[3]+r(3,3)+[0]+r(3,p+2)+[4]+r(3,a+1)+[1],'k11':lambda p:[3]+r(3,3)+[0]+r(3,p+5)+[1],'k12':lambda a:[4]+r(3,2)+[0]+r(3,2)+[4]+r(3,a+5)+[1]}[k](*v)
def ev(form,n,p,f,e): # forms of the walk -> events
    return {'k3':('k3',n,p,f,e),'k4':('k4',n,p,f-1,e),'k6':('k6',n,p,f-1,e),'k7':('k7',n,p,f,e),'a':('k0',n,n+2,p,f-1,e),'b':('k0',n,n,p,f-1,e)}[form]
