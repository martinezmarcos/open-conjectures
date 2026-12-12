# Task: Erdős Problem #892, round 4. Verify Theorem 2 of `prime-cuts.md` adversarially and turn it into a publishable paper

## Working constraints
- Work alone in a single thread. Do NOT spawn, delegate to, or call subagents, parallel workers, or other agents.
- **This round is verification and exposition, not creation.** Do not propose new invariants or conjectures. The only goal is one result, Theorem 2 of `results/erdos892/prime-cuts.md` (§3.4), either proved correct in a complete, self-contained, publishable form or shown to be wrong.
- **Treat the round 3 proof as a claim by an untrusted author.** It was self-checked only. Your first job is to try to break it. If a step fails, say so plainly, give the exact location and a counterexample or the missing estimate, and repair it if you can. A correct "the theorem is false / unproven as stated" is a far better outcome than a paper with a gap.
- A false theorem in a published paper is the worst possible outcome. Weaken the statement rather than keep a step you cannot prove.

## The problem
A set of positive integers is *primitive* if no element divides another. For E ⊂ ℕ write P(E) for: there exist a primitive A and c > 0 with |A ∩ [1, 2^n]| ≥ c·2^n for all n ∈ E. Erdős Problem #892 (Q3) asks for a necessary and sufficient condition on E for P(E) (erdosproblems.com/892; [Er80, p.101], [Er98], [ESS68], [ESS70, p.41]).

## What is to be verified
Read first: `results/erdos892/prime-cuts.md` (all of it, especially §3.3, §3.4, and §4 "Two deterministic comparisons"), then `reflected-peaks.md` (Theorem 3 and §7) and `prescribed-scales-round2.md` (the window obstruction). The claim, in round 3's notation:

- The nested family (14): arms T_i − V_r, r ∈ [i, 2i], where V_r consists of short arithmetic runs (length about w = P·e^{−aR(H)/2}, step D = e^{bR(H)/2}) repeated once per period P = √H, with a = A·z_r, b = B·z_r.
- **(i)** For z_r = 1, P(E) fails for every A, B > 0.
- **(ii)** For z_r = √(2 log r), P(E) holds if and only if Q(A,B) ≥ 1, where Q(A,B) = √(2(A²+B²)) if A > B and A + B if A ≤ B. This includes the critical case Q = 1.
- **(iii)** In both regimes E satisfies the window bound N_E(X) ≤ X·exp(−η√(log X)·log log X) and the two capped-cell tests of `reflected-peaks.md` Theorem 3. Hence those conditions together do not imply P(E).

## Step 0 (brief)
Re-check https://www.erdosproblems.com/892 (statement, comments, proof claims, history) and github.com/teorth/erdosproblems for changes since 11 Dec 2026. Record the exact date you actually observed. (Round 3 reported a "12 December 2026" snapshot; confirm or correct that.) Also search the literature (arXiv, MathSciNet-visible sources, the ESS papers, Davis's prescribed-scales report) for any prior construction showing that window/density-type conditions do not characterize P(E). If you find one, report it and reassess novelty before writing the paper.

## Phase 1: adversarial verification
Check each item below line by line. For each one write a verdict: **correct**, **correct after repair** (give the repair), or **broken** (give the failure). Re-derive the constants yourself; do not copy them.

1. **Parameters of (14).** Check that the construction is well defined for all large r and both choices of z_r: w ≥ D, P − w > D, that the arms for r ∈ [i, 2i] are disjoint and lie where claimed, that the groups for different i do not interact (T_i = H_{2i}^8), and that E is infinite.
2. **Lower obstruction (Q < 1, and every A, B when z_r = 1).** Ideally prove the non-existence **directly** for this family. Use the first-moment/second-moment transfer argument specialized to two prime bands, without going through the general tree invariant of Theorem 1. If a direct proof works, the paper does not need Theorem 1 and its many ad hoc constants. If you must use Theorem 1, then Theorem 1 itself (§3.2) becomes part of what you verify, including the prime estimate (4), the pricing bound (7)–(8), the second moment (9), and the counting/grouping step after (10).
3. **The mass table (16)** and the choice of k₁, k₂ bands; the energy calculation Σe_i ≤ Q²z_r² + O(1 + z_r); and the conclusion "the sum is ≥ i^{1−Q²−o(1)}".
4. **The Gaussian model (12)–(13).** Verify the concave-majorant formula, both bounds in (12), and the two-deadline formula (13). Check whether the exact positive/negative threshold at Q = 1 really requires the lower bound in (12) with its polynomial factor, and whether that factor is harmless at equality.
5. **The upper-set certificate (17).** This is the heart of the positive direction. Check that F_S is an increasing (upward-closed under multiples) event, the count of unit log intervals O(P·w·L²), the use of (4) with the stated weights, and the supporting-line inequality x·X₁ + y·X₂ ≥ x² + y² + 2x on the region X₁ ≥ a+2, X₁+X₂ ≥ a+b+2. Check both cases A > B and A ≤ B. Check the claim that the sum over the i+1 source levels is o(1) at Q = 1.
6. **Positive source mass.** The joint central limit theorem for the two centered band counts on odd integers in I_m, by the method of moments. Check uniformity in m, the truncation at 2^{H/4}, and that the limit variances are each 1/2.
7. **Completing the construction.** Check the chaining/regularity bound sup|Z_d(x)| ≤ C'√L, the same-arm conflict bound (distance s ≥ D), the cross-group conflict bound, and that a positive fraction of each shell survives uniformly. Check that the deletions do not depend on the order in which shells are processed in a way that breaks primitivity.
8. **(iii) The old tests pass.** State the window bound and both capped-cell tests exactly as in `reflected-peaks.md` Theorem 3. Then verify the argument in §3.4 "Why the previous necessary conditions miss (14)", including the separated-witness variant.
9. **Rounding and floors.** Floors and ceilings in w, D, P, the band widths, and the e_i. List every place where "for large r" is used and make sure the needed threshold exists.

