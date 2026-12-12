# Task: Close Erdős Problem #892, starting with Q3 (round 2)

## Working constraints
- Work alone in a single thread. Do NOT spawn, delegate to, or call subagents, parallel workers, or other agents.
- Rigor over ambition. A false "solved" claim is the worst possible outcome. A precise, proved partial result with an exact missing lemma is acceptable; a vague or reformulated "solution" is not.

## The problem (erdosproblems.com/892; [Er80, p.101], [Er98], [ESS68], [ESS70, p.41])
A set of positive integers is *primitive* if no element divides another.

- **Q3 (primary target of this round).** Let n_1 < n_2 < … be positive integers. Find a necessary and sufficient condition on (n_i) for the existence of a primitive A and c > 0 with |A ∩ [1, 2^{n_i}]| ≥ c·2^{n_i} for all i.
- **Q1.** For an increasing sequence b_1 < b_2 < …, find a necessary and sufficient condition for a primitive a_1 < a_2 < … with a_n ≤ C·b_n for some constant C.
- **Q2.** Same as Q1 under the hypothesis that gcd(b_i, b_j) = b_k has no solution with b_i, b_j incomparable (neither divides the other).

## What counts as closing a question
A theorem of the form "property holds ⇔ Φ(n_i)" (resp. Φ(b_n)), fully proved in both directions, where Φ is **explicit**:
- Φ is built from the input sequence using finitely many quantifiers over integers or reals, finite sums, limits, lim sup / lim inf, and explicit elementary or classical arithmetic functions (logarithms, counts of n_i in windows, divisor-type densities with closed-form or standard asymptotics).
- Existential constants are allowed and expected: "∃ c > 0 ∀ t: …" is fine.
- For every fixed finite input, the inner condition must be decidable by a computation whose size is polynomial in the numbers n_i themselves (not in 2^{n_i}).

**Explicitly NOT acceptable** (round 1 produced one of these; do not repeat it):
- Any condition that quantifies over, optimizes over, integrates over, or computes the volume of sets, fractional points, LP solutions, or polytopes whose dimension grows with 2^{n_i}. This includes König/compactness restatements, LP or flow feasibility, energy relaxations, and integral or moment encodings of the same.
- Impossibility theorems that exclude only classes not containing "∃c"-type criteria. Such a theorem does not close the question.
- Answers for special subclasses presented as the general answer.

If you resolve Q3 but not Q1, that is a valid and valuable outcome: say so plainly.

## Established input (round 1, independently spot-checked; you may use these, but re-verify any step you rely on)
1. **Lemma W (window bound).** For every ε > 0 there is K_ε such that for every primitive A and all 1 ≤ X < Y: Σ_{a∈A, X<a≤Y} 1/a ≤ ε·log(Y/X) + K_ε. Proof: factor a = r·m with r P-smooth; for fixed m the r's form an antichain; under the product measure ρ/r antichains have mass η_P → 0 (Sperner/LYM on the fair-coin coordinates). Check priority against Behrend 1935, ESS 1967 and Erdős–Sárközy–Szemerédi on logarithmic density before calling it new.
2. **Necessary conditions for Q3.** Σ 1/n_i < ∞. And by Lemma W, if for some c the exponents contain arbitrarily long arithmetic runs {t, t+j, …, t+(m−1)j} with m ≫_{j} 1 for every j, Q3 fails. In particular arbitrarily long runs of consecutive exponents kill Q3.
3. **Sufficient condition for Q3 (via Ford 2008, Annals 168, Thm 1(v)).** With δ = 1 − (1+log log 2)/log 2 and w(t) = t^{−δ}(log 2t)^{−3/2}: if lim_{J→∞} sup_{i>J} Σ_{J≤j<i} w(min(n_j, n_i − n_j)) = 0, then Q3 holds.
4. **Repair lemma.** If T has T(2^{n_i}) ≥ c·2^{n_i} and Σ over divisibility-pair deletions of 1/a is finite, deleting all elements with a smaller divisor in T loses only o(x), so a primitive set with the same density profile exists.
5. **Sparse repetition.** Any fixed finite pattern of exponents, repeated at sufficiently sparse starts, is feasible for Q1 and Q3.
6. **Q3 in the smooth case** and the Martin–Pomerance (2011) threshold for smooth b_n are known; any criterion must reproduce them.

