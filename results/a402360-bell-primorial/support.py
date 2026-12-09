"""Certify small supports by tail capacities, then exact monotone intervals."""
import sys
from functools import cache
from itertools import accumulate
from math import comb, prod
from operator import mul
from audit import orbits
from check import primes, count
from third_deficit import stirling_rows


def ilog(x,base):
    e = 0
    while x>=base:
        x //= base
        e += 1
    return e


@cache
def factor(j,e):
    types = (1<<(j-1))-1
    return comb(e+types,types)


@cache
def projected(sig, multiplicity):
    # Coefficient of F(sig variables)**multiplicity.
    if len(sig)<=1:
        return comb(sig[0]+multiplicity-1,sig[0]) if sig else 1
    h = sig[-1]
    total = 0
    for j in range(1,h+1):
        rems = [(h-j,)] if h>j else [()]
        for e in sig[:-1]:
            rems = ([(e,)+a for a in rems] +
                    [(e-j,)+a if e>j else a for a in rems])
        total += sum(projected(tuple(sorted(a,reverse=True)),multiplicity) for a in rems)
    value, remainder = divmod(multiplicity*total,h)
    assert not remainder
    return value


def run(m, use_euler=False):
    D = (1<<m)-m-1
    bells = []
    for r,row in enumerate(stirling_rows(100000)):
        bells.append(sum(row))
        if r>=21 and bells[r]>(1+r*(r+1))**D and bells[r]*r**D>bells[r-1]*(r+2)**D:
            break
    stop = r
    ps = list(accumulate(primes(stop),mul))
    leaves = singles = 0
    for r in range(22,stop):
        target = bells[r]
        def visit(j,h,budget,tail,capacity):
            nonlocal leaves,singles
            upper = capacity
            for i in range(2,j+1):
                upper *= factor(i,h+ilog(budget,ps[i-1]))
            if upper < target:
                return
            if j == 1:
                # Group colors 2,3 and then 4..m, ignoring earlier incidences.
                if projected(tail[:2],2)*projected(tail[2:],8) < target:
                    return
                leaves += 1
                high = min(h+ilog(budget,2),sum(tail))
                # Once the largest exponent reaches the sum of the rest, it saturates.
                def value(a):
                    if use_euler:
                        return count((a,)+tail)
                    return orbits(tuple(reversed(tail))+(a,))
                if value(high)<target or value(h)>target:
                    return
                low = h
                while low<high:
                    mid = (low+high)//2
                    if value(mid)<target:
                        low = mid+1
                    else:
                        high = mid
                singles += 1
                if value(low)==target:
                    raise ValueError((r,(low,)+tail))
                return
            for e in range(h,h+ilog(budget,ps[j-1])+1):
                visit(j-1,e,budget,(e,)+tail,capacity*factor(j,e))
                budget //= ps[j-1]
        visit(m,1,(ps[r-1]-1)//ps[m-1],(),1)
    print('support, analytic cutoff, tails requiring counts, binary searches',m,stop,leaves,singles,flush=True)


if __name__ == '__main__':
    use_euler = '--euler' in sys.argv
    for m in map(int,[x for x in sys.argv[1:] if x!='--euler']):
        run(m,use_euler)
