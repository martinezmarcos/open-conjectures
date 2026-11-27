import sys
from math import isqrt
from collections import defaultdict
T=lambda k:k*(k+1)//2
def sq(x): return x>=0 and isqrt(x)**2==x
def ok(a,b,c): return all(sq(T(x)*T(y)+1) for x,y in ((a,b),(a,c),(b,c)))
N=int(sys.argv[2])
adj=defaultdict(set)
for line in open(sys.argv[1]):
    a,b=map(int,line.split()); adj[a].add(b); adj[b].add(a)
tri=set()
for a in adj:
    for b in adj[a]:
        if b>a:
            for c in adj[a]&adj[b]:
                if c>b: tri.add((a,b,c))
print("triples with max index <=",N,":",len(tri))
def seed(t):
    a,b,c=t
    return t==(1,2,15) or (b==a+4 and c==4*a*a+20*a+8)
bad=[]; roots=defaultdict(int)
for t in sorted(tri):
    assert ok(*t)
    cur=t; path=[cur]
    while True:
        if seed(cur): roots['seed']+=1; break
        a,b,c=cur; c2=4*a*b+2*a+2*b-c
        if 0<c2<c and ok(a,b,c2): cur=tuple(sorted((a,b,c2))); path.append(cur); continue
        bad.append((t,cur,c2)); break
print("reach a seed:",roots['seed'],"  do NOT:",len(bad))
for t,cur,c2 in bad[:40]:
    print("triple",t,"-> stuck at",cur,"c'=",c2, "T-values",[T(x) for x in cur])
# explicit regularity check of {8,x,y,z}: (a+b-c-d)^2 == 4(ab+1)(cd+1) with (a,b,c,d) sorted
irr=0
for t in tri:
    q=sorted([8]+[T(x) for x in t]); a,b,c,d=q
    if (a+b-c-d)**2 != 4*(a*b+1)*(c*d+1): irr+=1; print("IRREGULAR",t,q)
print("irregular quadruples {8,x,y,z} found:",irr)
from collections import Counter
print("smallest-index distribution (first 15):",sorted(Counter(t[0] for t in tri).items())[:15])
