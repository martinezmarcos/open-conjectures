"""Period proof for Bell residues and a saturated-coordinate obstruction mod 8."""
from itertools import product
from math import comb, prod
from audit import orbits
from support import projected


def slot_weight(core,b):
    ans = 0
    for take in product(*(range(min(b,e)+1) for e in core)):
        rem = tuple(sorted((e-u for e,u in zip(core,take) if e>u),reverse=True))
        ans += prod(comb(b,u) for u in take)*projected(rem,2)
    return ans


def residue(core):
    return (2*slot_weight(core,1)+4*slot_weight(core,2))%8


def run():
    q = 8
    first = [1]+[0]*(q-1)
    state = first
    readouts = []
    while True:
        readouts.append(sum(state)%q)
        state = [(j*x+state[j-1])%q for j,x in enumerate(state)]
        if state==first:
            break
    bell = sorted(set(readouts))
    print('Bell modulo',q,'state return',len(readouts),'attained',bell)
    assert 0 not in bell and 6 not in bell
    print('empty core',residue(()))
    assert residue(()) == 6
    for b in range(2,18):
        assert residue((b,)) == (4*b+2)%8
    for c in [(),(2,),(3,),(4,),(2,2),(2,3),(3,3),(2,2,2)]:
        ans = residue(c)
        for s in range(2,8):
            a = s+sum(c)
            sig = tuple(sorted((a,)+c+(1,)*s))
            assert orbits(sig)%8 == ans
        print('core, saturated residue, Bell possible mod 8',c,ans,ans in bell)


if __name__=='__main__':
    run()
