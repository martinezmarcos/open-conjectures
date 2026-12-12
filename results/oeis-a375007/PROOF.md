# Proof: OEIS A375007, Conjecture 1 (a(n) + 1 is prime for n > 6)

**Status: proved (elementary).** The OEIS comment "every term greater than 3 is divisible by 4" is also proved. The second conjecture in the entry, on nextprime(u(n)) − u(n), remains open.

## Setting

A375007 lists the integers t ≥ 1 such that the only k ∈ [1, t] with

  t mod k = ⌊(t − k)/k⌋ mod k  (∗)

are k = 1 and k = t. Its terms begin 1, 2, 3, 4, 8, 24, 28, 40, 60, 112, … For 1 ≤ k ≤ t, write q = ⌊t/k⌋ ≥ 1 and r = t mod k. Since t − k ≥ 0, ⌊(t − k)/k⌋ = q − 1, so (∗) reads

  r ≡ q − 1 (mod k).

Call k ∈ (1, t) a **witness** for t if (∗) holds. Then t is a term exactly when it has no witness.

## Theorem

If t is a term, then t + 1 is prime or t ∈ {3, 8, 24}. Since a(6) = 24, this gives a(n) + 1 prime for every n > 6, which is the conjecture. Moreover, every term t > 3 is divisible by 4.

## Proof

We exhibit a witness for every t ≥ 2 whose successor t + 1 is composite and different from 4, 9 and 25.

1. **t + 1 = AB with 2 ≤ A < B.** Take k = B − 1. Then 2 ≤ k < t, and
   t = A(B − 1) + (A − 1), with 0 ≤ A − 1 < B − 1 = k.
   So q = A and r = A − 1 = q − 1. Hence (∗) holds and k is a witness.
2. **t + 1 = p² with p prime, p ≥ 7.** Take k = p − 2 ≥ 5. Then
   t = p² − 1 = (p − 2)(p + 2) + 3, with 3 < k.
   So q = p + 2 and r = 3. Also q − 1 = p + 1 = (p − 2) + 3 ≡ 3 = r (mod k). Hence (∗) holds and k is a witness.

Every composite t + 1 falls under case 1 (A its smallest prime factor, B = (t+1)/A > A) unless t + 1 = p². Thus a term t has t + 1 prime or t + 1 ∈ {4, 9, 25}, that is, t ∈ {3, 8, 24}. All three are indeed terms.

**Divisibility by 4.** Let t > 3 be a term. If t ∈ {8, 24}, then 4 | t. Otherwise p = t + 1 is a prime ≥ 5. If p ≡ 3 (mod 4), then t ≡ 2 (mod 4), and k = 2 is a witness: t mod 2 = 0 and ⌊(t − 2)/2⌋ = t/2 − 1 is even. Hence p ≡ 1 (mod 4) and 4 | t. ∎

## Remarks

- The theorem gives only a necessary condition for t to be a term. Not every prime p ≡ 1 (mod 4) gives a term; for example, t = 12 (p = 13) has the witness k = 3 (q = 4, r = 0 ≡ q − 1 mod 3).
- A pending OEIS edit by Malcolm McBratney (revision #10, Dec 10 2026) reduces the conjecture to the case t = p² − 1 with p ≥ 7. It also reports a computer verification for p ≤ 10⁹ and for all terms below 10¹⁸. Case 2 above settles that remaining case for all p.

## Verification

`node verification/check.cjs` ([output](verification/output.txt)) checks:
- the definition by brute force for t ≤ 20000, reproducing the 19 OEIS terms, the theorem and the divisibility by 4;
- the three explicit witnesses (k = B − 1, k = p − 2, k = 2) for every t ≤ 10⁷.
