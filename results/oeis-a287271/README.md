# Real zeros of Bernoulli polynomials in (−1, 1) (OEIS A287271)

**Proved, with a sharp threshold.** Let a(n) be the number of distinct real zeros of B_n(x) in (−1, 1). For every n ≥ 17, a(n) = 3 if n ≡ 1 (mod 4) and a(n) = 4 otherwise. The OEIS conjecture (R. Israel, 2017) stated this for n ≥ 13. It fails exactly at n = 12 (a = 3) and n = 16 (a = 5), both proved. The proof is elementary. It uses the sign structure of B_n on [0, 1], the leading Fourier term, and B_n(x+1) = B_n(x) + n·x^(n−1), with one explicit inequality, 0.999·2·n!/(2π)^n > n for n ≥ 17. By-product: Barker's recurrence a(n) = a(n−4), recorded in the OEIS for n > 16, fails at n = 20 and holds for n > 20. His generating function is correct.

The odd-degree cases are classical (Inkeri 1959, as stated by Delange 1991). What is new here is the sharp threshold, including the exceptional degree 16, and a self-contained proof.

- [Paper (PDF)](paper/bernoulli-zeros-en.pdf) · [LaTeX source](paper/bernoulli-zeros-en.tex)
- [Detailed report with proof and audit](PROOF.md)
- [Scope and audit](AUDIT.md)
- [Verification code](verification/): two independent exact root-isolation methods for n ≤ 200 (`node verification/check.cjs`, about 20 s)
- [Proposed OEIS edit](OEIS-EDIT.md)
- Source: [OEIS A287271](https://oeis.org/A287271)
