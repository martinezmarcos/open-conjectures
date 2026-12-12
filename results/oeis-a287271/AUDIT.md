# Audit: OEIS A287271

## What was checked
- **The proof:** checked line by line, independently of the agent that wrote it: Lemma on [0, 1), the four residue classes mod 4, and the degree-16 argument.
- **Numerical constants:** checked by exact integer comparisons: 7 < A₁₆ < 15, A₁₇ > 19, 16·(7/8)¹⁵ < 3, ε₁₆ < 10⁻³, F₁₆(1) = 16 − 3617/510 > 0.
- **`verification/check.cjs`:** run on 12 Dec 2026 (Node.js). Both exact methods agree for every n ≤ 200 and match all 87 OEIS terms. The last exception to the pattern is n = 16.

## Priority search
- **No proof found** in the OEIS entry or its history, DeepMind formal-conjectures, Epoch "OEIS Open", the Left to Solve registry, about 720 GitHub repositories that resolve OEIS conjectures, or arXiv.
- **Classical background:** Inkeri (1959), as stated by Delange (1991, §1.1.2), gives the number of zeros in (1, 2), equivalently (−1, 0), for odd n ≥ 5 (n ≡ 1 mod 4) and n ≥ 11 (n ≡ 3 mod 4). For even n it gives two zeros once the largest real zero exceeds 2. So the theorem holds for all sufficiently large n by Inkeri's results. The sharp threshold 17 and the exceptional value a(16) = 5 were not found stated anywhere.
- **Not read in full:** Inkeri (1959) and Edwards–Leeming, J. Approx. Theory 164 (2012), whose full text was not accessible. Edwards–Leeming count the total number of real zeros. Their method may imply interval counts for small n, so priority for the exact threshold cannot be fully excluded.

## Not peer reviewed
This is a preprint. The proof has been checked by the author with AI assistance, not by an independent referee.
