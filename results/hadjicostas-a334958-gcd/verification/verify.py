# Checks a(n) = gcd(X(n), X(n+1)) with X(n) = n! * sum_{k<=n} (-1)^(k+1)/k  (A024167)
# against the conjectured formula n! * prod_p p^min(0, v_p(H'(n))) = n! / denominator(H'(n)).
from math import gcd, factorial
from fractions import Fraction
H=Fraction(0); X=[None]
for n in range(1,1501):
    H+=Fraction((-1)**(n+1),n); X.append(H*factorial(n))
for n in range(1,1500):
    assert X[n].denominator==1 and gcd(int(X[n]),int(X[n+1]))==factorial(n)//(X[n]/factorial(n)).denominator
print("A334958 formula verified for n < 1500")
