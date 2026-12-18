import astronomy as A, csv, json, sys
sys.path.insert(0,'.')
from ultimos import NAMES, con
def edges(year,k,ab=True):
    t0=A.Time.Make(year-1,12,1,0,0,0)
    a=A.SearchSunLongitude(30*k,t0,400); b=A.SearchSunLongitude((30*k+30)%360,a.AddDays(5),40)
    n=int((b.ut-a.ut)*1440); prev=con(a)==NAMES[k]; segs=[]; st=a if prev else None
    def ref(t1,t2,v1):
        for _ in range(25):
            m=t1.AddDays((t2.ut-t1.ut)/2)
            if (con(m)==NAMES[k])==v1: t1=m
            else: t2=m
        return t1
    for i in range(1,n+1):
        t=a.AddDays(i/1440); c=con(t)==NAMES[k]
        if c!=prev:
            e=ref(a.AddDays((i-1)/1440),t,prev)
            if c: st=e
            else: segs.append((st,e)); st=None
            prev=c
    if st is not None: segs.append((st,b))
    return segs
out={}
for row in csv.DictReader(open('limites.csv')):
    if row['nome']=='Total': continue
    k=['Carneiro','Touro','Gémeos','Caranguejo','Leão','Virgem','Balança','Escorpião','Sagitário','Capricórnio','Aquário','Peixes'].index(row['nome'])
    Y=int(row['ultimo']); s=edges(Y,k)
    out[row['nome']]=[(str(x),str(y),round((y.ut-x.ut)*86400)) for x,y in s]
    print(row['nome'],Y,out[row['nome']],row['seg_ultimo'],flush=True)
json.dump(out,open('ultimos.json','w'),ensure_ascii=False,indent=1)
