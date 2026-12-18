import erfa, numpy as np, astronomy as A, math, json, time
YR=365.2422; RAD=math.pi/180
WIN={'Cetus':(-12,28),'Orion':(82,96),'Ophiuchus':(238,274)}
def frame(Y):
    P=np.array(erfa.ltpecl(Y)); Q=np.array(erfa.ltpequ(Y))
    E=np.cross(Q,P); E/=np.linalg.norm(E); F=np.cross(P,E); return E,F
def con(E,F,l):
    v=math.cos(l)*E+math.sin(l)*F
    return A.Constellation((math.degrees(math.atan2(v[1],v[0]))%360)/15, math.degrees(math.asin(v[2]))).name
def kep(Y):
    T=(Y-2000)/100; return max(0.004,0.016708634-0.000042037*T), math.radians((282.937+1.7195*T)%360)
def Wint(a,b,e,per,n=20):
    h=(b-a)/n; s=0
    for i in range(n+1):
        l=a+i*h; w=(1-e*e)**1.5/(1+e*math.cos(l-per))**2; s+=w*(1 if i in(0,n) else (4 if i%2 else 2))
    return s*h/3
def dias(Y,step=0.01):
    E,F=frame(Y); e,per=kep(Y); shift=50.29/3600*(Y-2000)
    out={}
    for name,(a,b) in WIN.items():
        l0=(a+shift)*RAD; n=int((b-a)/step); h=step*RAD
        ls=[l0+i*h for i in range(n+1)]; cs=[con(E,F,l) for l in ls]
        tot=0.; start=None
        # edges refined
        pts=[]
        for i in range(n):
            if cs[i]!=cs[i+1]:
                lo,hi=ls[i],ls[i+1]
                for _ in range(30):
                    m=(lo+hi)/2
                    if con(E,F,m)==cs[i]: lo=m
                    else: hi=m
                pts.append(((lo+hi)/2,cs[i+1]))
        # walk segments
        cur=cs[0]; x=ls[0]
        for (p,nxt) in pts:
            if cur==name: tot+=Wint(x,p,e,per)
            x=p; cur=nxt
        if cur==name: tot+=Wint(x,ls[-1],e,per)
        if cs[0]==name or cs[-1]==name: tot=float('nan')  # janela insuficiente
        out[name]=tot/(2*math.pi)*YR
    return out
if __name__=='__main__':
    t=time.time()
    for Y in [2026,5400,5440,5500,6400,6450,6500,10000,25448]: print(Y,{k:round(v,4) for k,v in dias(Y).items()})
    print('t',time.time()-t)
