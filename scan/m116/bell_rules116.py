# Digit automaton of no. 116 and the closed-form Bell-to-Bell rule for one digit (checked against the automaton).
# word -> (next word, shift of the word start in cells, head passes?)
NX={'4.4':('12',-2,0),'12':('4__4',8,1),'4__4':('4',8,0),'4':('16',-2,0),'16':('4.12',8,0),
    '4.12':('20',-2,0),'20':('4.4',8,1),
    '4.2.2':('10.2',-2,0),'10.2':('6',8,0),'6':("4'",10,1),"4'":('4.12',-4,0)}   # X path; 4' = 4 with 2 extra leading zeros
# in the sweep that reaches the right end (the Bell sweep) the passing words return differently:
RV={'12':('4.2.2',5),'20':('4.4',5),'6':('2.2',5)}
def need(w,p):
    """arrivals until the p-th pass (the last one is the Bell sweep): (arrivals, new word, total shift)"""
    a=sh=passes=0
    while True:
        n,s,ps=NX[w]; a+=1
        if ps:
            passes+=1
            if passes==p:
                n2,s2=RV[w]; return a,n2,sh+s2
        w=n; sh+=s
def closed(t,p):
    """t: 'Y' (4.4), 'X' (4.2.2) or 'N' (new digit 4.12); p = carries the digit must pass on in this Bell"""
    if t=='Y':
        if p==1: return 2,'4.2.2',3
        return (7*p//2,'4.4',13*p-3) if p%2==0 else (7*(p-1)//2+2,'4.2.2',13*p-10)
    if t=='X':
        if p==1: return 3,'2.2',11
        return (7*p//2-1,'4.4',13*p-11) if p%2==0 else (7*(p-1)//2+1,'4.2.2',13*p-18)
    return (7*p//2-3,'4.2.2',13*p-17) if p%2==0 else (7*(p-1)//2+2,'4.4',13*p-10)
if __name__=='__main__':
    bad=0
    for p in range(1,2000):
        for t,w in (('Y','4.4'),('X','4.2.2'),('N','4.12')):
            if need(w,p)!=closed(t,p): bad+=1
    print('closed form vs automaton, p<2000: mismatches =',bad)
