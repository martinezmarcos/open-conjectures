VERDICT: CORRECT WITH MINOR ISSUES — The proof works, but the paper overstates what its key inequality alone implies and the verification labels are stale.

## Priority audit

I found no earlier proof of Hoft's implication or an equivalent theorem before 12 December 2026. This is a limited negative search result. I did find earlier statements of the prime-sigma classification.

- I retrieved [A193574](https://oeis.org/A193574) directly, checked the data, offset, comments including (1)–(6), links and attribution, and screened the revision entries on [page 1](https://oeis.org/history?seq=A193574), [page 2](https://oeis.org/history?seq=A193574&start=10), [page 3](https://oeis.org/history?seq=A193574&start=20) and [page 4](https://oeis.org/history?seq=A193574&start=30) for relevant changes. Adams-Watters supplied the definition in August 2011. Hoft's [revision 22](https://oeis.org/history/view?seq=A193574&v=22) of 5 May 2017 had the conjecture as (5). His [revision 30](https://oeis.org/history/view?seq=A193574&v=30) of 10 May made it (4). The latest displayed revision was 35, approved 12 May 2017. The entry reports testing through 20,000,000 and still calls it a conjecture.
- I read the comments and formula at [A023194](https://oeis.org/A023194), including Berman (2008), Lagneau (2011), Israel (2015) and Ordowski (2017), and the question and relevant answer by [Raymond Manzoni, 25 August 2012](https://math.stackexchange.com/a/186842). These establish the prior status of the restrictions on inputs with prime divisor sum. They do not supply the implication from the least missing divisor. I checked the titles of the eight subsequences below.
- I searched the web generally and by domain for [arXiv](https://arxiv.org/search/?query=A193574&searchtype=all), [Google Scholar](https://scholar.google.com/scholar?q=%22A193574%22+sigma), [MathOverflow](https://mathoverflow.net/search?q=A193574), [Math Stack Exchange](https://math.stackexchange.com/search?q=A193574) and [GitHub](https://github.com/search?q=A193574&type=issues). Searches included A193574, Hoft, “smallest divisor of sigma(n)” with “does not divide n”, “least divisor of σ(n) not dividing n” with “exceeds n” and “prime”, and the stronger prime-factor question about composite σ(n) having a prime factor greater than n. I screened returned titles and snippets. Direct arXiv all-field and both Stack Exchange advanced searches for A193574 yielded no hits. GitHub issue search for A193574 with sigma returned zero. The [manuscript's GitHub link](https://github.com/martinezmarcos/open-conjectures/tree/main/results/oeis-a193574-sigma-divisor) resolved to the project under review. I did not search private repositories or the full GitHub code index. Scholar returned HTTP 403 for both the identifier and the phrase search, and the Scholar domain search returned nothing. I could not inspect Scholar's results. No claim of exhaustive priority follows.

## Step-by-step audit

I read [PROOF.md](PROOF.md) lines 1–86 (M) and [the English TeX source](paper/sigma-divisor-en.tex) lines 1–169 (T) in full. Rows follow the actual text. Lemma names use M's numbering. T12–16 shares a counter, so the printed results are Theorem 1, Corollary 2 and Lemmas 3–6. This typesetting choice is consistent internally. Throughout, divisors are positive, n is an integer ≥ 2, and prime-power exponents are positive integers unless explicitly zero.

| Location and claim | What the line uses and how it could fail | Verdict and reason |
|---|---|---|
| M3–16, T18–39, 43–57, definition and statements | 1 and n are distinct divisors, so σ(n) ≥ n+1 > n. Thus σ(n) is eligible and 1 is ineligible. The minimum exists and divides σ(n). | OK. The abstract compresses the cases. The formal corollary specifies k ≥ 1. The displayed 17 terms match. |
| T39, a(n)=2 | Requires 2 ∤ n and 2 dividing σ(n). For odd n, divisor pairs sum to even numbers, with one odd unpaired divisor exactly for a square. | OK in both directions. “Typically” has no quantitative role. |
| M20–22, T63–67, notation | ω(1)=Ω(1)=0. Empty product 1. Each new ratio exceeds 1, giving 2, 3, 15/4, 35/8 successively. | OK. Strict increase holds at every integer index. |
| Lemma 1, M24–28, T69–76, minimality and split | a>n≥2. For at least two distinct prime factors, put the entire power of one into u and the rest into v. Then 1<u,v<a, both divide σ(n), hence n. Coprimality makes their lcm equal a. | OK. “Two distinct” includes more than two. The contradiction is a ∤ n. |
| Lemma 1, M29–30, T78, exact power | If a=q^k, k≥2, then q^(k−1)<a divides σ(n), hence n. Since q^k ∤ n the valuation is exactly k−1. Divide q^(k−1)≤n<q^k by the positive lower bound. | OK. 1≤r<q and q ∤ r. The strict upper bound needs a>n. |
| Lemma 1, M31–32, T78–80, cancellation and size | Coprime multiplicativity applies. All terms of 1+q+…+q^(k−1) except 1 vanish modulo q, so the sum is coprime to **all** of q^k. Thus q^k divides σ(r)>0. But q²≤q^k≤σ(r)≤r(r+1)/2≤(q−1)q/2<q². | OK. The divisors are a subset of 1,…,r. Equality in the sum bound at r=1 is harmless. For q=2 only r=1 remains, giving σ(r)=1<4. |
| Lemma 2, M34–36, T87–97 | For q prime, e≥1, 0<1−q^(−e−1)<1 and 1−1/q>0. The finite geometric ratio is strictly below q/(q−1). Multiply positive bounds over at least one exact prime power. Ordered distinct primes satisfy qᵢ≥pᵢ and x/(x−1) decreases for x>1. | OK. The second sign is ≤, with equality for the initial prime set. T92 clarifies the product in M. |
| Lemma 3, M38–40, T99–105 | Coprime prime powers give the product of sums. Each includes 1 and qᵢ, so is ≥1+qᵢ≥3, with 3 attained at 2¹. Each contributes Ω≥1. | OK. No coprimality of the sums is required. Shared primes count repeatedly. |
| Lemma 4, M42–44, T107–113 | Integer j≥2. At 2, 15/4<4. Then p_(j+2)≥7, so the ratio is ≤7/6≤5/4<2. Thus f(j+2)<2f(j+1)≤2^(j+1) by the induction hypothesis. | OK. The stated weaker bound suffices. Extending to j=1 would fail since 3>2. |
| M48–54, T117–124, equations (i), (ii) | p=a is prime, p>n≥2 so odd, and m=σ(n)/p is an integer ≥1. Positive σ(n) gives m<σ(n)/n strictly. Prime valuations add in mp, including at p even if p divides m. Hence Ω(σ(n))=Ω(m)+1 and ω(n)≤Ω(m)+1. | OK. Lemma 2 and increasing f yield σ(n)/n<f(ω(n))≤f(Ω(m)+1). Only the last comparison can tie. |
| T125, force m=1 from the display | The display permits 2<σ(n)/n<3 with ω(n)=2. | Minor issue. The factorization is also needed in the ensuing argument. |
| M56, T127, Ω(m)=j≥2 | Each prime factor is ≥2, giving m≥2^j≥f(j+1), incompatible with strict m<f(j+1). | OK. At m=4 the first bound ties and 4>15/4. For m=2ℓ with ℓ an odd prime, j=2 and m≥6>15/4. |
| M57, T129, odd prime m | Ω(m)=1 gives m<f(2)=3≤m. | OK. Strictness excludes m=3. |
| M58–59, T131–132, m=2 and one prime | 1≤ω(n)≤Ω(2p)=2. For n=q^e, σ(n)/n<q/(q−1)≤2=m, while (i) gives >2. | OK even for q=2, where the weak inequality ties. |
| M60, T133, m=2 and two primes | Distinct exact prime powers give two integer factors ≥3 of product 2p. As p is an odd prime, the only ordered proper pairs are (2,p),(p,2). | OK. Neither pair works. This uses more than the display. |
| M62, T135, m=1 | Ω=0 exactly for 1, Ω=1 exactly for primes, and all other positive integers have Ω≥2. | OK. Exhaustive, and σ(n)=1·p=a. |
| M66–67, T139–141, (1) ⇔ (2) | Forward needs both theorem and Lemma 1. Conversely the only divisors are 1 and σ(n)>n. | OK. Equality a=σ(n) also implies a>n independently. |
| M68–71, T143–147, (2) ⇒ (3) | 1≤ω(n)≤Ω(σ(n))=1. For n=q^e, e+1≥2. If e+1=uv with u,v≥2, T145 multiplies sums with exponents i+uj covering 0,…,uv−1 once each. The factors are ≥1+q and ≥1+q^u respectively. | OK. Thus e+1 is prime. At 2 an odd q gives even q+1≥4, leaving q=2. Otherwise e=2k≥2. |
| M72, T149, (3) ⇒ (2) | σ(2)=3. The other branch explicitly assumes the prime geometric sum. | OK. Dropping this condition fails at n=49, σ=57=3·19. |
| M76–78, T41, 84, 152, attribution and values | Hoft (1) states Lemma 1. His (2) concerns n>2 and equality, which implies the strict threshold. Read “only” as necessity. | OK. Sufficiency still requires primality. The n=2 exception is outside the n>2 clause. |
| M78, T59, infinitude | Both p and q in the repunit expression must be prime. Each fixed output S has only finitely many preimages since n<S. | OK as an equivalence under that convention. The search found no resolution. The Mersenne subcase alone cannot establish that the larger problem is open. |
| M82–86, T155–158, computation | Existing assertions at verification/check.cjs lines 39–60 check the prefix, theorem, first equivalence and necessary shape under primality. The reverse shape direction is immediate from its prime-sum condition and σ(2)=3. | Minor issue with labels below. Counts agree. Timing is environment-dependent. |

T1–17 and the remaining section and environment commands add no mathematical assumptions. T162 records authorship and review disclosures, which I cannot independently authenticate. T166 points to the correct entry.

## Errors and fixes

1. **T125, immediately after equation (2), label eq:key.** Taken literally, the display does not force m=1. Set n=12 and try m=2. Then σ=28, ω=2, and 2<28/12<3=3 satisfies the entire display. Here σ/m=14 is composite, so this example attacks only the wording. Replace the sentence with “We use (2) to reduce to m=1 or 2 and exclude 2 using σ(n)=2p with p prime.” T131–133 already supplies that proof.
2. **verification/check.cjs lines 6–8, 48, 51, 54, 60, 64 and verification/output.txt line 3**, referenced at M82. The labels refer to two corollaries and call the product bound Lemma 3. Use “Corollary (1) ⇔ (2), (2) ⇒ (3)” and “product bound, M Lemma 4 / printed Lemma 6.” The check itself compares the right quantities. The original files are untouched.
3. **Scope clarification for M78 and T59.** Say “with p and q prime” explicitly in the infinitude sentence. The preceding classification supplies this context. If arbitrary bases are admitted, every prime S≥3 is obtained from p=S−1, q=2, making that reading trivially infinite. This does not affect the formal corollary.

## Independent computation

[Source](review/audit.cjs) · [stdout](review/output.txt) · [all hits](review/hits.csv) · [all near misses with a, σ and cofactor](review/near.csv)

Run `node --single-threaded audit.cjs` inside `review/` with Node.js 22.24.0. The script writes the CSVs. To save stdout in PowerShell, pipe it to `Set-Content -Encoding ascii output.txt`. I wrote and ran the independent check before inspecting the old script's assertions and labels.

The odd-composite sieve stores least prime factors through 100,000,000. Larger odd inputs use trial division. For each n I formed σ by multiplying finite sums, then inspected powers of each prime in σ. Any failing divisor contains a failing prime power by unique factorization, and that power is itself eligible. A remaining least prime ≥ the current best cannot improve it. This algorithm needs no threshold conjecture. Through 10,000 I also summed divisors and searched d in ascending order directly. The shape predicate separately evaluates the geometric quotient for even powers. Its numerator before subtraction is n times the base, at most 10¹², and the maximum σ observed was 487,710,720. All these integers fit exactly. Product comparisons and gap comparisons use BigInt cross multiplication.

| Inclusive range starting at 2 | Inputs with a>n | Failed theorem or equivalence checks |
|---|---:|---:|
| 10,000 | 14 | 0 |
| 10,000,000 | 69 | 0 |
| 20,000,000 | 82 | 0 |
| 100,000,000 | 138 | 0 |

The parity test also passed throughout. The first 32 terms in stdout match A193574. The complete input list through 10,000 is **2, 4, 9, 16, 25, 64, 289, 729, 1681, 2401, 3481, 4096, 5041, 7921**. The counts concern inputs. For instance 16 and 25 both yield 31.

For each hit through 10⁷ I enumerated every positive m dividing M=σ(n)/a(n) and checked m<σ(n)/n<f(ω(n))≤f(Ω(m)+1). **69 pairs passed.** All had M=m=1 and ω=1, so the last comparison always tied. This experiment has no coverage of hypothetical M>1 under the theorem's hypothesis. In particular Ω(m)≤Ω(M) would go the wrong way to deduce the final inequality for arbitrary divisors from the pre-conclusion bound alone. Separately, for all 999 integers 2≤j≤1000, the numerator of f(j+1) was strictly less than its denominator times 2^j. The script generates the first 1001 primes and checks unreduced products exactly.

### Slack through 10⁷

For m=M the signed gap is σ(n)/n−M=M(a(n)−n)/n. I measured both the signed minimum and the distance to zero. In stdout, x is the numerator over n, with absolute value taken for the abs field.

| Strict threshold | Pairs | Smallest signed gap | Smallest absolute gap |
|---|---:|---|---|
| a>n, m=M | 69 | 3138/9840769 | 3138/9840769 |
| a>n/2, m=M | 80 | −20/12 at 12 | 3138/9840769 |
| a>n/2, all m dividing M | 97 | −20/12 at 12 | 3138/9840769 |
| a>n/10, m=M | 115 | −1272/60 at 60 | 3138/9840769 |

All absolute minima occur at n=9840769, σ=9843907, m=1. For M itself, the smallest positive gap is the same in all three threshold sets. No uniform positive margin is needed.

### All 46 near misses

For 2≤n≤10⁷, 10a(n)>n and a(n)≠σ(n), the inputs are

```text
3, 5, 6, 7, 8, 10, 11, 12, 13, 14, 15, 17, 18, 19, 20, 22,
24, 26, 28, 30, 36, 48, 52, 60, 81, 90, 112, 192, 240, 448,
960, 1458, 7290, 9604, 12288, 28672, 61440, 196608, 257049,
458752, 786432, 983040, 1062882, 1835008, 3932160, 5314410
```

The largest ratio is 797161/1062882, just below 3/4. Here n=2·3^12 and σ=3·797161. The factor 3 divides n, and the missing prime is below n. All 46 reverse the strict comparison in (i) for M. At n=6, a=4, the Lemma 1 decomposition gives q=2 and r=3, violating r<q. At n=81, a=11 and σ=11², so the prime divides its cofactor and Ω still adds correctly.

## Direct attack and assessment

Trying to realize the surviving numerical case m=2 requires ω(n)=2 since a single prime power is deficient. It also requires one of two local sums to equal 2. The smallest possible local sum is 3. This rules out the last case at every scale.

There is a stronger obstruction independent of the table's proof. For **any** prime p>n dividing σ(n), Euclid's lemma puts p in some σ(q^e) with q^e exactly dividing n. If n/q^e≥2, then

`p ≤ σ(q^e) < 2q^e ≤ n`.

Thus n=q^e. Now `mp=σ(n)<2n<2p`, forcing m=1. This also shows directly that no arbitrarily large example can evade the argument. It uses the local strict geometric bound even at q=2.

The output description follows in both directions from the corollary, with prime base, k≥1 and prime sum required. The fixed exponents 2, 4, 6, 10 give [A053183](https://oeis.org/A053183), [A190527](https://oeis.org/A190527), [A194257](https://oeis.org/A194257), [A286301](https://oeis.org/A286301). Bases 2, 3, 5, 7 give [A000668](https://oeis.org/A000668), [A076481](https://oeis.org/A076481), [A086122](https://oeis.org/A086122), [A102170](https://oeis.org/A102170). Composite length factors the sum as in T145. Length 2 contributes only 3 at base 2.

**Publication judgment.** Hoft's own observation (1) is the closest prior step. Manzoni and A023194 already cover the prime-sigma side. Once the prime is available, the local bound above settles the remaining implication in a few lines. I would recommend an OEIS proof and possibly a brief problem-column solution. A standalone research article would need a stronger contribution. I found insufficient evidence to call the implication established folklore.
