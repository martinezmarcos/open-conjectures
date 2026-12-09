"""Enumerate exponent vectors and compute exact Euler-product coefficients."""
import sys
from hashlib import sha256
from functools import cache
from itertools import accumulate
from math import comb, isqrt
from operator import mul


def primes(n):
    result = []
    k = 2
    while len(result) < n:
        if all(k % d for d in range(2, isqrt(k) + 1)):
            result.append(k)
        k += 1
    return result


def signatures(prime, limit, value=1, sig=()):
    yield value, sig
    i = len(sig)
    if i == len(prime):
        return
    bound = sig[-1] if sig else limit.bit_length()
    for exponent in range(1, bound + 1):
        value *= prime[i]
        if value > limit:
            break
        yield from signatures(prime, limit, value, sig + (exponent,))


@cache
def count(sig):
    if len(sig) < 2:
        return 1
    total = 0
    h = sig[-1]
    for j in range(1, h + 1):
        tails = [(h-j,)] if j < h else [()]
        for e in sig[:-1]:
            selected = [(e-j,) + t if e > j else t for t in tails]
            tails = [(e,) + t for t in tails] + selected
        total += sum(count(tuple(sorted(t, reverse=True))) for t in tails)
    assert total % h == 0
    return total // h


def main(n):
    prime = primes(n)
    bell = [1]
    for r in range(n):
        bell.append(sum(comb(r, j)*v for j, v in enumerate(bell)))
    bounds = list(accumulate(prime, mul))
    rows = sorted((v,count(s)) for v,s in signatures(prime,bounds[-1]))
    digest = sha256()
    for v, f in rows:
        digest.update(f"{v} {f}\n".encode())
    print('sha256', digest.hexdigest())
    print('r Bell primorial below less equal greater')
    for r in range(2,n+1):
        bound = bounds[r-1]
        vals = [f for v,f in rows if v < bound]
        assert count((1,)*r) == bell[r]
        eq = vals.count(bell[r])
        low = sum(f < bell[r] for f in vals)
        print(r,bell[r],bound,len(vals),low,eq,len(vals)-low-eq)
        if eq:
            print('witnesses', [v for v,f in rows if v < bound and f == bell[r]])


if __name__ == '__main__':
    main(int(sys.argv[1]))
