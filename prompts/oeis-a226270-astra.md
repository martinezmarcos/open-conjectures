# Task: Prove Bala's conjectures for OEIS A226270 (Ocneanu's primitive permutations)

## Working constraints
- Work alone in a single thread. Do NOT spawn, delegate to, or call subagents, parallel workers, or other agents. Do all reading, reasoning and computation yourself.
- Rigor governs every claim. Be bold in what you *try* and exact in what you *claim*. A false "proof" is the worst possible outcome. A clearly labeled partial result with complete proofs is valuable.
- This problem has two layers. Layer 1 is making Ocneanu's definitions precise and computable. Layer 2 is proving the formulas. Do not skip Layer 1: a proof about a misread definition is worthless.

## The problem (https://oeis.org/A226270)
A226270(n) is the "number of primitive permutations with n buds and 3 red or blue elements", in the sense of
- A. Ocneanu, *On the inner structure of a permutation: bicolored partitions and Eulerians, trees and primitives*, arXiv:1304.1263 (2013).

Offset 0. Known terms, taken from Ocneanu's tables: **1, 7, 69, 843, 12081, 197127**.

The companion sequences count the same objects with more red or blue elements:
- **A226297** (4 elements): 1, 12, 159, 2388, 40221, 751032;
- **A226298** (5 elements): 1, 18, 309, 5628, 110781, 2361222;
- **A226299** (6 elements): 1, 25, 540, 11760, 268365, 6495345.

## Conjectures to prove (Peter Bala)
Let d(n) = (2n−1)!! (A001147), with d(0) = 1, and let A(x) = Σ a(n) xⁿ.

1. **Recurrence (Dec 2019).** For n ≥ 1, with a(0) = 1:
   a(n) = (1/3)·(n+1)·d(n+2) − Σ_{k=0}^{n−1} d(n+1−k)·a(k).
   It predicts the continuation 3595509, 72393003, 1594224801, 38123341767, 984142175589, …
2. **Stieltjes continued fraction (Jul 2022):**
   1 + 2x·A(x) = 1/(1 − 2x/(1 − 5x/(1 − 4x/(1 − 7x/(1 − 6x/(1 − 9x/(1 − 8x/(1 − …)))))))).
3. **Jacobi continued fraction (Jul 2022):**
   1 + 2x·A(x) = 1/(1 + 3x − 5x/(1 + 5x − 7x/(1 + 7x − 9x/(1 + 9x − 11x/(1 + 11x − …))))).
4. **Consequence (Jul 2022).** If the above hold, then 1 + x/(1 − 2x − 6x²·A(x)) is the g.f. of A000698: 1, 1, 2, 10, 74, 706, … These are indecomposable perfect matchings, or "Feynman numbers" (shellings of the n-cube divided by 2ⁿn!).

Related: A167872, with continued fraction 1/(1 − 3x/(1 − 4x/(1 − 5x/…))) and the recurrence a(n) = (2n−1)a(n−1) + 2Σ a(k−1)a(n−k); and A000698, with a(n) = (2n−1)!! − Σ_{k=1}^{n−1} (2k−1)!!·a(n−k).

Equivalent formal-power-series facts that may be easier to prove:
- the recurrence in 1 is a statement of the form "A(x) times the d-series equals an explicit series";
- 2 and 3 are equivalent to each other by the standard even/odd contraction of continued fractions;
- 1 and 2 should be checked to be mutually consistent as formal power series before any combinatorics is attempted.

## What to do

### Step 0 (mandatory, brief)
- Check https://oeis.org/A226270 and its history, and A226297–A226299, A000698, A167872.
- Search arXiv, Google Scholar and GitHub for any later proof or extension:
  - Ocneanu's later work;
  - papers citing arXiv:1304.1263;
  - Xu and Yang, arXiv:2403.04631, p. 6, which cites A226270. Read what they actually use or prove.
- If the conjectures are already proved, stop and report the exact reference.

### Step 1. Formal consistency (pure algebra, do it first)
- Prove, as identities of formal power series, that conjectures 1, 2, 3 and 4 are equivalent to one another, or state exactly which implications hold.
- Use standard tools: contraction of S-fractions into J-fractions; the known continued fractions for Σ (2n−1)!! xⁿ and for the A000698 g.f.; Riccati-type equations.
- This reduces the problem to proving **one** of them combinatorially.
- Label each implication (a) or (b).

