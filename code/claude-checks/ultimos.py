import astronomy as A, math, csv, json, sys
ABER=False
NAMES=['Aries','Taurus','Gemini','Cancer','Leo','Virgo','Libra','Scorpius','Sagittarius','Capricornus','Aquarius','Pisces']
def con(t):
    v=A.GeoVector(A.Body.Sun,t,ABER); eq=A.EquatorFromVector(v); return A.Constellation(eq.ra,eq.dec).name
def overlap(year,k):
    # tropical sign k interval: Sun longitude 30k..30k+30
    t0=A.Time.Make(year,1,1,0,0,0)-5 if False else A.Time.Make(year,1,1,0,0,0).AddDays(-40)
    a=A.SearchSunLongitude(30*k,t0,400); b=A.SearchSunLongitude((30*k+30)%360,a,40)
    if a.ut< A.Time.Make(year,1,1,0,0,0).AddDays(-35).ut: pass
    # scan in 2-min steps inside sign interval
    n=int((b.ut-a.ut)*720); inside=[]; prev=None; st=None; tot=0
    for i in range(n+1):
        t=a.AddDays(i/720); c=con(t)==NAMES[k]
        if c and st is None: st=t
        if (not c or i==n) and st is not None:
            inside.append((st,t)); tot+=(t.ut-st.ut)*86400; st=None
    return a,b,inside,tot
def fmt(t):
    u=t.Utc(); return u.strftime('%Y-%m-%d %H:%M') if hasattr(u,'strftime') else str(u)
for row in csv.DictReader(open('limites.csv')):
    pass
