# Priority audit — prime powers and translated thresholds for quasi-primitive sets

Date: December 3, 2026. This audit is internal and unrefereed. Its purpose was to find earlier publications of the four claims in [README.md](README.md), of more general results that imply them, or of the essential steps of their proofs.

## Claims audited

Let $`Q`$ be the set of prime powers and let $`\mathcal F=Q\cup\{pq^j:p\lt q\text{ prime},\ j\ge1\}`$. Write $`w_h(n)=1/[n(\log n+h)]`$.

1. For $`h=0`$, $`Q`$ is the unique maximizer of the weight among quasi-primitive subsets of $`\mathcal F`$. The same holds at every cutoff $`X`$ and within each class of least prime factor.
2. For each prime $`p`$ there is a unique threshold $`h_p`$, the root of $`D_p(h)=1`$. The tower $`\{p,p^2,\dots\}`$ maximizes its class at every cutoff if and only if $`h\le h_p`$.
3. The minimum of $`h_p`$ is attained only at $`p=2`$, with $`\log2\lt h_2\lt\tfrac74\log2\lt h_p`$ for odd $`p`$. Moreover $`h_p/\log p\to e-2`$.
4. Slightly beyond $`h_2`$, the tower of 2 is beaten inside its own class, yet $`Q`$ remains the unique global maximizer on $`\mathcal F`$ at every cutoff.

## Findings

| # | Closest prior work | Verdict |
|---|---|---|
| 1 | Erdős–Zhang 1993: the conjecture (p. 1) and Lemma 4 (pp. 2–3), which restricts the class of the least prime $`p`$ to the tower plus one branch. Clark 1998 (p. 106) shows that Lemma 4 is false in general; his counterexample $`\{p,\,p\,p'p''\}`$ lies outside $`\mathcal F`$. Lichtman 2023, Theorem 1.3 ("Erdős strong" primes), is the per-class analogue for primitive sets. | **Partial precedent** for the structural step and the per-class approach. **No prior statement found** for the inequality on $`\mathcal F`$. |
| 2 | Lichtman 2022, Theorem 1 and Corollary 5: a unique "if and only if" threshold for primitive sets, comparing primes and semiprimes globally and proved by monotonicity in $`h`$. Laib–Mouli–Rezzoug 2024 and Laib 2025 give non-sharp global thresholds for quasi-primitive sets. | **Partial precedent (method).** No prior statement found for the per-class threshold. The internal lemmas of the two Laib papers could not be checked. |
| 3 | None found. | **No prior statement found.** |
| 4 | Laib–Mouli–Rezzoug 2024: the semiprimes, which lie in $`\mathcal F`$, beat $`Q`$ for $`h\ge4.92`$. Laib 2025 uses another family for $`h\ge1.461`$. Rezzoug–Laib–Guenda 2024 (p. 12) and Rezzoug–Laib–Hamtat 2026 (p. 67) leave the structure of maximizers open. | **No prior statement found.** The claim is consistent with all known counterexamples. |

**Attribution in the text.** The structural step is a corrected version of Erdős–Zhang's Lemma 4, valid on $`\mathcal F`$. The threshold method follows Lichtman 2022. The thresholds per least prime factor, the limit $`e-2`$ and the persistence of the global maximizer beyond $`h_2`$ were not found in the sources reviewed.

## Independent numerical check

- **Thresholds.** Primes up to $`5\cdot10^7`$, plus a tail estimate from the prime number theorem, give:

  | $`p`$ | 2 | 3 | 5 | 7 | 11 | 1009 |
  |---|---|---|---|---|---|---|
  | $`h_p`$ | 1.0141 | 1.630 | 1.881 | 2.183 | 2.164 | 5.006 |

  For $`p=1009`$, $`h_p/\log p=0.724`$. This is consistent with claims 2–3; the sequence $`h_p`$ is not monotone, and the text does not claim that it is.
- **Semiprimes against prime powers.** Integrals of the prime zeta function show that $`f(N_2,h)-f(Q,h)`$ is negative up to $`h=2`$ and changes sign before $`h=3`$. Two consequences:
  - The semiprime threshold 4.92 of Laib–Mouli–Rezzoug is not sharp.
  - The value 1.461 of Laib 2025 comes from a different family.

  None of this contradicts claim 4, which covers only $`(h_2,h_2+0.01]`$.
- **A possible confusion.** The value $`h_2\approx1.014`$ is close to Lichtman's 1.04, but the two are different quantities.

## Sources and depth of reading

| Source | Access |
|---|---|
| P. Erdős, Z. Zhang, Comput. Math. Appl. 26(3) (1993) 1–5, [doi](https://doi.org/10.1016/0898-1221(93)90104-4) | Read in full (Elsevier open archive) |
| D. A. Clark, Comput. Math. Appl. 35(4) (1998) 105–109, [doi](https://doi.org/10.1016/S0898-1221(97)00293-9) | Read in full (Elsevier open archive) |
| J. D. Lichtman, Translated sums of primitive sets, C. R. Math. 360 (2022) 409–414, [arXiv:2110.10146](https://arxiv.org/abs/2110.10146) | Read in full |
| N. Rezzoug, I. Laib, A. Hamtat, Math. Montisnigri 66 (2026) 59–67, [pdf](https://www.montis.pmf.ac.me/allissues/66/Mathematica-Montisnigri-66-6.pdf) | Read in full |
| N. Rezzoug, I. Laib, K. Guenda, SEES 5(2) (2024), [doi](https://doi.org/10.54021/seesv5n2-429) | Read in full |
| I. Laib, IJNT 21(3) (2025) 615–624, [doi](https://doi.org/10.1142/S1793042125500307) | Abstract and references only |
| I. Laib, K. Mouli, N. Rezzoug, Period. Math. Hung. 89 (2024) 129–138, [doi](https://doi.org/10.1007/s10998-024-00577-2) | Not accessible; known through later papers |
| J. D. Lichtman, Forum Math. Pi (2023); Lichtman–Pomerance, Proc. AMS Ser. B (2019) | Theorem statements only |

**Searches.**
- arXiv: "quasi-primitive", "translated sum", and the author names.
- The web, in English and French: "sommes translatées", "suites quasi-primitives", "Erdős strong" for translated sums.
- Semantic Scholar: the papers that cite the Laib articles.
- DataCite/Zenodo, and the issues of public conjecture trackers on GitHub.

**Scope.**
- Not covered: doctoral theses (USTHB, HAL, theses.fr).
- Priority is not settled until the two Laib papers are read in full.
