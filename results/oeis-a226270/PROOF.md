# Primitive permutations of Ocneanu: proof of Bala's conjectures (OEIS A226270)

**Status: proved.** This covers all four conjectures of P. Bala recorded in A226270 (the recurrence, the S-fraction, the J-fraction and the A000698 identity). It also covers a closed convolution formula for every number k ≥ 2 of active (red or blue) elements, which settles the companion sequences A226297, A226298 and A226299 at the same time.

The proof was first found by the agent Astra (see [astra-report.md](astra-report.md)). The version below follows Astra's argument with one change: the key counting lemma is proved here by a direct backward induction on states, in place of Astra's partial-matching bijection. Everything was rechecked independently (see [verification/](verification/)).

## 1. Objects

Words have distinct letters. A word is compared up to standardization, which replaces its letters by their ranks.

A **family** is a word
r₁ r₂ ⋯ r_p b_q ⋯ b₂ b₁ with b₁ < ⋯ < b_q < r₁ < ⋯ < r_p and p, q ≥ 1.

The letters r_i are the **reds** and the b_j are the **blues**. Equivalently, a word of length ≥ 2 is a family if:
- it increases up to its maximum;
- it strictly decreases after the maximum, and the maximum is not the last letter;
- every letter after the maximum is smaller than the first letter.

**Primitive permutations (Ocneanu, arXiv:1304.1263, pp. 26–27, Theorem 7.4).** Start from the word 21, with both letters *active*. At length t, choose an active letter m, called the *friend*, and insert t+1 immediately before m in the full word. Then apply the test inside the active subword with t+1 inserted before m:
- if that subword is still a family, t+1 becomes active (**growth**);
- otherwise the adjacent pair (t+1, m) is frozen as a **bud**, and m stops being active (**exit**). Neither letter of a bud is ever used again.

A word obtained this way with n buds and k active letters has length 2n + k. Write (p, q) for the red and blue counts of its active family, so p + q = k.

**Histories are unique.** Deleting the largest letter gives the previous word, and in that word the right neighbour of the deleted letter is the friend. So the sequence of words, and hence the choice of friend at every step, is determined by the final word. The growth or exit decisions then follow by replaying forward. Different histories therefore give different words, and counting words is the same as counting histories.

**Local test.** Inserting the new maximum M before m inside the active family r₁⋯r_p b_q⋯b₁:
- *before b_q* (the largest blue) gives r₁⋯r_p M b_q⋯b₁, a family. This is growth, (p, q) → (p+1, q).
- *before r₁ when p = 1* gives M r₁ b_q⋯b₁, a family. This is growth, (1, q) → (1, q+1): the old red becomes the largest blue.
- *before b_j with j < q* puts M after the descent b_{j+1}, so the subword is not a family. This is an exit, (p, q) → (p, q−1). There are q − 1 such choices.
- *before r_i when p ≥ 2*: if i < p, M is followed by the rise r_i < r_{i+1}; if i = p, the new blue r_p exceeds the first red r₁. Either way it is not a family. This is an exit, (p, q) → (p−1, q). There are p such choices.

After an exit the remaining active subword is still a family with p, q ≥ 1.

For k ≥ 2, n ≥ 0 and a fixed split 1 ≤ p < k, let P_{k,n}(p) be the number of primitive words with n buds and active split (p, k−p). The OEIS rows are:
- A167872 for k = 2;
- A226270 for k = 3;
- A226297, A226298 and A226299 for k = 4, 5 and 6, each tabulated for one split.

## 2. The counting lemma

Record a history by its step sequence s ∈ {U, D}*: U for growth, D for exit. The active size starts at h = 2 after the initial word, U raises it by 1, D lowers it by 1, and it never drops below 2. Define the weight

W(s) = ∏ over the D-steps of s of (the active size just before that step).

**Lemma 1.** For every step sequence s and every final state (p, q) with p + q equal to the final size of s, the number of histories with step sequence s ending at state (p, q) is W(s). In particular, it does not depend on p.

*Proof.* Induction on the length of s. If s is empty, the only state is (1,1), reached by one history, and W = 1.

*Last step U*, final state (p, q), h = p + q ≥ 3. By the local test, the only growth reaching (p, q) is:
- from (p−1, q), inserting before the largest blue, if p ≥ 2;
- from (1, q−1), inserting before the sole red, if p = 1 (then q ≥ 2 because h ≥ 3).

