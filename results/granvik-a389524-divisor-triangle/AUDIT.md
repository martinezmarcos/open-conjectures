# Scope and audit

**Source.** The conjectures appear in the comments of [OEIS A389524](https://oeis.org/A389524) (Mats Granvik, Oct 2025). Conjecture 1 is stated as verified for n ≤ 1000, Conjecture 2 for n ≤ 500 and Conjecture 3 for n ≤ 250.

**Status check (27 Nov 2026).**
- The OEIS entry records no proof.
- The web search found nothing.
- The sequence is not in Google DeepMind’s `formal-conjectures` OEIS corpus.
- It is not in Epoch AI’s OEIS Open benchmark (`epoch-research/LeanOpenProblems`), which resolves OEIS conjectures with language models.

**What was checked.**
- The generating-function derivation, the unrolled formula (1) and the partition Lemma were checked symbolically and numerically.
- From the literal recurrence: Conjecture 1 was checked for n ≤ 400; Conjecture 2 for n ≤ 400, against h(n) = ν₂(n) + 2σ(n) − d(n) with ν₂ counted directly (Han et al., Prop. 3); Conjecture 3, T(2n, n) = n − d(n), for n ≤ 200.
- Uchimura’s identity was checked numerically to x²⁰⁰; it is also re-derived in §5, Lemma B.
- Each piece of the Conjecture 2 proof (Lemma A, Lemma B, the combination and the counting identity) was checked separately by enumeration for n ≤ 70.
- Conjecture 2 uses Han et al., Electron. J. Combin. 23(3) (2016), Prop. 3 (h = ν₂ + 2σ − d), which was read in the source.

**Not claimed.** There is no Lean formalization, no external review and no absolute priority claim. The identity Σ(−1)^{#π−1}s(π) = d(n) over distinct partitions is classical (Uchimura; Fine). What is new here is that Granvik’s recursive triangle is that statistic split by largest part.

Work by [martinezmarcos](https://github.com/martinezmarcos) with Claude (Anthropic).
