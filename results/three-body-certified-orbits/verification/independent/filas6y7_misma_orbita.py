"""¿Son las filas 6 y 7 del catalogo la misma orbita? (verificacion no rigurosa, doble precision)

1. Periodo invariante de escala T* = T |E|^(3/2) (Hristov et al. §5.3) con 50 cifras.
2. Busqueda explicita: se integra la fila 7 y se buscan los instantes en que la configuracion es de
   tipo Euler con medio giro (un cuerpo en el origen = centro de masas y los otros dos con velocidades
   iguales). En cada uno se rota, se reescala (distancia entre externos = 2) y se compara (vx, vy) con
   la fila 6 modulo las simetrias (reflexion, inversion temporal, rotacion de pi).

Uso: cd fase1 && uv run python ../laboratorio/experimentos/verificaciones/P-006/filas6y7_misma_orbita.py
"""
from decimal import Decimal as Dm, getcontext
import numpy as np
from scipy.integrate import solve_ivp
from scipy.optimize import brentq

getcontext().prec = 50
RUTA = "data/ics_971_100.txt"
rows = [l.split() for l in open(RUTA) if l.strip()]


def Tstar(r):
    vx, vy, T = map(Dm, rows[r - 1][:3])
    E = Dm(-2.5) + 3 * (vx * vx + vy * vy)
    return T * (-E) ** Dm("1.5"), E, T


for r in (6, 7):
    ts, E, T = Tstar(r)
    print(f"fila {r}: E = {E:.20f}  T = {T:.20f}  T* = {ts:.45f}")
print(f"|T*_6 - T*_7| = {abs(Tstar(6)[0] - Tstar(7)[0]):.3e}")


def f(t, x):
    q = x[:6].reshape(3, 2)
    a = np.zeros((3, 2))
    for i in range(3):
        for j in range(i + 1, 3):
            d = q[j] - q[i]
            k = d / np.linalg.norm(d) ** 3
            a[i] += k
            a[j] -= k
    return np.concatenate([x[6:], a.ravel()])


def x0(vx, vy):
    return np.array([-1, 0, 0, 0, 1, 0, vx, vy, -2 * vx, -2 * vy, vx, vy], float)


v6 = np.array([float(rows[5][0]), float(rows[5][1])])
vx7, vy7, T7 = float(rows[6][0]), float(rows[6][1]), float(rows[6][2])
sol = solve_ivp(f, (0, T7), x0(vx7, vy7), method="DOP853", rtol=1e-13, atol=1e-13, dense_output=True)
print(f"fila 7: |phi_T(x0)-x0| (doble) = {np.abs(sol.y[:, -1] - x0(vx7, vy7)).max():.2e}")

ts = np.linspace(0, T7, 400001)
Y = sol.sol(ts)
mejores = []
for c in range(3):
    others = [b for b in range(3) if b != c]
    # condicion: cuerpo c en el origen <=> q_c = 0 ; usamos x_c e y_c; buscamos minimos de |q_c|^2
    r2 = Y[2 * c] ** 2 + Y[2 * c + 1] ** 2
    idx = np.where((r2[1:-1] < r2[:-2]) & (r2[1:-1] <= r2[2:]))[0] + 1
    for i in idx:
        if r2[i] > 1e-3:
            continue
        # refinar: raiz de d/dt |q_c|^2 = 2 q_c . v_c
        g = lambda t: float(np.dot(sol.sol(t)[2 * c:2 * c + 2], sol.sol(t)[6 + 2 * c:8 + 2 * c]))
        try:
            tc = brentq(g, ts[i - 1], ts[i + 1], xtol=1e-15)
        except ValueError:
            tc = ts[i]
        y = sol.sol(tc)
        qc = np.hypot(y[2 * c], y[2 * c + 1])
        a, b = others
        dv = np.hypot(*(y[6 + 2 * a:8 + 2 * a] - y[6 + 2 * b:8 + 2 * b]))
        if qc > 1e-6 or dv > 1e-6:
            continue
        # rotar para que el cuerpo a quede en (-s, 0); escalar s -> 1
        qa = y[2 * a:2 * a + 2]
        s = np.hypot(*qa)
        ang = np.arctan2(qa[1], qa[0])
        rot = np.pi - ang
        Rm = np.array([[np.cos(rot), -np.sin(rot)], [np.sin(rot), np.cos(rot)]])
        va = Rm @ y[6 + 2 * a:8 + 2 * a] * np.sqrt(s)  # velocidades escalan como s^(1/2)
        cand = []
        for sx in (1, -1):
            for sy in (1, -1):
                w = np.array([sx * va[0], sy * va[1]])
                cand.append((np.abs(w - v6).max(), (sx, sy)))
        d, sg = min(cand)
        mejores.append((d, tc, c, s, va, sg))
mejores.sort(key=lambda z: z[0])
for d, tc, c, s, va, sg in mejores[:6]:
    print(f"t = {tc:.12f}, cuerpo central {c+1}, escala s = {s:.12f}, (vx,vy) normalizado = ({va[0]:.13f}, {va[1]:.13f}),"
          f" signos {sg}, |diferencia con fila 6| = {d:.2e}; T7 / s^(3/2) = {T7 / s**1.5:.12f}")
print(f"fila 6: (vx, vy) = ({v6[0]:.13f}, {v6[1]:.13f}), T6 = {float(rows[5][2]):.12f}")
