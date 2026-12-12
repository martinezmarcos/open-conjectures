# Smallest divisor of σ(n) that does not divide n (OEIS A193574)

**Proved.** Let a(n) be the smallest divisor of σ(n) that does not divide n. Hoft's conjecture, recorded in the OEIS in 2017 and tested up to 2·10⁷, states that a(n) > n implies a(n) = σ(n). It holds.

The proof is elementary:
- if a(n) > n, then a(n) = p is prime;
- writing σ(n) = m·p, one has m < σ(n)/n, while ω(n) ≤ Ω(m) + 1;
- comparing with ∏ pᵢ/(pᵢ − 1) over the first primes leaves only m = 1.

Consequently, a(n) > n if and only if σ(n) is prime, that is, if and only if n = 2 or n = p^(2k) with 2k+1 prime and σ(p^(2k)) prime.

- [Paper (PDF)](paper/sigma-divisor-en.pdf) · [LaTeX source](paper/sigma-divisor-en.tex)
- [Complete proof](PROOF.md)
- [Scope and audit](AUDIT.md)
- [Verification code](verification/) (n ≤ 10⁷, about 2 s)
- [Proposed OEIS edit](OEIS-EDIT.md)
- Source: [OEIS A193574](https://oeis.org/A193574)