**Priority rule.** The z_r = 1 case of (i) together with (iii) already gives the counterexample: E fails P(E) but passes all three old tests. Verify this core first and completely. The exact threshold (ii), and especially its positive direction, is the harder second result. If (ii) cannot be fully verified, the paper should prove (i) + (iii) and state (ii) only as far as it is proved, for example the negative direction for Q < 1 plus positive for Q > 1 if the critical case fails.

## Phase 2: computation (only if it tests something nontrivial)
Finite computations cannot validate asymptotic prime estimates; do not pretend they do. Useful checks:
- Exact arithmetic of the parameters of (14) for the first few admissible r, confirming the inequalities of item 1 hold from an explicit r₀ onward (or giving that r₀).
- An independent numerical check of (12)–(13): compute the least squared shift by quadratic programming for random deadline lists and compare with the concave-majorant formula. Also do a Monte Carlo estimate of the event probability against the bounds in (12).
- If useful, a direct check of the capped-cell counts of (iii) on explicit truncations of E.

Put scripts in `results/erdos892/computational/scripts/` and outputs in `results/erdos892/computational/results/`. Record the exact command, runtime environment and range.

## Phase 3: the paper
Only if Phase 1 ends with a theorem you are confident in. Write a self-contained research paper presenting the verified result. The paper must not rely on the unpublished round reports.

- **Statement first.** Define P(E), N_E, the window bound and the capped-cell conditions from scratch in the paper. Do not call them "the round 2 tests" or anything that refers to the reports. Frame the main theorem in terms a referee will care about, roughly: *there is an explicit E that satisfies the natural density/window/capped-cell necessary conditions, yet admits no primitive set with positive lower density along 2^E; moreover, for a one-parameter deformation the existence of such a set has a sharp threshold Q(A,B) = 1, and the threshold depends on the order in which the nested scales lose density.* Adjust it to exactly what is proved.
- **Prove the necessary conditions** you compare against (or cite them precisely to published work). If a condition is necessary only by an argument from the reports, either include a complete proof or present it as "a condition one might hope suffices" and do not claim it is necessary.
- Use the simplest proof available. If a direct two-band argument replaces the general tree invariant, use it. Move the Gaussian model to a short section that explains the threshold.
- State every published theorem you use with an exact reference: prime number theorem, Mertens, the Hall–Tenenbaum/Shiu-type bound used for (4) (or prove (4) in an appendix), the moment method and the continuity theorem.
- Include a short related-work section: ESS, Erdős's original question, the erdosproblems.com page, Davis's prescribed-scales report, and anything found in Step 0. Make no priority claim you have not checked.
- **Format.** LaTeX, `article` class, same preamble style as `results/three-body-certified-orbits/paper/orbits-en.tex`. Author: **Marcos Martinez Jaime**, "Independent researcher" (Spanish: "Investigador independiente"); no affiliation. Date December 2026, "Preprint, not peer reviewed". Write it in **English and Spanish**: `results/erdos892/paper/nested-clusters-en.tex` and `nested-clusters-es.tex`, both compiled to PDF if a TeX installation is available. If none is available, say so; do not fake the PDFs.
- Keep it short: one main theorem, full proofs, roughly 15–25 pages. No conjectures beyond at most one clearly labeled open question at the end.

## Output requirements
Write a verification report to `results/erdos892/theorem2-verification.md`. **Its first line** is exactly one of:
- `STATUS: THEOREM 2 VERIFIED — paper written`
- `STATUS: THEOREM 2 PARTIALLY VERIFIED — paper written for: <exact statement proved>`
- `STATUS: THEOREM 2 BROKEN — <one sentence: where and why>`

Then, in order:
1. Step 0 findings (date observed, literature found).
2. The Phase 1 table: item, verdict, and a one-line note, followed by the detailed check of each item. Every repair must be given in full.
3. Errors found in `prime-cuts.md` outside Theorem 2, if you came across any.
4. Computation (code, exact range, output).
5. What the paper proves, exactly, and what was dropped relative to round 3's claims, with the reason.
6. What a human referee should check first: the three steps you consider most fragile.

Label every claim in the report with exactly one of: **(a)** fully proved here; **(b)** proved modulo a named published theorem (exact statement and reference); **(c)** heuristic or conjectural; **(d)** computational only (exact range, code, output). The paper itself must contain only (a) and (b) material, apart from the single open question.

Write in English. Be exact. Saying "broken" or "partially verified" is acceptable; saying "verified" falsely is not.
