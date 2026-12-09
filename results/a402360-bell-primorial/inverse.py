"""Solve the affine equation for the exponent; no loop over candidate exponents."""
from functools import cache
from math import comb,prod
from check import primes,count
from third_deficit import stirling_rows


@cache
def penalty(j,u):
    return sum(comb(j,i)*comb(j,l)*max(i-u,l)
               for i in range(j+1) for l in range(j+1))


def run(d=7):
    limit = 1
    while True:
        r = limit+d+2
        if 6**(limit-1)>=(4*r*r)**d and 6*r**(2*d)>(r+1)**(2*d):
            break
        limit += 1
    ps = primes(limit+d+2)
    rows = list(stirling_rows(limit+d+3))
    bells = [sum(row) for row in rows]
    equations = solutions = affordable = 0
    for s in range(limit):
        r = s+d+2
        budget = prod(ps[s+2:r])
        slope = sum(v*4**j for j,v in enumerate(rows[s]))
        for u in range(s+1):
            offset = sum(v*penalty(j,u) for j,v in enumerate(rows[s]) if v)
            equations += 1
            x,rem = divmod(bells[r]+offset,slope)
            b = x-1
            if rem or b<max(2,s):
                continue
            solutions += 1
            # Before forming enormous powers, use 2**(b-1) <= extra cost.
            fits = b<=budget.bit_length() and 6**(b-1)*2**u < budget
            affordable += fits
            print('inverse hit s,u,b,affordable',s,u,b,fits)
    print('deficit, first s ruled out by cost, affine equations, integral admissible b, affordable',
          d,limit,equations,solutions,affordable)
    print('u=s represents all larger u at the same b')
    r0 = d+2
    a = bells[r0]
    print('unrestricted core a=a_prime; target offsets t and t+1',a,
          a+1,bells[r0],4*a+1,bells[r0+1])
    assert a+1>bells[r0] and 4*a+1<bells[r0+1]
    for s in range(6):
        for u in range(s+2):
            b = max(2,s)+1
            row = rows[s]
            predicted = (b+1)*sum(v*4**j for j,v in enumerate(row))
            predicted -= sum(v*penalty(j,u) for j,v in enumerate(row))
            assert predicted==count((b+u,b)+(1,)*s)
    print('small direct-count cross-check passed')


def one_tall(d=7):
    # Cost alone bounds s when a >= s, even if b is small.
    stop = 1
    while not (2**(stop-1)>=(4*(stop+d+2)**2)**d
               and 2*(stop+d+2)**(2*d)>(stop+d+3)**(2*d)):
        stop += 1
    ps = primes(stop+d+2)
    rows = list(stirling_rows(stop+d+3))
    tested_s = []
    fibres = brackets = hits = 0
    for s in range(stop):
        r = s+d+2
        budget = prod(ps[s+2:r])
        limit = (budget-1)//(1<<(max(2,s)-1))
        if limit<3:
            continue
        bmax = 1
        while 3**bmax<=limit:
            bmax += 1
        target = sum(rows[r])
        slope = sum(x*4**j for j,x in enumerate(rows[s]))
        if (bmax+1)*slope<target:
            continue
        tested_s.append(s)
        choose = [[sum(comb(j,i) for i in range(min(j,v)+1)) for v in range(2*s+1)]
                  for j in range(s+1)]
        for u in range(s+1):
            low = max(2,s-u)
            high = bmax
            while high>=low and 6**(high-1)*(1<<u)>=budget:
                high -= 1
            if high<low:
                continue
            fibres += 1
            def value(b):
                return (max(0,b-s)*slope +
                        sum(x*sum(choose[j][v]*choose[j][v+u] for v in range(min(s,b)+1))
                            for j,x in enumerate(rows[s])))
            if value(low)>target or value(high)<target:
                continue
            brackets += 1
            while low<high:
                mid = (low+high)//2
                if value(mid)<target:
                    low = mid+1
                else:
                    high = mid
            if value(low)==target:
                print('candidate found',r,low+u,low,s)
                hits += 1
    print('one tall exponent: cost cutoff',stop,'singleton sizes requiring inversion',tested_s)
    print('affordable difference fibres, brackets, equalities',fibres,brackets,hits)
    assert not hits
    # Attack inside the residual region, where both exponents can be smaller than s.
    s = tested_s[0]
    target = sum(rows[s+d+2])
    def diagonal(b):
        return sum(x*sum(sum(comb(j,i) for i in range(min(v,j)+1))**2
                         for v in range(b+1)) for j,x in enumerate(rows[s]))
    lo,hi = 1,s
    while hi-lo>1:
        mid = (lo+hi)//2
        if diagonal(mid)<target:
            lo = mid
        else:
            hi = mid
    assert diagonal(lo)<target<diagonal(hi)
    assert 6**(hi-1)<prod(ps[s+2:s+d+2])
    print('affordable diagonal attempt: s, adjacent b, f_low, Bell, f_high',
          s,lo,hi,diagonal(lo),target,diagonal(hi))
    # What fails if the positive part is omitted below the affine threshold?
    for n in range(3,9):
        linear = 3*sum(v*4**j for j,v in enumerate(rows[n]))-sum(
            v*penalty(j,0) for j,v in enumerate(rows[n]))
        actual = count((2,2)+(1,)*n)
        if linear!=actual:
            print('invalid affine extrapolation: a=b=2, s, linear, actual',n,linear,actual)
            break


if __name__=='__main__':
    run()
    one_tall()
