# Ocneanu's primitive permutations: Bala's conjectures (OEIS A226270)

**Proved.** A226270 counts Ocneanu's primitive permutations with n buds and 3 red or blue active elements. All four conjectures of P. Bala recorded there are true:
- the recurrence with double factorials (2019);
- the Stieltjes continued fraction (2022);
- the Jacobi continued fraction (2022);
- the identity with the indecomposable perfect matchings of A000698 (2022).

More generally, for every number k ≥ 2 of active elements and every n ≥ 0,

  Σ_{j=0}^{n} (2n−2j+1)!! · P_{k,j} = (2n+k)! / (2ⁿ n! k!),

and P_{k,n} does not depend on how the k active elements split into reds and blues. This settles the companion rows A226297, A226298 and A226299 (k = 4, 5, 6) as well. It also gives A167872(n+1) = 3·A226270(n).

The proof is elementary:
1. a backward induction on the red–blue state turns primitives into weighted lattice paths that stay at height ≥ 2;
2. a last-passage cut compares those paths with partial matchings.

Before this work only six terms of each row were known. They are now extended to n = 100.

The case k = 2 is already in Ocneanu's paper (§11.2). What is new is k ≥ 3, including Bala's conjectures. The proof was found by an AI research agent (Astra) and then rewritten and checked independently. This is a preprint and has not been refereed.

- [Paper (PDF)](paper/primitive-permutations-en.pdf) · [LaTeX source](paper/primitive-permutations-en.tex)
- [Full proof](PROOF.md) · [Astra's original report](astra-report.md)
- [Verification code](verification/): two independent brute-force enumerators of Ocneanu's definition, exact checks of the four conjectures, and b-files for n ≤ 100
- [Proposed OEIS edits](OEIS-EDIT.md)
- Sources: [OEIS A226270](https://oeis.org/A226270) · [Ocneanu, arXiv:1304.1263](https://arxiv.org/abs/1304.1263)
