# Task: Adversarial review of a claimed proof of Hoft's conjecture (OEIS A193574)

## Working constraints
- Work alone in a single thread. Do NOT spawn, delegate to, or call subagents, parallel workers, or other agents. Do all reading, reasoning and computation yourself.
- **Your role is to break the proof, not to confirm it.** Assume there is an error and try hard to find it. A confirmed error is the most valuable outcome. Agreement is only worth something if you earn it by failing to break every step.
- Do not rewrite the proof in your own words and then check your version. Check the text as written, line by line.

## The problem (https://oeis.org/A193574)
For n ≥ 2, let a(n) be the smallest divisor of σ(n) that does not divide n. It is well defined because σ(n) > n.

Hartmut F. W. Hoft, OEIS comment (4), May 2017: **"Conjecture: a(n) > n implies a(n) = sigma(n); tested through n = 20000000."**

## The claimed proof
The proof is in `results/oeis-a193574-sigma-divisor/`:
- `PROOF.md` is the proof in Markdown;
- `paper/sigma-divisor-en.tex` is the same proof as a paper;
- `verification/check.cjs` is the check for n ≤ 10⁷.

Read `PROOF.md` and the `.tex` file in full. In outline:

1. **Lemma 1.** If a(n) > n, then a(n) is prime. If a = uv with u, v > 1 coprime, both divide n, so a | n. If a = q^k with k ≥ 2, then n = q^(k−1)·r with r < q, and q^k | σ(r) ≤ r(r+1)/2 < q².
2. **Lemma 2.** σ(n)/n < ∏_{q|n} q/(q−1) ≤ f(ω(n)), where f(k) = ∏_{i≤k} pᵢ/(pᵢ−1) over the first k primes.
3. **Lemma 3.** ω(n) ≤ Ω(σ(n)).
4. **Lemma 4.** f(j+1) ≤ 2^j for j ≥ 2.
5. **Main step.** Write σ(n) = m·p with p = a(n). Then m < σ(n)/n < f(ω(n)) ≤ f(Ω(m)+1).
   - If Ω(m) ≥ 2, the inequality fails by Lemma 4.
   - If m is a prime ≥ 3, it fails because f(2) = 3.
   - If m = 2, a separate argument applies: for n = q^e, σ(n)/n < 2; for ω(n) = 2, 2p cannot be a product of two factors ≥ 3.
   - Hence m = 1.
6. **Corollary.** a(n) > n ⇔ σ(n) is prime ⇔ n = 2 or n = p^(2k) with 2k+1 prime and σ(p^(2k)) prime.

## What to do

### Step 0 (mandatory, brief)
Re-check https://oeis.org/A193574 and its history, and search arXiv, Google Scholar, MathOverflow, Math StackExchange and GitHub for a proof of this conjecture or of an equivalent statement. Equivalent statements include: "smallest divisor of sigma(n) not dividing n", and "if the least divisor of σ(n) not dividing n exceeds n then σ(n) is prime". If the conjecture was proved before 12 Dec 2026, report the exact reference. That is a priority issue, not an error in the proof.

### Step 1. Line-by-line audit
For every lemma and every case of the main step:
- state exactly what is used, including every inequality, strict or non-strict, and every implicit hypothesis (n ≥ 2, p odd, m ≥ 1, …);
- check that each inequality points the right way and is strict where strictness is needed;
- check that the case split in the main step is exhaustive over all m ≥ 1: Ω(m) ≥ 2, m an odd prime, m = 2, m = 1. Check in particular m = 4 and m = 2·(odd prime);
- check Lemma 1's prime-power case carefully: the claim r < q, the congruence σ(q^(k−1)) ≡ 1 (mod q), the step q^k | σ(r), and the bound σ(r) ≤ r(r+1)/2, including r = 1 and q = 2;
- check Lemma 3: is σ(q^e) ≥ 3 for every prime power q^e with e ≥ 1?
- check that Ω(σ(n)) = Ω(m) + 1 really follows from σ(n) = m·p with p prime, whether or not p divides m.

### Step 2. Attack with computation
Write your own code. Do not reuse `check.cjs`.
- Compute a(n) independently up to at least 10⁸, or as far as is feasible, and test the theorem and both equivalences of the corollary.
- **Stress the inequalities, not just the conclusion.** For every n ≤ 10⁷ with a(n) > n and every m dividing σ(n)/a(n), verify numerically m < σ(n)/n < f(ω(n)) ≤ f(Ω(m)+1). Also report the smallest gap between σ(n)/n and m among the n where a(n) exceeds some threshold, for example a(n) > n/2. This shows how much room the argument has.
- Run a near-miss search. List the n ≤ 10⁷ where a(n) is large relative to n (say a(n) > n/10) but a(n) ≠ σ(n), and explain why the proof does not apply to them. Check that they do not reveal a gap in the reasoning.
- Check Lemma 4 exactly for j ≤ 1000.

### Step 3. Attack the logic directly
Try to construct a counterexample from the structure of the proof. Suppose a(n) = p > n with σ(n) = m·p and m ≥ 2. Which constraints on n follow? Can you find, even heuristically or for very large n, a configuration that satisfies all of them? If not, explain precisely which inequality rules it out and why the argument is uniform in n.

### Step 4. Check the corollary and the remarks
Check the claim that the values a(n) > n are exactly the primes σ(p^(2k)) with 2k+1 prime, plus a(2) = 3. Check also the listed values n ≤ 10⁴ (2, 4, 9, 16, 25, 64, 289, 729, 1681, 2401, 3481, 4096, 5041, 7921) and the count of 69 values up to 10⁷.

## Output requirements
**First line of the report**, exactly one of:
- `VERDICT: CORRECT — no errors found`
- `VERDICT: CORRECT WITH MINOR ISSUES — <one sentence>`
- `VERDICT: GAP — <the step and why it fails>`
- `VERDICT: FALSE — counterexample n = <value>`
- `VERDICT: ALREADY KNOWN — <reference>`

Then:
1. **Priority audit:** sources actually read, and how far.
2. **Step-by-step audit table:** one row per lemma and per case, with what is claimed, what is used, and your verdict (OK, minor issue, or gap) with a reason.
3. **Errors and fixes:** for each issue found, the exact location (file and line or equation), why it is wrong, and a corrected argument if one exists.
4. **Computation:** your code, the exact ranges, the outputs, the near-miss list and the slack statistics.
5. **Assessment:** is the result publishable as a short note, or is it trivial or folklore? Name the closest prior work you found.

Write the report to `results/oeis-a193574-sigma-divisor/REVIEW.md`, and code and outputs under `results/oeis-a193574-sigma-divisor/review/`. Do not modify `PROOF.md`, the paper or the existing verification files.

Write in English. Be adversarial in method and exact in claims. "I could not break it" is an acceptable verdict only after every step above has been carried out.