In both cases there is exactly one predecessor state with both counts ≥ 1, through exactly one choice of friend. By induction the count is W(s′) = W(s).

*Last step D*, final state (p, q), h = p + q, previous size h + 1. The exits reaching (p, q) are:
- from (p+1, q), removing one of p+1 ≥ 2 reds: p + 1 choices;
- from (p, q+1), removing a blue other than the largest: q choices.

By induction the count is (p + 1 + q)·W(s′) = (h + 1)·W(s′) = W(s). ∎

**Corollary 2.** P_{k,n}(p) = P_{k,n} does not depend on the split, and

P_{k,n} = Σ W(s),

where s runs over the ±1 paths that start at height 2, never go below 2, have n down-steps, and end at height k. Each down-step from height h weighs h.

(The forward exit counts from a fixed state are p·[p ≥ 2] + q − 1 and *do* depend on the split. Lemma 1 holds only because the count is taken backwards from a fixed final state.)

## 3. The convolution theorem

Let d_n = (2n−1)!!, with d₀ = 1.

**Theorem 3.** For every k ≥ 2 and n ≥ 0,

  Σ_{j=0}^{n} d_{n−j+1} · P_{k,j} = (2n+k)! / (2ⁿ n! k!) = C(2n+k, k) · d_n.

*Proof.* Consider all ±1 paths from height 0 to height k with n down-steps, of length N = 2n + k, never below 0, with a down-step from height h weighted by h.

Their total weight is the number of partial matchings of [N] with n edges, which is C(N, 2n)·d_n = C(2n+k, k)·d_n. To see this, scan 1, …, N. A point that is unmatched or a left endpoint is an up-step that *opens* a point. A right endpoint is a down-step that closes one of the h points open at that moment, and there are h choices. The map is a bijection.

Every such path starts 0 → 1 and ends at k ≥ 2. Cut it just after its **last visit to height 1**, at time 2i + 1:
- The prefix is a path 0 → 1 with i down-steps. Its total weight is the number of partial matchings of [2i+1] with i edges, which is (2i+1)·d_i = d_{i+1}.
- The suffix goes 1 → 2 and then stays ≥ 2 until it ends at k. Shifted by one step, it is exactly a path from Corollary 2 with n − i down-steps.

Weights depend only on heights, so the weight is multiplicative across the cut. The cut is unique, and any prefix can be joined to any such suffix. Summing over i gives Σ_i d_{i+1}·P_{k,n−i}. ∎

Equivalently, with E(x) = Σ_n d_{n+1} xⁿ = Σ_n (2n+1)!! xⁿ,

  P_k(x) = Σ_n P_{k,n} xⁿ = ( Σ_n C(2n+k, k)·d_n·xⁿ ) / E(x).

## 4. Bala's four conjectures (k = 3)

Write A(x) = P₃(x), D(x) = Σ d_n xⁿ, F = 1 + 2xA, and E_r(x) = Σ_n ∏_{i<n}(r+2i)·xⁿ. Then:
- D = E₁ and E = (D − 1)/x = E₃;
- E_r = 1 + r x E_{r+2};
- the infinite continued fractions are understood coefficientwise. Their partial numerators carry a factor x, so they converge in ℚ[[x]], and the tail recursions below determine them uniquely.

**(1) Recurrence.** For k = 3, C(2n+3, 3)·d_n = (n+1)(2n+3)!!/3 = (n+1)d_{n+2}/3. The j = n term of Theorem 3 is d₁·a(n) = a(n). Isolating it gives exactly

  a(n) = (1/3)(n+1)·d(n+2) − Σ_{k=0}^{n−1} d(n+1−k)·a(k),  a(0) = 1.

**From (1) to F = E₅/E₃.** The recurrence is 3AE = E′. Since d_{m+1} = (2m+1)d_m, we have 2x²E′ = E − 1 − 3xE. Hence E − 1 = 3xE + 6x²AE = 3xE·F, so F = (E₃ − 1)/(3xE₃) = E₅/E₃. Each step reverses.

