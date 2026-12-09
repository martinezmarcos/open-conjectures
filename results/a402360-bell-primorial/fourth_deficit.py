"""Finite d=4 certificate. Trim at two successive total multiplicities."""
from bisect import bisect_right
from math import comb, factorial, prod
from check import primes
from third_deficit import decorations, extend, stirling_rows, L
from thresholds import crossing, crossing_target

def extras(ps,budget,max_total,prefix=()):
    yield prefix
    p = ps[len(prefix)]
    for e in range(1,min(max_total,prefix[-1] if prefix else max_total)+1):
        budget //= p
        if budget==0:
            break
        yield from extras(ps,budget,max_total-e,prefix+(e,))


def run():
    d = 4
    t = 1
    while t*(t-comb(d+3,2)) < factorial(d+3):
        t += 1
    mid = crossing_target(t)
    end = crossing(d)
    print('d, two-step ratio threshold, two-step cutoff, one-step cutoff',d,t,mid,end,flush=True)
    ps = primes(end)
    limits = [prod(ps[r-d:r]) if r>=d else 0 for r in range(end)]
    moduli = (53,59,61)
    rows = list(stirling_rows(L))
    bells = [sum(row) for row in rows]
    targets = {p:extend(bells,p,end) for p in moduli}
    for start,stop,cap in [(d+1,mid,limits[mid-1].bit_length()),(mid,end,d+1)]:
        tally = [0]*(len(moduli)+1)
        left = []
        for extra in extras(ps,limits[stop-1]-1,cap):
            if sum(extra)<=d:
                continue
            h = len(extra)
            value = prod(p**e for p,e in zip(ps,extra))
            first = max(start,h+d,bisect_right(limits,value))
            if first>=stop:
                continue
            core = tuple(e+1 for e in reversed(extra))
            assert max(core)<min(moduli)
            weights = decorations(core)
            initial = [sum(a*b for a,b in zip(row,weights)) for row in rows]
            candidates = list(range(first,stop))
            tally[0] += len(candidates)
            for i,p in enumerate(moduli,1):
                seq = extend(initial,p,stop-1-d-h)
                candidates = [r for r in candidates if seq[r-d-h]==targets[p][r]]
                tally[i] += len(candidates)
                if not candidates:
                    break
            left.extend((r,core) for r in candidates)
        print('interval',start,stop-1,'moduli',moduli,'counts',tally,flush=True)
        # Recompute survivors exactly by the singleton/core decomposition.
        for r,core in left:
            from deficits import decorated
            s = r-d-len(core)
            bell = value = None
            for n,row in enumerate(stirling_rows(r+1)):
                if n==s:
                    value = sum(st*decorated(core,b) for b,st in enumerate(row) if st)
                if n==r:
                    bell = sum(row)
            assert value is not None and value!=bell,(r,core)
            # Exhibit a small integer modulus that distinguishes these exact counts.
            q = 2
            while (value-bell)%q == 0:
                q += 1
            print('exact survivor: r, core, modulus, count residue, Bell residue',
                  r,core,q,value%q,bell%q)
        print('survivors checked exactly',len(left),flush=True)


if __name__ == '__main__':
    run()
