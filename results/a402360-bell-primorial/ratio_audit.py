"""Certify Bell-ratio crossings by summing outward from the comparison index."""
from thresholds import reciprocal_ratio, threshold, exact_above
import sys


def dominates(part,weight,h,a,b):
    # Tail of weights at relative distances h+i is at most weight*(a/b)^i.
    gap = b-a
    return gap>0 and part*gap**2 > weight*a*(h*gap+b)


def centered(n,t):
    if not n:
        return 1>t
    q = 1<<112
    ulo = uhi = vlo = vhi = q
    low = high = 0
    for h in range(1,n+t+2):
        # Advance the two normalized weights w_(t+h)/w_t and w_(t-h)/w_t.
        a,b = reciprocal_ratio(t+h,n,q)
        if not a:
            return exact_above(n,t)
        ulo = ulo*q//b
        uhi = -(-(uhi*q)//a)
        if h<t:
            a,b = reciprocal_ratio(t-h+1,n,q)
            vlo = vlo*a//q
            vhi = -(-(vhi*b)//q)
        else:
            vlo = vhi = 0
        low += h*(ulo-vhi)
        high += h*(uhi-vlo)
        if h>=t-1:
            if low>0:
                return True
        else:
            _,b = reciprocal_ratio(t-h,n,q)
            if dominates(low,vhi,h,b,q):
                return True
        a,_ = reciprocal_ratio(t+h+1,n,q)
        if dominates(-high,uhi,h,q,a):
            return False
    return exact_above(n,t)


def run(d):
    t = threshold(d)
    lo,hi = 0,2*t*(2*t).bit_length()+1
    while hi-lo>1:
        mid = (lo+hi)//2
        if centered(mid,t):
            hi = mid
        else:
            lo = mid
    print(d,t,hi,flush=True)


if __name__=='__main__':
    for d in map(int,sys.argv[1:]):
        run(d)
