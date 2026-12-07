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
// Version 4 (2026-12-07): ninguna excepcion de CAPD termina el programa con abort. La integracion puntual de
// F(u0) se hace paso a paso dentro de try/catch (si falla: JSON limpio, codigo 1, motivo "integracion puntual
// falla en t~..."); tambien el Newton no riguroso, la etapa de monodromia/espectro y, como red de seguridad,
// todo main. El log se vuelca a stderr al final de cada etapa (antes solo se imprimia al terminar).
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

// Encierro de phi y D phi sobre la caja X = (vx, vy, tau) con un conjunto C1 en intervalos double.
// La caja double se obtiene redondeando hacia afuera la caja X (que puede ser MP), asi que la
// contiene. Devuelve tambien una cota inferior rigurosa de la distancia minima entre cuerpos.
void encloseDouble(const IVec& X, int order, IVec& Y, IMat& DY, double& md, int& pieces) {
  static capd::IMap dvf(threeBody, DIM, DIM, 0);
  capd::IOdeSolver ds(dvf, order);
  capd::ITimeMap dtm(ds);
  capd::IVector Xd(3);
  for (int i = 0; i < 3; ++i) Xd[i] = capd::interval(loD(X[i]), hiD(X[i]));
  double cvx = Xd[0].mid().leftBound(), cvy = Xd[1].mid().leftBound();
  capd::IVector c = initialState<capd::IVector, capd::interval>(capd::interval(cvx), capd::interval(cvy));
  capd::IVector r0(DIM);
  r0[0] = Xd[0] - capd::interval(cvx);
  r0[1] = Xd[1] - capd::interval(cvy);
  capd::C1Rect2Set s1(c, embedding<capd::IMatrix>(), r0);
  capd::ITimeMap::SolutionCurve sol(0.);
  capd::interval tEnd = capd::interval(Xd[2].rightBound()) + capd::interval(1e-6);
  dtm(tEnd, s1, sol);
  capd::IVector y = sol(Xd[2]);
  capd::IMatrix d = sol.derivative(Xd[2]);
  Y = IVec(DIM);
  DY = IMat(DIM, DIM);
  for (int i = 0; i < DIM; ++i) {
    Y[i] = I(y[i].leftBound(), y[i].rightBound());
    for (int j = 0; j < DIM; ++j) DY[i][j] = I(d[i][j].leftBound(), d[i][j].rightBound());
  }
  int N = 2000;
  capd::interval tl(Xd[2].rightBound());
  md = 1e300;
  for (int k = 0; k < N; ++k) {
    capd::interval tk = tl * capd::interval(k) / capd::interval(N), tk1 = tl * capd::interval(k + 1) / capd::interval(N);
    capd::IVector z = sol(capd::interval(tk.leftBound(), tk1.rightBound()));
    int pr[3][2] = {{0, 1}, {0, 2}, {1, 2}};
    for (auto& p : pr) {
      capd::interval dx = z[2 * p[0]] - z[2 * p[1]], dy = z[2 * p[0] + 1] - z[2 * p[1] + 1];
      capd::interval d2 = dx * dx + dy * dy;
      double l = d2.leftBound();
      md = std::min(md, l > 0 ? sqrt(capd::interval(l)).leftBound() : 0.);
    }
  }
  pieces = (int)sol.getNumberOfPieces();
}

// ---------------------------------------------------------------- programa principal
static ostringstream LOGS;  // log global (se vuelca por etapas a stderr)
static size_t logPrinted = 0;
void flushLog() {
  string s = LOGS.str();
  cerr << s.substr(logPrinted) << flush;
  logPrinted = s.size();
}

