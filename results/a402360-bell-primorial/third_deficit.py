"""Finite d=3 certificate using Touchard recurrences for decorated partitions."""
from bisect import bisect_right
from collections import Counter
from functools import cache
from math import prod
from audit import orbits
from check import primes, signatures
from thresholds import crossing, bell_pair

MODULI = (43,47,53,59,61)
L = max(MODULI)


@cache
def decorations(core,size=L):
    # H_b(core) for b=0..size-1. Give each color at most one place in a new slot.
    vals = [orbits(core)]
    smaller = Counter()
    for mask in range(1,1<<len(core)):
        rem = sorted(e-((mask>>i)&1) for i,e in enumerate(core))
        smaller[tuple(v for v in rem if v)] += 1
    increments = [0]*(size-1)
    for rem, mult in smaller.items():
        for j,x in enumerate(decorations(rem,size)[:-1]):
            increments[j] += mult*x
    for v in increments:
        vals.append(vals[-1]+v)
    return vals


def stirling_rows(n):
    row = [1]
    for _ in range(n):
        yield row
        row = [0]+[(row[i] if i<len(row) else 0)*i+row[i-1] for i in range(1,len(row)+1)]


def extend(initial, p, end):
    seq = [x%p for x in initial[:p]]
    for s in range(end+1-len(seq)):
        seq.append((seq[s]+seq[s+1])%p)
    return seq


def run():
    d = 3
    stop = crossing(d)
    # Independent exact Bell triangle checks both sides of the ratio crossing.
    x,y = bell_pair(stop-1)
    z = bell_pair(stop)[1]
    from thresholds import threshold
    assert y <= x*threshold(d) and z > y*threshold(d)
    prime = primes(stop)
    limits = [prod(prime[r-d:r]) if r>=d else 0 for r in range(stop)]
    rows = list(stirling_rows(L))
    bells = [sum(row) for row in rows]
    targets = {p:extend(bells,p,stop) for p in MODULI}
    tally = [0]*(len(MODULI)+1)
    for value,extra in signatures(prime,limits[-1]-1):
        h = len(extra)
        first = max(d+1,d+h,bisect_right(limits,value))
        if sum(extra)<=d or first>=stop:
            continue
        core = tuple(e+1 for e in reversed(extra))
        candidates = list(range(first,stop))
        tally[0] += len(candidates)
        assert max(core)<min(MODULI)
        weights = decorations(core)
        initial = [sum(a*b for a,b in zip(row,weights)) for row in rows]
        for i,p in enumerate(MODULI,1):
            seq = extend(initial,p,stop-d-h)
            candidates = [r for r in candidates if seq[r-d-h] == targets[p][r]]
            tally[i] += len(candidates)
            if not candidates:
                break
        if candidates:
            raise ValueError((core,candidates))
    print('d, analytic cutoff',d,stop)
    print('moduli',*MODULI)
    print('candidate pairs before and after each modulus',*tally)


if __name__ == '__main__':
    run()
