# Task: Prove Karttunen's fixed-point conjecture for OEIS A243071

## Working constraints
- Work alone in a single thread. Do NOT spawn, delegate to, or call subagents, parallel workers, or other agents. Do all reading, reasoning and computation yourself.
- Rigor governs every claim. Be bold in what you *try* and exact in what you *claim*. A clearly labeled partial result with a complete proof is valuable. A false "proof" is the worst possible outcome.
- If the full conjecture resists, the goal is the strongest fully proved partial result plus a precise statement of the missing step.

## The problem (https://oeis.org/A243071)
A243071 is a permutation of the nonnegative integers, defined on n ≥ 1 by
- a(1) = 0, a(2) = 1,
- a(2n) = 2·a(n),
- a(2n+1) = 1 + 2·a(A064989(2n+1)).

Here A064989 is the multiplicative "prime shift down": p_k ↦ p_{k−1} for k ≥ 2, and 2 ↦ 1, where p_1 = 2, p_2 = 3, p_3 = 5, … The inverse permutation is A163511. Known: a(p_k) = 2^k − 1, and a(n) = A054429(A156552(n)) for n ≥ 2.

**Conjecture (Antti Karttunen, Nov 30 2026):** a(n) = n if and only if n = 3·2^k for some k ≥ 0; that is, A007283 lists the fixed points.

## What is already established (verify before you use it)
1. **Reduction to odd n.** a(2^j·m) = 2^j·a(m) for odd m > 1, and a(2^j) = 2^(j−1). So the even fixed points are exactly 2^j times the odd fixed points, and powers of 2 are never fixed. It suffices to prove that **n = 3 is the only odd fixed point**.
2. **Closed form for odd n.** Let n = ∏_{k=2}^{K} p_k^{e_k} be odd, with e_K ≥ 1, so p_K is the largest prime factor. Unrolling the recursion gives
   a(n) = 1 + 2^{1+e_2}·(1 + 2^{1+e_3}·(1 + … ·(1 + 2^{e_K})…)).
   Hence a(n) has exactly K one-bits. Their positions are c_0 = 0 and c_j = c_{j−1} + 1 + e_{j+1} for 1 ≤ j ≤ K−2, and the top bit is at c_{K−1} = c_{K−2} + e_K. The bit length of a(n) is K − 1 + Ω(n). Check this against the definition, e.g. a(9) = 5, a(15) = 13, a(25) = 11.
3. **The fixed-point equation is "self-describing".** An odd n > 1 is a fixed point iff all of the following hold:
   - popcount(n) = K = π(gpf(n));
   - the gaps between consecutive one-bits of n, read from the least significant bit, are 1 + v_3(n), 1 + v_5(n), …, 1 + v_{p_{K−1}}(n);
   - the final gap is v_{p_K}(n).
   In particular v_2(n − 1) = 1 + v_3(n) when K ≥ 3.
4. **Size constraint.** Comparing log₂ n = Σ e_k log₂ p_k with the bit length gives
   Σ_{k=2}^{K} e_k·(log₂ p_k − 1) ∈ [K − 2, K − 1).
   Infinitely many exponent vectors satisfy it, so size alone does not finish the proof.
5. **Computation.** An exact search over all odd n ≤ 10⁸ finds only the fixed point n = 3. It used the closed form and the popcount filter, and was cross-checked against the recursive definition for small n. Re-verify independently.

## Status (as of 12 Dec 2026)
No proof was found on the OEIS page, in the Left to Solve registry or on GitHub; GitHub has only programs that compute the sequence. The conjecture is 12 days old. It is listed in the Left to Solve catalogue, so others may be working on it.

## What we want

### Step 0 (mandatory, brief)
Re-check https://oeis.org/A243071 and its history, the related entries (A163511, A156552, A054429, A064989, A007283, A245611, A253566, A334859), and GitHub and arXiv for a proof. If it is already proved, stop and report the reference.

### Ideas to consider (none mandatory)
- **Congruence obstructions.** The low bits of n are determined by e_2, e_3, …, so n is fixed modulo high powers of 2. Combine this with the condition that p_k divides n exactly e_k times. Look for an obstruction modulo 3, 5, 8 or 16, or via Legendre or Jacobi symbols. Start with the cases e_2 = 0 (then n ≡ 3 mod 4 and 3 ∤ n) and e_2 ≥ 1 (then n ≡ 1 mod 4 and 3 | n).
- **Top-bits / Diophantine view.** With L the bit length of n,
  n / 2^{L−1} = 1 + 2^{−e_K} + 2^{−e_K−1−e_{K−1}} + …,
  so the fractional part of Σ e_k log₂ p_k is determined by the exponents read from the top. Can the top bits and the bottom bits both be satisfied?
- **Use the inverse permutation.** A fixed point of a is a fixed point of A163511. Its recursive definition may make the obstruction easier to see.
- **An ordering or monotonicity argument.** Compare a(n) with n along the recursion, using a potential function that changes in a controlled way under the prime shift, to show a(n) ≠ n for odd n ≠ 3.
- **Structural induction** on K or on Ω(n).
- **Partial results**, if the full statement resists. Prove the conjecture for natural subclasses and push them as far as possible:
  - ω(n) ≤ 2 or 3;
  - n squarefree;
  - all e_k ≤ 1, or bounded exponents;
  - K ≤ K₀ for an explicit K₀, by combining the size constraint with a finite exact search;
  - e_K = 1;
  - n with v_3(n) = 0.
  Each fully proved subclass counts.

### Rules for exploration
- Begin with a short section "Ideas considered": at least four genuinely different approaches, one paragraph each, with an honest estimate of each one's promise. Then pursue the best one or two in depth. Keep failed attempts in the report, with the reason they failed.
- Every computational claim must give the exact range, the code and the output. Do not extrapolate from computation to a theorem.

## Output requirements
**First line of the report**, exactly one of:
- `STATUS: PROVED`
- `STATUS: PARTIAL — proved for <classes>; missing: <one sentence>`
- `STATUS: NOT PROVED — main obstacle: <one sentence>`
- `STATUS: FALSE — counterexample n = <value>`
- `STATUS: ALREADY KNOWN — <reference>`

Label every claim with exactly one of:
- **(a)** fully proved here;
- **(b)** proved modulo a named published theorem (exact statement and reference);
- **(c)** heuristic or conjectural;
- **(d)** computational only (exact range, code, output).

Deliverables, in this order:
1. **Status and literature audit:** sources actually read, and how far.
2. **Verification of facts 1–5 above:** flag any error you find.
3. **Ideas considered:** approaches, assessed promise, and which you pursued.
4. **Main results:** precisely stated, with complete LaTeX-ready proofs for everything labeled (a) or (b).
5. **Computation:**
   - an independent search for odd fixed points, as far as is feasible (target 10⁹ or beyond, using the popcount and size filters);
   - any finite verification a proof needs, with code and outputs.
6. **Self-check:** the most fragile steps and at least one deliberate attempt to break your own argument.
7. **If not fully proved:** the precise missing lemma as a formal conjecture, with evidence for and against it.

Files: write the report to `results/oeis-a243071/report.md`, and scripts and outputs under `results/oeis-a243071/computational/`.

Write in English, as a research report. Saying "not proved" is acceptable; saying "proved" falsely is not.
