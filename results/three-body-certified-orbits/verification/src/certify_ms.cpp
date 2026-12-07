// certify_ms.cpp -- VARIANTE CON DISPARO MULTIPLE de certify.cpp (version 3). Las rutinas auxiliares y el
// bloque espectral se copian literalmente de certify.cpp v3 (sha256 62978faf...). Solo se compila en MPFR.
// Diferencia: el medio periodo [0, tau] se divide en N tramos iguales (N potencia de 2, para que tau/N sea
// exacto) y Krawczyk se aplica al sistema de dimension n = 3 + 12 (N-1):
//   incognitas U = (vx, vy, tau, x_1, ..., x_{N-1});
//   F_1 = phi_{tau/N}(x0(vx,vy)) - x_1,  F_k = phi_{tau/N}(x_{k-1}) - x_k (k = 2..N-1),  F_N = G(phi_{tau/N}(x_{N-1})).
// Un cero de F da phi_tau(x0) en Fix(R), es decir una orbita periodica de periodo 2 tau (mismo argumento que
// certify.cpp). D phi_tau(x0*) se encierra como producto D_{N-1} ... D_0 de los encierros C1 de cada tramo
// sobre su caja (contienen la solucion) y el intervalo de tiempo X_tau / N. Los puntos intermedios de partida
// se calculan con integracion MPFR NO rigurosa: solo eligen el centro de la caja, que luego se verifica.
// Version 2 (2026-12-06): la matriz C de Krawczyk (aproximacion de DF^-1, no necesita rigor) se calcula con
// la ecuacion variacional NO rigurosa en MPFR en los puntos de referencia, en lugar de con una primera pasada
// intervalar completa; rho inicial = max(rho_min, 2 |C| |F(U0)|).
// Version 3 (2026-12-07): ninguna excepcion termina el programa con abort: la integracion puntual de F(U0)
// tramo por tramo va en try/catch (motivo "integracion puntual falla en el tramo k") y main tiene una red de
// seguridad que escribe un JSON valido con codigo 1. El log se vuelca a stderr por etapas.
// Version 4 (2026-12-07): encierro de D = D_{N-1}...D_0 mejorado [DERIVADO]. Con M_k = punto medio (MPFR) de
// D_k y E_k = D_k - M_k: D - prod M = sum_k T_k E_k B_k, B_k = M_{k-1}...M_0, T_k = prod_{j>k}(M_j+E_j), y
// T_k - A_k = sum_{m>k} T_m E_m M_{m-1}...M_{k+1} (A_k = M_{N-1}...M_{k+1}). Con normas infinito (cotas
// superiores rigurosas) se acota ||T_k|| hacia atras y err = sum_k ||T_k|| ||E_k|| ||B_k||; cada entrada de D
// esta en (prod M)_{ij} + [-err, err]. Se interseca con el producto intervalar directo. Evita el factor
// prod ||D_k|| del producto ingenuo (solo intervienen las sensibilidades entre tramos).
// Uso: certify_ms <ics> <angulos> <fila> <salida.json> <orden> <N> <bits> [rho_min] [rho_max]
//
// P-006 -- Prueba asistida por computadora (aritmetica de intervalos, CAPD::DynSys 6.1) de
// existencia y estabilidad lineal (eliptica) de orbitas periodicas del problema de tres
// cuerpos plano, masas iguales, G = 1, momento angular cero, con condiciones iniciales
// "Euler half-twist" del catalogo de Hristov, Hristova y Tanikawa (arXiv:2510.22802):
//   r1 = (-1,0), r2 = (0,0), r3 = (1,0),  v1 = v3 = (vx,vy),  v2 = -2 (vx,vy).
//
// Codigo propio. Ideas de metodo tomadas de Kapela & Simo, Nonlinearity 20 (2007) 1241
// (Krawczyk sobre un mapa de disparo; teorema 6.1 para el espectro).
//
//  1. Simetria reversora R(q,p) = (-s q, s p), s = intercambio de los cuerpos 1 y 3.
//     x0 esta en Fix(R). Si phi_tau(x0) esta en Fix(R), la orbita es periodica con T = 2 tau.
//     Fix(R) = {q1 = -q3, q2 = 0, p1 = p3}. Como L = 0 y el centro de masas esta en el origen
//     basta G(y) = (x1+x3, y1+y3, (v1-v3).q1) = 0  (L = q1 x (v1-v3) = 0 anula la otra componente).
//  2. Krawczyk en u = (vx, vy, tau) para F(u) = G(phi_tau(x0(vx,vy))).
//  3. Monodromia por reversibilidad: M = R D^{-1} R D, D = D phi_tau(x0), D^{-1} = -J D^T J.
//     Encierro de D en el punto periodico: conjunto C1 sobre la caja, intersecado (si hace falta)
//     con la forma de valor medio D(xc,[tau]) + H(caja,[tau]) (x* - xc).
//  4. Reduccion simplectica: bandera span{r,f} c K c R^12, K = ker(dGx,dGy,dPx,dPy,dH,dL).
//     En la base B = [r, f, w1..w4 (en K), z1..z6], B^{-1} M B es triangular por bloques y el
//     bloque central 4x4 Mh tiene como autovalores los 4 multiplicadores no triviales; su
//     polinomio caracteristico es reciproco => P(x) = x^2 - s1 x + (s2 - 2), x = lambda + 1/lambda.
//     Delta > 0, P(2) > 0, P(-2) > 0, |s1/2| < 2  =>  4 multiplicadores distintos en el circulo
//     unidad (equivalente al teorema 6.1 de Kapela-Simo con T_k = x_k).
//
// Compilacion: make  (genera bin/certify [intervalos double] y bin/certify_mp [intervalos MPFR])
// Uso: certify[_mp] <ics> <angulos> <fila> <salida.json> [orden] [rho_min] [rho_max] [bits (solo mp)]
//      [opciones (solo mp): c1=mp  mem=ligera]
// Version 2 (2026-12-06): se agrega la opcion mem=ligera (solo con c1=mp). En lugar de guardar la curva de
// solucion completa del conjunto C1 (memoria proporcional al numero de pasos), se integra paso a paso, se acota
// la distancia minima entre cuerpos con el encierro de cada paso (4 subintervalos por paso) y solo se guardan
// los trozos de curva que cubren el intervalo de tiempo X_tau. Sin la opcion, el comportamiento es el de la
// version 1 (sha256 e3c3e587...).
// Version 3 (2026-12-06): (i) codigo de salida 0 exige ademas que el dato del catalogo (vx, vy, T y, si hay
// angulos publicados, omega1 y omega2) caiga en los encierros y los controles s3 n s1 != vacio y 1 en det(Mh)
// (antes solo figuraban en el JSON). (ii) opcion coreo=<c>:<rho_ref> (certificacion de coreografia, ver abajo).
//   Coreografia [DERIVADO]: sea R' = (-t q, t p) con t la transposicion de los dos cuerpos distintos de c
//   (Fix(R') = {q_c = 0, q_a = -q_b, v_a = v_b}). Si x0 en Fix(R) y phi_s(x0) en Fix(R'), entonces
//   x(t + 2s) = R'R x(t) = P x(t), con P = t s13 permutacion ciclica: la orbita es una coreografia de periodo
//   6s, y x(3s) en Fix(R). Por lo tanto (vx, vy, 3s) es cero de F (problema de medio periodo). Se aplica
//   Krawczyk a F'(vx, vy, s) = G'(phi_s(x0)), G' = (x_a+x_b, y_a+y_b, (v_a-v_b).q_a), centrado en T/6 del
//   catalogo; si la caja K'nX' (con s multiplicado por 3) esta contenida en la caja de unicidad
//   X = u0 + [-rho_ref, rho_ref]^3 del certificado de existencia (rho_ref = campo "rho" de ese certificado),
//   la unicidad de Krawczyk implica que la orbita certificada ES la coreografia. En este modo no se calcula
//   la monodromia; el codigo de salida 0 significa: existencia de la coreografia + inclusion en X.
#include <mpfr.h>
#include <sys/resource.h>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <memory>
#include "capd/capdlib.h"
#ifdef CERT_MP
#include "capd/mpcapdlib.h"
#endif

