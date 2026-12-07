"""Verificaciones algebraicas independientes (segunda revision escéptica de P-006).

1. Coreografia: R = (-s q, s v), s = (13); R' = (-t q, t v), t = (23) (cuerpo del medio c = 1).
   Comprueba: R, R' involuciones; P = R'R es una permutacion pura (sin signos) y ciclica de orden 3;
   R R' R = R' R R' (=> si y in Fix(R') entonces P y in Fix(R)); y para y aleatorio en Fix(R'), R(Py) = Py.
2. Cota de error del producto de matrices por punto medio (certify_ms v4):
   D = (M_{N-1}+E_{N-1}) ... (M_0+E_0);  ||D - prod M||_inf <= sum_k t_k e_k ||B_k||,
   t_k = ||A_k|| + sum_{m>k} t_m e_m ||M_{m-1}...M_{k+1}||.
   Reimplementacion propia (no copia el codigo) en aritmetica exacta (fracciones) y prueba con
   perturbaciones aleatorias y adversariales (E_k = e_k * matriz de signos alineada).
"""
import random
from fractions import Fraction as Fr

import numpy as np

# ------------------------------------------------------------------ 1. reversores
def perm_matrix(p):  # p: imagen de cada cuerpo (0-indexado); (Px)_b = x_{p[b]}
    Pm = np.zeros((6, 6))
    for b in range(3):
        for c in range(2):
            Pm[2 * b + c, 2 * p[b] + c] = 1
    return Pm


def rev(p):
    S = perm_matrix(p)
    R = np.zeros((12, 12))
    R[:6, :6] = -S
    R[6:, 6:] = S
    return R


R = rev([2, 1, 0])   # s = (13)
Rp = rev([0, 2, 1])  # t = (23)
I12 = np.eye(12)
P = Rp @ R
print("R^2 = I:", np.allclose(R @ R, I12), "| R'^2 = I:", np.allclose(Rp @ Rp, I12))
print("P = R'R sin signos negativos:", (P >= 0).all(), "| P^3 = I:", np.allclose(np.linalg.matrix_power(P, 3), I12),
      "| P != I, P^2 != I:", not np.allclose(P, I12) and not np.allclose(P @ P, I12))
print("R R' R = R' R R':", np.allclose(R @ Rp @ R, Rp @ R @ Rp))
rng = np.random.default_rng(1)
worst = 0
for _ in range(1000):
    y = rng.normal(size=12)
    y = 0.5 * (y + Rp @ y)  # proyeccion sobre Fix(R')
    z = P @ y
    worst = max(worst, np.abs(R @ z - z).max())
print("max |R(Py) - Py| para y en Fix(R') (1000 casos):", worst)
# Fix(R'): q1 = 0, q2 = -q3, v2 = v3
y = 0.5 * (rng.normal(size=12) + Rp @ rng.normal(size=12) * 0)
y = 0.5 * (y + Rp @ y)
print("Fix(R') ejemplo: q1 =", y[0:2].round(12), " q2+q3 =", (y[2:4] + y[4:6]).round(12), " v2-v3 =", (y[8:10] - y[10:12]).round(12))

# ------------------------------------------------------------------ 2. cota de punto medio
def mm(A, B):
    n, k, m = len(A), len(B), len(B[0])
    return [[sum(A[i][l] * B[l][j] for l in range(k)) for j in range(m)] for i in range(n)]


def nrm(A):
    return max(sum(abs(x) for x in row) for row in A)


def eye(n):
    return [[Fr(int(i == j)) for j in range(n)] for i in range(n)]


def bound(Ms, es):
    N, n = len(Ms), len(Ms[0])
    B = [eye(n)]
    for k in range(N):
        B.append(mm(Ms[k], B[k]))
    c = [[None] * (N + 1) for _ in range(N)]
    for k in range(N):
        Pp = eye(n)
        for m in range(k + 1, N + 1):
            c[k][m] = nrm(Pp)
            if m < N:
                Pp = mm(Ms[m], Pp)
    t = [None] * N
    for k in range(N - 1, -1, -1):
        t[k] = c[k][N] + sum(t[m] * es[m] * c[k][m] for m in range(k + 1, N))
    return sum(t[k] * es[k] * nrm(B[k]) for k in range(N)), B[N]


random.seed(7)
peor = Fr(0)
for trial in range(300):
    n = random.choice([2, 3, 4])
    N = random.choice([1, 2, 3, 5, 8])
    scale = random.choice([Fr(1, 10), Fr(1), Fr(5)])
    Ms = [[[Fr(random.randint(-20, 20), 10) * scale for _ in range(n)] for _ in range(n)] for _ in range(N)]
    es = [Fr(random.randint(1, 50), 1000) for _ in range(N)]
    Es = []
    for k in range(N):
        if trial % 2:  # adversarial: todas las entradas con el mismo signo, norma infinito = e_k exacta
            Es.append([[es[k] / n] * n for _ in range(n)])
        else:  # aleatorio, norma <= e_k
            E = [[Fr(random.randint(-100, 100), 100) for _ in range(n)] for _ in range(n)]
            s = nrm(E) or Fr(1)
            Es.append([[x * es[k] / s for x in row] for row in E])
    D = eye(n)
    for k in range(N):
        D = mm([[Ms[k][i][j] + Es[k][i][j] for j in range(n)] for i in range(n)], D)
    err, PM = bound(Ms, es)
    real = nrm([[D[i][j] - PM[i][j] for j in range(n)] for i in range(n)])
    assert real <= err, (trial, float(real), float(err))
    if err:
        peor = max(peor, real / err)
print(f"cota de punto medio: 300 casos (exactos), nunca violada; max (error real / cota) = {float(peor):.4f}")