int certifyMain(int argc, char* argv[]) {
  if (argc < 5) {
    cerr << "uso: certify[_mp] ics.txt angles.txt fila salida.json [orden] [rho_min] [rho_max] [bits]\n";
    return 2;
  }
  string icsPath = argv[1], angPath = argv[2], outPath = argv[4];
  int row = atoi(argv[3]);
#ifdef CERT_MP
  int order = argc > 5 ? atoi(argv[5]) : 20;
  double rhoMin = argc > 6 ? atof(argv[6]) : 1e-40;
  double rhoMax = argc > 7 ? atof(argv[7]) : 1e-8;
  PREC = argc > 8 ? atol(argv[8]) : 128;
  c1double = true;
  for (int i = 9; i < argc; ++i) {
    if (string(argv[i]) == "c1=mp") c1double = false;
    else if (string(argv[i]) == "mem=ligera") memLigera = true;
    else if (string(argv[i]).rfind("coreo=", 0) == 0) {
      string v = string(argv[i]).substr(6);
      size_t c = v.find(':');
      if (c == string::npos) throw runtime_error("coreo=<cuerpo>:<rho_ref>");
      coreoC = atoi(v.substr(0, c).c_str());
      coreoRhoStr = v.substr(c + 1);
      if (coreoC < 1 || coreoC > 3) throw runtime_error("coreo: cuerpo 1..3");
    }
    else throw runtime_error(string("opcion desconocida: ") + argv[i]);
  }
  if (memLigera && c1double) throw runtime_error("mem=ligera requiere c1=mp");
  Real::setDefaultPrecision(PREC);
  Real::setDefaultRndMode(Real::RoundNearest);
#else
  int order = argc > 5 ? atoi(argv[5]) : 20;
  double rhoMin = argc > 6 ? atof(argv[6]) : 1e-13;
  double rhoMax = argc > 7 ? atof(argv[7]) : 1e-6;
#endif
  string cmd;
  for (int i = 0; i < argc; ++i) cmd += string(i ? " " : "") + argv[i];

  auto wall0 = chrono::steady_clock::now();
  double cpu0 = cpuSeconds();
  ostringstream& log = LOGS;
  log.precision(17);

  vector<string> cols = readRow(icsPath, row);
  Dec vx = parseDec(cols.at(0)), vy = parseDec(cols.at(1)), Tc = parseDec(cols.at(2));
  vector<string> ang = readAngles(angPath, row);
  log << "modo " << MODE << " (" << PREC << " bits), orden " << order << "; fila " << row << ": vx=" << vx.d
      << " vy=" << vy.d << " T=" << Tc.d << "\n";

  // ------------------------------------------------ 1. punto de partida u0 (no riguroso)
  IVec u0(3);
  double res = -1, normC = -1;
  try {
    DMap dvf(threeBody, DIM, DIM, 0);
    DOdeSolver dsolver(dvf, order);
    DTimeMap dtm(dsolver);
    DMatrix dE = embedding<DMatrix>();
#ifdef CERT_MP
    if (coreoC) {  // (en modo MP la asignacion de GA, GB se hace despues; aqui se adelanta)
      int o[2], k = 0;
      for (int b = 0; b < 3; ++b)
        if (b != coreoC - 1) o[k++] = b;
      GA = o[0];
      GB = o[1];
    }
#endif
    double u[3] = {vx.d, vy.d, (coreoC ? 1. / 6. : 0.5) * Tc.d};
    for (int it = 0; it < 8; ++it) {
      DVector x = initialState<DVector, double>(u[0], u[1]);  // (DTimeMap sobrescribe x)
      DMatrix D(DIM, DIM);
      DVector y = dtm(u[2], x, D);
      DVector g = Gfun(y);
      DMatrix dg = DGfun<DMatrix>(y);
      DVector fy = dvf(y);
      DMatrix A = dg * D * dE;
      DVector gt = dg * fy;
      DMatrix DF(3, 3);
      for (int i = 0; i < 3; ++i) {
        DF[i][0] = A[i][0];
        DF[i][1] = A[i][1];
        DF[i][2] = gt[i];
      }
      res = 0;
      for (int i = 0; i < 3; ++i) res = std::max(res, fabs(g[i]));
      DVector du = capd::matrixAlgorithms::gauss(DF, g);
      DMatrix Ci = capd::matrixAlgorithms::gaussInverseMatrix(DF);
      normC = 0;
      for (int i = 0; i < 3; ++i) normC = std::max(normC, fabs(Ci[i][0]) + fabs(Ci[i][1]) + fabs(Ci[i][2]));
      log << "  Newton(double) it " << it << ": |F|=" << res << " |du|=" << du.euclNorm() << " |DF^-1|=" << normC
          << "\n";
#ifdef CERT_MP
      break;  // en modo MP solo se usa la jacobiana aproximada (para elegir rho)
#endif
      if (it > 0 && du.euclNorm() < 1e-15) break;
      for (int i = 0; i < 3; ++i) u[i] -= du[i];
    }
    for (int i = 0; i < 3; ++i) u0[i] = I(u[i]);
  } catch (exception& e) {
    log << "  Newton(double) fallo (no riguroso; solo afecta la eleccion de rho): " << string(e.what()).substr(0, 120) << "\n";
    u0[0] = I(vx.d);
    u0[1] = I(vy.d);
    u0[2] = I((coreoC ? 1. / 6. : 0.5) * Tc.d);
    normC = -1;
  }
  flushLog();
#ifdef CERT_MP
  // decimales del catalogo (100 digitos) redondeados a PREC bits; tau0 = T/2 (division exacta)
  u0[0] = vx.pt;
  u0[1] = vy.pt;
  u0[2] = Tc.pt / I(2.);
  if (coreoC) {
    int o[2], k = 0;
    for (int b = 0; b < 3; ++b)
      if (b != coreoC - 1) o[k++] = b;
    GA = o[0];
    GB = o[1];
    I t6 = Tc.pt / I(6.);
    u0[2] = I(t6.mid().leftBound());  // punto (no hace falta que sea exactamente T/6)
    log << "  modo coreografia: cuerpo del medio " << coreoC << " en s ~ T/6; rho_ref = " << coreoRhoStr << "\n";
  }
#endif

  // ------------------------------------------------ 2. Krawczyk riguroso
  IMapT ivf(threeBody, DIM, DIM, 0);
  IOde isolver(ivf, order);
  ITM itm(isolver);
  IMat iE = embedding<IMat>();
  IVec F0;
  string whyPoint;
  {
    C0S s(initialState<IVec, I>(u0[0], u0[1]));
    double tLast = 0;
    try {
      itm.stopAfterStep(true);
      IVec y;
      do {
        y = itm(u0[2], s);
        tLast = approxD(itm.getCurrentTime().leftBound());
      } while (!itm.completed());
      itm.stopAfterStep(false);
      F0 = Gfun(y);
    } catch (exception& e) {
      itm.stopAfterStep(false);
      ostringstream w;
      w.precision(6);
      w << "integracion puntual falla en t~" << tLast << " (tau ~ " << midD(u0[2]) << "): "
        << string(e.what()).substr(0, 100);
      whyPoint = w.str();
      for (char& ch : whyPoint)
        if (ch == '\n' || ch == '"' || ch == '\\') ch = ' ';
      log << "  " << whyPoint << "\n";
    }
  }
  double wF0 = 0;
  if (whyPoint.empty()) {
    for (int i = 0; i < 3; ++i) wF0 = std::max(wF0, absUp(F0[i]));
    log << "  max|F(u0)| (cota superior) = " << wF0 << "\n";
  }
  flushLog();

  bool ok = false;
  // primer rho: del orden de |DF^-1| |F(u0)| (estimacion no rigurosa; solo elige la caja de prueba)
  double rho = std::max(rhoMin, 2. * normC * wF0);
  log << "  rho inicial = " << rho << "\n";
  IVec X(3), K(3), Y;
  IMat DY, DFI;
  double kratio = 0, minDistLower = -1;
  int nPieces = 0;
  double factor = PREC > 53 ? 16. : 4.;
  if (!whyPoint.empty()) rho = 2. * rhoMax + 1.;  // se saltea Krawczyk
  for (; rho <= rhoMax * 1.0000001; rho *= factor) {
    try {
      for (int i = 0; i < 3; ++i) X[i] = u0[i] + I(-rho, rho);
      double mdTry = -1;
      int pcTry = 0;
      std::unique_ptr<ITM::SolutionCurve> solp;
      if (c1double) {
        encloseDouble(X, std::min(order, 30), Y, DY, mdTry, pcTry);
      } else {
        IVec c = initialState<IVec, I>(u0[0], u0[1]);
        IVec r0(DIM);
        r0[0] = I(-rho, rho);
        r0[1] = I(-rho, rho);
        C1S s1(c, iE, r0);
        I tEnd = I(X[2].rightBound()) + I(1e-6);
        if (!memLigera) {
          solp.reset(new ITM::SolutionCurve(I(0.)));
          itm(tEnd, s1, *solp);
          Y = (*solp)(X[2]);
          DY = solp->derivative(X[2]);
          pcTry = (int)solp->getNumberOfPieces();
        } else {
          // paso a paso: tPrev = tiempo (intervalo) al inicio del paso; el trozo de curva del paso tiene
          // dominio [0, h] relativo a tPrev (misma contabilidad que SolutionCurve::add).
          std::unique_ptr<ITM::SolutionCurve> tail;
          I tPrev(0.);
          double md = 1e300;
          int nst = 0;
          itm.stopAfterStep(true);
          do {
            itm(tEnd, s1);
            const auto& piece = itm.getSolver().getCurve();
            Real hr = piece.getRightDomain();
            for (int q = 0; q < 4; ++q) {  // cota inferior de la distancia minima en este paso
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
            if (!tail && tNext.rightBound() >= X[2].leftBound()) {
              if (!(tPrev.rightBound() < X[2].leftBound())) throw runtime_error("mem=ligera: inicio de la cola");
              tail.reset(new ITM::SolutionCurve(tPrev));
            }
            if (tail) tail->add(piece);
            tPrev = tNext;
            ++nst;
          } while (!itm.completed());
          itm.stopAfterStep(false);
          if (!tail) throw runtime_error("mem=ligera: cola vacia");
          Y = (*tail)(X[2]);
          DY = tail->derivative(X[2]);
          pcTry = nst;
          mdTry = md;
        }
      }
      IVec fY = ivf(Y);
      IMat dg = DGfun<IMat>(Y);
      IMat A = dg * DY * iE;
      IVec gt = dg * fY;
      DFI = IMat(3, 3);
      for (int i = 0; i < 3; ++i) {
        DFI[i][0] = A[i][0];
        DFI[i][1] = A[i][1];
        DFI[i][2] = gt[i];
      }
      IMat Cm = toI(capd::matrixAlgorithms::gaussInverseMatrix(midM(DFI)));
      K = u0 - Cm * F0 + (identity(3) - Cm * DFI) * (X - u0);
      bool in = true;
      kratio = 0;
      for (int i = 0; i < 3; ++i) {
        in = in && subsetInterior(K[i], X[i]);
        kratio = std::max(kratio, absUp(K[i] - u0[i]) / rho);
      }
      log << "  rho=" << rho << ": max|K-u0|/rho = " << kratio << (in ? "  -> K en int(X)" : "  -> falla") << "\n";
      flushLog();
      if (in) {
        ok = true;
        minDistLower = mdTry;
        nPieces = pcTry;
        if (solp && !memLigera) {
        auto& sol = *solp;
        // cota inferior rigurosa de la distancia minima entre cuerpos en [0, tau]
        int N = 2000;
        I tl = I(X[2].rightBound());
        double md = 1e300;
        for (int k = 0; k < N; ++k) {
          I tk = tl * I(k) / I(N), tk1 = tl * I(k + 1) / I(N);
          IVec z = sol(I(tk.leftBound(), tk1.rightBound()));
          int pr[3][2] = {{0, 1}, {0, 2}, {1, 2}};
          for (auto& p : pr) {
            I dx = z[2 * p[0]] - z[2 * p[1]], dy = z[2 * p[0] + 1] - z[2 * p[1] + 1];
            I d2 = dx * dx + dy * dy;
            double l = loD(d2);
            md = std::min(md, l > 0 ? loD(sqrt(I(l))) : 0.);
          }
        }
        minDistLower = md;
        }
        break;
      }
    } catch (exception& e) {
      string w = e.what();
      log << "  rho=" << rho << ": excepcion: " << w.substr(0, 120) << "\n";
      flushLog();
    }
  }
  double cpuK = cpuSeconds() - cpu0;

  // ------------------------------------------------ 3-4. monodromia y espectro
  bool stable = false;
  string why;
  IMat Mono, Mh, Cblk;
  I s1(0.), s2(0.), s3(0.), s4(0.), Delta(0.), P2(0.), Pm2(0.), xp(0.), xm(0.), om1(0.), om2(0.), Tper(0.),
      Energy(0.);
  double offmax = 0, wDY = 0, wDmv = -1, wD = 0;
  bool catIn[5] = {false, false, false, false, false};
  bool zeroOk = false;
  bool coreoIncl = false, s3s1 = false, s3conts1 = false, detOk = false, catOk = false;
  IVec XfC(3);
  try {
  if (ok && coreoC) {
    // caja de unicidad del certificado de existencia: X = u0 + [-rho_ref, rho_ref], u0 = (vx, vy, T/2) del catalogo
    double rr = atof(coreoRhoStr.c_str());
    for (int i = 0; i < 3; ++i) intersection(K[i], X[i], XfC[i]);
    I Xr[3] = {vx.pt + I(-rr, rr), vy.pt + I(-rr, rr), Tc.pt / I(2.) + I(-rr, rr)};
    I img[3] = {XfC[0], XfC[1], I(3.) * XfC[2]};
    coreoIncl = true;
    for (int i = 0; i < 3; ++i) coreoIncl = coreoIncl && Xr[i].contains(img[i]);
    log << "  coreografia: (vx, vy, 3s) de K'nX' contenida en la caja de unicidad X: " << (coreoIncl ? "si" : "NO") << "\n";
    if (!coreoIncl) why = "la caja de la coreografia no esta contenida en la caja de unicidad del certificado";
    Tper = I(6.) * XfC[2];
    catIn[0] = XfC[0].contains(vx.iv);
    catIn[1] = XfC[1].contains(vy.iv);
    catIn[2] = Tper.contains(Tc.iv);
    for (int i = 0; i < 3; ++i) X[i] = XfC[i];
  } else if (ok) {
    IVec Xf(3);
    for (int i = 0; i < 3; ++i) intersection(K[i], X[i], Xf[i]);  // la solucion exacta esta en K n X
    for (int i = 0; i < DIM; ++i)
      for (int j = 0; j < DIM; ++j) wDY = std::max(wDY, diamUp(DY[i][j]));
    if (wDY > 1e-12 && PREC == 53) {
      // valor medio con hessiano (solo si el encierro C1 sobre la caja es grueso)
      double rf = std::max(absUp(Xf[0] - u0[0]), absUp(Xf[1] - u0[1]));
      try {
        IVec c = initialState<IVec, I>(u0[0], u0[1]);
        I tEnd = I(Xf[2].rightBound()) + I(1e-6);
        C1S sc(c);
        ITM::SolutionCurve solc(I(0.));
        itm(tEnd, sc, solc);
        IMat Dc = solc.derivative(Xf[2]);
        IMapT ivf2(threeBody, DIM, DIM, 0, 2);
        IC2Ode is2(ivf2, order);
        IC2TM itm2(is2);
        IVec r0(DIM);
        r0[0] = I(-rf, rf);
        r0[1] = I(-rf, rf);
        C2S cs2(c, iE, r0);
        IC2TM::SolutionCurve sol2(I(0.));
        itm2(tEnd, cs2, sol2);
        auto Hb = sol2.hessian(Xf[2]);
        // convencion CAPD (verificada): H(i,j,k) = d2/dxj dxk si j != k ; H(i,j,j) = (1/2) d2/dxj^2
        IVec dx = initialState<IVec, I>(I(-rf, rf) + u0[0], I(-rf, rf) + u0[1]) - c;
        IMat Dmv = Dc;
        for (int i = 0; i < DIM; ++i)
          for (int j = 0; j < DIM; ++j)
            for (int k = 6; k < DIM; ++k) Dmv[i][j] += ((j == k) ? I(2.) * Hb(i, j, k) : Hb(i, j, k)) * dx[k];
        wDmv = 0;
        for (int i = 0; i < DIM; ++i)
          for (int j = 0; j < DIM; ++j) {
            wDmv = std::max(wDmv, diamUp(Dmv[i][j]));
            I z;
            if (!intersection(DY[i][j], Dmv[i][j], z)) throw runtime_error("encierros de D disjuntos");
            DY[i][j] = z;
          }
      } catch (exception& e) {
        log << "  valor medio con hessiano fallo (" << string(e.what()).substr(0, 120) << ")\n";
      }
    }
    for (int i = 0; i < DIM; ++i)
      for (int j = 0; j < DIM; ++j) wD = std::max(wD, diamUp(DY[i][j]));
    log << "  ancho max de D: conjunto C1 = " << wDY << " ; valor medio = " << wDmv << " ; usado = " << wD << "\n";
    for (int i = 0; i < 3; ++i) X[i] = Xf[i];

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
    why = whyPoint.empty() ? "Krawczyk no cerro para ningun rho en [rho_min, rho_max]" : whyPoint;
  }
  } catch (exception& e) {
    stable = false;
    coreoIncl = false;
    why = "excepcion en la etapa de monodromia/espectro: " + string(e.what()).substr(0, 100);
    for (char& ch : why)
      if (ch == '\n' || ch == '"' || ch == '\\') ch = ' ';
    log << "  " << why << "\n";
  }
  flushLog();
  // criterio de exito (version 3)
  bool success;
  if (coreoC) {
    success = ok && coreoIncl;
  } else {
    I z;
    s3s1 = intersection(s3, s1, z);
    s3conts1 = s3.contains(s1);
    detOk = s4.contains(I(1.));
    catOk = catIn[0] && catIn[1] && catIn[2] && (ang.size() != 2 || (catIn[3] && catIn[4]));
    success = stable && catOk && s3s1 && detOk;
    if (stable && !success) why = "criterio v3: catalogo fuera de los encierros o fallan s3 n s1 / 1 en det";
  }

  double cpu = cpuSeconds() - cpu0;
  double wall = chrono::duration<double>(chrono::steady_clock::now() - wall0).count();

  // ------------------------------------------------ certificado JSON
  ofstream o(outPath);
  o << "{\n";
  o << " \"fila\": " << row << ",\n";
  o << " \"comando\": \"" << cmd << "\",\n";
  o << " \"capd_version\": \"" << CAPD_VER_STR << "\",\n";
  o << " \"aritmetica\": \"" << MODE << "\", \"bits\": " << PREC << ", \"C1_en_double\": " << (c1double ? "true" : "false") << ",\n";
  if (memLigera) o << " \"memoria_ligera\": true,\n";
  o << " \"orden_taylor\": " << order << ",\n";
  o << " \"catalogo\": {\"vx\": \"" << vx.s << "\", \"vy\": \"" << vy.s << "\", \"T\": \"" << Tc.s << "\"";
  if (ang.size() == 2) o << ", \"omega_a\": \"" << ang[0] << "\", \"omega_b\": \"" << ang[1] << "\"";
  o << "},\n";
  o << " \"existencia_certificada\": " << (ok ? "true" : "false") << ",\n";
  o << " \"estabilidad_lineal_certificada\": " << (stable ? "true" : "false") << ",\n";
  o << " \"version_fuente\": 4,\n";
  if (coreoC) {
    o << " \"modo_coreografia\": {\"cuerpo_medio_en_T6\": " << coreoC << ", \"rho_ref\": \"" << coreoRhoStr
      << "\", \"coreografia_certificada\": " << (ok && coreoIncl ? "true" : "false") << "},\n";
  } else {
    o << " \"criterio_v3\": {\"catalogo_en_encierros\": " << (catOk ? "true" : "false") << ", \"s3_interseca_s1\": "
      << (s3s1 ? "true" : "false") << ", \"s3_contiene_s1\": " << (s3conts1 ? "true" : "false")
      << ", \"det_contiene_1\": " << (detOk ? "true" : "false") << "},\n";
  }
  o << " \"exito_codigo_0\": " << (success ? "true" : "false") << ",\n";
  if (!why.empty()) o << " \"motivo_fallo\": \"" << why << "\",\n";
  o << " \"newton_double_residuo\": " << decd(res) << ",\n";
  o << " \"max_abs_F_u0\": " << decd(wF0) << ",\n";
  if (ok) {
    o << " \"rho\": " << decd(rho) << ",\n";
    o << " \"caja_existencia_KnX\": {\"vx\": " << jI(X[0]) << ",\n   \"vy\": " << jI(X[1]) << ",\n   \"tau\": " << jI(X[2])
      << "},\n";
    o << " \"max_abs(K-u0)/rho\": " << decd(kratio) << ",\n";
    o << " \"periodo_T\": " << jI(Tper) << ",\n";
    o << " \"energia\": " << jI(Energy) << ",\n";
    o << " \"cota_inferior_distancia_minima_entre_cuerpos\": " << decd(minDistLower) << ",\n";
    o << " \"pasos_integracion_medio_periodo\": " << nPieces << ",\n";
    o << " \"catalogo_en_encierros\": {\"vx\": " << catIn[0] << ", \"vy\": " << catIn[1] << ", \"T\": " << catIn[2]
      << ", \"omega1\": " << catIn[3] << ", \"omega2\": " << catIn[4] << "},\n";
    if (!coreoC) {
    o << " \"ancho_max_D_conjuntoC1\": " << decd(wDY) << ", \"ancho_max_D_valor_medio\": " << decd(wDmv)
      << ", \"ancho_max_D_usado\": " << decd(wD) << ",\n";
    double mw = 0;
    for (int i = 0; i < DIM; ++i)
      for (int j = 0; j < DIM; ++j) mw = std::max(mw, diamUp(Mono[i][j]));
    o << " \"ancho_max_monodromia\": " << decd(mw) << ",\n";
    o << " \"bloques_nulos_contienen_0\": " << (zeroOk ? "true" : "false") << ", \"max_abs_bloques_nulos\": "
      << decd(offmax) << ",\n";
    o << " \"s1_traza\": " << jI(s1) << ",\n \"s2\": " << jI(s2) << ",\n \"s3_debe_contener_s1\": " << jI(s3)
      << ",\n \"s4_det_debe_contener_1\": " << jI(s4) << ",\n";
    o << " \"Delta\": " << jI(Delta) << ",\n \"P(2)=(2-T1)(2-T2)\": " << jI(P2) << ",\n \"P(-2)=(2+T1)(2+T2)\": "
      << jI(Pm2) << ",\n";
    o << " \"T1=2cos(2pi w1)\": " << jI(xp) << ",\n \"T2=2cos(2pi w2)\": " << jI(xm) << ",\n";
    o << " \"margen_2-T1\": " << decd(2. - hiD(xp)) << ",\n \"margen_T2+2\": " << decd(loD(xm) + 2.)
      << ",\n \"separacion_T1-T2\": " << decd(loD(xp) - hiD(xm)) << ",\n";
    o << " \"omega1\": " << jI(om1) << ",\n \"omega2\": " << jI(om2) << ",\n";
    o << " \"monodromia_12x12\": " << jIM(Mono) << ",\n";
    o << " \"bloque_reducido_4x4\": " << jIM(Mh) << ",\n";
    }
  }
  o << " \"cpu_s_krawczyk\": " << decd(cpuK) << ",\n";
  o << " \"cpu_s\": " << decd(cpu) << ",\n \"wall_s\": " << decd(wall) << ",\n \"max_rss_kb\": " << maxRssKB()
    << ",\n";
  string L = log.str(), esc;
  for (char ch : L) {
    if (ch == '\n') esc += "\\n";
    else if (ch == '"') esc += "\\\"";
    else if (ch == '\\') esc += "\\\\";
    else esc += ch;
  }
  o << " \"log\": \"" << esc << "\"\n}\n";
  o.close();
  flushLog();
  cout << "existencia=" << ok << " estabilidad=" << stable << (why.empty() ? "" : "  (" + why + ")") << "\n";
  if (ok && !coreoC) {
    cout.precision(17);
    cout << "T in [" << loD(Tper) << ", " << hiD(Tper) << "]\nT1 in [" << loD(xp) << ", " << hiD(xp) << "]\nT2 in ["
         << loD(xm) << ", " << hiD(xm) << "]\nomega1 in [" << loD(om1) << ", " << hiD(om1) << "]\nomega2 in ["
         << loD(om2) << ", " << hiD(om2) << "]\ncatalogo en encierros (vx,vy,T,w1,w2): " << catIn[0] << catIn[1]
         << catIn[2] << catIn[3] << catIn[4] << "\n";
  }
  if (coreoC) {
    cout.precision(17);
    cout << "coreografia_certificada=" << (ok && coreoIncl) << "  T=6s in [" << loD(Tper) << ", " << hiD(Tper) << "]\n";
  }
  cout << "exito (codigo 0) = " << success << "\n";
  cout << "cpu=" << cpu << " s  wall=" << wall << " s  maxrss=" << maxRssKB() << " kB\n";
  return success ? 0 : 1;
}

// red de seguridad: cualquier excepcion no prevista produce un JSON valido y codigo 1 (nunca abort)
int main(int argc, char* argv[]) {
  try {
    return certifyMain(argc, argv);
  } catch (exception& e) {
    string w = e.what();
    for (char& ch : w)
      if (ch == '\n' || ch == '"' || ch == '\\') ch = ' ';
    flushLog();
    cerr << "excepcion no prevista: " << w << endl;
    if (argc > 4) {
      ofstream o(argv[4]);
      string L = LOGS.str(), esc;
      for (char ch : L) {
        if (ch == '\n') esc += "\\n";
        else if (ch == '"') esc += "\\\"";
        else if (ch == '\\') esc += "\\\\";
        else esc += ch;
      }
      o << "{\n \"existencia_certificada\": false,\n \"estabilidad_lineal_certificada\": false,\n \"version_fuente\": 4,\n"
        << " \"exito_codigo_0\": false,\n \"motivo_fallo\": \"excepcion no prevista: " << w.substr(0, 200) << "\",\n"
        << " \"log\": \"" << esc << "\"\n}\n";
    }
    return 1;
  }
}
