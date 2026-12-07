# Proof

## 1. Setting

The setting is the planar three-body problem with G = 1, unit masses, and state (q, v) ∈ ℝ¹².

We start from the "Euler half-twist" initial conditions of the catalogue of Hristov, Hristova and Tanikawa [HHT] (arXiv:2510.22802; data at https://db2.fmi.uni-sofia.bg/3bodystab971/):

r₁ = (−1, 0), r₂ = (0, 0), r₃ = (1, 0), v₁ = v₃ = (v_x, v_y), v₂ = −2(v_x, v_y).

Total linear momentum and total angular momentum are both zero. The catalogue gives v_x, v_y and the period T to 100 digits. It also gives the scale-invariant period T* = T|E|^{3/2} and the stability angles ω₁, ω₂.

## 2. Method

All claims below are checked with interval arithmetic by CAPD::DynSys 6.1.0 [CAPD]. We use Taylor–Lohner integration of C⁰ and C¹ sets, in double or MPFR intervals with directed rounding. The catalogue decimals are converted to intervals with outward rounding. Everything computed in floating point only *chooses* objects (approximate zeros, preconditioners, bases), which are then *verified* with intervals.

**Existence.**
- Let σ swap bodies 1 and 3. Then R(q, v) = (−σq, σv) is a time-reversing involution, and the initial condition x₀ lies in Fix(R).
- If φ_τ(x₀) ∈ Fix(R), then φ_{2τ}(x₀) = x₀.
- Because the centre of mass and the zero angular momentum are conserved, and q₁ ≠ 0 (no collision), membership in Fix(R) reduces to three equations: G(y) = (x₁ + x₃, y₁ + y₃, (v₁ − v₃)·q₁) = 0.
- We apply the Krawczyk operator to F(v_x, v_y, τ) = G(φ_τ(x₀(v_x, v_y))) on a box X:
  - K = u₀ − C F(u₀) + (I − C DF(X))(X − u₀);
  - K ⊂ int X proves a unique zero in X.
- The successful enclosure of the flow excludes collisions on [0, T], and gives a rigorous lower bound on the minimal mutual distance.

**Multiple shooting.** Orbits with close encounters need a different setup (rows 8, 13, 15). There the half period is split into N = 16 or 32 equal pieces, and Krawczyk is applied to the chained system of dimension 3 + 12(N − 1). Each piece is integrated over its own 12-dimensional box.

**Monodromy.**
- With D = Dφ_τ(x₀*), reversibility gives M = R D⁻¹ R D.
- Symplecticity gives D⁻¹ = −J Dᵀ J, so only half a period is integrated and no interval matrix is inverted.
- In multiple shooting, D = D_{N−1}⋯D₀ is enclosed as a midpoint product plus a rigorous bound on the error. The skeptical review re-derived this bound and tested it in exact arithmetic.

**Spectrum.**
- Eight of the twelve multipliers equal 1. They come from translations and boosts (4), rotation and angular momentum (2), and the flow direction and energy (2).
- We build a basis adapted to K* = ker(dG_cm, dP, dH, dL). This basis reduces M to a 4×4 block M̂ acting on the symplectic quotient. The eigenvalues of M̂ are the four non-trivial multipliers.
- The characteristic polynomial of M̂ is reciprocal. So x = λ + 1/λ solves P(x) = x² − s₁x + (s₂ − 2), where s₁ = tr M̂ and s₂ is the sum of the principal 2×2 minors.
- Suppose four conditions hold over the whole enclosure of (s₁, s₂): the discriminant is positive, P(2) > 0, P(−2) > 0, and |s₁/2| < 2.
- Then the two roots T₁ > T₂ are real, distinct and inside (−2, 2). Hence the four multipliers are distinct and lie on the unit circle. This is **linear (elliptic) stability**, the notion used in [HHT, §4] and [KS07]. We write T_k = 2cos 2πω_k.

**Choreography.**
- Let R′ be the reverser of the transposition of bodies 2 and 3.
- If x₀ ∈ Fix(R) and φ_s(x₀) ∈ Fix(R′), then x(t + 2s) = R′R x(t), where R′R is a cyclic permutation of the bodies. So the orbit is a choreography of period 6s.
- We prove a zero near s ≈ T/6 by Krawczyk. We then check, with intervals, that (v_x, v_y, 3s) lies inside the existence box of the half-period certificate. By uniqueness, the certified orbit *is* the choreography. This is a reverser variant of the idea behind [KS07, Thm 4.5]; we did not reproduce their exact formulation.

**Acceptance.** A program returns exit code 0 only if all of the following hold:
- Krawczyk closes;
- all spectral inequalities hold;
- the catalogue values (v_x, v_y, T, ω₁, ω₂) lie inside the certified enclosures;
- two consistency checks pass: s₃ ∩ s₁ ≠ ∅, and 1 ∈ det M̂.

## 3. Results

Every number below is an enclosure from a certificate in [verification/certificates/](verification/certificates/). Values are rounded outward for display.

### Theorem 1 (Šuvakov's k = 7 choreography, catalogue rows 6 and 7)

There is a periodic orbit with initial condition in the certified box around row 6 (and, in another normalisation, row 7). This orbit:
- has no collisions;
- has period T ∈ [35.043087021667382, 35.04308702166739] (row 6) and T* = 64.65542233189638…;
- is linearly stable, with ω₁ ∈ [0.1585434650, 0.1585434652] and ω₂ ∈ [0.2721604272, 0.2721604274] (row 7 enclosure; row 6 overlaps);
- is a choreography: the three bodies follow one curve, shifted by T/3.

Rows 6 and 7 are the same orbit. They share T* to 10⁻⁷⁸, the same angles and the same syzygy word (213)¹⁴. [HHT §5.3] states that 286 solutions appear as two adjacent rows. Each row was certified independently. The identification itself is numerical, not interval-certified.

Certificates: `row6_mpfr128`, `row7_mpfr128` (single shooting, MPFR 128 bits, about 10 min each); `row{6,7}_coreografia`.

### Theorem 2 (row 8)

The orbit of row 8 exists and is linearly stable:
- T ∈ [33.867750721443272, 33.867750721443279];
- ω₁ ∈ [0.03604232933536071, 0.03604232933536992];
- ω₂ ∈ [0.27753009627215397, 0.27753009627215586];
- minimal distance between bodies ≥ 5.88·10⁻³.

The proof uses multiple shooting with N = 16 and MPFR at 192 bits. Krawczyk runs in dimension 183 and closes with ratio 0.029. CPU time: 1.0 h. Certificate: `row8_ms16_mpfr192`.

### Theorem 3 (row 13)

The orbit of row 13 exists and is linearly stable:
- T ∈ [53.471491431130886, 53.47149143113089];
- T₁ ∈ [1.8647919746, 1.8684118764] and T₂ ∈ [0.4167464551, 0.4201060560];
- d_min ≥ 6.7·10⁻³.

The proof uses N = 32 and MPFR at 128 bits; CPU time is 27 min. The frequencies are certified to only about 3 digits, which is enough for the stability criterion but not as a measurement. Certificate: `row13_ms32_mpfr128`.

### Theorem 4 (row 15)

The orbit of row 15 exists and is linearly stable:
- T ∈ [46.13407355222726, 46.134073552227264];
- ω₁ ∈ [0.020776403701484668, 0.02077640370148467];
- ω₂ ∈ [0.43609432814012095, 0.436094328140121];
- d_min ≥ 1.15·10⁻³.

The proof uses N = 32 and MPFR at 192 bits; CPU time is 1.6 h. Certificate: `row15_ms32_mpfr192`.

### Control: the figure-eight (row 1)

We certify the figure-eight in double, hybrid and MPFR modes:
- ω₁ ∈ [8.4227247081313778·10⁻³, 8.4227247081313794·10⁻³];
- ω₂ ∈ [0.29809252900475008, 0.29809252900475014].

These enclosures contain the [HHT] values and lie inside the trace enclosures of [KS07, Table 4]. The T₁ width drops from 8.6·10⁻⁶ to 9.2·10⁻²³. Unlike in 2007, the proof also succeeds in double precision. Its choreography property is certified as well.

Row 2 (already certified by others, see AUDIT) was also re-certified as a timing data point.

## 4. Independent checks (skeptical review, two rounds)

The checks below were done with separate code. The review found no fatal or major issue. The minor issues it found are listed in AUDIT.md.
- **Integrator.** Our own Taylor integrator in `__float128`, orders 24 and 30, with exact automatic differentiation, uses neither CAPD nor the symmetry. For rows 1, 6, 7, 8, 13 and 15, all 144 entries of the full-period monodromy, as well as T₁, T₂, ω₁ and ω₂, fall inside the certified enclosures.
- **Characteristic polynomial.** It factors as (λ − 1)⁸ times a reciprocal quartic; the remainders are ≲ 3·10⁻²⁸.
- **Re-runs.** Rows 6, 13 and the row 6 choreography were re-run from rebuilt binaries. The JSON output is bit-identical, apart from command lines and timings.
- **Midpoint-product bound.** The error bound for the multiple-shooting monodromy was re-derived and tested on 300 cases in exact arithmetic, including adversarial ones. It was never violated.

## 5. What failed and why

- **Close encounters.** In single shooting the interval enclosure blows up when crossing near-collisions. For row 8, with distance 5.9·10⁻³, a point enclosure inflates about 10²³ times. More precision does not help: 192 and 256 bits failed or did not finish. Multiple shooting fixes this.
- **Existence without stability.** Multiple shooting at 128 bits certifies existence for rows 8 and 15, but the product of the piece derivatives is too wide for the spectrum. This is resolved at 192 bits.
- **Long orbits.** For row 71 (T = 126, no close encounters), existence is certified both in single shooting and with N = 32, but stability is not: the interval product of midpoint matrices loses precision. Not yet fixed.
- **Very close encounters.** For row 59 (d ≈ 4.9·10⁻⁵) even a short piece fails. This needs regularisation (Levi-Civita), which the code does not implement.
- **Program aborts (a bug, fixed).** Early versions aborted with an uncaught CAPD exception whenever the point integration blew up. These runs were recorded as aborts, not as results. Version 4 fails cleanly with the reason.
- **Batch feasibility.** The target set has 278 rows with ω_min > 10⁻². They are 187 distinct orbits, of which 177 are not covered by anyone.
  - Measured cost: a median of about 31 s of CPU per unit of period, over the four certified orbits plus row 2. Extrapolating, the batch would take about 485 h of CPU (range 283–1948 h), with 168 of the 177 orbits needing over 1 h each.
  - 47 % of these orbits have an encounter closer than 10⁻³.
  - We judged the full batch **not feasible** with the present code. It needs Levi-Civita regularisation, block linear algebra for large N, and automatic choice of precision.
  - The batch sample and all logs are in [verification/attempts/](verification/attempts/).

## References
- [HHT] I. Hristov, R. Hristova, K. Tanikawa, *An extensive search for stable periodic orbits of the equal-mass zero angular momentum three-body problem*, New Astronomy 125 (2026) 102528, arXiv:2510.22802.
- [KS07] T. Kapela, C. Simó, *Computer assisted proofs for nonsymmetric planar choreographies and for stability of the Eight*, Nonlinearity 20 (2007) 1241–1255, doi:10.1088/0951-7715/20/5/010. We read the theorem and table numbering in the authors' preprint.
- [KS17] T. Kapela, C. Simó, *Rigorous KAM results around arbitrary periodic orbits for Hamiltonian systems*, Nonlinearity 30 (2017) 965–986, arXiv:1105.3235.
- [KZ03] T. Kapela, P. Zgliczyński, *The existence of simple choreographies for the N-body problem — a computer-assisted proof*, Nonlinearity 16 (2003) 1899–1918.
- [Š14] M. Šuvakov, Celest. Mech. Dyn. Astr. 119 (2014) 369–377, doi:10.1007/s10569-014-9572-5.
- [ŠS16] M. Šuvakov, M. Shibayama, *Three topologically nontrivial choreographic motions of three bodies*, Celest. Mech. Dyn. Astr. 124 (2016) 155–162.
- [D18] V. Dmitrašinović, A. Hudomal, M. Shibayama, A. Sugita, J. Phys. A 51 (2018) 315101, arXiv:1705.03728.
- [LL17] X. Li, S. Liao, Sci. China Phys. Mech. Astron. 60 (2017) 129511, arXiv:1705.00527.
- [CAPD] CAPD::DynSys, https://github.com/CAPDGroup/CAPD, commit 37057e5.
