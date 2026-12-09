"""All-signature residue survey, with exact cost-constrained cell envelopes."""
import csv
from bisect import bisect_left
from collections import Counter, defaultdict
from itertools import accumulate
from math import prod
from operator import mul
from audit import orbits
from check import primes, signatures
from third_deficit import stirling_rows

MODS = (2,3,4,5,7,8,9,11,72,2520,27720)


def run(end=21):
    ps = primes(end)
    bounds = [1,*accumulate(ps,mul)]
    bells = [sum(row) for row in stirling_rows(end+1)]
    all_matches = [Counter() for _ in bounds]
    below = Counter()
    survey = defaultdict(list)
    # A row stores an entire class of values when several signatures have the same cell.
    for v,sig in signatures(ps,bounds[-1]-1):
        f = orbits(tuple(reversed(sig)))
        m = len(sig)
        h = sum(e>1 for e in sig)
        n = sum(sig)
        changes = [v//ps[i]*ps[j] for i in range(h) if i+1<h and sig[i]>sig[i+1]
                   for j in range(i+1,h) if sig[j-1]>sig[j] and sig[i]>=sig[j]+2]
        next_cost = min(changes, default=bounds[-1])
        lower_shape = h==0 or all(e==2 for e in sig[1:h])
        first = max(2,bisect_left(bounds,v+1))
        for r in range(first,end+1):
            below[r] += 1
            delta = f-bells[r]
            for q in MODS:
                all_matches[r][q] += (delta%q == 0)
            if 4<=m<=r-3 and n>r:
                survey[r,m,n,h].append((f,next_cost,lower_shape,sig,v))
    print('r below all-signature matches for moduli',*MODS)
    for r in range(2,end+1):
        print(r,below[r],*(all_matches[r][q] for q in MODS))
    print('r original-region shapes, straddling cells, shapes in cells, matches mod 2520, matches mod 27720')
    stats = defaultdict(Counter)
    with open('residual-cells.tsv','w') as out:
        writer = csv.writer(out,delimiter='\t',lineterminator='\n')
        writer.writerow(('r','m','N','repeated','shape','value','f','cell_min','cell_max','deficit'))
        for (r,m,n,h),group in sorted(survey.items()):
            target = bells[r]
            lo, = [f for f,_,is_min,_,_ in group if is_min]
            hi = max(f for f,step,_,_,_ in group if step>=bounds[r])
            assert (lo,hi)==(min(row[0] for row in group),max(row[0] for row in group))
            c = stats[r]
            c['all'] += len(group)
            if lo<=target<=hi:
                c['cells'] += 1
                c['kept'] += len(group)
                for f,_,_,sig,v in group:
                    if (f-target)%2520==0:
                        c['matches'] += 1
                        c['matches2'] += (f-target)%27720==0
                        writer.writerow((r,m,n,h,','.join(map(str,sig)),v,f,lo,hi,r-m))
    for r in range(2,end+1):
        print(r,*(stats[r][key] for key in ('all','cells','kept','matches','matches2')))


if __name__ == '__main__':
    run()
