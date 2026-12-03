"""Certificado de R+(p)<1 con operaciones enteras y racionales."""
from fractions import Fraction
from math import isqrt

N = 2**12
primos = [n for n in range(2, N + 1)
          if all(n % d for d in range(2, isqrt(n) + 1))]


def piso_log2_escalado(n):
    return (n**16).bit_length() - 1


for p in primos:
    if p >= 31:
        break
    alto = piso_log2_escalado(p) + 1
    parcial = sum(Fraction(alto, (q - 1) * piso_log2_escalado(p * q))
                  for q in primos if q > p)
    # π(t) ≤ 1.25506 t/log t; log N ≥ 12·(2/3).
    cola = (Fraction(125506, 100000) * Fraction(N + 1, N)
            * Fraction(alto, 16 * 12) * (1 + Fraction(1, 16)))
    milesimas = (1000 * (parcial + cola)).__ceil__()
    assert milesimas < 1000
    print(p, milesimas, '/ 1000')
