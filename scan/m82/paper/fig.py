import numpy as np, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
TM='1LB0LE_0RC1RE_0LD1RD_1LA1RF_1RC0LA_0RB---'
W=np.zeros((6,2),int);M=np.zeros((6,2),int);Q=np.zeros((6,2),int)
for q in range(6):
    for b in range(2):
        x=TM[q*7+3*b:q*7+3*b+3]
        if x[0]=='-': W[q,b]=-1
        else: W[q,b]=int(x[0]);M[q,b]=1 if x[1]=='R' else -1;Q[q,b]=ord(x[2])-65
def run(N,rows,width,off):
    t=np.zeros(width,np.uint8); p=off; s=0; img=np.zeros((rows,width),np.uint8); hp=np.zeros(rows,int); dt=N//rows; r=0
    tl=t.tolist(); Wl=W.tolist();Ml=M.tolist();Ql=Q.tolist()
    for k in range(N):
        c=tl[p]; tl[p]=Wl[s][c]; p+=Ml[s][c]; s=Ql[s][c]
        if (k+1)%dt==0 and r<rows: img[r]=tl; hp[r]=p; r+=1
    return img,hp
for name,N,rows,width,off,xr in (('st_big',3500000,1400,3200,3150,(700,3170)),('st_small',3000,750,140,130,(55,136))):
    img,hp=run(N,rows,width,off)
    img=img[:,xr[0]:xr[1]]
    fig=plt.figure(figsize=(6.3,4.6 if name=='st_big' else 4.2)); ax=fig.add_axes([0.1,0.1,0.88,0.86])
    ax.imshow(img,cmap='Greys',aspect='auto',interpolation='nearest',extent=(xr[0]-off,xr[1]-off,N,0))
    if name=='st_small': ax.plot(hp-off+0.5,np.arange(1,rows+1)*(N//rows),'.',ms=1.2,color='red')
    ax.set_xlabel('Zelle (0 = Startzelle)'); ax.set_ylabel('Schritt')
    fig.savefig(name+'.png',dpi=220); print(name,'done')
