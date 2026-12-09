"""Separate total multiplicities before sieving the d=5 family."""
from bisect import bisect_right
from math import factorial, comb, prod
from check import primes
from fourth_deficit import extras
from third_deficit import decorations, extend, stirling_rows
from thresholds import crossing_target


def run(d=5):
    cutoffs = []
    for j in range(1,8):
        a = d+j+1
        t = comb(a,2)
        while t**(j-1)*(t-comb(a,2)) < factorial(a):
            t += 1
        n = crossing_target(t)
        cutoffs.append((n,d+j-1))
        print('jump, ratio floor, cutoff',j,t,n,flush=True)
    end = cutoffs[0][0]
    moduli = (67,71,73,79,83) if d==5 else (79,83,89,97,101)
    size = max(moduli)
    rows = list(stirling_rows(size))
    targets = {p:extend([sum(row) for row in rows],p,end) for p in moduli}
    boundaries = sorted({d+1,*[r for r,_ in cutoffs if d+1<r<=end]})
    for start,stop in zip(boundaries,boundaries[1:]):
        active = [v for n,v in cutoffs if n<=start]
        cap = min(active) if active else None
        # At fixed total of the extra exponents the largest cost uses all ones.
        all_fit = cap is not None and prod(primes(cap)) < (start-d+2)**d
        if all_fit:
            ps = primes(cap+1)
            limit = prod(ps[:cap])
        else:
            ps = primes(stop)
            budgets = [prod(ps[r-d:r]) if r>=d else 0 for r in range(stop)]
            limit = budgets[-1]-1
            cap = min(cap,limit.bit_length()) if cap is not None else limit.bit_length()
        tally = [0]*(1+len(moduli))
        for extra in extras(ps,limit,cap):
            if sum(extra)<=d:
                continue
            value = prod(p**e for p,e in zip(ps,extra))
            h = len(extra)
            first = max(start,d+h,0 if all_fit else bisect_right(budgets,value))
            if first>=stop:
                continue
            core = tuple(e+1 for e in reversed(extra))
            assert max(core)<min(moduli)
            weights = decorations(core,size)
            initial = [sum(x*y for x,y in zip(row,weights)) for row in rows]
            candidates = range(first,stop)
            tally[0] += len(candidates)
            for i,p in enumerate(moduli,1):
                seq = extend(initial,p,stop-d-h-1)
                candidates = [r for r in candidates if seq[r-d-h]==targets[p][r]]
                tally[i] += len(candidates)
                if not candidates:
                    break
            assert not candidates,(core,candidates)
        print('interval, extra cap, counts',start,stop-1,cap,tally,flush=True)


if __name__=='__main__':
    import sys
    run(int(sys.argv[1]) if len(sys.argv)>1 else 5)
