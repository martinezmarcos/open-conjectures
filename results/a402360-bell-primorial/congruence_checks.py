"""Direct checks of the group-action formula and examples of its obstructions."""
from itertools import combinations_with_replacement,product
from math import comb, prod
from audit import orbits
from check import count,primes
from third_deficit import extend,stirling_rows
from thresholds import above,bell_pair

def f(core,s):
    return orbits(tuple(sorted((*core, *((1,)*s)))))


def run():
    tests = 0
    for h in range(4):
        for core in combinations_with_replacement(range(2,6),h):
            for s,p in product(range(5),(2,3,5)):
                old = [i for i,e in enumerate(core) if e>=p]
                correction = 0
                for mask in range(1<<len(old)):
                    rem = list(core)
                    for j,i in enumerate(old):
                        rem[i] -= p*((mask>>j)&1)
                    correction += f(tuple(e for e in rem if e),s)
                assert (f(core,s+p)-f(core,s+1)-correction)%p==0
                tests += 1
    print('exact checks of generalized Touchard',tests)
    saturated_tests = 0
    for h in range(4):
        for other in combinations_with_replacement(range(1,5),h):
            for s in range(1,5):
                a = sum(other)+s
                assert f(tuple(other)+(a,),s)%2==0
                saturated_tests += 1
    print('saturated parity checks',saturated_tests)
    d = 6
    core = (2,)*7
    for p in (3,5):
        period = (p**p-1)//(p-1)
        offset = len(core)+d
        bell = extend([sum(row) for row in stirling_rows(p)],p,period+offset+p)
        dec = extend([f(core,s) for s in range(p)],p,period+p)
        assert dec[:p]==dec[period:period+p]
        good = [s for s in range(period) if dec[s]==bell[s+offset]]
        print('two-only core, deficit, prime, period, matches, first matches',core,d,p,period,len(good),good[:20])
    ps = primes(21)
    m = 8
    for q in (2,3,4):
        # Same total, number of repeated colors and multiset of residues.
        seen = {}
        for exps in combinations_with_replacement(range(1,15),4):
            sig = tuple(sorted(exps+(1,)*(m-4),reverse=True))
            if sum(sig)<=21 or prod(p**e for p,e in zip(ps,sig))>=prod(ps):
                continue
            key = (sum(sig),sum(e>1 for e in sig),tuple(sorted(e%q for e in sig)))
            residue = count(sig)%q
            if key in seen and seen[key][1]!=residue:
                print('failed residue-only pattern',q,seen[key],(sig,residue))
                break
            seen[key]=(sig,residue)
        else:
            raise ValueError(q)
    for n in range(80):
        a,b = bell_pair(n)
        for t in (1,b//a,b//a+1):
            assert above(n,t)==(b>t*a)
    print('ratio decision agrees with exact boundary tests through',n)


if __name__=='__main__':
    run()
