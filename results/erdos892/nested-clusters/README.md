# Nested clusters of prescribed density peaks for primitive sets

**Status:** 🟡 partial result on [Erdős Problem #892](https://www.erdosproblems.com/892) (Q3). Preprint, not peer reviewed.

**Paper:** [English (PDF)](paper/nested-clusters-en.pdf) · [Español (PDF)](paper/nested-clusters-es.pdf) · LaTeX sources in [`paper/`](paper/)

Erdős asked for which sets of exponents $`E`$ a single primitive set $`\mathcal A`$ (no element divides another) can satisfy $`|\mathcal A\cap[1,2^n]|\ge c\,2^n`$ for every $`n\in E`$. The general question is open. This paper settles it for an explicit two-parameter family: short arithmetic progressions repeated periodically inside nested intervals that approach a common endpoint. The parameters $`A,B>0`$ measure the loss of density between the periods and within them.

**Theorem.** With growing normalisation $`z_r=\sqrt{2\log r}`$, a primitive set with the required density exists **if and only if** $`Q(A,B)\ge1`$, where

```math
Q(A,B)=\begin{cases}\sqrt{2(A^2+B^2)}, & A>B,\\ A+B, & A\le B,\end{cases}
```

including the critical case $`Q=1`$. With constant normalisation no such primitive set exists for any $`A,B`$. In every case the family satisfies a uniform bound on counts in translated windows and two local cell-counting tests, so these conditions together do not imply existence.

Two consequences:

- **Order matters.** $`(A,B)=(0.7,0.2)`$ and $`(0.2,0.7)`$ give blocks with the same number of exponents, $`(1+o(1))\,H e^{-0.9 z_r R(H)/2}`$, yet $`Q^2=1.06`$ and $`0.81`$: the first admits a primitive set and the second does not. A large loss at the coarse scale is harder for multiples to absorb than the same loss at the fine scale.
- **A Gaussian explanation.** $`Q^2`$ is the energy of the least concave majorant of the two cumulative losses, which is the least squared shift that lets a Gaussian path clear both deadlines.

## Method

- *Obstruction.* Multiplying each block by random products of primes from two prime ranges sends harmonic mass into later blocks. A weighted second-moment estimate, paid for at the first prime position where two products differ, shows that the covered mass grows without bound when $`Q<1`$.
- *Construction.* For $`Q\ge1`$, members are chosen with two simultaneous conditions on divisors: one on the part free of small primes, one on the full integer. Multiples of earlier blocks that satisfy both have summable density, including at $`Q=1`$. The remaining divisibilities are removed by uniform control of small prime factors.

The proofs use only the prime number theorem, Mertens' theorem and the multivariate continuity theorem for characteristic functions.

## Files

| File | Contents |
| :--- | :--- |
| [`paper/`](paper/) | Manuscript in English and Spanish (LaTeX and PDF) |
| [`VERIFICATION.md`](VERIFICATION.md) | Adversarial line-by-line check of every step, literature search, and the three steps a referee should check first |
| [`verification/nested-audit.cjs`](verification/nested-audit.cjs) | Explicit geometric cutoffs; independent quadratic-programming and Monte Carlo checks of the Gaussian model ([output](verification/nested-audit.out)) |

Reproduce with Node.js 22, no dependencies:

```
node results/erdos892/nested-clusters/verification/nested-audit.cjs
```

The computations are illustrative; no proof depends on them.

## Status and caveats

- Proved for this family only. No general criterion for Erdős #892 is claimed.
- The paper does not prove that the three counting conditions are necessary; it shows that together they do not suffice.
- The results and proofs were developed with the assistance of Claude (Anthropic) and checked adversarially in a separate pass. There has been no independent human review yet. Comments and corrections are welcome via issues.
- Priority: the searches are listed in [`VERIFICATION.md`](VERIFICATION.md) §1. Full MathSciNet search was not available.

Earlier exploratory reports that led to this result are in the parent folder ([`prime-cuts.md`](../prime-cuts.md) and others). They are unreviewed working notes.
