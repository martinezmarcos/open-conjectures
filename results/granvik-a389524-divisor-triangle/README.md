# Granvik’s divisor-triangle conjectures (OEIS A389524)

**Proved (Conjectures 1 and 3); Conjecture 2 reduced, open.** The rows of Granvik’s triangle sum to the number of divisors $d(n)$, and $T(2n,n)=n-d(n)$. The key step identifies $T(n,k)$ as the signed sum of smallest parts over partitions into distinct parts with largest part $k$. This reduces both conjectures to Uchimura’s identity (1981). Conjecture 2 becomes a signed smallest-times-largest-part identity, which we verified for $n\le400$.

- [Complete proof](PROOF.md)
- [Scope and audit](AUDIT.md)
- [Verification code](verification/)
- Source: [OEIS A389524](https://oeis.org/A389524)