**(3) J-fraction.** Subtracting E_r = 1 + rxE_{r+2} and E_{r+2} = 1 + (r+2)xE_{r+4} gives E_r = (1+rx)E_{r+2} − (r+2)xE_{r+4}. So R_r = E_{r+2}/E_r satisfies R_r = 1/(1 + rx − (r+2)x R_{r+2}). Starting from r = 3:

  F = R₃ = 1/(1 + 3x − 5x/(1 + 5x − 7x/(1 + 7x − ⋯))).

**(2) S-fraction.** Put (u)_j = u(u+1)⋯(u+j−1) and H(a,b) = Σ_j (a)_j (b)_j / j! · (2x)^j, so that H(1,b) = E_{2b}. Since (b+1)_j − (b)_j = j·(b+1)_{j−1}, we get H(a,b+1) − H(a,b) = 2ax·H(a+1,b+1). Using H(a,b) = H(b,a), the ratio Q(a,b) = H(a,b+1)/H(a,b) satisfies

  Q(a,b) = 1/(1 − 2ax·Q(b+1, a)).

Now F = E₅/E₃ = Q(1, 3/2). Iterating the parameters, (1, 3/2) → (5/2, 1) → (2, 5/2) → (7/2, 2) → (3, 7/2) → ⋯, produces the weights 2a = 2, 5, 4, 7, 6, 9, 8, …. So

  F = 1/(1 − 2x/(1 − 5x/(1 − 4x/(1 − 7x/(1 − 6x/(1 − ⋯)))))).

**(4) A000698.** A000698 is defined by c₀ = 1 and Σ_{k=0}^{n−1} d_k c_{n−k} = d_n for n ≥ 1, that is D(C − 1) = D − 1. So C = 2 − 1/D = 1 + xE/D. The claim C = 1 + x/(1 − 2x − 6x²A) is therefore equivalent to D/E = 1 − 2x − 6x²A = 1 + x − 3xF. Since D = 1 + xE, this reads 1/E = 1 − 3xF, which is 3xEF = E − 1, proved above.

All four statements are therefore equivalent to F = E₅/E₃, which Theorem 3 proves. ∎

## 5. Further consequences

- **Product formula.** Let T_h count weighted excursions from h back to h that stay ≥ h. A first-return decomposition gives T_h = 1/(1 − (h+1)x·T_{h+1}). Splitting a path of Corollary 2 at its last departures from heights 2, …, k−1 gives P_k = T₂T₃⋯T_k. In particular P₂ = T₂ is the S-fraction with weights 3, 4, 5, … (A167872), and T₂ = 1 + 3x·T₃T₂ gives

  **A167872(n+1) = 3·A226270(n)** for all n ≥ 0 (3 = 3·1, 21 = 3·7, 207 = 3·69, …).

- **Prior work.** The case k = 2 (the series of A167872) is already in Ocneanu's paper (§11.2). What is new here is k = 3 (Bala's conjectures) and the general formula of Theorem 3 for all k.
- **Xu–Yang.** Xu and Yang (arXiv:2403.04631, eq. (28)) define s_j by exp(−Σ s_j z^j) = E(−z). Then a(j−1) = (−1)^{j+1}·j·s_j/3. Their printed normalization on p. 6 has the opposite sign under their own definition (28), since s₁ = 3. See Astra's report, §5.3.

## 6. Verification

All files are in [verification/](verification/); see the README there for how to run them.
- `enumerate.cjs` (Astra) brute-forces the recursive definition for n ≤ 5 and k ≤ 6, for every split. It reproduces every published term of A167872 and A226270–A226299, and extends the rows to n = 100 with a state DP (`rows.csv`).
- `independent.cjs` (written separately, sharing no code with `enumerate.cjs`) brute-forces the definition for n ≤ 4 and k ≤ 6 and checks that no final word appears twice. It also checks the recurrence, both continued fractions and the A000698 identity to x²⁴ in exact integer arithmetic.
- `paths.cjs` checks the weighted-path model and the identity of Theorem 3 for 2 ≤ k ≤ 8 and n ≤ 40.
- `crosscheck.cjs` checks that the b-files for k = 3…6 (n ≤ 100) satisfy Theorem 3.

**Caveat on the definition.** The theorem concerns the recursive objects of Ocneanu pp. 26–27, whose counts reproduce all 30 entries of his table (p. 38). A weaker "static" reading of pp. 34–35 is *not* equivalent: the word 25(43)1 satisfies that reading but violates the recursion. See Astra's report, §6.
