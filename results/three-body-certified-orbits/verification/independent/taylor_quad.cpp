// Verificacion independiente (NO rigurosa) para la revision escéptica de P-006.
// Integrador de Taylor propio, escrito desde cero (no usa CAPD ni reutiliza certify.cpp),
// en __float128 (113 bits, ~34 cifras). La derivada respecto de la condicion inicial se
// obtiene por diferenciacion automatica hacia adelante (numeros duales con 12 parciales)
// aplicada al propio esquema de Taylor: es la derivada exacta del mapa numerico, que
// aproxima Dphi_T al nivel del error de truncamiento.
//
// Problema: tres cuerpos planos, m = G = 1, estado (x1,y1,x2,y2,x3,y3,vx1,...,vy3).
// Condicion inicial del catalogo (convencion que se quiere verificar):
//   r1=(-1,0), r2=(0,0), r3=(1,0), v1=v3=(vx,vy), v2=-2(vx,vy).
//
// Uso: taylor_quad vx vy T [orden] [eps] [Tfin]
//   Integra hasta Tfin (por defecto T) y escribe: residuo phi_T(x0)-x0, estado final,
//   monodromia completa M = Dphi_T(x0) (12x12), tr M, tr M^2, T1, T2 por trazas.
#include <quadmath.h>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <string>

typedef __float128 Q;
static const int ND = 12;

struct Du {
  Q v;
  Q d[ND];
  Du() : v(0) { for (int i = 0; i < ND; ++i) d[i] = 0; }
  explicit Du(Q a) : v(a) { for (int i = 0; i < ND; ++i) d[i] = 0; }
};
static inline Du operator+(const Du& a, const Du& b) { Du r; r.v = a.v + b.v; for (int i = 0; i < ND; ++i) r.d[i] = a.d[i] + b.d[i]; return r; }
static inline Du operator-(const Du& a, const Du& b) { Du r; r.v = a.v - b.v; for (int i = 0; i < ND; ++i) r.d[i] = a.d[i] - b.d[i]; return r; }
static inline Du operator*(const Du& a, const Du& b) { Du r; r.v = a.v * b.v; for (int i = 0; i < ND; ++i) r.d[i] = a.v * b.d[i] + b.v * a.d[i]; return r; }
static inline Du operator*(Q s, const Du& a) { Du r; r.v = s * a.v; for (int i = 0; i < ND; ++i) r.d[i] = s * a.d[i]; return r; }
static inline Du operator/(const Du& a, const Du& b) {
  Du r; Q ib = 1 / b.v; r.v = a.v * ib;
  for (int i = 0; i < ND; ++i) r.d[i] = (a.d[i] - r.v * b.d[i]) * ib;
  return r;
}
static inline void acc(Du& r, const Du& a, const Du& b) {  // r += a*b
  r.v += a.v * b.v;
  for (int i = 0; i < ND; ++i) r.d[i] += a.v * b.d[i] + b.v * a.d[i];
}
static inline Du powm15(const Du& s) {  // s^(-3/2)
  Du r; Q sq = sqrtq(s.v); r.v = 1 / (s.v * sq);
  Q dd = (Q)(-1.5) * r.v / s.v;
  for (int i = 0; i < ND; ++i) r.d[i] = dd * s.d[i];
  return r;
}

// Coeficientes de Taylor del estado: c[k][comp], k = 0..N
void taylorCoeffs(int N, std::vector<std::vector<Du>>& c) {
  int pr[3][2] = {{0, 1}, {0, 2}, {1, 2}};
  // series auxiliares por par
  std::vector<std::vector<Du>> dx(3, std::vector<Du>(N + 1)), dy(3, std::vector<Du>(N + 1)), s(3, std::vector<Du>(N + 1)),
      w(3, std::vector<Du>(N + 1)), ax(3, std::vector<Du>(N + 1)), ay(3, std::vector<Du>(N + 1));
  for (int k = 0; k < N; ++k) {
    // en este punto se conocen c[0..k] de todas las componentes; calculamos aceleraciones de orden k
    for (int p = 0; p < 3; ++p) {
      int i = pr[p][0], j = pr[p][1];
      dx[p][k] = c[k][2 * j] - c[k][2 * i];
      dy[p][k] = c[k][2 * j + 1] - c[k][2 * i + 1];
      Du sk;
      for (int m = 0; m <= k; ++m) { acc(sk, dx[p][m], dx[p][k - m]); acc(sk, dy[p][m], dy[p][k - m]); }
      s[p][k] = sk;
      if (k == 0) w[p][0] = powm15(s[p][0]);
      else {
        Du num;
        for (int jj = 0; jj < k; ++jj) acc(num, Du((Q)(-1.5) * (Q)(k - jj) - (Q)jj) * s[p][k - jj], w[p][jj]);
        w[p][k] = num / ((Q)k * s[p][0]);
      }
      Du a1, a2;
      for (int m = 0; m <= k; ++m) { acc(a1, dx[p][m], w[p][k - m]); acc(a2, dy[p][m], w[p][k - m]); }
      ax[p][k] = a1; ay[p][k] = a2;
    }
    // aceleraciones: cuerpo i recibe +a_ij (a_ij = (r_j - r_i)/|r_j-r_i|^3), cuerpo j recibe -a_ij
    Du A[6];
    for (int p = 0; p < 3; ++p) {
      int i = pr[p][0], j = pr[p][1];
      A[2 * i] = A[2 * i] + ax[p][k]; A[2 * i + 1] = A[2 * i + 1] + ay[p][k];
      A[2 * j] = A[2 * j] - ax[p][k]; A[2 * j + 1] = A[2 * j + 1] - ay[p][k];
    }
    Q inv = 1 / (Q)(k + 1);
    for (int q = 0; q < 6; ++q) {
      c[k + 1][q] = inv * c[k][6 + q];
      c[k + 1][6 + q] = inv * A[q];
    }
  }
}