using namespace capd;
using namespace std;
using capd::autodiff::Node;

#ifdef CERT_MP
typedef capd::MpInterval I;
typedef capd::MpIVector IVec;
typedef capd::MpIMatrix IMat;
typedef capd::MpIMap IMapT;
typedef capd::MpITaylor IOde;
typedef capd::MpITimeMap ITM;
typedef capd::MpC0Rect2Set C0S;
typedef capd::MpC1Rect2Set C1S;
typedef capd::MpIC2Taylor IC2Ode;
typedef capd::MpIC2TimeMap IC2TM;
typedef capd::MpC2Rect2Set C2S;
typedef capd::multiPrec::MpReal Real;
static const char* MODE = "mpfr";
#else
typedef capd::interval I;
typedef capd::IVector IVec;
typedef capd::IMatrix IMat;
typedef capd::IMap IMapT;
typedef capd::IOdeSolver IOde;
typedef capd::ITimeMap ITM;
typedef capd::C0Rect2Set C0S;
typedef capd::C1Rect2Set C1S;
typedef capd::IC2OdeSolver IC2Ode;
typedef capd::IC2TimeMap IC2TM;
typedef capd::C2Rect2Set C2S;
typedef double Real;
static const char* MODE = "double";
#endif

static const int DIM = 12;
static long PREC = 53;
static bool c1double = true;  // en modo MP: true = D y DF con conjunto C1 en double (hibrido)
static bool memLigera = false;
static int coreoC = 0;          // >0: modo coreografia, cuerpo del medio (1..3) en t = T/6
static string coreoRhoStr;      // rho de la caja de unicidad del certificado de existencia  // en modo MP con c1=mp: integracion paso a paso sin guardar la curva completa

// ---------------------------------------------------------------- campo vectorial
// estado: (x1,y1,x2,y2,x3,y3, vx1,vy1,vx2,vy2,vx3,vy3); m = G = 1
void threeBody(Node, Node in[], int, Node out[], int, Node[], int) {
  Node dx12 = in[2] - in[0], dy12 = in[3] - in[1];
  Node dx13 = in[4] - in[0], dy13 = in[5] - in[1];
  Node dx23 = in[4] - in[2], dy23 = in[5] - in[3];
  // exponente -1.5: representable exactamente en binario
  Node k12 = (dx12 * dx12 + dy12 * dy12) ^ (-1.5);
  Node k13 = (dx13 * dx13 + dy13 * dy13) ^ (-1.5);
  Node k23 = (dx23 * dx23 + dy23 * dy23) ^ (-1.5);
  Node ax12 = dx12 * k12, ay12 = dy12 * k12;
  Node ax13 = dx13 * k13, ay13 = dy13 * k13;
  Node ax23 = dx23 * k23, ay23 = dy23 * k23;
  for (int i = 0; i < 6; ++i) out[i] = in[6 + i];
  out[6] = ax12 + ax13;
  out[7] = ay12 + ay13;
  out[8] = -ax12 + ax23;
  out[9] = -ay12 + ay23;
  out[10] = -ax13 - ax23;
  out[11] = -ay13 - ay23;
}

// ---------------------------------------------------------------- conversiones rigurosas
double approxD(const Real& x) {
#ifdef CERT_MP
  return toDouble(x);
#else
  return x;
#endif
}
// mayor double <= x  y  menor double >= x (comparaciones exactas)
double downD(const Real& x) {
  double d = approxD(x);
  while (Real(d) > x) d = nextafter(d, -INFINITY);
  return d;
}
double upD(const Real& x) {
  double d = approxD(x);
  while (Real(d) < x) d = nextafter(d, INFINITY);
  return d;
}
double loD(const I& x) { return downD(x.leftBound()); }
double hiD(const I& x) { return upD(x.rightBound()); }
double absUp(const I& x) { return std::max(fabs(loD(x)), fabs(hiD(x))); }
double diamUp(const I& x) { return upD(diam(x).rightBound()); }
double midD(const I& x) { return approxD(x.mid().leftBound()); }

struct Dec {
  string s;
  I iv;   // encierro riguroso del decimal (MPFR, redondeo hacia abajo y hacia arriba, PREC bits)
  I pt;   // redondeo al mas cercano (intervalo punto)
  double d;
};

