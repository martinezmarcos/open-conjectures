"""Control numerico independiente (NO riguroso) de la propiedad de coreografia.
Integra con taylor_quad (__float128, sin CAPD) hasta T/3 y compara x(T/3) con las 6 permutaciones de los cuerpos
aplicadas a x(0). Si la orbita es una coreografia con permutacion ciclica, una de las dos permutaciones ciclicas
debe dar residuo ~1e-28; las demas, O(1). Control negativo: filas 8, 13 y 15.
Uso: python3 coreografia_numerica.py
"""
import itertools
import subprocess
from decimal import Decimal, getcontext

getcontext().prec = 60
V = "laboratorio/experimentos/verificaciones/P-006/"
ICS = "data/ics_971_100.txt"


def fila(r):
    k = 0
    for ln in open(ICS):
        if ln.strip():
            k += 1
            if k == r:
                return ln.split()[:3]


for r in (1, 6, 7, 8, 13, 15):
    vx, vy, T = fila(r)
    T3 = str(Decimal(T) / 3)
    out = subprocess.run([V + "bin/taylor_quad", vx, vy, T, "30", "1e-32", T3], capture_output=True, text=True).stdout
    ls = out.split("\n")
    i = ls.index("estado_final")
    xf = [Decimal(v) for v in ls[i + 1:i + 13]]
    dvx, dvy = Decimal(vx), Decimal(vy)
    x0 = [Decimal(-1), 0, 0, 0, Decimal(1), 0, dvx, dvy, -2 * dvx, -2 * dvy, dvx, dvy]
    res = {}
    for p in itertools.permutations(range(3)):
        px = [None] * 12
        for b in range(3):
            for c in range(2):
                px[2 * b + c] = x0[2 * p[b] + c]
                px[6 + 2 * b + c] = x0[6 + 2 * p[b] + c]
        res[p] = max(abs(a - b) for a, b in zip(xf, px))
    best = min(res, key=res.get)
    ciclica = best in ((1, 2, 0), (2, 0, 1))
    print(f"fila {r}: min_perm |x(T/3) - P x(0)| = {float(res[best]):.3g} con P = {best} (ciclica: {ciclica}); "
          f"siguiente = {float(sorted(res.values())[1]):.3g}")
