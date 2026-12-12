# Open Conjectures

Proofs, counterexamples and partial results on open conjectures in combinatorics, number theory and celestial mechanics. Each result comes with reproducible verification code.

Curated by [martinezmarcos](https://github.com/martinezmarcos) with Claude (Anthropic). Every result states its exact status. Partial results are labelled as partial.

## Results

| Problem | Status | Source |
| :--- | :---: | :--- |
| [Granvik’s divisor-triangle conjectures (OEIS A389524)](results/granvik-a389524-divisor-triangle/) | ✅ proved (all three conjectures) | [OEIS A389524](https://oeis.org/A389524) |
| [Hadjicostas’s gcd formula (OEIS A334958)](results/hadjicostas-a334958-gcd/) | ✅ proved (elementary), Lean-verified | [OEIS A334958](https://oeis.org/A334958) | 
| [Real zeros of Bernoulli polynomials in (−1, 1) (OEIS A287271)](results/oeis-a287271/) | ✅ proved for n ≥ 17, sharp (a(16) = 5); Barker’s recurrence corrected. Preprint, unrefereed | [OEIS A287271](https://oeis.org/A287271) |
| [Smallest divisor of σ(n) not dividing n (OEIS A193574)](results/oeis-a193574-sigma-divisor/) | ✅ proved (Hoft’s conjecture; elementary): a(n) > n iff σ(n) is prime. Preprint, unrefereed | [OEIS A193574](https://oeis.org/A193574) |
| [A375007: a(n) + 1 is prime for n > 6](results/oeis-a375007/) | ✅ proved (elementary, explicit witnesses k = B − 1 and k = p − 2); also 4 \| a(n) for a(n) > 3 | [OEIS A375007](https://oeis.org/A375007) |
| [Ocneanu’s primitive permutations: Bala’s conjectures (OEIS A226270)](results/oeis-a226270/) | ✅ proved (all four conjectures), plus a convolution formula for every number k of active elements (settles A226297–A226299). Preprint, unrefereed | [OEIS A226270](https://oeis.org/A226270) |
| [Erdős–Zhang quasi-primitive conjecture: prime powers and translated thresholds](results/erdos892/paper/) | 🟡 partial: proved on a restricted support (prime powers and $`pq^j`$), with exact per-class thresholds for translated weights. Research draft, unrefereed; priority review in progress | [Erdős–Zhang 1993](https://doi.org/10.1016/0898-1221(93)90104-4) · [Erdős #892](https://www.erdosproblems.com/892) |
| [Erdős #892 (Q3): exact threshold for nested clusters of density peaks](results/erdos892/nested-clusters/) | 🟡 partial: sharp criterion $`Q(A,B)\ge1`$ for an explicit family, incl. the critical case; window and cell-counting conditions shown insufficient. Preprint, unrefereed | [Erdős #892](https://www.erdosproblems.com/892) |
| [Existence and linear stability of four periodic three-body orbits, incl. Šuvakov’s k = 7 choreography](results/three-body-certified-orbits/) | ✅ proved (interval arithmetic; 4 orbits, no prior rigorous proof found) | [Hristov–Hristova–Tanikawa 2026](https://arxiv.org/abs/2510.22802) |
| [Least number with B_r squarefree factorizations (OEIS A402360)](results/a402360-bell-primorial/) | 🟡 partial: verified for r ≤ 21; any counterexample needs r ≥ 22 and 8 ≤ m ≤ r−7 distinct primes. Unreviewed draft | [OEIS A402360](https://oeis.org/A402360) |
| [Fixed points of A243071 / A163511 (OEIS A364294)](results/oeis-a243071/) | 🟡 partial: effective finiteness for each fixed number of distinct primes (Matveev), O(N^ε) fixed points per interval, prime powers/squares/cubes excluded, none below 2⁵². Unreviewed draft | [OEIS A364294](https://oeis.org/A364294) |


## Conventions

Each folder `results/<problem>/` contains:
- `README.md`: the status in one paragraph.
- `PROOF.md`: the full argument.
- `AUDIT.md`: sources, priority search and what was and was not checked.
- `verification/`: code to reproduce every computation.

The Erdős–Zhang entry is still a research draft and uses a different layout: `paper/` holds the manuscript and the statement of results, and `computational/` holds the rational certificates and their outputs.
