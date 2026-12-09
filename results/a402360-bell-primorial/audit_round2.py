"""Independent small-grid checks and exact moderate-index Bell ratio audit."""
from collections import Counter
from math import prod
from audit import orbits
from check import count, primes, signatures
from deficits import decorated
from support import projected
from third_deficit import decorations
from thresholds import threshold, crossing

ps = primes(9)
tally = Counter()
for _,e in signatures(ps,prod(ps)):
    if not e:
        continue
    f = count(e)
    assert f == orbits(tuple(reversed(e)))
    for j in range(len(e)-1):
        for k in range(j+1,len(e)):
            if e[j] >= e[k]+2:
                moved = list(e)
                moved[j] -= 1
                moved[k] += 1
                assert f <= count(tuple(sorted(moved, reverse=True)))
                tally['balances'] += 1
    if len(e)>=4:
        assert f <= projected(e[1:3],2)*projected(e[3:],8)
        tally['group_caps'] += 1
    if len(e)<=4 and max(e)<=6:
        c = tuple(reversed(e))
        assert decorations(c,10)==[decorated(c,b) for b in range(10)]
        tally['slot_rows'] += 1
print(dict(tally),flush=True)

# Compute Bell numbers in increasing order once, independent of Poisson ratios.
pairs = {crossing(d): threshold(d) for d in (1,2,3,4)}
row = [1]
previous = 1
for r in range(1,1+max(pairs)):
    v = row[-1]
    nxt = [v]
    for x in row:
        v += x
        nxt.append(v)
    row = nxt
    if r in pairs:
        t = pairs[r]
        assert row[0] <= t*previous and row[-1] > t*row[0]
        print('exact adjacent Bell comparisons at',r,'threshold',t,flush=True)
    previous = row[0]
