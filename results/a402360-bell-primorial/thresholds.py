"""Exact Bell-ratio crossings by certified summation of Dobinski moments."""
from math import comb, factorial
import sys


def threshold(d):
    return factorial(d+2)+comb(d+2,2)


def exact_above(n,t):
    # Test sum (k-t) k^n / k! > 0. Partial sums scaled by k!.
    scaled = 0
    k = 0
    while True:
        scaled = k*scaled + (k-t)*k**n
        if k >= t:
            if scaled > 0:
                return True
            # Beyond k+1 the ratio of consecutive positive terms decreases.
            j = k+1
            if (j-t+1)*(j+1)**n*2 <= (j-t)*(j+1)*j**n:
                if scaled*j + 2*(j-t)*j**n < 0:
                    return False
            # Exact equality is decided separately if bounds stay inconclusive.
            if k > 4*(n+t+1):
                a,b = bell_pair(n)
                return b > t*a
        k += 1


def reciprocal_ratio(k,n,Q):
    """Outward fixed-point bounds for k*((k-1)/k)^n, scaled by Q."""
    low = (k-1)*Q//k
    high = -(-((k-1)*Q)//k)
    a = b = Q
    while n:
        if n&1:
            a = a*low//Q
            b = -(-(b*high)//Q)
        low = low*low//Q
        high = -(-(high*high)//Q)
        n >>= 1
    return k*a,k*b


def above(n,t):
    if n == 0:
        return 1 > t
    Q = 1<<96
    lo = hi = (1-t)*Q
    for k in range(2,2*(n+t+2)):
        a,b = reciprocal_ratio(k,n,Q)
        # Before adding term k, test the positive tail from term k onward.
        m = k-1
        gap = a-Q
        if m>=t and gap>0 and hi*gap**2 + Q**2*((m-t)*gap+a)<0:
            return False
        lo = (k-t)*Q + min(lo*a,lo*b)//Q
        hi = (k-t)*Q - (-max(hi*a,hi*b)//Q)
        if k>=t and lo>0:
            return True
    return exact_above(n,t)


def bell_pair(n):
    row = [1]
    for _ in range(n):
        left = row[-1]
        row = [left, *accumulated(left,row)]
    return row[0],row[-1]


def accumulated(left,row):
    for x in row:
        left += x
        yield left


def crossing_target(t):
    a,b = 0,2*t*(2*t).bit_length()+1
    # R_0 = 1. The anchor bound proves R_b > t.
    while b-a > 1:
        m = (a+b)//2
        if above(m,t):
            b = m
        else:
            a = m
    return b


def crossing(d):
    return crossing_target(threshold(d))


if __name__ == '__main__':
    for d in map(int,sys.argv[1:]):
        t = threshold(d)
        n = crossing(d)
        print(d,t,n,2*t*(2*t).bit_length()+1,flush=True)
