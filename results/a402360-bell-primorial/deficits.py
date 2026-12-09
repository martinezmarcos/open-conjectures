"""Finite certificates below the Bell-ratio cutoff for support deficits 1 and 2."""
from functools import cache
from itertools import accumulate, product
from operator import mul
from math import comb, factorial, prod
from audit import orbits
from check import count, primes, signatures
from examples import stirling


@cache
def core_terms(core):
    terms = []
    for taken in product(*(range(e+1) for e in core)):
        residual = tuple(sorted(e-u for e,u in zip(core,taken) if e>u))
        terms.append((taken,orbits(residual)))
    return terms


@cache
def decorated(core,b):
    return sum(weight*prod(comb(b,u) for u in taken)
               for taken,weight in core_terms(core))


@cache
def peel(core,s):
    # Remove the unique block containing a specified singleton color.
    if not s:
        return count(tuple(reversed(core)))
    total = 0
    for take in product((0,1),repeat=len(core)):
        residual = tuple(e-u for e,u in zip(core,take))
        new = tuple(sorted(e for e in residual if e>1))
        singles = residual.count(1)
        total += sum(comb(s-1,j)*peel(new,j+singles) for j in range(s))
    return total


def run():
    for d in (1,2):
        threshold = factorial(d+2)+comb(d+2,2)
        r = d+1
        while sum(stirling(r+1)) <= threshold*sum(stirling(r)):
            r += 1
        print('deficit',d,'ratio threshold',threshold,'first r',r,
              'Bell(r)',sum(stirling(r)),'Bell(r+1)',sum(stirling(r+1)))
        ps = primes(r)
        examined = hits = 0
        for t in range(d+1,r):
            m = t-d
            target = sum(stirling(t))
            limit = prod(ps[m:t])-1
            # Independent enumeration by products of primorials.
            expected = {1}
            for g in accumulate(ps[:m],mul):
                if g > limit:
                    break
                new = set()
                for value in expected:
                    value *= g
                    while value <= limit:
                        new.add(value)
                        value *= g
                expected.update(new)
            for value,extra in signatures(ps[:m],limit):
                assert value == prod(p**e for p,e in zip(ps,extra))
                expected.remove(value)
                core = tuple(e+1 for e in reversed(extra))
                s = m-len(core)
                row = stirling(s)
                result = sum(v*decorated(core,b) for b,v in enumerate(row))
                assert result == peel(core,s), (t, core, s, result, peel(core,s))
                if result == target:
                    print('match',t,core,s)
                    hits += 1
                examined += 1
            assert not expected
        print('finite signature/index pairs',examined,'equal',hits)
        assert hits == 0


if __name__ == '__main__':
    run()
