"""Comprobacion independiente (Decimal, 120 digitos) de que los datos del catalogo (vx, vy, T con 100 digitos y los
angulos publicados con 40 digitos) caen en los encierros de los certificados de disparo multiple y de coreografia.
Lee los textos 'texto_precision_trabajo' (precision de trabajo) y, ademas, los extremos hex en doble.
No usa el codigo del equipo.
"""
import json
from decimal import Decimal, getcontext

getcontext().prec = 120
BASE = "experimentos/"
ICS = BASE + "exploracion_2026-12-05/astrofisica/datos_hristov2026/ics_971_100.txt"
ANG = BASE + "exploracion_2026-12-05/astrofisica/datos_hristov2026/res_eig_angles.txt"
CERT = BASE + "P-006/certificados/"


def fila(r):
    k = 0
    for ln in open(ICS):
        if ln.strip():
            k += 1
            if k == r:
                return [Decimal(x) for x in ln.split()[:4]]


def angulos(r):
    ls = [l.strip() for l in open(ANG) if l.strip()]
    i = ls.index(f"i.c. {r}")
    return sorted([Decimal(ls[i + 7]), Decimal(ls[i + 8])])


def txt(e):
    a, b = e["texto_precision_trabajo"].strip("[]").split(",")
    return Decimal(a.strip()), Decimal(b.strip())


def hexi(e):
    return Decimal(float.fromhex(e["lo"])), Decimal(float.fromhex(e["hi"]))


def check(nombre, x, e, tol=Decimal(0)):
    lo, hi = txt(e)
    hlo, hhi = hexi(e)
    ok = lo - tol <= x <= hi + tol
    okh = hlo - tol <= x <= hhi + tol
    print(f"  {nombre}: dentro (texto) = {ok}, dentro (hex) = {okh}; ancho = {float(hi - lo):.3g}; "
          f"distancia al centro / semiancho = {float(abs(x - (lo + hi) / 2) / max((hi - lo) / 2, Decimal('1e-300'))):.3g}")
    return ok and okh


todo = True
for r, f in ((8, "fila8_ms16_mpfr192"), (13, "fila13_ms32_mpfr128"), (15, "fila15_ms32_mpfr192")):
    c = json.load(open(CERT + f + ".json"))
    vx, vy, T, Ts = fila(r)
    a1, a2 = angulos(r)
    print(f"fila {r} ({f}):")
    todo &= check("vx", vx, c["caja_existencia_KnX"]["vx"])
    todo &= check("vy", vy, c["caja_existencia_KnX"]["vy"])
    todo &= check("T", T, c["periodo_T"])
    todo &= check("omega1 (tol 1e-38)", a1, c["omega1"], Decimal("1e-38"))
    todo &= check("omega2 (tol 1e-38)", a2, c["omega2"], Decimal("1e-38"))
    # T* = T |E|^{3/2}, E = -5/2 + 3 (vx^2 + vy^2)
    E = Decimal(-5) / 2 + 3 * (vx * vx + vy * vy)
    print(f"  T* recalculado - columna 4 = {float(T * abs(E) ** Decimal(1.5) - Ts):.3g}")

for r in (1, 6, 7):
    c = json.load(open(CERT + f"fila{r}_coreografia.json"))
    e = json.load(open(CERT + f"fila{r}_mpfr128.json"))
    vx, vy, T, Ts = fila(r)
    print(f"fila {r} (coreografia):")
    todo &= check("vx", vx, c["caja_existencia_KnX"]["vx"])
    todo &= check("vy", vy, c["caja_existencia_KnX"]["vy"])
    todo &= check("T = 6s", T, c["periodo_T"])
    # caja (vx, vy, 3s) dentro de la caja de unicidad X = catalogo redondeado +- rho_ref (aprox. con el decimal)
    rho = Decimal(c["modo_coreografia"]["rho_ref"])
    lo, hi = txt(c["caja_existencia_KnX"]["tau"])
    marg = min(rho - abs(3 * lo - T / 2), rho - abs(3 * hi - T / 2))
    print(f"  3s dentro de T/2 +- rho_ref: {marg > 0}  (margen / rho_ref = {float(marg / rho):.6f}; "
          f"rho_ref = rho del certificado de existencia (mismo double): {float(c["modo_coreografia"]["rho_ref"]) == e["rho"]})")
    todo &= marg > 0
print("TODO DENTRO:", todo)