// Conversion rigurosa de un decimal: MPFR con redondeo dirigido (mpfr_strtofr / mpfr_set_str
// garantizan redondeo correcto) a PREC bits.
Dec parseDec(const string& s) {
  Dec r;
  r.s = s;
  mpfr_t a;
  mpfr_init2(a, 53);
  char* end;
  mpfr_strtofr(a, s.c_str(), &end, 10, MPFR_RNDN);
  if (*end != '\0') throw runtime_error("decimal mal formado: " + s);
  r.d = mpfr_get_d(a, MPFR_RNDN);
#ifdef CERT_MP
  mpfr_clear(a);
  Real lo(s, Real::RoundDown, PREC), hi(s, Real::RoundUp, PREC), nr(s, Real::RoundNearest, PREC);
  r.iv = I(lo, hi);
  r.pt = I(nr);
#else
  mpfr_strtofr(a, s.c_str(), &end, 10, MPFR_RNDD);
  double lo = mpfr_get_d(a, MPFR_RNDD);  // exacto: a tiene 53 bits
  mpfr_strtofr(a, s.c_str(), &end, 10, MPFR_RNDU);
  double hi = mpfr_get_d(a, MPFR_RNDU);
  mpfr_clear(a);
  r.iv = I(lo, hi);
  r.pt = I(r.d);
#endif
  if (!(r.iv.leftBound() <= r.iv.rightBound())) throw runtime_error("conversion invalida");
  return r;
}

vector<string> readRow(const string& path, int row) {
  ifstream f(path);
  if (!f) throw runtime_error("no se puede abrir " + path);
  string line;
  int k = 0;
  while (getline(f, line)) {
    if (line.find_first_not_of(" \t\r") == string::npos) continue;
    if (++k == row) {
      istringstream is(line);
      vector<string> v;
      string t;
      while (is >> t) v.push_back(t);
      return v;
    }
  }
  throw runtime_error("fila no encontrada");
}

vector<string> readAngles(const string& path, int row) {
  ifstream f(path);
  string line;
  vector<string> lines;
  while (getline(f, line)) {
    size_t a = line.find_first_not_of(" \t\r");
    if (a == string::npos) continue;
    size_t b = line.find_last_not_of(" \t\r");
    lines.push_back(line.substr(a, b - a + 1));
  }
  string tag = "i.c. " + to_string(row);
  for (size_t i = 0; i < lines.size(); ++i)
    if (lines[i] == tag) return {lines[i + 7], lines[i + 8]};
  return {};
}

template <class V, class S>
V initialState(const S& vx, const S& vy) {
  V x(DIM);
  x[0] = S(-1.); x[1] = S(0.); x[2] = S(0.); x[3] = S(0.); x[4] = S(1.); x[5] = S(0.);
  x[6] = vx; x[7] = vy; x[8] = S(-2.) * vx; x[9] = S(-2.) * vy; x[10] = vx; x[11] = vy;
  return x;
}

template <class M>
M embedding() {  // d x0 / d(vx,vy) en las columnas 0 y 1
  M E(DIM, DIM);
  E[6][0] = 1.; E[8][0] = -2.; E[10][0] = 1.;
  E[7][1] = 1.; E[9][1] = -2.; E[11][1] = 1.;
  return E;
}

// cuerpos a y b de la condicion de simetria (0-indexados): por defecto 1 y 3 (reversor R)
static int GA = 0, GB = 2;
template <class V>
V Gfun(const V& y) {
  V g(3);
  int a = 2 * GA, b = 2 * GB;
  g[0] = y[a] + y[b];
  g[1] = y[a + 1] + y[b + 1];
  g[2] = (y[6 + a] - y[6 + b]) * y[a] + (y[7 + a] - y[7 + b]) * y[a + 1];
  return g;
}

template <class M, class V>
M DGfun(const V& y) {
  M d(3, DIM);
  int a = 2 * GA, b = 2 * GB;
  d[0][a] = 1.; d[0][b] = 1.;
  d[1][a + 1] = 1.; d[1][b + 1] = 1.;
  d[2][a] = y[6 + a] - y[6 + b];
  d[2][a + 1] = y[7 + a] - y[7 + b];
  d[2][6 + a] = y[a]; d[2][6 + b] = -y[a];
  d[2][7 + a] = y[a + 1]; d[2][7 + b] = -y[a + 1];
  return d;
}

template <class M>
M reversor() {  // R(q,p) = (-s q, s p); s intercambia cuerpos 1 y 3
  M R(DIM, DIM);
  int perm[3] = {2, 1, 0};
  for (int b = 0; b < 3; ++b)
    for (int c = 0; c < 2; ++c) {
      R[2 * b + c][2 * perm[b] + c] = -1.;
      R[6 + 2 * b + c][6 + 2 * perm[b] + c] = 1.;
    }
  return R;
}

template <class M>
M symplecticJ() {
  M J(DIM, DIM);
  for (int i = 0; i < 6; ++i) {
    J[i][6 + i] = 1.;
    J[6 + i][i] = -1.;
  }
  return J;
}

double normInfUpper(const IMat& A) {
  double mx = 0;
  for (int i = 0; i < (int)A.numberOfRows(); ++i) {
    I s(0.);
    for (int j = 0; j < (int)A.numberOfColumns(); ++j) s += I(absUp(A[i][j]));
    mx = std::max(mx, hiD(s));
  }
  return mx;
}

DMatrix midM(const IMat& A) {
  DMatrix m(A.numberOfRows(), A.numberOfColumns());
  for (int i = 0; i < (int)A.numberOfRows(); ++i)
    for (int j = 0; j < (int)A.numberOfColumns(); ++j) m[i][j] = midD(A[i][j]);
  return m;
}

IMat toI(const DMatrix& A) {
  IMat m(A.numberOfRows(), A.numberOfColumns());
  for (int i = 0; i < (int)A.numberOfRows(); ++i)
    for (int j = 0; j < (int)A.numberOfColumns(); ++j) m[i][j] = I(A[i][j]);
  return m;
}

IMat identity(int n) {
  IMat m(n, n);
  for (int i = 0; i < n; ++i) m[i][i] = I(1.);
  return m;
}

// Inversa rigurosa: P ~ mid(A)^{-1}, E = I - P A, ||E|| < 1/2,
// (PA)^{-1} = I + E + E^2 (I-E)^{-1}, con ||E^2 (I-E)^{-1}||_inf <= ||E||^2/(1-||E||).
IMat rigInverse(const IMat& A) {
  int n = A.numberOfRows();
  DMatrix P = capd::matrixAlgorithms::gaussInverseMatrix(midM(A));
  IMat Pi = toI(P);
  IMat E = identity(n) - Pi * A;
  double e = normInfUpper(E);
  if (!(e < 0.5)) throw runtime_error("rigInverse: ||I - PA|| no es pequena");
  I delta = I(e) * I(e) / (I(1.) - I(e));
  double d = hiD(delta);
  IMat S = identity(n) + E;
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j) S[i][j] += I(-d, d);
  return S * Pi;
}

