N=60
T=[[0]*(N+2) for _ in range(N+2)]
for n in range(1,N+1):
    for k in range(1,n+1):
        T[n][k]=1 if n==1 else 1+sum(T[n-i][k-1] for i in range(1,k))-sum(T[n-i][k] for i in range(1,n))
def distinct_parts(n,maxp=None):
    if maxp is None: maxp=n
    if n==0: yield []; return
    for p in range(min(n,maxp),0,-1):
        for rest in distinct_parts(n-p,p-1): yield [p]+rest
for n in range(1,N+1):
    W={}
    for pi in distinct_parts(n):
        W[pi[0]]=W.get(pi[0],0)+(-1)**(len(pi)-1)*pi[-1]
    assert all(T[n][k]==W.get(k,0) for k in range(1,n+1)), n
print("combinatorial interpretation of T(n,k) ok for n<=",N)
# Uchimura: sum_n n q^n (q^{n+1};q)_inf = sum d(n) q^n, check coefficients up to M
M=200
def mul(a,b):
    c=[0]*(M+1)
    for i,x in enumerate(a):
        if x:
            for j in range(M+1-i): c[i+j]+=x*b[j]
    return c
tot=[0]*(M+1)
P=[1]+[0]*M  # (q^{n+1};q)_inf computed from top down
for n in range(M,0,-1):
    # P currently = (q^{n+1};q)_inf truncated
    for e in range(M,-1,-1):
        pass
    term=[0]*(M+1)
    for e in range(M+1-n): term[e+n]+=n*P[e]
    tot=[x+y for x,y in zip(tot,term)]
    f=[0]*(M+1); f[0]=1; f[n]-=1
    P=mul(P,f)
d=lambda n: sum(1 for i in range(1,n+1) if n%i==0)
assert all(tot[n]==d(n) for n in range(1,M+1)); print("Uchimura identity ok to q^",M)
