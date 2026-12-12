# Task: Prove the corrected conjecture in OEIS A287271 (real zeros of Bernoulli polynomials in (−1, 1))

## Working constraints
- Work alone in a single thread. Do NOT spawn, delegate to, or call subagents, parallel workers, or other agents. Do all reading, reasoning and computation yourself.
- Rigor matters more than ambition. Never claim a proof unless every step is proved, including every explicit constant and the finite range. If the full statement resists, report the strongest fully proved partial result and the exact missing lemma.
- This is meant to be a complete, short, publishable proof: an analytic argument for all n ≥ N₀ plus a rigorous exact computation for the finitely many n below N₀. Keep N₀ explicit and as small as you reasonably can.

## The problem (https://oeis.org/A287271)
Let B_n(x) be the Bernoulli polynomials, t·e^{xt}/(e^t − 1) = Σ_{n≥0} B_n(x) tⁿ/n!. Let a(n) be the number of distinct real zeros of B_n(x) in the **open** interval (−1, 1).

- Michel Lagneau (May 2017) conjectured: for n > 32, a(n) = 3 for n odd and a(n) = 4 for n even. **This is false.**
- Robert Israel (May 29, 2017) wrote: "It appears that for n ≥ 13, a(n) = 3 for n ≡ 1 (mod 4) and a(n) = 4 otherwise."
- Colin Barker (Jan 2020) conjectured the equivalent forms a(n) = a(n−4) for n > 16, and a rational generating function.

**Check the threshold first.** The OEIS data read a(12) = 3, a(13) = 3, a(14) = 4, a(15) = 4, **a(16) = 5**, a(17) = 3, and from then on the pattern 4, 4, 4, 3 repeats. So Israel's statement appears to fail at n = 16 (and at n = 12), and the correct statement appears to be:

> **Target theorem.** For every n ≥ 17: a(n) = 3 if n ≡ 1 (mod 4), and a(n) = 4 otherwise.

Recompute a(n) for 0 ≤ n ≤ 100 yourself with exact arithmetic, state the exact threshold you find, and prove the theorem with that threshold. Also record exactly where the exceptions below the threshold come from (e.g. why a(16) = 5). Note: for odd n ≥ 3, x = 0 is a zero of B_n and lies in (−1, 1), so it counts; x = 1 is also a zero but is excluded.

## Status (as of 12 Dec 2026; verify in Step 0)
A systematic scan found no proof anywhere: not on the OEIS page, not in DeepMind formal-conjectures, not in Epoch's "OEIS Open" problems, not in the Left to Solve registry (no statement and no proof), not in about 720 GitHub repositories that resolve OEIS conjectures, and not on arXiv.

## Known facts you may use (verify each from the primary source before use)
1. Symmetry: B_n(1 − x) = (−1)ⁿ B_n(x). Difference: B_n(x + 1) − B_n(x) = n·x^{n−1}. Derivative: B_n′(x) = n·B_{n−1}(x).
2. Fourier series: for n ≥ 2 and 0 ≤ x ≤ 1,
   B_n(x) = −(2·n!/(2π)ⁿ) · Σ_{k≥1} cos(2πkx − πn/2)/kⁿ.
   The k = 1 term dominates, and the tail is bounded by 2·n!/(2π)ⁿ · (ζ(n) − 1).
3. Zeros in [0, 1] are classical. For even n ≥ 2, B_n has exactly two zeros in (0, 1). For odd n ≥ 3, its zeros in [0, 1] are exactly 0, 1/2 and 1. (Inkeri 1959; Brillhart 1969. Check the exact statements.)
4. For x ∈ (−1, 0): B_n(x) = B_n(x + 1) − n·x^{n−1}, with x + 1 ∈ (0, 1). On (−1, 0), |n·x^{n−1}| ≤ n, while the main term has size about 2·n!/(2π)ⁿ, which grows super-exponentially. So away from x = −1 the zeros in (−1, 0) are small perturbations of the zeros of cos(2π(x + 1) − πn/2).
5. The difficulty is concentrated near x = −1. There B_n(−1) = B_n(0) + (−1)ⁿ·n, and the main term itself passes through a zero or an extremum depending on n mod 4. Whether a perturbed zero enters (−1, 0) or leaves through −1 decides between 3 and 4 zeros, which is exactly the mod 4 pattern. This is the step that needs the most care.
6. Literature on real zeros of Bernoulli polynomials: Inkeri (Ann. Univ. Turku 1959); Brillhart (J. reine angew. Math. 1969); Delange (asymptotic count of real zeros, 1986 and 1991); Dilcher (Mem. AMS 386, 1988); Veselov–Ward (J. Math. Anal. Appl. 305 (2005) 712–721), cited on the OEIS page. Look in particular for explicit-error asymptotics of B_n(x) on bounded real intervals, which may shorten the proof.