double qd(Q x) { return (double)x; }
std::string qs(Q x) { char b[80]; quadmath_snprintf(b, sizeof b, "%.34Qe", x); return b; }

int main(int argc, char** argv) {
  if (argc < 4) { fprintf(stderr, "uso: taylor_quad vx vy T [orden] [eps] [Tfin]\n"); return 2; }
  Q vx = strtoflt128(argv[1], nullptr), vy = strtoflt128(argv[2], nullptr), T = strtoflt128(argv[3], nullptr);
  int N = argc > 4 ? atoi(argv[4]) : 30;
  double eps = argc > 5 ? atof(argv[5]) : 1e-32;
  Q Tf = argc > 6 ? strtoflt128(argv[6], nullptr) : T;
  std::vector<Du> x(ND);
  Q x0v[ND] = {-1, 0, 0, 0, 1, 0, vx, vy, -2 * vx, -2 * vy, vx, vy};
  for (int i = 0; i < ND; ++i) { x[i] = Du(x0v[i]); x[i].d[i] = 1; }
  std::vector<std::vector<Du>> c(N + 1, std::vector<Du>(ND));
  Q t = 0;
  long steps = 0;
  double minDist = 1e300;
  while (t < Tf) {
    for (int i = 0; i < ND; ++i) c[0][i] = x[i];
    taylorCoeffs(N, c);
    // paso (Jorba-Zou simplificado): usa los dos ultimos coeficientes (solo valores)
    double nN = 0, nN1 = 0, nx = 0;
    for (int i = 0; i < ND; ++i) {
      nN = std::max(nN, fabs(qd(c[N][i].v)));
      nN1 = std::max(nN1, fabs(qd(c[N - 1][i].v)));
      nx = std::max(nx, fabs(qd(c[0][i].v)));
    }
    double sc = std::max(1.0, nx);
    double h1 = pow(eps * sc / std::max(nN, 1e-300), 1.0 / N), h2 = pow(eps * sc / std::max(nN1, 1e-300), 1.0 / (N - 1));
    Q h = (Q)(0.9 * std::min(h1, h2));
    bool last = false;
    if (t + h >= Tf) { h = Tf - t; last = true; }
    // Horner
    for (int i = 0; i < ND; ++i) {
      Du r = c[N][i];
      for (int k = N - 1; k >= 0; --k) r = c[k][i] + h * r;
      x[i] = r;
    }
    t = last ? Tf : t + h;
    ++steps;
    for (int a = 0; a < 3; ++a)
      for (int b = a + 1; b < 3; ++b) {
        double ddx = qd(x[2 * a].v - x[2 * b].v), ddy = qd(x[2 * a + 1].v - x[2 * b + 1].v);
        minDist = std::min(minDist, sqrt(ddx * ddx + ddy * ddy));
      }
  }
  printf("orden %d eps %g pasos %ld  (dist. minima muestreada en los nodos %.6g)\n", N, eps, steps, minDist);
  printf("estado_final\n");
  for (int i = 0; i < ND; ++i) printf("%s\n", qs(x[i].v).c_str());
  Q res = 0;
  for (int i = 0; i < ND; ++i) { Q d = fabsq(x[i].v - x0v[i]); if (d > res) res = d; }
  printf("residuo_max|phi(x0)-x0| %s\n", qs(res).c_str());
  // simetria: G en el estado final (util si Tfin = T/2)
  printf("G %s %s %s\n", qs(x[0].v + x[4].v).c_str(), qs(x[1].v + x[5].v).c_str(),
         qs((x[6].v - x[10].v) * x[0].v + (x[7].v - x[11].v) * x[1].v).c_str());
  printf("monodromia\n");
  Q M[ND][ND];
  for (int i = 0; i < ND; ++i) {
    for (int j = 0; j < ND; ++j) { M[i][j] = x[i].d[j]; printf("%s%s", qs(M[i][j]).c_str(), j + 1 < ND ? " " : "\n"); }
  }
  Q tr = 0, tr2 = 0;
  for (int i = 0; i < ND; ++i) {
    tr += M[i][i];
    for (int k = 0; k < ND; ++k) tr2 += M[i][k] * M[k][i];
  }
  // 8 multiplicadores = 1; los 4 restantes son {l1,1/l1,l2,1/l2}, Tk = lk + 1/lk
  // T1+T2 = trM - 8 ; T1^2+T2^2 = trM^2 - 8 + 4
  Q S = tr - 8, S2 = tr2 - 4;
  Q P = (S * S - S2) / 2;  // T1*T2
  Q disc = S * S - 4 * P;
  Q T1 = (S + sqrtq(disc)) / 2, T2 = (S - sqrtq(disc)) / 2;
  printf("trM %s\ntrM2 %s\nT1 %s\nT2 %s\n", qs(tr).c_str(), qs(tr2).c_str(), qs(T1).c_str(), qs(T2).c_str());
  Q pi = M_PIq;
  printf("omega1 %s\nomega2 %s\n", qs(acosq(T1 / 2) / (2 * pi)).c_str(), qs(acosq(T2 / 2) / (2 * pi)).c_str());
  return 0;
}