## The gap to close
Necessary (2) and sufficient (3) are far apart:
- (2) only forbids long runs at bounded spacing and requires Σ 1/n_i < ∞.
- (3) uses only interval-type blocks (whole dyadic intervals) and Ford's exponent δ ≈ 0.086, which is surely not the truth when the blocks are chosen cleverly.

The true criterion must measure how much "dense demand" the exponents place inside windows at the multiplicative scale where divisibility conflicts are unavoidable. Lemma W suggests windows in log-scale, i.e. exponents in [t, λt]. Find the exact quantity.

## Suggested lines of attack (not exhaustive)
1. **Sharpen the necessary side.** Lemma W is a uniform bound with an unspecified ε-dependence. Prove a quantitative version: Σ_{A∩(X,Y]} 1/a ≤ F(X, Y) with explicit F, e.g. ≍ log(Y/X)/√(log log Y) when Y ≥ X^{1+η}, in the style of Behrend/ESS, uniformly in X. Translate it into an explicit necessary condition on the counts #{i : n_i ∈ [t, λt]}.
2. **Sharpen the sufficient side.** Replace whole dyadic intervals by structured dense blocks, e.g. integers in (2^{n−1}, 2^n] with Ω(a) or ω(a) in a window of width ≍ √(log n) around log n, or restricted to primes in chosen ranges, in the style of Martin–Pomerance and Erdős's Ω-level constructions. Compute exactly which pairs of scales (n, m) can coexist with negligible conflict, and how many scales can share one multiplicative window.
3. **Match the two.** Aim for a statement of the form: Q3 ⇔ ∃ c > 0 such that Ψ_c(t) := (an explicit weighted count of exponents in [t, λ(t)·t]) stays below an explicit threshold for all large t, together with Σ 1/n_i < ∞ if that is not already implied. Test every candidate Ψ against (a) sparse spikes, (b) long arithmetic runs, (c) geometric sequences n_i = ⌊θ^i⌋, (d) n_i = i^p for several p, and (e) the smooth Martin–Pomerance boundary.
4. **Q1 from Q3.** Once Q3 is settled, reduce Q1 to a weighted, multi-density version of Q3 (the density demanded at scale 2^s is D(2^s)/2^s for an arbitrary profile, not just c or 0). State and prove the corresponding criterion, or the exact obstruction.
5. **Q2.** Only after Q3 and Q1. Test the missing lemma from round 1 against the structure the Q1 criterion predicts.

## Step 0 (mandatory, brief)
Re-check https://www.erdosproblems.com/892 (statement, comments, proof-claims, history) and github.com/teorth/erdosproblems for any change since 11 Dec 2026. If Q3 or Q1 has been resolved, stop and report the reference.

## Output requirements
**First line of the report**, exactly one of:
- `STATUS: Q3 RESOLVED` / `STATUS: Q1 RESOLVED` / `STATUS: Q1, Q2, Q3 RESOLVED`
- `STATUS: NOT RESOLVED — strongest result: <one sentence>`

Claim RESOLVED only if the main theorem and every lemma it depends on are labeled (a) or (b) and Φ meets the explicitness definition above. Then add one line on why Φ is not a restatement of the kind excluded.

Label every claim with exactly one of:
- **(a)** fully proved here;
- **(b)** proved modulo a named published theorem (exact statement and reference);
- **(c)** heuristic or conjectural;
- **(d)** computational only (exact range, code, output).

Deliverables:
1. Main theorem, stated precisely, with complete LaTeX-ready proofs of both directions.
2. Consistency checks: recover Erdős 1935, ESS 1967, Martin–Pomerance in the smooth case, and all results 1–5 above as corollaries or compatible special cases.
3. Adversarial self-check: for each direction, the most fragile step and at least two attempted counterexamples to the final criterion, with the explicit computation showing why each fails.
4. If not resolved: the precise missing lemma as a formal conjecture, the exact point where the proof breaks, and the evidence for and against.
5. Priority notes for every new lemma.

Write in English, concisely, as a research report. Do not overstate. Saying "not resolved" is acceptable; saying "resolved" falsely is not.