## Suggested route (you are not bound to it)
1. **Interval [0, 1).** Use fact 3, plus the symmetry for the endpoint, to get the exact count in [0, 1) for each parity class.
2. **Interval (−1, 0), away from −1.** On [−1 + δ, 0) write B_n(x) = M_n(x) + R_n(x), with M_n(x) = −(2·n!/(2π)ⁿ)·cos(2π(x + 1) − πn/2) and |R_n(x)| ≤ 2·n!/(2π)ⁿ·(ζ(n) − 1) + n. Show that for n ≥ N₀ every zero of B_n in this range lies in a small window around a zero of M_n, and that each window holds exactly one zero (by sign at the window ends, and monotonicity from B_n′ = n·B_{n−1} with the same decomposition).
3. **Neighbourhood of −1.** Treat [−1, −1 + δ] separately for each residue class n mod 4. Use the sign of B_n(−1), the sign of B_n′(−1) = n·B_{n−1}(−1), and a second-order bound if needed, to decide whether a zero lies in (−1, −1 + δ). Choose δ = δ(n) carefully (it may shrink with n).
4. **Finite range.** For 0 ≤ n < N₀, compute a(n) exactly by Sturm sequences (or Descartes / Vincent–Collins–Akritas root isolation) on B_n with exact rational coefficients, counting roots in (−1, 1) and handling the endpoint zero at x = 1 for odd n. This must be exact, not floating-point root-finding.
5. **Cross-check.** Compute a(n) independently by a second exact method for n up to at least max(N₀, 200), and compare with the OEIS data.

## Step 0 (mandatory, brief)
Re-check https://oeis.org/A287271 and its history, and search arXiv, Google Scholar and GitHub for "A287271", and for "zeros of Bernoulli polynomials in (−1,1)" and similar phrasings. Also check whether the count of real zeros of B_n in an interval like (−1, 1) or [−1, 2] already follows directly from a published theorem (Delange, Dilcher, Veselov–Ward, or later work). If the target theorem is already proved, stop and report the exact reference and statement.

## Output requirements
**First line of the report**, exactly one of:
- `STATUS: PROVED for n ≥ <threshold>`
- `STATUS: PROVED for n ≥ N₀ = <value>, finite range <range> unverified`
- `STATUS: NOT PROVED — missing step: <one sentence>`
- `STATUS: ALREADY KNOWN — <reference>`

Label every claim with exactly one of:
- **(a)** fully proved here;
- **(b)** proved modulo a named published theorem (exact statement and reference);
- **(c)** heuristic or conjectural;
- **(d)** computational only (exact range, code, output).

Deliverables, in this order:
1. **Status and literature audit:** sources actually read, and how far (full text, statements only, or abstract).
2. **Exact statement:** the corrected theorem with the true threshold, and the table a(0..30) with the exceptions explained.
3. **Main proof**, LaTeX-ready, with every constant explicit: the bound on R_n, the choice of δ, the value of N₀, and the case analysis by n mod 4 near x = −1.
4. **Finite verification:** self-contained code (exact rational arithmetic; PARI/GP, Sage, Python with `fractions`/`sympy`, or similar), the exact range, and the output. Include an independent second method.
5. **Self-check:** the most fragile steps (especially near x = −1 and the passage between the analytic range and the computed range), how you verified each, and at least one deliberate attempt to break your own argument.
6. **Bonus (optional, only if the main theorem is fully done):** the analogous count on (−k, k) or [−1, 2] in general, or a Lean 4 / Mathlib formalization of the finite check or of the main lemma.

Files: write the report to `results/oeis-a287271/report.md`, and scripts and outputs under `results/oeis-a287271/computational/`.

Write in English, as a research report. Saying "not proved" is acceptable; saying "proved" falsely is not.
