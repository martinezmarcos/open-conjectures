# Conjectures with Claude

Proofs, counterexamples and partial results on open conjectures in combinatorics and number theory. Each result comes with reproducible verification code.

Curated by [martinezmarcos](https://github.com/martinezmarcos) with Claude (Anthropic). Every result states its exact status. Partial results are labelled as partial.

## Results

| Problem | Status | Source |
| :--- | :---: | :--- |
| [Granvik’s divisor-triangle conjectures 1 and 3 (OEIS A389524)](results/granvik-a389524-divisor-triangle/) | ✅ proved (Conj. 1, 3); Conj. 2 reduced, open | [OEIS A389524](https://oeis.org/A389524) |
| [Hadjicostas’s gcd formula (OEIS A334958)](results/hadjicostas-a334958-gcd/) | ✅ proved (elementary) | [OEIS A334958](https://oeis.org/A334958) |
| [Bagchi–Zhou-Zheng triangular-triple completeness conjecture](results/bagchi-zhou-zheng-triangular-triples/) | 🟡 partial: equivalent to a case of the regularity conjecture; finitely many exceptions; many cases proved | [arXiv:2608.27697](https://arxiv.org/abs/2608.27697) |

## Conventions

Each folder `results/<problem>/` contains:
- `README.md`: the status in one paragraph.
- `PROOF.md`: the full argument.
- `AUDIT.md`: sources, priority search and what was and was not checked.
- `verification/`: code to reproduce every computation.