string hexd(double x) {
  char b[64];
  snprintf(b, sizeof b, "%a", x);
  return b;
}
string decd(double x) {
  char b[64];
  snprintf(b, sizeof b, "%.17g", x);
  return b;
}
// encierro exterior en double (lo/hi redondeados hacia afuera) + texto en precision de trabajo
string jI(const I& x) {
  ostringstream mp;
  mp.precision(PREC > 53 ? (int)(PREC * 0.30103) + 2 : 17);
  mp << x;
  return "{\"lo\": \"" + hexd(loD(x)) + "\", \"hi\": \"" + hexd(hiD(x)) + "\", \"lo_dec\": " + decd(loD(x)) +
         ", \"hi_dec\": " + decd(hiD(x)) + ", \"diam\": " + decd(diamUp(x)) + ", \"texto_precision_trabajo\": \"" +
         mp.str() + "\"}";
}
string jIM(const IMat& A) {
  string s = "[";
  for (int i = 0; i < (int)A.numberOfRows(); ++i) {
    s += (i ? ",\n   [" : "[");
    for (int j = 0; j < (int)A.numberOfColumns(); ++j) {
      s += (j ? ", " : "");
      s += "[\"" + hexd(loD(A[i][j])) + "\", \"" + hexd(hiD(A[i][j])) + "\"]";
    }
    s += "]";
  }
  return s + "]";
}

double cpuSeconds() {
  rusage u;
  getrusage(RUSAGE_SELF, &u);
  return u.ru_utime.tv_sec + 1e-6 * u.ru_utime.tv_usec + u.ru_stime.tv_sec + 1e-6 * u.ru_stime.tv_usec;
}
long maxRssKB() {
  rusage u;
  getrusage(RUSAGE_SELF, &u);
  return u.ru_maxrss;
}

I det3(const IMat& A, int a, int b, int c) {
  return A[a][a] * (A[b][b] * A[c][c] - A[b][c] * A[c][b]) - A[a][b] * (A[b][a] * A[c][c] - A[b][c] * A[c][a]) +
         A[a][c] * (A[b][a] * A[c][b] - A[b][b] * A[c][a]);
}
I det4(const IMat& A) {
  I s(0.);
  for (int j = 0; j < 4; ++j) {
    int c[3], k = 0;
    for (int t = 0; t < 4; ++t)
      if (t != j) c[k++] = t;
    IMat m(3, 3);
    for (int r = 0; r < 3; ++r)
      for (int q = 0; q < 3; ++q) m[r][q] = A[r + 1][c[q]];
    s += ((j % 2) ? I(-1.) : I(1.)) * A[0][j] * det3(m, 0, 1, 2);
  }
  return s;
}


// integra un conjunto C1 desde c + M0 r0 hasta hEnd paso a paso (memoria constante); devuelve el encierro de
// phi y de D phi (respecto del estado inicial) sobre el intervalo de tiempo hI y una cota inferior de la
// distancia minima entre cuerpos en [0, hEnd].
void segmentC1(IOde& solver, const IVec& c, const IMat& M0, const IVec& r0, const I& hI, IVec& Y, IMat& DY, double& md, int& nst) {
  ITM itm(solver);
  C1S s1(c, M0, r0);
  I tEnd = I(hI.rightBound()) + I(1e-6);
  std::unique_ptr<ITM::SolutionCurve> tail;
  I tPrev(0.);
  md = 1e300;
  nst = 0;
  itm.stopAfterStep(true);
  do {
    itm(tEnd, s1);
    const auto& piece = itm.getSolver().getCurve();
    Real hr = piece.getRightDomain();
    for (int q = 0; q < 4; ++q) {
      I ta = I(hr) * I(q) / I(4), tb = I(hr) * I(q + 1) / I(4);
      Real a = q == 0 ? Real(0.) : ta.leftBound(), b = q == 3 ? hr : tb.rightBound();
      IVec z = piece(I(a, b));
      int pr[3][2] = {{0, 1}, {0, 2}, {1, 2}};
      for (auto& p : pr) {
        I dx = z[2 * p[0]] - z[2 * p[1]], dy = z[2 * p[0] + 1] - z[2 * p[1] + 1];
        I d2 = dx * dx + dy * dy;
        double l = loD(d2);
        md = std::min(md, l > 0 ? loD(sqrt(I(l))) : 0.);
      }
    }
    I tNext = tPrev + I(hr);
    if (!tail && tNext.rightBound() >= hI.leftBound()) {
      if (!(tPrev.rightBound() < hI.leftBound())) throw runtime_error("segmentC1: inicio de la cola");
      tail.reset(new ITM::SolutionCurve(tPrev));
    }
    if (tail) tail->add(piece);
    tPrev = tNext;
    ++nst;
  } while (!itm.completed());
  if (!tail) throw runtime_error("segmentC1: cola vacia");
  Y = (*tail)(hI);
  DY = tail->derivative(hI);
}

