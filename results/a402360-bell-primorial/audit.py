"""Independent primorial-monoid enumeration and block-permutation orbit count."""
import sys
from functools import cache
from hashlib import sha256
from itertools import groupby
from math import factorial, prod


@cache
def cycle_types(h, maximum):
    if h == 0:
        return [()]
    return [(i,) + tail for i in range(1,min(h,maximum)+1)
            for tail in cycle_types(h-i,i)]


@cache
def cycle_terms(h):
    result = []
    for parts in cycle_types(h,h):
        ways = [1] + [0]*h
        for j in parts:
            for u in range(h,j-1,-1):
                ways[u] += ways[u-j]
        z = 1
        for j, group in groupby(parts):
            a = len(list(group))
            z *= j**a * factorial(a)
        result.append((factorial(h)//z,tuple((u,c) for u,c in enumerate(ways) if c)))
    return result


@cache
def orbits(sig):
    if len(sig) <= 1:
        return 1
    if len(sig) == 2:
        return 1 + min(sig)
    if len(sig) == 3:
        # Fix the triple, then the pairs incident with the least frequent color.
        c,b,a = sig
        return sum(1+min(a-t-x,b-t-y) for t in range(c+1)
                   for x in range(c-t+1) for y in range(c-t-x+1))
    h, *rest = sig
    total = 0
    for permutations, options in cycle_terms(h):
        states = {():1}
        for exponent in rest:
            next_states = {}
            for old, weight in states.items():
                for u, c in options:
                    remainder = exponent-u
                    new = tuple(sorted((*old,remainder))) if remainder else old
                    next_states[new] = next_states.get(new,0) + weight*c
            states = next_states
        total += permutations*sum(weight*orbits(key) for key,weight in states.items())
    answer, remainder = divmod(total,factorial(h))
    assert remainder == 0
    return answer


def run(n):
    primes, primorials = [], []
    candidate = 1
    while len(primes) < n:
        candidate += 1
        if all(candidate % p for p in primes):
            primes.append(candidate)
            primorials.append(prod(primes))
    limit = primorials[-1]
    # Multisets of primorials, taken in nonincreasing index order.
    def visit(value, largest, sig):
        yield value, orbits(tuple(sorted(sig)))
        for i in range(largest+1):
            new = value*primorials[i]
            if new > limit:
                break
            updated = list(sig or [0]*(i+1))
            for j in range(i+1):
                updated[j] += 1
            yield from visit(new,i,updated)
    rows = sorted(visit(1,n-1,[]))
    assert rows[0] == (1,1) and rows[-1][0] == limit
    digest = sha256()
    previous = 0
    for value,f in rows:
        assert value > previous
        previous = value
        digest.update(f"{value} {f}\n".encode())
    print('sha256',digest.hexdigest())
    stirling = [1]
    print('r Bell primorial below less equal greater')
    for r,bound in enumerate(primorials,1):
        stirling = [0]+[stirling[j-1]+j*stirling[j] for j in range(1,r)]+[1]
        if r < 2:
            continue
        target = sum(stirling)
        nums = [0,0,0]
        for v,f in rows:
            if v >= bound:
                assert (v,f) == (bound,target)
                break
            nums[(f>target)-(f<target)+1] += 1
        print(r,target,bound,sum(nums),*nums)


if __name__ == '__main__':
    run(int(sys.argv[1]))
