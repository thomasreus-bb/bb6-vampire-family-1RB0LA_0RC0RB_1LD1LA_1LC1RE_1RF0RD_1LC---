import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt, numpy as np
D=[(1,22,0),(2,85,0),(3,325,0),(4,994,1),(5,1503,1),(6,2226,0),(7,6559,0),(8,19684,0),(9,59111,1),(10,88528,1),(11,132974,1),(12,199707,0),(13,598118,0),(14,1795012,0),(15,5387781,1),(16,8078318,0),(17,24246602,0),(18,72747138,0),(19,218230187,1),(20,327320219,0),(21,981996617,1),(22,1472975306,0)]
k=np.array([x[0] for x in D]); d=np.array([x[1] for x in D],float); v=np.array([x[2] for x in D])
bits=0.585*d
fig,ax=plt.subplots(figsize=(6.3,3.6))
ax.semilogy(k,bits/8,'o-',color='#1f4e79',ms=4,label='Größe von $n$ im Speicher (Byte)')
kk=np.arange(22,37); g=bits[-1]/8*np.sqrt(4.5)**(kk-22)
ax.semilogy(kk,g,'--',color='#1f4e79',alpha=0.6,label='typische Fortsetzung ($\\times 2{,}12$ je innere Bell)')
ax.fill_between(kk,bits[-1]/8*1.5**(kk-22),bits[-1]/8*3.0**(kk-22),color='#1f4e79',alpha=0.08)
for y,t in ((16e9,'16 GB (Notebook)'),(1e12,'1 TB')): ax.axhline(y,color='gray',lw=0.7,ls=':'); ax.text(1,y*1.6,t,fontsize=8,color='gray')
ax.axvline(34,color='#a00',lw=0.8); ax.text(27.3,2e14,'frühestmöglicher Halt',fontsize=8,color='#a00')
for i in range(len(k)):
    if v[i]: ax.plot(k[i],bits[i]/8,'s',color='orange',ms=5)
ax.plot([],[],'s',color='orange',label='Bell mit Variante 1')
ax.set_xlabel('Nummer $k$ der inneren Bell'); ax.set_ylabel('Byte'); ax.legend(fontsize=7.5,loc='lower right'); ax.grid(alpha=0.2)
fig.tight_layout(); fig.savefig('growth.png',dpi=220)
