"""Encierra el primer umbral local de E2 usando sólo enteros y fracciones."""
from fractions import Fraction as F
from math import ceil, isqrt

N = 65536
PRECISION = 128
UNIT = 10**9
primes = [q for q in range(2, N + 1)
          if all(q % d for d in range(2, isqrt(q) + 1))]
logs = {q: (q**PRECISION).bit_length() - 1 for q in primes}


def upper(p, shift):
    # shift en unidades de (log 2)/128. H=log p+h.
    high = logs[p] + 1 + shift
    head = 0
    for q in primes:
        if q > p:
            den = (q - 1) * (high + logs[q])
            head += (UNIT * high + den - 1) // den
    u = F(high, 16 * PRECISION)
    # log N > 32/3. La cota usa log N en ambos factores de error.
    tail = (F(N+1, N) * (1 + F(9, 64)) * (1 + F(3, 32))
            * (u - u*u/(2*(1+u))))
    return F(head, UNIT) + tail


def lower_at_two():
    high_shift = 7 * PRECISION // 4
    H = PRECISION + high_shift
    head = 0
    for q in primes[1:]:
        for j in range(1, 5):
            den = q**j * (H + j * (logs[q] + 1))
            head += UNIT * H // den
    # Sólo j=1 en la cola. π(t) ≥ t/log t para t≥N.
    u = F(H, PRECISION * 16)
    boundary = F(len(primes), N) * u/(1+u)
    return F(head, UNIT) + u/(1+u) - boundary


low_shift = upper(2, PRECISION)
high_shift = max((upper(p, 7 * PRECISION // 4), p)
                 for p in primes if 3 <= p < 4096)
witness = lower_at_two()
assert low_shift < 1 and high_shift[0] < 1 and witness > 1
print("R_2(log 2) <=", ceil(1000*low_shift), "/1000")
print("Máximo de cotas para 3 ≤ p < 4096 en h=(7/4)log 2:",
      ceil(1000*high_shift[0]), "/1000; p =", high_shift[1])
print("R_2((7/4)log 2) >=", (1000*witness).__floor__(), "/1000")
