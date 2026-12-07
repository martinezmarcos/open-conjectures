"""Compara la monodromia 12x12 calculada de forma independiente (taylor_quad.cpp, periodo completo,
sin usar reversibilidad ni la formula M = R D^-1 R D) con el encierro certificado por certify.cpp.

Uso: python3 comparar_monodromia.py <certificado.json> <salida_taylor_quad.txt>
Tambien compara T1, T2 y omega con los encierros certificados (texto de precision de trabajo).
"""
import json
import sys
from fractions import Fraction
from decimal import Decimal, getcontext

getcontext().prec = 60

cert = json.load(open(sys.argv[1]))
lines = open(sys.argv[2]).read().split("\n")
i0 = lines.index("monodromia")
M = [[Decimal(v) for v in lines[i0 + 1 + i].split()] for i in range(12)]
vals = {}
for ln in lines:
    p = ln.split()
    if len(p) == 2 and p[0] in ("T1", "T2", "omega1", "omega2"):
        vals[p[0]] = Decimal(p[1])

enc = cert["monodromia_12x12"]
fuera = 0
margen_min = None
ancho_max = 0
for i in range(12):
    for j in range(12):
        lo = Decimal(float.fromhex(enc[i][j][0]))
        hi = Decimal(float.fromhex(enc[i][j][1]))
        x = M[i][j]
        ancho_max = max(ancho_max, hi - lo)
        if not (lo <= x <= hi):
            fuera += 1
            print(f"FUERA ({i},{j}): {x} no esta en [{lo}, {hi}]")
        m = min(x - lo, hi - x) / max(hi - lo, Decimal("1e-300"))
        margen_min = m if margen_min is None else min(margen_min, m)
print(f"entradas de M fuera del encierro certificado: {fuera} / 144; "
      f"margen relativo minimo (distancia al borde / ancho) = {float(margen_min):.3g}; ancho max = {float(ancho_max):.3g}")


def parse_txt(s):
    a, b = s.strip("[]").split(",")
    return Decimal(a), Decimal(b)


for k_cert, k in (("T1=2cos(2pi w1)", "T1"), ("T2=2cos(2pi w2)", "T2"), ("omega1", "omega1"), ("omega2", "omega2")):
    lo, hi = parse_txt(cert[k_cert]["texto_precision_trabajo"])
    x = vals[k]
    print(f"{k}: independiente = {x}; certificado = [{lo}, {hi}]; dentro = {lo <= x <= hi}")
