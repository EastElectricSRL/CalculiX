"""python check.py FOLDER : matrices of the decks ax_*.inp against the values from theory (rigid translation, one entry) and against T*A*T^T of ax_global"""
import sys,os,math
F=sys.argv[1]; bad=0
def T(deck,n):
    x,y=[(0,0),(1,0),(1,1),(0,1)][(n-1)%4]; low=n<5; I=[[1,0,0],[0,1,0],[0,0,1]]; R=[[0,1,0],[-1,0,0],[0,0,1]]
    if deck=='ax_two':
        a=math.pi/6 if low else math.atan2(y+1,x+1); c,s=math.cos(a),math.sin(a); return [[c,s,0],[-s,c,0],[0,0,1]]
    return I if deck=='ax_global' else R if low==(deck!='ax_last') else I
def rd(deck,e):
    dof=[tuple(map(int,l.split('.'))) for l in open(f'{F}/{deck}.dof')]; A={}
    for l in open(f'{F}/{deck}.{e}'):
        i,j,v=l.split(); i,j=dof[int(i)-1],dof[int(j)-1]; A[i,j]=A[j,i]=float(v)
    return A
nodes=range(1,9); G={e:rd('ax_global',e) for e in ('sti','mas')}
for deck in ('ax_global','ax_first','ax_unused','ax_last','ax_two'):
    for e in ('sti','mas'):
        A=rd(deck,e); big=max(map(abs,A.values())); t={n:T(deck,n) for n in nodes}; r=0
        for g in range(3):
            u={(n,k+1):t[n][k][g] for n in nodes for k in range(3)}; w={i:sum(A.get((i,j),0)*u[j] for j in u) for i in u}
            r=max(r,max(map(abs,w.values()))/big if e=='sti' else abs(sum(u[i]*w[i] for i in u)-3))
        d=max(abs(A.get(((i,a+1),(j,b+1)),0)-sum(t[i][a][k]*G[e].get(((i,k+1),(j,l+1)),0)*t[j][b][l] for k in range(3) for l in range(3))) for i in nodes for j in nodes for a in range(3) for b in range(3))/big
        ok=r<1e-10 and d<1e-10 and (e=='sti' or deck!='ax_global' or abs(A[(1,1),(5,1)]-1/18)<1e-12); bad+=not ok; print('ok ' if ok else 'BAD',deck,e,'rigid translation %.1e'%r,'T*A*T^T %.1e'%d,*(['(1.1,5.1)=%.5f (1.1,5.2)=%.5f'%(A[(1,1),(5,1)],A[(1,1),(5,2)])] if e=='mas' else []))
for deck in ('ax_global','ax_first','ax_unused','ax_last','ax_two'):
    if os.path.exists(f'{F}/{deck}.log'):
        w='global' if deck=='ax_global' else 'local'; ok=f'node and {w} direction per entry' in open(f'{F}/{deck}.log',encoding='latin-1').read(); bad+=not ok; print('ok ' if ok else 'BAD',deck,'message',w)
sys.exit(bad>0)
