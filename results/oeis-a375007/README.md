# A375007: a(n) + 1 is prime for n > 6

**Proved (elementary).** A375007 lists the t such that t mod k = ⌊(t−k)/k⌋ mod k holds only for k = 1 and k = t. The conjecture in the entry, that a(n) + 1 is prime for n > 6, holds.

The proof gives an explicit k for every t whose successor t + 1 is composite:
- k = B − 1 when t + 1 = AB with 2 ≤ A < B;
- k = p − 2 when t + 1 = p² with p ≥ 7.

The only exceptions are t = 3, 8 and 24. The same argument, with k = 2, proves the entry's comment that every term greater than 3 is divisible by 4. The entry's second conjecture, on nextprime(u(n)) − u(n), is not addressed.

A pending OEIS edit by M. McBratney (Dec 10 2026) had reduced the conjecture to the case t = p² − 1 and checked it for p ≤ 10⁹. The witness k = p − 2 closes that case.

- [Proof](PROOF.md)
- [Verification](verification/)
- [Proposed OEIS comment](OEIS-EDIT.md)
- Source: [OEIS A375007](https://oeis.org/A375007)
