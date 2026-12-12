# Smallest divisor of σ(n) that does not divide n (OEIS A193574)

**Proved.** Let a(n) be the smallest divisor of σ(n) that does not divide n. Hoft's conjecture, recorded in the OEIS in 2017 and tested up to 2·10⁷, states that a(n) > n implies a(n) = σ(n). It holds.

The proof is elementary and a few lines long:
- if a(n) > n, then a(n) = p is prime;
- p divides σ(q^e) for some prime power q^e exactly dividing n, and σ(q^e) < 2q^e, so n must be a prime power;
- then σ(n) < 2n < 2p forces σ(n) = p.

Consequently, a(n) > n if and only if σ(n) is prime, that is, if and only if n = 2 or n = p^(2k) with 2k+1 prime and σ(p^(2k)) prime.

- [Paper (PDF)](paper/sigma-divisor-en.pdf) · [LaTeX source](paper/sigma-divisor-en.tex)
- [Complete proof](PROOF.md)
- [Scope and audit](AUDIT.md)
- [Adversarial review](REVIEW.md): no errors found, independent check to 10⁸, shorter proof
- [Verification code](verification/) (n ≤ 10⁷, about 2 s) · [independent review code](review/) (n ≤ 10⁸)
- [Proposed OEIS edit](OEIS-EDIT.md)
- Source: [OEIS A193574](https://oeis.org/A193574)
