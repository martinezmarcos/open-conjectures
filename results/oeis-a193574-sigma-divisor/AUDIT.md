# Audit: OEIS A193574

## Status of the conjecture (checked 12 Dec 2026, about 17:00 ART)

- **Live OEIS entry:** comment (4) is still "Conjecture: a(n) > n implies a(n) = sigma(n); tested through n = 20000000." The last revision is #35 (May 12, 2017), and there are no pending edits.
- **No proof found** in DeepMind formal-conjectures, Epoch "OEIS Open", the Left to Solve registry (no statement, no proof), about 720 GitHub repositories that resolve OEIS conjectures, arXiv, or a web search for the sequence's name.

## What was checked

- **The proof:** every step was checked by hand.
  - The case analysis m ≥ 4, m = 3 and m = 2 is exhaustive given m ≥ 1.
  - The m = 2 case uses both (i) and the factorization of 2p.
- **Lemma 1, prime-power case:** this was the step left informal in the OEIS comment. It is proved here with the bound σ(r) ≤ r(r+1)/2 < q².
- **`verification/check.cjs`:**
  - For n ≤ 10⁷ it checks the theorem and both equivalences of the corollary, and finds 69 values with a(n) > n.
  - It checks Lemma 4 for j ≤ 60 exactly, and the first 32 OEIS terms.

## Adversarial review (12 Dec 2026)

[REVIEW.md](REVIEW.md) is an independent adversarial review of the first proof.
- **Verdict:** correct with minor issues.
- **Checks:** line-by-line audit; independent code for n ≤ 10⁸ (138 values with a(n) > n, no failures); all 46 near misses for n ≤ 10⁷; Lemma 4 exactly for j ≤ 1000.
- **Minor issues, all fixed:**
  - the paper said the key inequality alone forces m = 1, but the m = 2 case also needs the factorization argument;
  - stale lemma and corollary labels in `verification/check.cjs`;
  - the infinitude remark needed "both p and q prime".
- **Shorter proof:** the review found it, and it is now the main proof in the paper and in PROOF.md.
- **Assessment:** suitable for an OEIS proof note or a short problem-column note rather than a standalone research article.

## Not peer reviewed

This is a preprint. The proof was found with AI assistance (Claude) and checked by the author, not by an independent referee.
