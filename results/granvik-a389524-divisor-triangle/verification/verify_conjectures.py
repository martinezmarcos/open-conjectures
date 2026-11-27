from math import gcd, factorial
from fractions import Fraction
N=400
# A389524 by the literal recurrence
T=[[0]*(N+2) for _ in range(N+2)]
for n in range(1,N+1):
    for k in range(1,n+1):
        T[n][k]=1 if n==1 else 1+sum(T[n-i][k-1] for i in range(1,k))-sum(T[n-i][k] for i in range(1,n))
d=lambda n: sum(1 for i in range(1,n+1) if n%i==0)
assert all(sum(T[n][1:n+1])==d(n) for n in range(1,N+1)); print("Conj1 (row sums = d(n)) ok n<=",N)
assert all(T[2*n][n]==n-d(n) for n in range(1,N//2+1)); print("Conj3 (T(2n,n)=n-d(n)) ok n<=",N//2)
# column GF recurrence C_k = x^k + (x - x^k) C_{k-1}
for k in range(2,40):
    for n in range(1,N+1):
        rhs=(1 if n==k else 0)+T[n-1][k-1]-(T[n-k][k-1] if n-k>=0 else 0)
        assert T[n][k]==rhs
print("column GF recurrence ok")
print("weighted sums sum k*T(n,k):",[sum(k*T[n][k] for k in range(1,n+1)) for n in range(1,25)])
# A334958
def a334958(n):
    X=lambda m: sum(Fraction((-1)**(k+1),k) for k in range(1,m+1))*factorial(m)
    return gcd(int(X(n)),int(X(n+1)))
def conj(n):
    H=sum(Fraction((-1)**(k+1),k) for k in range(1,n+1))
    return factorial(n)//H.denominator
assert all(a334958(n)==conj(n) for n in range(1,300)); print("A334958 conjecture ok n<300")
