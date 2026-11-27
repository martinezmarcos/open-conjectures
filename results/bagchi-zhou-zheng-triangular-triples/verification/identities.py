from math import isqrt
T=lambda k:k*(k+1)//2
import sys
from collections import defaultdict
adj=defaultdict(set)
for line in open(sys.argv[1]):
    a,b=map(int,line.split()); adj[a].add(b); adj[b].add(a)
tri=sorted({(a,b,c) for a in adj for b in adj[a] if b>a for c in adj[a]&adj[b] if c>b})
checked=0
for (x,y,z) in tri:
  for (i,j,k) in ((x,y,z),(x,z,y),(y,z,x)):   # keep T_i,T_j ; replace T_k
    X,Y,Z=T(i),T(j),T(k)
    p,q=2*i+1,2*j+1; w=isqrt(X*Y+1); assert w*w==X*Y+1
    dp=8+X+Y+16*X*Y+2*p*q*w; dm=8+X+Y+16*X*Y-2*p*q*w     # d+- of triple {8,X,Y}
    assert 8*dp+1==(8*w+p*q)**2 and 8*dm+1==(8*w-p*q)**2
    assert Z in (dp,dm)                                    # regularity of {8,X,Y,Z}
    if max(8,X,Y)<Z: assert Z==dp and dm<max(8,X,Y)        # d- < c < d+
    c2=4*i*j+2*i+2*j-k; Tc2=T(c2) if c2>=0 else T(-c2-1)   # authors' L, T_{-n}=T_{n-1}
    other = dm if Z==dp else dp
    assert Tc2==other                                      # L == Vieta swap
    checked+=1
for n in range(1,2000):  # Euler seed: d+(8,T_n,T_{n+4}) = T_{4n^2+20n+8}
    X,Y=T(n),T(n+4); p,q=2*n+1,2*n+9; w=isqrt(X*Y+1)
    assert 8+X+Y+16*X*Y+2*p*q*w==T(4*n*n+20*n+8) and Y==8+X+2*p
print("all identities hold on",checked,"(triple,position) cases; seeds n<2000 ok")