int msMain(int argc, char* argv[]) {
  if (argc < 8) {
    cerr << "uso: certify_ms ics angulos fila salida.json orden N bits [rho_min] [rho_max]\n";
    return 2;
  }
  string icsPath = argv[1], angPath = argv[2], outPath = argv[4];
  int row = atoi(argv[3]), order = atoi(argv[5]), N = atoi(argv[6]);
  PREC = atol(argv[7]);
  double rhoMin = argc > 8 ? atof(argv[8]) : 1e-60;
  double rhoMax = argc > 9 ? atof(argv[9]) : 1e-8;
  if (N < 1 || (N & (N - 1))) throw runtime_error("N debe ser potencia de 2");
  Real::setDefaultPrecision(PREC);
  Real::setDefaultRndMode(Real::RoundNearest);
  string cmd;
  for (int i = 0; i < argc; ++i) cmd += string(i ? " " : "") + argv[i];
  auto wall0 = chrono::steady_clock::now();
  double cpu0 = cpuSeconds();
  ostringstream log;
  log.precision(17);
  vector<string> cols = readRow(icsPath, row);
  Dec vx = parseDec(cols.at(0)), vy = parseDec(cols.at(1)), Tc = parseDec(cols.at(2));
  vector<string> ang = readAngles(angPath, row);
  log << "modo mpfr disparo multiple (" << PREC << " bits), orden " << order << ", N = " << N << "; fila " << row
      << ": vx=" << vx.d << " vy=" << vy.d << " T=" << Tc.d << "\n";
  const int n = 3 + 12 * (N - 1);
  I tau0 = Tc.pt / I(2.);
  I h0 = tau0 / I(double(N));  // exacto: N potencia de 2
  // ---- puntos de referencia (no rigurosos)
  vector<IVec> P(N);
  P[0] = initialState<IVec, I>(vx.pt, vy.pt);
  DMatrix DFm(3 + 12 * (N - 1), 3 + 12 * (N - 1));  // DF aproximada (no rigurosa), solo para elegir C
  {
    MpMap vfr(threeBody, DIM, DIM, 0);
    MpOdeSolver sr(vfr, order);
    MpTimeMap tmr(sr);
    MpVector x(DIM);
    for (int i = 0; i < DIM; ++i) x[i] = P[0][i].leftBound();
    DMatrix E = embedding<DMatrix>();
    for (int k = 0; k < N; ++k) {
      Real hh = h0.leftBound();
      MpMatrix Dm(DIM, DIM);
      MpVector xin = x;
      MpVector y = tmr(hh, xin, Dm);
      MpVector fy = vfr(y);
      DMatrix D(DIM, DIM);
      DVector f(DIM), yd(DIM);
      for (int i = 0; i < DIM; ++i) {
        f[i] = toDouble(fy[i]) / N;
        yd[i] = toDouble(y[i]);
        for (int j = 0; j < DIM; ++j) D[i][j] = toDouble(Dm[i][j]);
      }
      if (k < N - 1) {
        int r = 12 * k;
        DMatrix DE = D * E;
        for (int i = 0; i < DIM; ++i) {
          if (k == 0) {
            DFm[r + i][0] = DE[i][0];
            DFm[r + i][1] = DE[i][1];
          } else
            for (int j = 0; j < DIM; ++j) DFm[r + i][3 + 12 * (k - 1) + j] = D[i][j];
          DFm[r + i][2] = f[i];
          DFm[r + i][3 + 12 * k + i] = -1.;
        }
        P[k + 1] = IVec(DIM);
        for (int i = 0; i < DIM; ++i) P[k + 1][i] = I(y[i]);
      } else {
        int r = 12 * (N - 1);
        DMatrix dg = DGfun<DMatrix>(yd);
        DMatrix A = dg * D, AE = A * E;
        DVector gt = dg * f;
        for (int i = 0; i < 3; ++i) {
          if (k == 0) {
            DFm[r + i][0] = AE[i][0];
            DFm[r + i][1] = AE[i][1];
          } else
            for (int j = 0; j < DIM; ++j) DFm[r + i][3 + 12 * (k - 1) + j] = A[i][j];
          DFm[r + i][2] = gt[i];
        }
      }
      x = y;
    }
  }
  IVec U0(n);
  U0[0] = vx.pt;
  U0[1] = vy.pt;
  U0[2] = tau0;
  for (int k = 1; k < N; ++k)
    for (int i = 0; i < DIM; ++i) U0[3 + 12 * (k - 1) + i] = P[k][i];
  IMapT ivf(threeBody, DIM, DIM, 0);
  IOde isolver(ivf, order);
  // ---- F(U0) riguroso (conjuntos C0 desde puntos, tiempo h0 exacto)
  IVec F0(n);
  for (int k = 0; k < N; ++k) {
    ITM itm(isolver);
    C0S s(P[k]);
    IVec y;
    try {
      y = itm(h0, s);
    } catch (exception& e) {
      string w = "integracion puntual falla en el tramo " + to_string(k) + " de " + to_string(N) + ": " + string(e.what()).substr(0, 80);
      for (char& ch : w)
        if (ch == '\n' || ch == '"' || ch == '\\') ch = ' ';
      throw runtime_error(w);
    }
    if (k < N - 1)
      for (int i = 0; i < DIM; ++i) F0[12 * k + i] = y[i] - P[k + 1][i];
    else {
      IVec g = Gfun(y);
      for (int i = 0; i < 3; ++i) F0[12 * (N - 1) + i] = g[i];
    }
  }
  double wF0 = 0;
  for (int i = 0; i < n; ++i) wF0 = std::max(wF0, absUp(F0[i]));
  log << "  dimension " << n << "; max|F(U0)| (cota superior) = " << wF0 << "\n";
  cerr << log.str() << flush;
  IMat iE = embedding<IMat>(), Id = identity(DIM);
  bool ok = false;
  double rho = rhoMin, kratio = 0, minDistLower = 1e300;
  IVec X(n), K(n);
  vector<IMat> Dk(N);
  int totalSteps = 0;
  IMat Cm = toI(capd::matrixAlgorithms::gaussInverseMatrix(DFm));
  {
    double est = 2. * normInfUpper(Cm) * wF0;
    log << "  |C| = " << normInfUpper(Cm) << "; rho estimado = " << est << "\n";
    rho = std::max(rhoMin, est);
  }
  for (; rho <= rhoMax * 1.0000001; rho *= 16.) {
    try {
      for (int i = 0; i < n; ++i) X[i] = U0[i] + I(-rho, rho);
      I hI = X[2] / I(double(N));
      IMat DF(n, n);
      double md = 1e300;
      int st = 0;
      for (int k = 0; k < N; ++k) {
        IVec Y;
        IMat D;
        double mdk;
        int nk;
        IVec r0(DIM);
        if (k == 0) {
          r0[0] = I(-rho, rho);
          r0[1] = I(-rho, rho);
          segmentC1(isolver, P[0], iE, r0, hI, Y, D, mdk, nk);
        } else {
          for (int i = 0; i < DIM; ++i) r0[i] = I(-rho, rho);
          segmentC1(isolver, P[k], Id, r0, hI, Y, D, mdk, nk);
        }
        md = std::min(md, mdk);
        st += nk;
        Dk[k] = D;
        IVec fY = ivf(Y);
        if (k < N - 1) {
          int r = 12 * k;
          for (int i = 0; i < DIM; ++i) {
            if (k == 0) {
              IMat DE = D * iE;
              DF[r + i][0] = DE[i][0];
              DF[r + i][1] = DE[i][1];
            } else
              for (int j = 0; j < DIM; ++j) DF[r + i][3 + 12 * (k - 1) + j] = D[i][j];
            DF[r + i][2] = fY[i] / I(double(N));
            DF[r + i][3 + 12 * k + i] = I(-1.);
          }
        } else {
          int r = 12 * (N - 1);
          IMat dg = DGfun<IMat>(Y);
          IMat A = dg * D;
          IVec gt = dg * fY;
          for (int i = 0; i < 3; ++i) {
            if (k == 0) {
              IMat AE = A * iE;
              DF[r + i][0] = AE[i][0];
              DF[r + i][1] = AE[i][1];
            } else
              for (int j = 0; j < DIM; ++j) DF[r + i][3 + 12 * (k - 1) + j] = A[i][j];
            DF[r + i][2] = gt[i] / I(double(N));
          }
        }
      }
      K = U0 - Cm * F0 + (identity(n) - Cm * DF) * (X - U0);
      bool in = true;
      kratio = 0;
      for (int i = 0; i < n; ++i) {
        in = in && subsetInterior(K[i], X[i]);
        kratio = std::max(kratio, absUp(K[i] - U0[i]) / rho);
      }
      log << "  rho=" << rho << ": max|K-U0|/rho = " << kratio << (in ? "  -> K en int(X)" : "  -> falla") << "\n";
      cerr << "rho=" << rho << " ratio=" << kratio << endl;
      if (in) {
        ok = true;
        minDistLower = md;
        totalSteps = st;
        break;
      }
    } catch (exception& e) {
      log << "  rho=" << rho << ": excepcion: " << string(e.what()).substr(0, 120) << "\n";
      cerr << "rho=" << rho << " excepcion " << string(e.what()).substr(0, 120) << endl;
    }
  }
  double cpuK = cpuSeconds() - cpu0;
  bool stable = false;
  string why;
  IMat Mono, Mh, Cblk, DY;
  I s1(0.), s2(0.), s3(0.), s4(0.), Delta(0.), P2(0.), Pm2(0.), xp(0.), xm(0.), om1(0.), om2(0.), Tper(0.), Energy(0.);
  double offmax = 0, wD = 0;
  bool catIn[5] = {false, false, false, false, false};
  bool zeroOk = false;
  if (ok) {
    for (int i = 0; i < n; ++i) {
      I zz;
      if (!intersection(K[i], X[i], zz)) throw runtime_error("K n X vacio");
      X[i] = zz;
    }
    DY = Dk[0];
    for (int k = 1; k < N; ++k) DY = Dk[k] * DY;
    double wNaive = 0;
    for (int i = 0; i < DIM; ++i)
      for (int j = 0; j < DIM; ++j) wNaive = std::max(wNaive, diamUp(DY[i][j]));
    {  // encierro por punto medio + cota de error (version 4)
      vector<IMat> Mk(N), Bk(N + 1);
      vector<I> e(N);
      for (int k = 0; k < N; ++k) {
        Mk[k] = IMat(DIM, DIM);
        for (int i = 0; i < DIM; ++i)
          for (int j = 0; j < DIM; ++j) Mk[k][i][j] = I(Dk[k][i][j].mid().leftBound());
        e[k] = I(normInfUpper(Dk[k] - Mk[k]));
      }
      Bk[0] = identity(DIM);
      for (int k = 0; k < N; ++k) Bk[k + 1] = Mk[k] * Bk[k];
      // c[k][m] = || M_{m-1} ... M_{k+1} ||  (m = k+1 .. N)
      vector<vector<I>> c(N, vector<I>(N + 1, I(0.)));
      for (int k = 0; k < N; ++k) {
        IMat Pp = identity(DIM);
        for (int m = k + 1; m <= N; ++m) {
          c[k][m] = I(normInfUpper(Pp));
          if (m < N) Pp = Mk[m] * Pp;
        }
      }
      vector<I> t(N, I(0.));
      for (int k = N - 1; k >= 0; --k) {
        I acc = c[k][N];
        for (int m = k + 1; m < N; ++m) acc += t[m] * e[m] * c[k][m];
        t[k] = I(hiD(acc));
      }
      I err(0.);
      for (int k = 0; k < N; ++k) err += t[k] * e[k] * I(normInfUpper(Bk[k]));
      double er = hiD(err);
      int nVacio = 0;
      for (int i = 0; i < DIM; ++i)
        for (int j = 0; j < DIM; ++j) {
          I z, cand = Bk[N][i][j] + I(-er, er);
          if (intersection(DY[i][j], cand, z)) DY[i][j] = z;
          else ++nVacio;
        }
      if (nVacio) throw runtime_error("encierros de D disjuntos (producto directo vs punto medio)");
      log << "  producto de D: directo ancho " << wNaive << "; punto medio + error: err = " << er << "\n";
    }
    for (int i = 0; i < DIM; ++i)
      for (int j = 0; j < DIM; ++j) wD = std::max(wD, diamUp(DY[i][j]));
    log << "  ancho max de D (producto de " << N << " tramos) = " << wD << "\n";
    IMat R = reversor<IMat>(), J = symplecticJ<IMat>();
    IMat Dinv = -(J * transpose(DY) * J);
    Mono = R * Dinv * R * DY;
    Tper = I(2.) * X[2];
    Energy = I(-2.5) + I(3.) * (X[0] * X[0] + X[1] * X[1]);

    IVec x0 = initialState<IVec, I>(X[0], X[1]);
    IVec f = ivf(x0);
    IVec r(DIM);
    for (int b = 0; b < 6; ++b) {  // rotacion infinitesimal de posiciones y velocidades
      r[2 * b] = -x0[2 * b + 1];
      r[2 * b + 1] = x0[2 * b];
    }
    IMat N(6, DIM);
    for (int b = 0; b < 3; ++b) {
      N[0][2 * b] = 1.;      // d(centro de masas x)
      N[1][2 * b + 1] = 1.;  // d(centro de masas y)
      N[2][6 + 2 * b] = 1.;  // dPx
      N[3][7 + 2 * b] = 1.;  // dPy
    }
    for (int i = 0; i < 6; ++i) {  // dH = (-a, v)
      N[4][i] = -f[6 + i];
      N[4][6 + i] = f[i];
    }
    for (int b = 0; b < 3; ++b) {  // dL
      N[5][2 * b] = x0[7 + 2 * b];
      N[5][2 * b + 1] = -x0[6 + 2 * b];
      N[5][6 + 2 * b] = -x0[2 * b + 1];
      N[5][7 + 2 * b] = x0[2 * b];
    }
    DMatrix Nm = midM(N);
    IMat A = toI(transpose(Nm));
    IMat Pi = identity(DIM) - A * rigInverse(N * A) * N;  // proyector sobre K (exacto en x0*)
    DMatrix Pm = midM(Pi);
    DVector rm(DIM), fm(DIM);
    for (int i = 0; i < DIM; ++i) {
      rm[i] = midD(r[i]);
      fm[i] = midD(f[i]);
    }
    vector<DVector> acc = {rm / rm.euclNorm()}, basis;
    {
      DVector q = fm - (fm * acc[0]) * acc[0];
      acc.push_back(q / q.euclNorm());
    }
    for (int k = 0; k < 4; ++k) {
      double best = -1;
      DVector bv;
      for (int j = 0; j < DIM; ++j) {
        DVector e(DIM);
        e[j] = 1.;
        DVector q = Pm * e;
        for (auto& a : acc) q = q - (q * a) * a;
        double nq = q.euclNorm();
        if (nq > best) {
          best = nq;
          bv = q / nq;
        }
      }
      acc.push_back(bv);
      basis.push_back(bv);
    }
    IMat B(DIM, DIM);
    for (int i = 0; i < DIM; ++i) {
      B[i][0] = r[i];
      B[i][1] = f[i];
    }
    for (int k = 0; k < 4; ++k) {
      IVec bk(DIM);
      for (int i = 0; i < DIM; ++i) bk[i] = I(basis[k][i]);
      IVec w = Pi * bk;
      for (int i = 0; i < DIM; ++i) B[i][2 + k] = w[i];
    }
    for (int k = 0; k < 6; ++k)
      for (int i = 0; i < DIM; ++i) B[i][6 + k] = A[i][k];
    IMat Binv = rigInverse(B);
    Cblk = Binv * Mono * B;
    Mh = IMat(4, 4);
    for (int i = 0; i < 4; ++i)
      for (int j = 0; j < 4; ++j) Mh[i][j] = Cblk[2 + i][2 + j];
    zeroOk = true;  // los bloques que deben ser 0 contienen al 0 (control de consistencia)
    for (int i = 2; i < DIM; ++i)
      for (int j = 0; j < 2; ++j) {
        zeroOk = zeroOk && Cblk[i][j].contains(0.);
        offmax = std::max(offmax, absUp(Cblk[i][j]));
      }
    for (int i = 6; i < DIM; ++i)
      for (int j = 2; j < 6; ++j) {
        zeroOk = zeroOk && Cblk[i][j].contains(0.);
        offmax = std::max(offmax, absUp(Cblk[i][j]));
      }
    log << "  bloques nulos contienen 0: " << (zeroOk ? "si" : "NO") << "  (max |.| = " << offmax << ")\n";
    for (int i = 0; i < 4; ++i) s1 += Mh[i][i];
    for (int i = 0; i < 4; ++i)
      for (int j = i + 1; j < 4; ++j) s2 += Mh[i][i] * Mh[j][j] - Mh[i][j] * Mh[j][i];
    for (int a = 0; a < 4; ++a)
      for (int b = a + 1; b < 4; ++b)
        for (int c = b + 1; c < 4; ++c) s3 += det3(Mh, a, b, c);
    s4 = det4(Mh);
    Delta = s1 * s1 - I(4.) * (s2 - I(2.));
    // P(x) = x^2 - s1 x + (s2 - 2)
    P2 = I(2.) - I(2.) * s1 + s2;
    Pm2 = I(2.) + I(2.) * s1 + s2;
    I vert = s1 / I(2.);
    bool crit = Delta.leftBound() > 0 && P2.leftBound() > 0 && Pm2.leftBound() > 0 && vert.leftBound() > -2. &&
                vert.rightBound() < 2.;
    if (Delta.leftBound() > 0) {
      I sq = sqrt(Delta);
      xp = (s1 + sq) / I(2.);
      xm = (s1 - sq) / I(2.);
      for (I* xr : {&xp, &xm}) {  // Newton intervalar (valido para todo P con coeficientes en los encierros)
        for (int it = 0; it < 6; ++it) {
          I dP = I(2.) * (*xr) - s1;
          if (dP.contains(0.)) break;
          I m = I(xr->mid().leftBound());
          I Pm = m * m - s1 * m + (s2 - I(2.));
          I Nx = m - Pm / dP, z;
          if (!intersection(*xr, Nx, z)) break;
          *xr = z;
        }
      }
    }
    if (!crit) {
      why = "no se cumple con certeza Delta>0, P(2)>0, P(-2)>0, |s1/2|<2";
    } else if (!(xp.rightBound() < 2. && xm.leftBound() > -2. && xm.rightBound() < xp.leftBound())) {
      why = "inconsistencia en el encierro de las raices";
    } else {
      stable = zeroOk;
      if (!zeroOk) why = "inconsistencia: bloque nulo no contiene 0";
      om1 = acos(xp / I(2.)) / (I(2.) * I::pi());
      om2 = acos(xm / I(2.)) / (I(2.) * I::pi());
    }
    catIn[0] = X[0].contains(vx.iv);
    catIn[1] = X[1].contains(vy.iv);
    catIn[2] = Tper.contains(Tc.iv);
    if (ang.size() == 2 && stable) {
      Dec a1 = parseDec(ang[0]), a2 = parseDec(ang[1]);
      bool a1small = a1.d < a2.d;
      I lo = a1small ? a1.iv : a2.iv, hi = a1small ? a2.iv : a1.iv;
      // los angulos publicados tienen 40 digitos: se comparan con tolerancia 1e-38
      I tol(-1e-38, 1e-38);
      catIn[3] = (om1 + tol).contains(lo) || om1.contains(lo);
      catIn[4] = (om2 + tol).contains(hi) || om2.contains(hi);
    }
  } else {
    why = "Krawczyk no cerro para ningun rho en [rho_min, rho_max]";
  }
  I z;
  bool s3s1 = ok && intersection(s3, s1, z), detOk = ok && s4.contains(I(1.));
  bool catOk = catIn[0] && catIn[1] && catIn[2] && (ang.size() != 2 || (catIn[3] && catIn[4]));
  bool success = stable && catOk && s3s1 && detOk;
  if (stable && !success) why = "criterio v3: catalogo fuera de los encierros o fallan s3 n s1 / 1 en det";
  double cpu = cpuSeconds() - cpu0;
  double wall = chrono::duration<double>(chrono::steady_clock::now() - wall0).count();
  ofstream o(outPath);
  o << "{\n \"fila\": " << row << ",\n \"comando\": \"" << cmd << "\",\n \"programa\": \"certify_ms (disparo multiple)\",\n";
  o << " \"capd_version\": \"" << CAPD_VER_STR << "\",\n \"aritmetica\": \"mpfr\", \"bits\": " << PREC
    << ", \"orden_taylor\": " << order << ", \"tramos_N\": " << N << ", \"dimension_krawczyk\": " << n << ",\n";
  o << " \"catalogo\": {\"vx\": \"" << vx.s << "\", \"vy\": \"" << vy.s << "\", \"T\": \"" << Tc.s << "\"},\n";
  o << " \"existencia_certificada\": " << (ok ? "true" : "false") << ",\n";
  o << " \"estabilidad_lineal_certificada\": " << (stable ? "true" : "false") << ",\n";
  o << " \"criterio_v3\": {\"catalogo_en_encierros\": " << (catOk ? "true" : "false") << ", \"s3_interseca_s1\": "
    << (s3s1 ? "true" : "false") << ", \"det_contiene_1\": " << (detOk ? "true" : "false") << "},\n";
  o << " \"exito_codigo_0\": " << (success ? "true" : "false") << ",\n";
  if (!why.empty()) o << " \"motivo_fallo\": \"" << why << "\",\n";
  o << " \"max_abs_F_U0\": " << decd(wF0) << ",\n";
  if (ok) {
    o << " \"rho\": " << decd(rho) << ",\n";
    o << " \"caja_existencia_KnX\": {\"vx\": " << jI(X[0]) << ",\n   \"vy\": " << jI(X[1]) << ",\n   \"tau\": " << jI(X[2]) << "},\n";
    o << " \"max_abs(K-U0)/rho\": " << decd(kratio) << ",\n";
    o << " \"periodo_T\": " << jI(Tper) << ",\n \"energia\": " << jI(Energy) << ",\n";
    o << " \"cota_inferior_distancia_minima_entre_cuerpos\": " << decd(minDistLower) << ",\n";
    o << " \"pasos_integracion_medio_periodo\": " << totalSteps << ",\n";
    o << " \"catalogo_en_encierros\": {\"vx\": " << catIn[0] << ", \"vy\": " << catIn[1] << ", \"T\": " << catIn[2]
      << ", \"omega1\": " << catIn[3] << ", \"omega2\": " << catIn[4] << "},\n";
    o << " \"ancho_max_D_usado\": " << decd(wD) << ",\n";
    o << " \"bloques_nulos_contienen_0\": " << (zeroOk ? "true" : "false") << ", \"max_abs_bloques_nulos\": " << decd(offmax) << ",\n";
    o << " \"s1_traza\": " << jI(s1) << ",\n \"s2\": " << jI(s2) << ",\n \"s3_debe_contener_s1\": " << jI(s3)
      << ",\n \"s4_det_debe_contener_1\": " << jI(s4) << ",\n";
    o << " \"Delta\": " << jI(Delta) << ",\n \"P(2)=(2-T1)(2-T2)\": " << jI(P2) << ",\n \"P(-2)=(2+T1)(2+T2)\": " << jI(Pm2) << ",\n";
    o << " \"T1=2cos(2pi w1)\": " << jI(xp) << ",\n \"T2=2cos(2pi w2)\": " << jI(xm) << ",\n";
    o << " \"margen_2-T1\": " << decd(2. - hiD(xp)) << ",\n \"margen_T2+2\": " << decd(loD(xm) + 2.)
      << ",\n \"separacion_T1-T2\": " << decd(loD(xp) - hiD(xm)) << ",\n";
    o << " \"omega1\": " << jI(om1) << ",\n \"omega2\": " << jI(om2) << ",\n";
    o << " \"monodromia_12x12\": " << jIM(Mono) << ",\n \"bloque_reducido_4x4\": " << jIM(Mh) << ",\n";
  }
  o << " \"cpu_s_krawczyk\": " << decd(cpuK) << ",\n \"cpu_s\": " << decd(cpu) << ",\n \"wall_s\": " << decd(wall)
    << ",\n \"max_rss_kb\": " << maxRssKB() << ",\n";
  string L = log.str(), esc;
  for (char ch : L) {
    if (ch == '\n') esc += "\\n";
    else if (ch == '"') esc += "\\\"";
    else if (ch == '\\') esc += "\\\\";
    else esc += ch;
  }
  o << " \"log\": \"" << esc << "\"\n}\n";
  o.close();
  cout << L << "existencia=" << ok << " estabilidad=" << stable << (why.empty() ? "" : "  (" + why + ")") << "\n";
  if (ok) {
    cout.precision(17);
    cout << "T in [" << loD(Tper) << ", " << hiD(Tper) << "]\nT1 in [" << loD(xp) << ", " << hiD(xp) << "]\nT2 in ["
         << loD(xm) << ", " << hiD(xm) << "]\nomega1 in [" << loD(om1) << ", " << hiD(om1) << "]\nomega2 in [" << loD(om2)
         << ", " << hiD(om2) << "]\ncatalogo en encierros (vx,vy,T,w1,w2): " << catIn[0] << catIn[1] << catIn[2]
         << catIn[3] << catIn[4] << "\n";
  }
  cout << "exito (codigo 0) = " << success << "\ncpu=" << cpu << " s  wall=" << wall << " s  maxrss=" << maxRssKB() << " kB\n";
  return success ? 0 : 1;
}

// red de seguridad: cualquier excepcion produce un JSON valido y codigo 1 (nunca abort)
int main(int argc, char* argv[]) {
  try {
    return msMain(argc, argv);
  } catch (exception& e) {
    string w = e.what();
    for (char& ch : w)
      if (ch == '\n' || ch == '"' || ch == '\\') ch = ' ';
    cerr << "fallo: " << w << endl;
    if (argc > 4) {
      ofstream o(argv[4]);
      o << "{\n \"programa\": \"certify_ms (disparo multiple)\",\n \"existencia_certificada\": false,\n"
        << " \"estabilidad_lineal_certificada\": false,\n \"exito_codigo_0\": false,\n \"motivo_fallo\": \"" << w.substr(0, 250)
        << "\"\n}\n";
    }
    cout << "exito (codigo 0) = 0" << endl;
    return 1;
  }
}