### Step 2. Make Ocneanu's objects precise and computable
- Read arXiv:1304.1263 in full: families, the canonical tree decomposition, primitive permutations, "buds", and the red/blue (bicolored) elements.
- Write down self-contained, unambiguous definitions: what a primitive permutation is, what "n buds" means, and what "k red or blue elements" means.
- Implement a brute-force enumerator directly from those definitions.
- **Validation gate:** the enumerator must reproduce all six known terms of A226270 and the known terms of A226297–A226299. If it does not, your reading of the definitions is wrong; resolve this before going further.
- Then compute as many new terms as you can, ideally at least through n = 10. Compare them with Bala's predicted continuation.
- A mismatch is a disproof (label (d), with full certificate) and is a valuable result.

### Step 3. Prove it
Find a combinatorial or generating-function proof of one of the equivalent forms. Ideas, none mandatory:
- **Decomposition.** Ocneanu shows that every permutation decomposes canonically into a tree whose nodes are primitive permutations. Translate that decomposition into a functional equation linking the g.f. of all permutations (or of bicolored partitions, or matchings) to the g.f. of primitives. The d(n) = (2n−1)!! terms strongly suggest perfect matchings. Look for a bijection between Ocneanu's bicolored structures and perfect matchings or chord diagrams in which primitive corresponds to indecomposable or connected.
- **Continued fractions via Motzkin and Dyck paths.** The S-fraction weights 2, 5, 4, 7, 6, 9, 8, … can be read as Flajolet path weights. Find a weighted-path model of the primitive objects and match the weights.
- **Link to A000698 and A167872.** These count indecomposable and connected chord diagrams (Feynman diagrams), which have known decompositions (Arquès–Béraud, Touchard–Riordan, Nijenhuis–Wilf). Conjecture 4 says the primitives are the "3-colored" layer of that theory; make it precise.
- **Generalization.** If the method works, state and prove the analogous formula for k red/blue elements and check it against A226297–A226299. This would be a much stronger result.

### Partial results that count
- the formal equivalence of conjectures 1–4;
- precise definitions plus a validated enumerator and new terms;
- a proof of the recurrence for a subclass, or a bijective proof of one of the continued fractions;
- a disproof with a certified counterexample.

## Rules for exploration
- Begin with a short section "Ideas considered": at least four genuinely different approaches, one paragraph each, with an honest estimate of each one's promise. Pursue the best one or two in depth, and keep failed attempts with the reason they failed.
- Every computational claim must give the exact range, the code and the output.

## Output requirements
**First line of the report**, exactly one of:
- `STATUS: PROVED — <which conjectures>`
- `STATUS: PARTIAL — <what is proved>; missing: <one sentence>`
- `STATUS: FALSE — <first mismatching term and value>`
- `STATUS: NOT PROVED — main obstacle: <one sentence>`
- `STATUS: ALREADY KNOWN — <reference>`

Label every claim with exactly one of:
- **(a)** fully proved here;
- **(b)** proved modulo a named published theorem (exact statement and reference);
- **(c)** heuristic or conjectural;
- **(d)** computational only (exact range, code, output).

Deliverables, in this order:
1. **Status and literature audit:** sources actually read, and how far (full text, statements only, or abstract).
2. **Precise definitions** of Ocneanu's objects, with worked small examples (n = 0, 1, 2) showing why a(1) = 7 and a(2) = 69.
3. **Formal equivalences** among conjectures 1–4 (Step 1).
4. **Enumerator:** code, validation against all known terms of A226270 and A226297–A226299, and new terms.
5. **Main results:** precisely stated, with complete LaTeX-ready proofs for everything labeled (a) or (b).
6. **Self-check:** the most fragile steps, especially the reading of the definitions, and at least one deliberate attempt to break your own argument.
7. **If not fully proved:** the precise missing lemma, with evidence.

Files: write the report to `results/oeis-a226270/report.md`, and scripts and outputs under `results/oeis-a226270/computational/`.

Write in English, as a research report. Saying "not proved" is acceptable; saying "proved" falsely is not.
