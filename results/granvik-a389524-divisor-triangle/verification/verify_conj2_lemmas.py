# Independent numerical checks of the lemmas in the proof of Conjecture 2 (A389524).
N=70
def dp(n,maxp):
    if n==0: yield []; return
    for p in range(min(n,maxp),0,-1):
        for r in dp(n-p,p-1): yield [p]+r
D={n:list(dp(n,n)) for n in range(1,N+1)}
dv=lambda n:[k for k in range(1,n+1) if n%k==0]
d=lambda n:len(dv(n)); sig=lambda n:sum(dv(n))
conv=lambda n:sum(d(k)*d(n-k) for k in range(1,n))
sgn=lambda p:(-1)**(len(p)-1)
import random
for n in range(1,N+1):
    P=D[n]
    # Lemma A for each i: signed count of pi with l-s < i <= l equals [i|n]
    for i in range(1,n+1):
        assert sum(sgn(p) for p in P if p[0]-p[-1] < i <= p[0]) == (1 if n%i==0 else 0)
    # Lemma A with a random sequence
    a=[random.randint(-9,9) for _ in range(n+1)]
    assert sum(sgn(p)*sum(a[i] for i in range(p[0]-p[-1]+1,p[0]+1)) for p in P)==sum(a[k] for k in dv(n))
    S1=sum(sgn(p)*p[-1] for p in P); S2=sum(sgn(p)*p[-1]**2 for p in P); W=sum(sgn(p)*p[-1]*p[0] for p in P)
    assert S1==d(n)                                   # Uchimura
    assert S2==sig(n)+conv(n)                         # Lemma B
    assert 2*W==3*sig(n)-d(n)+conv(n)                 # combination
    # counting: #{(i,c,j,b): i,c>=1, 1<=j<=c, b>=0, ic+bj=n} == coefficient of sum x^{ij}/((1-x^i)(1-x^j))
    cnt=sum(1 for i in range(1,n+1) for c in range(1,n+1) if i*c<=n for j in range(1,c+1) for b in range(0,n+1) if i*c+b*j==n)
    assert 2*cnt==3*sig(n)-d(n)+conv(n)
print("Lemma A, Uchimura, Lemma B, combination and counting identity verified for n <=",N)
