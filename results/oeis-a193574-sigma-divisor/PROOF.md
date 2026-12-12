# Proof: smallest divisor of σ(n) that does not divide n (OEIS A193574)

**Status: proved.** Elementary and self-contained. Checked by two independent computations, for n ≤ 10⁷ and n ≤ 10⁸; the computations are not used in the proof. An adversarial review ([REVIEW.md](REVIEW.md)) found no mathematical errors (only minor wording and labelling issues, now fixed) and supplied the short proof below.

## Statement

For n ≥ 2 let a(n) be the smallest divisor of σ(n) that does not divide n. This is well defined because σ(n) > n, so σ(n) itself never divides n.

**Theorem (Hoft's conjecture, OEIS A193574, comment (4), 2017).** If a(n) > n, then a(n) = σ(n).

**Corollary.** For n ≥ 2 the following are equivalent:
1. a(n) > n;
2. σ(n) is prime;
3. n = 2, or n = p^(2k) with p prime, k ≥ 1, 2k+1 prime and σ(p^(2k)) prime.

In that case a(n) = σ(n).

## Notation

- ω(m) is the number of distinct prime factors of m, and Ω(m) the number counted with multiplicity.
- p₁ = 2, p₂ = 3, p₃ = 5, … are the primes.
- f(k) = ∏_{i ≤ k} pᵢ/(pᵢ − 1), so f(1) = 2, f(2) = 3, f(3) = 15/4 and f(4) = 35/8. The function f is strictly increasing.

## Lemma 1. If a(n) > n, then a(n) is prime.

Put a = a(n). By minimality, every divisor of σ(n) smaller than a divides n.

- **Two distinct prime factors.** Write a = uv with gcd(u, v) = 1 and u, v > 1. Both are divisors of σ(n) smaller than a, so both divide n. Being coprime, uv = a divides n, a contradiction.
- **a = q^k with q prime and k ≥ 2.** Then q^(k−1) < a divides σ(n), so q^(k−1) | n, while q^k ∤ n. Write n = q^(k−1)·r with q ∤ r.
  - Since q^(k−1) ≤ n < q^k, we have r < q.
  - σ(n) = σ(q^(k−1))·σ(r), and σ(q^(k−1)) ≡ 1 (mod q). So q^k | σ(r), hence σ(r) ≥ q^k ≥ q².
  - But σ(r) ≤ 1 + 2 + … + r = r(r+1)/2 ≤ (q−1)q/2 < q², a contradiction.

## Lemma 2. σ(n)/n < ∏_{q | n} q/(q−1) ≤ f(ω(n)).

For a prime power, σ(q^e)/q^e = (1 − q^(−e−1))/(1 − 1/q) < q/(q−1). Multiply over the prime powers that exactly divide n. The second inequality holds because x/(x−1) is decreasing and the i-th smallest prime factor of n is at least pᵢ.

## Lemma 3. ω(n) ≤ Ω(σ(n)).

σ(n) = ∏ σ(qᵢ^eᵢ), and each factor is at least qᵢ + 1 ≥ 3, so each contributes at least one prime factor.

## Lemma 4. f(j+1) ≤ 2^j for every j ≥ 2.

f(3) = 15/4 ≤ 4. For j ≥ 2, f(j+2) = f(j+1)·p_{j+2}/(p_{j+2} − 1) ≤ (5/4)·f(j+1) < 2·f(j+1).

## Short proof of the theorem

Let a(n) > n. By Lemma 1, p := a(n) is prime, and p > n.

- σ(n) = ∏ σ(qᵢ^eᵢ) over the prime powers exactly dividing n. Since p is prime, p | σ(q^e) for one of them, so p ≤ σ(q^e).
- For every prime power, σ(q^e) = q^e·(1 − q^(−e−1))/(1 − 1/q) < 2q^e.
- **n is a prime power.** If n ≠ q^e, then n/q^e ≥ 2 and p ≤ σ(q^e) < 2q^e ≤ n, contradicting p > n.
- **m = 1.** Write σ(n) = m·p. Then m·p = σ(n) < 2n < 2p, so m = 1, that is, a(n) = σ(n). ∎

The argument shows more: if a prime p > n divides σ(n), then n is a prime power and σ(n) = p.

## Second proof of the theorem (the original argument; uses Lemmas 2–4)

Let a(n) > n. By Lemma 1, p := a(n) is prime. Write σ(n) = m·p. Since p > n:

  (i) m = σ(n)/p < σ(n)/n.

Since Ω(σ(n)) = Ω(m) + 1, Lemma 3 gives ω(n) ≤ Ω(m) + 1. With Lemma 2 and the monotonicity of f:

  (ii) m < σ(n)/n < f(ω(n)) ≤ f(Ω(m) + 1).

- **Ω(m) ≥ 2.** Then m ≥ 2^Ω(m) ≥ f(Ω(m) + 1) by Lemma 4, which contradicts (ii).
- **m prime, m ≥ 3.** Then f(Ω(m) + 1) = f(2) = 3 ≤ m, which contradicts (ii).
- **m = 2.** Then σ(n) = 2p, and ω(n) ≤ Ω(2p) = 2.
  - If n = q^e, then σ(n)/n < q/(q−1) ≤ 2 = m, which contradicts (i).
  - If n = q₁^e₁·q₂^e₂, then 2p = σ(q₁^e₁)·σ(q₂^e₂) with both factors ≥ 3. But p is an odd prime (p > n ≥ 2), so every factorization of 2p into two factors > 1 includes the factor 2. Contradiction.

Hence m = 1, that is, a(n) = σ(n). ∎

## Proof of the corollary

- **(1) ⇒ (2):** by the theorem and Lemma 1, σ(n) = a(n) is prime.
- **(2) ⇒ (1):** the divisors of a prime σ(n) are 1, which divides n, and σ(n), which does not because σ(n) > n. So a(n) = σ(n) > n.
- **(2) ⇒ (3):**
  - By Lemma 3, ω(n) ≤ 1, so n = q^e.
  - If e + 1 = uv with u, v ≥ 2, then σ(q^e) = (q^u − 1)/(q − 1) · (1 + q^u + … + q^((v−1)u)) is composite. So e + 1 is prime.
  - If e + 1 = 2, then q + 1 is prime, which forces q = 2 and n = 2. Otherwise e = 2k with 2k + 1 an odd prime.
- **(3) ⇒ (2):** immediate. ∎

## Remarks

- Lemma 1 is Hoft's comment (1) in the OEIS entry. The prime-power case is given here in full.
- The corollary contains Hoft's comment (2) and shows that the values a(n) > n are exactly the primes σ(p^(2k)) with 2k+1 prime, plus a(2) = 3. His subsequences A000668, A053183, A076481, A086122, A102170, A190527, A194257 and A286301 are the special cases with a fixed exponent or a fixed base.
- The values n ≤ 10⁴ with a(n) > n are 2, 4, 9, 16, 25, 64, 289, 729, 1681, 2401, 3481, 4096, 5041 and 7921. There are 69 such n up to 10⁷. Whether there are infinitely many is open: it amounts to infinitely many primes of the form (p^q − 1)/(p − 1) with both p and q prime, which contains the question of infinitely many Mersenne primes (p = 2).

## Verification

`node verification/check.cjs` (about 2 seconds for N = 10⁷; output in [verification/output.txt](verification/output.txt)) checks, for 2 ≤ n ≤ 10⁷:
- the first 32 OEIS terms;
- the theorem;
- both equivalences of the corollary;
- Lemma 4 for j ≤ 60, in exact integer arithmetic.
