"""Comprueba (no riguroso) que el polinomio caracteristico de la monodromia completa 12x12 (calculada de forma
independiente con taylor_quad.cpp) es (l-1)^8 * (l^4 - s1 l^3 + s2 l^2 - s1 l + 1), con s1 = T1 + T2 y
s2 = 2 + T1 T2: es decir, que hay exactamente 8 multiplicadores triviales y que el factor no trivial es reciproco.

Uso: python3 polinomio_caracteristico.py fila6_quad_o30.txt
"""
import sys
from decimal import Decimal, getcontext

getcontext().prec = 80
lines = open(sys.argv[1]).read().split("\n")
i0 = lines.index("monodromia")
M = [[Decimal(v) for v in lines[i0 + 1 + i].split()] for i in range(12)]
n = 12


def matmul(A, B):
    return [[sum(A[i][k] * B[k][j] for k in range(n)) for j in range(n)] for i in range(n)]


# Faddeev-LeVerrier: p(l) = l^n + c1 l^(n-1) + ... + cn
c = [Decimal(1)]
Mk = [[Decimal(0)] * n for _ in range(n)]
I = [[Decimal(int(i == j)) for j in range(n)] for i in range(n)]
for k in range(1, n + 1):
    Mk = matmul(M, [[Mk[i][j] + c[-1] * I[i][j] for j in range(n)] for i in range(n)])
    ck = -sum(Mk[i][i] for i in range(n)) / k
    c.append(ck)
# division sintetica por (l - 1) ocho veces
q = c[:]
restos = []
for _ in range(8):
    nq = [q[0]]
    for a in q[1:]:
        nq.append(a + nq[-1])
    restos.append(nq[-1])
    q = nq[:-1]
print("restos de dividir por (l-1) ocho veces (deben ser ~0):", [f"{float(r):.2e}" for r in restos])
print("cociente (grado 4):", [f"{float(a):.25f}" for a in q])
s1 = -q[1]
s2 = q[2]
print(f"reciprocidad: q3 + s1 = {float(q[3] + s1):.2e}; q4 - 1 = {float(q[4] - 1):.2e}")
disc = (s1 * s1 - 4 * (s2 - 2)).sqrt()
T1, T2 = (s1 + disc) / 2, (s1 - disc) / 2
print(f"T1 = {T1:.30f}\nT2 = {T2:.30f}")
# un noveno factor (l-1)? el resto de la novena division no debe ser ~0
r9 = sum(q)
print(f"q(1) = {float(r9):.6f}  (distinto de 0: la multiplicidad de 1 es exactamente 8)")
