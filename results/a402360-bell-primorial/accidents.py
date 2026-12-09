"""Conditional accidental-hit estimate. Rational majorant, descriptive calibration."""
from fractions import Fraction
from math import prod, log
from check import primes,signatures,count
from third_deficit import stirling_rows


def ceil_root_ratio(num,den,degree):
    high = 1
    while high**degree*den<num:
        high *= 2
    low = 0
    while high-low>1:
        m = (low+high)//2
        if m**degree*den>=num:
            high=m
        else:
            low=m
    return high


def run():
    print('subjective complete-resolution percentages by notebook rank',3,2,0.5,1,1,1,0.5,1,0.5)
    ps = primes(32)
    bells = [sum(row) for row in stirling_rows(23)]
    for r in (10,11,12):
        bell = bells[r]
        broad = [n for _,e in signatures(ps[:r],prod(ps[:r])-1)
                 if bell<=2*(n:=count(e)) and n<=2*bell]
        distinct = set(broad)
        tight = sum(9*bell<=10*n<=11*bell for n in distinct)
        null = len(distinct)*log(11/9)/log(4)
        print('calibration r, broad signatures, broad distinct, narrow distinct, log-flat prediction',
              r,len(broad),len(distinct),tight,format(null,'.2f'))
    Q = 1<<48
    z = Fraction(1)
    price = 1
    for p in ps:
        price *= p
        x = Fraction(ceil_root_ratio(Q**8,price,8),Q)
        z /= 1-x
    decay = Fraction(23,25)
    assert 2*decay**8>1
    tail = x*decay/(1-decay)
    assert tail<1
    z /= 1-tail
    r = 22
    ratio = Fraction(5,6)
    assert 4*(r+1)**2*Fraction(2,r-1)**4 < ratio**8
    power = ceil_root_ratio(prod(ps[:r]),1,8)
    bound = 2*z*power/(bells[r]*(1-ratio))
    assert bound < Fraction(255,10**10)
    print('partition product upper <',z.numerator//z.denominator+1)
    print('P22 eighth-root ceiling, B22',power,bells[r])
    print('model union bound; numerical display',format(float(bound),'.6g'))
    for k in range(1,20):
        if bound>=Fraction(1,10**(k+1)):
            assert bound<Fraction(1,10**k)
            print('exact comparison: model bound < 10^(-k) for k =',k)
            break
    print('inverse bound, for sensitivity only',format(float(1/bound),'.6g'))


if __name__=='__main__':
    run()
