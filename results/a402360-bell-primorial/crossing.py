"""Isolate the singleton transition, without enumerating affordable signatures."""
from functools import cache
from itertools import groupby
from math import comb, factorial, log, isqrt
from thresholds import reciprocal_ratio
from third_deficit import stirling_rows


def coefficients(a):
    scale = factorial(a)
    return [sum((-1)**(j-i)*(scale//factorial(j))*comb(j,i)
                for j in range(i,a+1)) for i in range(a+1)]


def polynomial(k, coeff, a, t):
    value = coeff[-1]
    for i in range(a-1,-1,-1):
        value = coeff[i]+(k-i)*value
    return value-factorial(a)*k**t


def ceiling(a,b):
    return -(-a//b)


def poisson_sign(a,t,s):
    """Enclose the unnormalized signed Poisson moment divided by w_mode."""
    coeff = coefficients(a)
    norm = sum(map(abs,coeff))+factorial(a)
    # This floating-point choice affects speed only; every inequality below is integer.
    loc = s/log(s)
    for _ in range(5):
        loc -= (loc*log(loc)-s)/(1+log(loc))
    center = max(1,int(loc))
    radius = 12*isqrt(center)+48
    left,right = max(1,center-radius),center+radius
    for bits in (160,320,640):
        q = 1<<bits
        lower = upper = q*polynomial(center,coeff,a,t)
        tail = 0
        for direction,stop in ((-1,left),(1,right)):
            lo = hi = q
            for k in range(center+direction,stop+direction,direction):
                if direction<0:
                    u,v = reciprocal_ratio(k+1,s,q)
                    lo,hi = lo*u//q,ceiling(hi*v,q)
                else:
                    u,v = reciprocal_ratio(k,s,q)
                    assert u>0
                    lo,hi = lo*q//v,ceiling(hi*q,u)
                val = polynomial(k,coeff,a,t)
                lower += min(lo*val,hi*val)
                upper += max(lo*val,hi*val)
            if direction<0 and stop>1:
                _,v = reciprocal_ratio(stop,s,q)
                assert v<q
                tail += ceiling(norm*stop**a*hi*v,q-v)
            if direction>0:
                u,_ = reciprocal_ratio(stop+1,s+a,q)
                assert u>q
                tail += ceiling(norm*stop**a*hi*q,u-q)
        if lower>tail:
            return 1
        if upper < -tail:
            return -1
    raise ArithmeticError(('sign unresolved',a,t,s))


def first_nonnegative(fn,low,high):
    assert fn(low)<0 and fn(high)>=0
    while high-low>1:
        mid = (low+high)//2
        if fn(mid)<0:
            low = mid
        else:
            high = mid
    return high


def certificate(t=8):
    small = 512
    rows = list(stirling_rows(small+t+1))
    bells = [sum(row) for row in rows]
    def saturated(s):
        return sum(v<<j for j,v in enumerate(rows[s]))-bells[s+t]
    cutoff = first_nonnegative(saturated,0,small)
    assert saturated(cutoff)>0
    print('t, first saturated positive, previous sign, current sign',t,cutoff,-1,1)
    weights = [1]*(small+1)
    cases = []
    for a in range(1,cutoff+1):
        weights = [v+comb(k,a) for k,v in enumerate(weights)]
        if a<=t:
            continue
        @cache
        def sign(s):
            if s>small:
                return poisson_sign(a,t,s)
            delta = sum(v*x for v,x in zip(rows[s],weights))-bells[s+t]
            return (delta>0)-(delta<0)
        if sign(cutoff)>0:
            # All larger exponents reach the same transition by monotonicity
            # and the saturated upper bound on every earlier singleton index.
            cases.extend((b,cutoff) for b in range(a,cutoff+1))
            break
        high = small
        while sign(high)<0:
            high *= 2
        start = first_nonnegative(sign,0,high)
        assert sign(start-1)==-1 and sign(start)==1,(a,start)
        cases.append((a,start))
    for start,group in groupby(cases, key=lambda x:x[1]):
        exps = [a for a,_ in group]
        print('first positive s, exponents from/to',start,exps[0],exps[-1])
    return cases


if __name__=='__main__':
    certificate()
