"""Independent bracket and noncollision review of the crossing certificate."""
from math import comb, factorial, log
from pathlib import Path
from ratio_audit import centered
from third_deficit import stirling_rows


def shift_coeff(a,t):
    # Decompose the old-block extension polynomial into the monic polynomials L^i(1).
    L = [[1]*(2*a+1)]
    for _ in range(a):
        last = L[-1]
        L.append([b*last[b]+last[b+1] for b in range(len(last)-1)])
    scale = factorial(a)
    vals = [scale*sum(comb(b,j) for j in range(a+1)) for b in range(a+1)]
    coeff = [0]*(a+1)
    for i in range(a,-1,-1):
        num = sum((-1)**(i-b)*comb(i,b)*vals[b] for b in range(i+1))
        coeff[i],rem = divmod(num,factorial(i))
        assert rem==0
        vals = [x-coeff[i]*z for x,z in zip(vals,L[i])]
    assert not any(vals)
    coeff[t] -= scale
    return coeff


def ratio_floor(n):
    loc = n/log(n)
    for _ in range(5):
        loc -= (loc*log(loc)-n)/(1+log(loc))
    k = max(1,int(loc))
    while centered(n,k+1):
        k += 1
    while not centered(n,k):
        k -= 1
    return k  # k < R_n <= k+1


def interval(n,coeff):
    a = ratio_floor(n)
    b = ratio_floor(n+len(coeff)-2)+1
    return (sum(min(z*a**i,z*b**i) for i,z in enumerate(coeff)),
            sum(max(z*a**i,z*b**i) for i,z in enumerate(coeff)))


def mod_bells(p,n,size):
    # Evaluate the forward shift at n, modulo X^p-X-1.
    def mul(f,g):
        h = [0]*(2*p-1)
        for i,x in enumerate(f):
            for j,y in enumerate(g):
                h[i+j] += x*y
        for k in range(2*p-2,p-1,-1):
            h[k-p] += h[k]
            h[k-p+1] += h[k]
        return [v%p for v in h[:p]]
    power = [0,1]+[0]*(p-2)
    f = [1]+[0]*(p-1)
    while n:
        if n&1:
            f = mul(f,power)
        power=mul(power,power)
        n >>= 1
    initial = [sum(row)%p for row in stirling_rows(p)]
    out=[]
    for _ in range(size):
        out.append(sum(x*y for x,y in zip(f,initial))%p)
        f=[f[-1],(f[0]+f[-1])%p,*f[1:-1]]
    return out


def review():
    t = 8
    rows = Path(__file__).with_name('crossing.txt').read_text().splitlines()
    groups = [tuple(map(int,row.split()[-3:])) for row in rows[1:]]
    assert groups[0][1]==t+1 and all(x[2]+1==y[1] for x,y in zip(groups,groups[1:]))
    assert groups[-1][2]==groups[-1][0]
    small = [(s,lo,hi) for s,lo,hi in groups if s<3000]
    needed = {k for s,_,_ in small for k in (s-1,s,s+t-1,s+t)}
    data = {}
    A = [1]
    for k in range(max(needed)+1):
        if k in needed:
            data[k] = A
        # Mark exactly j occupied blocks. The new label either joins or creates a block.
        ext = [0]+A+[0,0]
        A = [ext[j]+(j+1)*(ext[j+1]+ext[j+2]) for j in range(k+2)]
    for s,lo,hi in small:
        assert sum(data[s][:lo+1])>data[s+t][0]
        assert sum(data[s-1][:hi+1])<data[s+t-1][0]
    print('marked-block recurrence verified the small endpoint groups',len(small))
    for s,a,last in groups:
        if s<3000:
            continue
        assert a==last
        coeff = shift_coeff(a,t)
        width = 8
        while not (interval(s-width,coeff)[1]<0 and interval(s+width,coeff)[0]>0):
            width *= 2
        start,end = s-width+1,s+width-1
        left = list(range(end-start+1))
        counts = [len(left)]
        for p in (31,37,41,43):
            seq = mod_bells(p,start,end-start+a+1)
            left = [j for j in left if sum(x*y for x,y in zip(coeff,seq[j:j+a+1]))%p==0]
            counts.append(len(left))
            if not left:
                break
        assert not left
        print('independent opposite-sign endpoints, exponent, successive local survivors',
              start-1,end+1,a,counts)


if __name__=='__main__':
    review()
