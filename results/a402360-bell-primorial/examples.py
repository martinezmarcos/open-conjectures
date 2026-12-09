"""Small exact witnesses and the sharp balancing test, independently of check.py."""
from math import comb, isqrt, prod
from audit import orbits


def stirling(n):
    row = [1]
    for _ in range(n):
        row = [0] + [i*row[i]+row[i-1] for i in range(1,len(row))] + [1]
    return row


def one_repeated(a, s):
    return sum(v * sum(comb(b,j) for j in range(min(b,a)+1))
               for b,v in enumerate(stirling(s)))


def direct(bound):
    # Integer-indexed squarefree-factor coin change, independently of signatures.
    ways = [0]*(bound+1)
    ways[1] = 1
    for f in range(2,bound+1):
        if any(f % (j*j) == 0 for j in range(2,1+isqrt(f))):
            continue
        for k in range(f,bound+1,f):
            ways[k] += ways[k//f]
    return ways


if __name__ == '__main__':
    print('three-color bound and Bell at r=20:', (1+20*21)**4,sum(stirling(20)))
    primes = [n for n in range(2,100) if all(n%d for d in range(2,isqrt(n)+1))]
    r = 7
    bound = prod(primes[:r])
    ways = direct(bound)
    bell = sum(stirling(r))
    first = next(k for k in range(1,bound) if ways[k] > bell)
    assert all(v != bell for v in ways[1:bound]) and ways[bound] == bell
    print('r, Bell, first overshoot k, f(k), primorial:', r,bell,first,ways[first],bound)
    for r in (20,50,100):
        bell = sum(stirling(r))
        ds = [d for d in range(1,r) if one_repeated(d+2,r-d-1) > bell]
        print('r, excluded support deficits by balancing alone:', r,ds)
    for a in range(1,9):
        for s in range(9):
            assert one_repeated(a,s) == orbits((1,)*s+(a,))
    print('one-repeated formula agrees with orbit counts on the test grid')
