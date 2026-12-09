"""Small adversarial tests via block-type coin change on labeled coordinates."""
from functools import cache
from itertools import combinations,product
from math import comb,prod,factorial
from fractions import Fraction
from third_deficit import stirling_rows


@cache
def direct(sig):
    # Index all subvectors by mixed radix. Each pass permits arbitrarily many
    # copies of exactly one block type.
    strides = [prod(e+1 for e in sig[:i]) for i in range(len(sig))]
    size = prod(e+1 for e in sig)
    ways=[0]*size
    ways[0]=1
    for mask in range(1,1<<len(sig)):
        selected=[i for i in range(len(sig)) if mask>>i&1]
        step=sum(strides[i] for i in selected)
        for k in range(step,size):
            if all(k//strides[i]%(sig[i]+1)>0 for i in selected):
                ways[k]+=ways[k-step]
    return ways[-1]


def determinant(matrix):
    a=[list(map(Fraction,row)) for row in matrix]
    det=1
    for i in range(len(a)):
        k=next((j for j in range(i,len(a)) if a[j][i]),None)
        if k is None:
            return 0
        if k!=i:
            a[i],a[k]=a[k],a[i]
            det=-det
        pivot=a[i][i]
        det*=pivot
        for row in a[i+1:]:
            scale=row[i]/pivot
            for j in range(i,len(a)):
                row[j]-=scale*a[i][j]
    return det


def run():
    rows=list(stirling_rows(12))
    bells=[sum(row) for row in rows]
    M=[[sum(x*comb(b,j) for b,x in enumerate(row)) for j in range(6)] for row in rows]
    minors=0
    for c in [(3,), (2,2),(3,2)]:
        for t in range(2,min(sum(c),4)):
            for indices in combinations(range(7),t+2):
                det=determinant([M[s][:t+1]+[direct(c+(1,)*s)-bells[s+t]] for s in indices])
                vdm=Fraction(prod(b-a for a,b in combinations(indices,2)),prod(
                    factorial(j) for j in range(t+2)))
                assert det>=vdm>0
                minors+=1
    curves=0
    for c in [(),(1,),(2,),(2,1),(2,2)]:
        n=sum(c)
        for u in range(n+2):
            vals=[0,0]+[direct((b+u,b)+c) for b in range(n+4)]
            dif=[z-2*y+x for x,y,z in zip(vals,vals[1:],vals[2:])]
            assert all(x>=0 for x in dif) and not any(dif[n+1:])
            curves+=1
    t=8
    k=8*t*(2*t-1).bit_length()
    limit=1+2*k*(2*k-1).bit_length()+t*(k+t-1).bit_length()
    print('constructive saturation bound: t, block cutoff, singleton bound',t,k,limit)
    print('strict marked-block determinants tested',minors)
    print('diagonal convexity and final affine slopes tested',curves)


if __name__=='__main__':
    run()
