# Granvik’s divisor-triangle conjectures (OEIS A389524)

**Proved (all three conjectures).** The proof first identifies $T(n,k)$ as the signed sum of smallest parts over partitions of $n$ into distinct parts with largest part $k$. From there:
- **Conjecture 1** (row sums equal $d(n)$) and **Conjecture 3** ($T(2n,n)=n-d(n)$) reduce to Uchimura’s identity.
- **Conjecture 2** (weighted row sums equal Nathanson’s orphan count $h(n)$) follows from a window identity for distinct partitions, a closed form for the smallest-part generating function, and Han et al.’s formula $h=\nu_2+2\sigma-d$.

- [Complete proof](PROOF.md)
- [Scope and audit](AUDIT.md)
- [Verification code](verification/)
- Source: [OEIS A389524](https://oeis.org/A389524)
