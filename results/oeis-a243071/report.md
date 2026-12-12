STATUS: PARTIAL — proved for odd prime powers and several exponent classes, with finite checks through \(K=44\) and farther in restricted families; missing: exclusion of balanced composite factorizations with unrestricted prime indices.

# Fixed points of A243071

## 1. Status and literature audit

**(a)** means proved here, **(b)** proved using the specified published theorem, **(c)** conjectural or an assessment, and **(d)** a finite computation or a record of the source inspection. A label applies to the whole paragraph or proof it introduces. The finite exclusions below are explicitly separated from the analytic results.

**(d) Source audit, 12 December 2026.** I found no complete proof. The question predates the date in the prompt. I read the definition, comments, formulas and relevant programs of [A243071](https://oeis.org/A243071), checked the [latest history](https://oeis.org/history?seq=A243071) and screened older pages at offsets 10, 20, 30, 40 and 50 for fixed-point or conjecture text. Revision 51 on 30 November 2026 added the conjecture here. The editor's note explains the choice of entry. [A163511](https://oeis.org/A163511) already discusses this fixed set, and [A007283](https://oeis.org/A007283) identifies the known points in a comment dated 6 September 2023. [A364294](https://oeis.org/A364294) states the equivalent uniqueness-of-zero question. The [Left to Solve entry](https://lefttosolve.com/p/oeis-a364294) described it as open.

**(d)** I checked the encoding recurrences and definitions in [A156552](https://oeis.org/A156552), [A054429](https://oeis.org/A054429) and [A064989](https://oeis.org/A064989), and the composition definitions and relevant cross-references of [A245611](https://oeis.org/A245611), [A253566](https://oeis.org/A253566) and [A334859](https://oeis.org/A334859). I also inspected the normalization in [A348717](https://oeis.org/A348717), the stronger conjecture in [A364297](https://oeis.org/A364297), the divisibility examples in [A364963](https://oeis.org/A364963), and power restrictions in [A365808](https://oeis.org/A365808), [A365801](https://oeis.org/A365801), [A366287](https://oeis.org/A366287) and [A366391](https://oeis.org/A366391).

**(d)** Direct arXiv all-field searches for [A243071](https://arxiv.org/search/?query=A243071&searchtype=all) and [A163511](https://arxiv.org/search/?query=A163511&searchtype=all) gave no results. I searched the web and GitHub issues and pull requests using these identifiers and A364294, and searched for A364297 proofs. The following material goes beyond sequence programs.

- **(d)** [PR 159549](https://github.com/lefttosolve2/open-math-agents/pull/159549) reports prime-power and semiprime exclusions and a finite two-prime check. [PR 160881](https://github.com/lefttosolve2/open-math-agents/pull/160881) reports an interval bound of order \(N^{\log_3 2}\) via suffixes. I read their descriptions. The adaptive stopping rule in §4 uses the same suffix divisor idea.
- **(d)** I inspected definitions and theorem headers in the changed Lean files of [PR 228012](https://github.com/lefttosolve2/open-math-agents/pull/228012), [PR 228339](https://github.com/lefttosolve2/open-math-agents/pull/228339) and [PR 228318](https://github.com/lefttosolve2/open-math-agents/pull/228318). The last two address H1 and H2. H3 in the reduction is a separate balanced case. I also read the summary and initial reduction in [PR 34 on A364297](https://github.com/NOELOO6/lean-conjecture-proofs/pull/34). I did not run Lean or rely on any of these claims in a proof. This was a targeted search, not a certification of priority.

## 2. Verification of the starting facts

**(a) 1. Domain and odd reduction.** Write \(D\) for the prime shift down and \(U\) for the shift up. Interpret the even recursion only at \(2m\) with \(m\ge2\), since at 2 it would conflict with the initial condition. The odd recursion starts at 3. Iteration gives
\[
 a(2^j m)=2^j a(m)\quad(m>1\text{ odd},\ j\ge0),\qquad
 a(2^j)=2^{j-1}\quad(j\ge1).
\]
Also \(a(1)=0\). Thus fixedness for a non-power of two depends exactly on its odd part. The word “permutation” uses two offsets. The bijection is from positive to nonnegative integers. Its inverse satisfies \(g(0)=1,\ g(1)=2,\ g(2x)=2g(x),\ g(2x+1)=U(g(x))\) for \(x\ge1\). Indeed \(D\) bijects odd integers greater than 1 with integers greater than 1, with inverse \(U\). The two recursive branches are distinguished by output parity after the base cases. Induction on the output gives a unique preimage by these rules, since \(a(m)\ge1\) for \(m\ge2\) by induction on \(m\). This is the recurrence of A163511.

**(a) 2. Exact word.** Let \(n>1\) be odd, \(n=\prod_{i=2}^K p_i^{e_i}\), \(e_K\ge1\), \(s=\Omega(n)=\sum e_i\), \(r=\omega(n)=\#\{i:e_i>0\}\). Define
\[
 F_K=1+2^{e_K},\qquad F_i=1+2^{1+e_i}F_{i+1}\quad(2\le i<K).
\]
Then \(a(n)=F_2\). In fact the odd number whose factorization at stage \(i\) is \(\prod_{h=i}^K p_{h-i+2}^{e_h}\) shifts to \(2^{e_i}\) times the next odd number for \(i<K\). At \(i=K\) it shifts to the pure power \(2^{e_K}\), accounting for the exceptional final gap. Each shift in \(F_i\) is positive, so adding 1 creates a new bit without carry. There are \(K\) ones, at \(c_0=0\), \(c_j=c_{j-1}+1+e_{j+1}\) for \(1\le j\le K-2\), and \(c_{K-1}=c_{K-2}+e_K\). The length is \(L=K-1+s\). In particular \(a(9)=5,\ a(15)=13,\ a(25)=11\). The prime case gives \(a(p_k)=2^k-1\), including \(k=1\) by definition.

**(a)** For the other encoding, A156552 has value 1 at 2. Above 2 its even and odd rules append respectively 1 and 0 to the code of the same smaller argument used by \(a\). Thus the leading 1 agrees and every lower bit is complemented. Reversing the order of the integers within a fixed bit length does precisely this, proving the A054429 composition for \(n\ge2\).

**(a) 3. Self-description.** Equality of positive integers is equality of their binary expansions. Since \(n\) is odd, its popcount and successive gaps specify that expansion uniquely. Hence the three tests in the question are necessary and sufficient. In particular \(v_2(n-1)=1+e_2\) for fixed \(n\) with \(K\ge3\). At \(K=2\) the final-gap rule replaces it.

**(a) 4. Size.** The length condition \(2^{K-2+s}\le n<2^{K-1+s}\) is equivalent to
\[
 K-2\le \sum e_i\log_2(p_i/2)<K-1. \tag{1}
\]
It leaves infinitely many vectors. For all sufficiently large \(K\), take \(e_K=1\), other exponents zero except \(e_2\), and increase \(e_2\) from zero until reaching the lower endpoint. The initial sum is below it by the elementary prime bound in §4, and the step is strictly between 0 and 1.

**(d) 5. Independent check.** The direct scan in §5 includes every odd input through \(10^8\) and continues to \(2^{32}-1\). The only hit is 3. The recursive cross-check includes every input from 1 through 311. I found no numerical error in the proposed starting examples.

## 3. Ideas considered

**(c) Low bits and divisibility. High promise for counting.** A low zero forces a factor of the inverse, giving a congruence modulo an odd product as well as the binary modulus. I pursued stopping each branch at a different depth. A long string of ones imposes no new odd factor, so a density estimate alone cannot imply uniqueness.

**(c) Top bits and signed powers. High promise for sparse support.** A word with few runs is a short alternating sum of powers of two. I pursued a logarithmic lower bound for its distance from successive truncations. It gives effective finiteness for each fixed \(r\), but the constants leave a large finite interval even at \(r=2\).

**(c) Modular restrictions. Moderate promise.** Common divisors of all exponents erase the gap lengths modulo a Mersenne number. I pursued this for perfect powers and also tested parity patterns modulo 3. Mixed parity leaves compatible residues, and a single modulus cannot control size.

**(c) Monotonicity under the shift. Low promise.** A step of the inverse replaces a factor \(p_i\) by \(p_{i+1}\) for every copy, while appending a binary one roughly doubles the input. The product of the ratios can lie on either side of 2. This spoils a simple induction on the sign of the difference. The exact examples \(a(5)=7>5\) and \(a(9)=5<9\) also rule out a one-sided comparison on all odd inputs.

**(c) Matching factorizations. High promise for finite exclusion.** The largest prime power can be indexed by its low residue and matched against all smaller factors. The number of searches then grows much more slowly than a direct Cartesian product. I used this for two and three distinct primes. It still has no uniform cutoff in the number of factors.

## 4. Main results

### 4.1 Elementary exclusions

**(a) Prime bound.** For \(k\ge20\), \(p_k\le k^2\).

**Proof.** Put \(m=\lfloor k^2/2\rfloor\). The product \(\binom{2m}{m}=\prod_{j=1}^m(1+m/j)\) is at least \(2^m\). For each prime \(p\), counting factors of \(p^h\) in the factorials shows that the valuation is the sum of \(\lfloor2m/p^h\rfloor-2\lfloor m/p^h\rfloor\), each 0 or 1. Hence the contributing power of \(p\) is at most \(2m\). Thus \(2^m\le(2m)^{\pi(2m)}\). Now \(m/k\ge k/2-1/k>2\log_2 k\) for \(k\ge20\), by evaluation at 20 and comparison of derivatives. Therefore \(\pi(2m)\ge k\). \(\square\)

**(a) Prime powers.** The only fixed odd prime power is 3.

**Proof.** For \(n=P^b,\ P=p_K\), the word gives
\[
 P^b+1=2^{K-2}(2+2^b) \tag{2}
\]
if fixed. For \(K\ge4\) an even \(b\) is impossible modulo 4. For odd \(b\), \((P^b+1)/(P+1)\) is odd by the alternating sum, so \(2^{K-2}\mid P+1\). For \(K\ge20\), \(P+1\le K^2+1<2^{K-2}\) by the bound and induction. For \(8\le K\le19\), \(P\le67\) and at \(K=8\) use \(P=19\) separately. For \(K=6,7\) the primes are 13 and 17. All give \(P+1<2^{K-2}\). For \(2\le K\le5\), \((P/2)^2>2^{K-1}\) for the respective primes \(3,5,7,11\), so (1) forces \(b=1\). Of \(3,7,15,31\) only the first equals its corresponding prime. \(\square\)

**(a) Parity of the exponents.** An odd square greater than 1 cannot be fixed. If the only odd exponent is \(e_i\), fixedness requires
\[
 \begin{cases}
 3\mid n,&i\text{ even},\\
 3\nmid n,\ p_i\equiv1\pmod3,&i\text{ odd}.
 \end{cases}
\]

**Proof.** If all exponents are even, the lower \(K-1\) bits contribute \(\sum_{j=0}^{K-2}(-1)^j\) modulo 3 and the last bit contributes \((-1)^{K-2}\). Their sum is always \(-1\bmod3\), impossible for a square. With exactly one odd exponent at \(i\), the signs flip from bit number \(i-1\) onwards, numbering from 0. The resulting sum is \(2\sum_{j=0}^{i-2}(-1)^j+1\), which is 0 for even \(i\) and 1 otherwise. Since \(n=p_i x^2\), the stated restrictions follow. \(\square\)

**(a) Perfect powers.** If \(n=x^d\) is fixed, \(d\ge2\), then
\[
 x^d\equiv 3\cdot2^{K-2}-1\pmod{2^d-1}. \tag{3}
\]
In particular cubes are impossible. For an odd prime \(d\) with \(2^{d-1}\not\equiv1\pmod{d^2}\), none of \(K\equiv0,1,2\pmod d\) is possible.

**Proof.** The positions reduce modulo \(d\) to \(0,1,\ldots,K-2,K-2\). Summing proves (3). For \(d=3\) the right side takes residues \(2,5,4\bmod7\), whereas cubes give \(0,1,6\). For the last assertion every prime \(\ell\mid2^d-1\) has order of 2 exactly \(d\), hence \(\ell\equiv1\pmod d\). Some such \(\ell\) is not 1 modulo \(d^2\), since otherwise their product with multiplicities would give \(2^d-1\equiv1\pmod{d^2}\), contrary to the hypothesis. In the three classes the right side is respectively \(-2^{-2},2^{-1},2\) modulo \(\ell\). Each has \(d\)-th power residuosity equivalent to that of 2, since \(d\) is odd and coprime to the exponents of 2 displayed. But a nonzero \(d\)-th power raised to \((\ell-1)/d\) is 1 by Fermat's elementary identity (multiplication permutes the nonzero residues), while \(2^{(\ell-1)/d}\ne1\) by its order. \(\square\)

### 4.2 A uniform interval bound

**(a) Theorem.** For each \(\varepsilon>0\), the number of odd fixed points in any interval \([X,X+N)\), \(N\ge1\), is at most
\[
 1+2N^\varepsilon
 \sum_{t\ge1}2^{-\varepsilon t}
 \prod_{j=1}^t\left(1-(2p_{j+1})^{-\varepsilon}\right)^{-1}. \tag{4}
\]
The series converges. This estimate holds even for the larger set passing the suffix divisibility tests used in the proof.

**Proof.** Grow binary suffixes to the left from the single bit 1. For a suffix \(w\) of length \(h\), let \(D(w)\) start at 1 and acquire a factor \(p_{j+1}\) whenever a zero is adjoined with \(j\) ones already present. In a completed word for a fixed point each such zero belongs to the gap after those \(j\) ones. The number of zeros in that gap is the corresponding exponent, or one less in the final gap. Thus \(D(w)\mid n\). Partial gaps cause no problem because only zeros already seen are counted.

The binary suffix specifies \(n\bmod 2^h\), and divisibility specifies \(n\bmod D(w)\). The moduli are coprime. With \(W(w)=2^hD(w)\), stop at the first node with \(W(w)\ge N\). At most one integer in the interval can have this suffix and pass the divisibility test. A shorter word may end at an internal node, which accounts for at most one additional integer there. No padding by leading zeros is used. Weight at least doubles per step, so the finite full binary tree with \(I\) internal nodes has \(I+1\) leaves. The count is at most \(2I+1\).

For an internal node \(1\le(N/W(w))^\varepsilon\). Sum over all suffixes, including ones that would have stopped. For a fixed number \(t\) of ones the word is specified by the zero counts after the first, second, through \(t\)-th ones, reading from the right. Each count is any nonnegative integer. Summing the resulting geometric series gives (4). The ratio of successive summands tends to \(2^{-\varepsilon}<1\) because \(p_{t+2}\to\infty\). \(\square\)

**(a) Consequence.** For every \(\delta>0\) the sum of \(n^{-\delta}\) over positive fixed points converges. For odd points apply (4) with \(\varepsilon=\delta/2\) to dyadic intervals and sum a geometric majorant. The even extensions contribute the finite multiplier \(1/(1-2^{-\delta})\).

### 4.3 Effective finiteness at each fixed number of distinct primes

**(b) Published input.** I use the real rational specialization of [Bugeaud, Mignotte and Siksek, *Classical and modular approaches to exponential Diophantine equations I. Fibonacci and Lucas perfect powers*, Annals of Mathematics 163 (2006), Theorem 9.4, p. 989](https://annals.math.princeton.edu/wp-content/uploads/annals-v163-n3-p05.pdf#page=21), a form of Matveev's theorem. I checked the statement and the preceding definitions. For positive rationals \(\alpha_1,\ldots,\alpha_t\), integer \(b_i\), \(B=\max_i|b_i|\ge1\), and \(\Lambda=\prod_i\alpha_i^{b_i}-1\ne0\), take \(A_i\ge\max\{h(\alpha_i),|\log\alpha_i|,0.16\}\), where \(h(u/v)=\log\max(u,v)\) in lowest terms. Then
\[
 \log|\Lambda|>-C_t(1+\log B)\prod_i A_i,\qquad
 C_t=1.4\cdot30^{t+3}t^{4.5}.
\]
Here and below unmarked logarithms are natural.

**(b) Theorem.** For any odd fixed point with \(K\ge20\), length \(L\) and \(r\) distinct prime factors,
\[
 L<\left[\frac{C_{r+2}}{\log 2}(1+\log L)(2\log L)^r\right]^{2r+1}. \tag{5}
\]
Hence for each fixed \(r\) the odd fixed points form an effectively bounded finite set. Along any unbounded family of odd fixed points,
\[
 \liminf r\sqrt{\frac{\log\log L}{\log L}}\ \ge\ \frac1{\sqrt2}.
\]

**Proof.** Only nonzero exponents can create zero runs between the ones of \(n\), so there are at most \(r+1\) runs of ones. Expand each run by \(2^u+\cdots+2^{v-1}=2^v-2^u\). This gives
\[
 n=\sum_{j=1}^m(-1)^{j-1}2^{b_j},\qquad
 L=b_1>b_2>\cdots>b_m=0,\quad m\le2r+2.
\]
Gaps of at least one zero separate distinct runs, giving strict inequalities. Let \(S_j\) denote the partial sum, \(D_j=L-b_j\). For \(j<m\), alternating decrease gives \(2^{L-1}\le S_j\le2^L\) and \(0<|n-S_j|\le2^{b_{j+1}}\). In particular the nonvanishing required by Matveev holds even when the remaining tail has just one term.

Write \(S_j=2^{b_j}H_j\), \(1\le H_j\le2^{D_j}\). Apply the stated bound to \(n/S_j-1\), with bases the \(r\) distinct prime factors of \(n\), then 2 and \(H_j\), with exponents their positive multiplicities, \(-b_j\) and \(-1\). If \(H_j=1\), omit it and enlarge the constant to \(C_{r+2}\). All multiplicities are at most \(L\), and \(p_K\le K^2\le L^2\). Thus \(B\le L\) and the respective height bounds \(2\log L,\log 2,\max(1,D_j)\) suffice. Put \(M=C_{r+2}(1+\log L)(2\log L)^r/\log2\). Comparing the logarithmic lower bound with the upper bound \(2^{1-D_{j+1}}\) gives
\[
 D_{j+1}<1+(\log 2)M\max(1,D_j)<M\max(1,D_j),
\]
since \(M>4\) and \(\log2<3/4\). Here the factor \(\log2\) on the right comes from taking the height bound for the base 2 exactly. As \(D_1=0\) we get \(D_2<M\), and \(D_j\ge1\) thereafter. Iterating from \(D_2\) to \(D_m=L\) proves (5).

For fixed \(r\), the right side is at most a computable constant times \((\log L)^{(r+1)(2r+1)}\). One can find an effective cutoff by increasing \(\log L\) beyond that exponent, where the exponential divided by the corresponding power is increasing to infinity. The smaller \(K\) are bounded by (1), since each factor contributes at least \(\log_2(3/2)>0\). Finally taking logarithms of (5) gives
\[
 \log L < (2r+1)\big((r+1)\log\log L+O(r+1)\big),
\]
with an absolute implied constant since \(\log C_{r+2}=O(r+1)\). Finiteness for bounded \(r\) implies \(r\to\infty\) along any sequence with \(L\to\infty\), which gives the liminf. \(\square\)

**(b) Scale of the unresolved range.** For \(r=2\) the estimate gives \(\log L<320\), and for \(r=3\) it gives \(\log L<520\), when \(K\ge20\). Indeed \(M<e^{45}(\log L)^{r+1}\) for these two values by \(30<e^4,\ 5<e^2,\ 1+\log L<2\log L\) and \(1.4\cdot2^{r+1}/\log2<e^4\). With \(x=\log L\), the inequality \(x<(2r+1)(45+(r+1)\log x)\) fails at 320 or 520 respectively (\(\log320<6,\ \log520<7\)) and thereafter by differentiation. Even these finite upper bounds vastly exceed the computations below.

## 5. Computation

**(d) Reproduction.** All runs used Node.js 22.24.0 in single-threaded mode. In [computational/](computational/) run the following PowerShell loop. Each script is self-contained. The links in the table give the source and full stdout, including intermediate counts.

```powershell
foreach ($name in 'scan','enumerate','few','two','sparse','powers') {
    node --single-threaded "$name.cjs" | Set-Content -Encoding ascii "$name.txt"
    if ($LASTEXITCODE) { throw $name }
}
```

| Label and source | Exact scope for odd inputs | Output |
|---|---|---|
| **(d)** [scan](computational/scan.cjs) | Recursion vs word for every 1–311, direct scan of odd 3 through \(2^{32}-1\), 1 handled separately | [Only 3](computational/scan.txt) |
| **(d)** [enumerate](computational/enumerate.cjs) | All \(2\le K\le44\), then squarefree \(45\le K\le51\) | [Only 3](computational/enumerate.txt) |
| **(d)** [few](computational/few.cjs) | \(45\le K\le127,\ \Omega(n)\le8\) | [No hits](computational/few.txt) |
| **(d)** [two](computational/two.cjs) | \(45\le K\le2048,\ r=2\), indexed separately by \(K\) | [No hits](computational/two.txt) |
| **(d)** [sparse](computational/sparse.cjs) | \(45\le K\le16384,\ r=2\) and \(45\le K\le512,\ r=3\) | [No hits](computational/sparse.txt) |
| **(d)** [powers](computational/powers.cjs) | Prime \(2\le d\le251\), testing prime divisors \(\ell\le10^6\) of \(2^d-1\) until obstruction or exhaustion | [Residue certificates](computational/powers.txt) |

**(d) Direct scan.** Of 2,147,483,647 odd inputs from 3, exactly 41,120,017 were divisible by the prime indexed by their popcount. Of these, 80,216 factored completely over the primes up to that prime, and 913 had the required bit length. Exact word comparison left 3. This method never needs to construct the enormous value of \(a(n)\) at a large prime. The separate recursion uses factor-by-factor downward prime shifts.

**(a) Why the general enumeration covers its range.** Start with one \(p_K\) and append additional prime indices in nondecreasing order, including \(K\). This represents each exponent vector uniquely. In squarefree mode exclude \(K\) from the extra indices and use strictly increasing indices. With current product \(x\) and multiplicity \(s\), a necessary condition is \(x/2^s<2^{K-1}\). Each further factor multiplies the left side by at least \(3/2\). The program tracks an upper estimate of \(S\,2^{K-1+s}/x\), with \(S=2^{\min(8,52-K)}\). It starts at \(\lceil S2^K/p_K\rceil\) and updates \(B\mapsto\lceil2B/p_i\rceil\). Upward rounding may add nodes. It cannot remove a valid one. A child with budget \(\le S\) and every larger choice of its index may be discarded. Budgets decrease while above \(S\) except possibly at very small integers, where the exact range here has \(S\ge2\) and \(B\ge3\), giving \(\lceil2B/3\rceil<B\). Numerators are at most \(2^{52}\). Division cannot round a nonintegral quotient down to an integer before the ceiling, since its distance to that integer is at least \(1/p_i\), larger than the rounding error.

Starting with the \(K\)-one word, adding \(p_i\) inserts one zero immediately below the one numbered \(i-1\). That one is currently at position \(i-1+s-1\) because all earlier additions are at indices \(\le i\). Doubling the upper block adds its former value to the word. This operation and product multiplication are valid modulo \(2^{32}\), using signed residues consistently. Every match of residues is rebuilt with arbitrary-precision integers and checked for full equality. The columns are \(K\), squarefree flag, nodes visited, residue matches and hits.

**(a) Few factors.** For \(s\le8\) the largest possible normalized product is \((p_K/2)^8\). For \(K\ge128\), \(16\log_2 K<K-2\) by differentiation and the initial inequality. Thus \(p_K\le K^2\) rules out this whole tail by (1). In the remaining search a partial product \(x\) of depth \(h\) must satisfy \(x p_K^{8-h}\ge2^{K+6}\), since padding a shorter completion to eight factors with \(p_K\) increases its normalized product. The script uses this necessary bound through depth four. At depths below four it explicitly checks that the partial product itself is too small. The first four factors fit exactly in binary64 since \(p_{127}<2^{10}\). Later products use low residues and exact reconstruction on collision. The output marks a size exclusion or reports the recursive node count from depth four, collisions and hits.

**(d) Combined implications.** The tables and the analytic tail exclusion give no additional odd fixed point for \(\Omega(n)\le8\), regardless of \(K\). Any additional odd point must have \(K\ge45,\ s\ge9\), so \(L\ge53\) and \(n\ge2^{52}\). The indirect exclusion below \(2^{52}\) uses factorization coverage, not a literal scan of every integer. It also follows that any further squarefree odd point has \(K\ge52\).

**(a) Two and three distinct primes.** Write \(n=p_i^a p_j^c p_K^b\), with \(2\le i<j<K\), \(a,b,c>0\). In the two-prime case omit \(p_j^c\) and set \(c=0\). The exact word has value
\[
 2^{K-2+a+c}(2+2^b)-1
 -2^{i-1}(2^a-1)-2^{j-1+a}(2^c-1). \tag{6}
\]
Indeed before inserting the two lower gaps the word has value \(2^{K-2}(2+2^b)-1\). Inserting \(a\) zeros multiplies the word by \(2^a\) except that the low \(i-1\) ones must stay in place. Equivalently it changes the leading term and subtracts the missing block \(2^{i-1}(2^a-1)\). The second missing block begins \(a\) positions farther left than \(j-1\), giving (6) by summing the one-bits of the lower block with both omissions.

For \(K\ge45\) the leading term vanishes modulo \(2^{32}\). Hence the last three terms times the inverse of \(p_i^a p_j^c\) must equal \(p_K^b\) in that ring. Each odd prime inverse is obtained from 1 by five steps \(u\mapsto u(2-pu)\), squaring the error \(1-pu\) each time. Hash collisions are traversed in full. In the combined search all possible \(p_K^b\) are stored, with their index and exponent, before matching the lower factors.

Let \(w_h=\lfloor64\log_2(p_h/2)\rfloor\), computed from the exact bit length of \(p_h^{64}\) minus 65. The positive weights permit finite loops. For \(W=aw_i+cw_j+bw_K\), condition (1) requires
\[
 W<64(K-1),\qquad W+a+b+c>64(K-2).
\]
Consequently bounding the lower factors by \(64(N-1)\) for the largest index \(N\) searched loses nothing. The stored index and top exponent fit in 16 bits, since \(K\le16384\) and \(w_K\ge64\) for \(K\ge45\). Exact comparison at the end of the combined search uses the nested recurrence independently of (6).

**(d)** The two-prime combined search stored 8,589,219 top powers and made 18,422,091 lookups. Of 38,163 residue matches, 39 passed the two weight inequalities. The three-prime search stored 12,810 powers and made 233,444,897 lookups. Of 736 matches, two passed. All 41 exact comparisons failed. The separate two-prime implementation through \(K=2048\) found 13 residue matches and none passed the weight bounds.

**(a) Power certificates.** For prime \(d\), each prime divisor \(\ell\) of \(2^d-1\) is \(1\bmod d\). Test the possible residues \(u=K-2\bmod d\) from (3). For each such \(\ell\) keep \(u\) only if \(z=3\cdot2^u-1\) is zero or \(z^{(\ell-1)/d}=1\bmod\ell\). This necessary condition follows from the same finite-field argument as in §4.1. Testing only some prime divisors remains sound for exclusions. Modular products are less than \(10^{12}\) before reduction.

**(d)** The empty survivor lists exclude all positive powers \(x^d>1\) as odd fixed points for the following prime exponents, and therefore also for all multiples of any of them.
\[
 2,3,7,11,19,23,29,43,47,53,73,113,151,163,179,181,211,223,233,239,251.
\]
The columns in [powers.txt](computational/powers.txt) are \(d\), prime divisors used, survivor count and surviving \(u\). For instance \(d=5\) leaves \(u=1\), so the method alone does not eliminate fifth powers.

## 6. Self-check and failed attacks

**(a) A tempting strengthening fails.** It would suffice if \(g(n)\mid n\) forced equality or a contradiction for odd \(n>1\). But \(16383=2^{14}-1=3\cdot43\cdot127\) and \(g(16383)=p_{14}=43\), as also illustrated in [A364963](https://oeis.org/A364963). This example passes every suffix divisor test. Even a very strong counting estimate for that sieve leaves room for exceptions.

**(a) A modular stress test.** In the fifth-power case \(K-2\equiv1\bmod5\) gives \(z=5\bmod31\). Indeed \(5^3\equiv1\bmod31\), so \(25^5\equiv5\bmod31\). Thus (3) has a genuine local solution in that class. More generally the common-exponent argument cannot be applied to squarefree inputs by treating their zeros as a common divisor condition.

**(d) Implementation faults found during the audit.** An early version of the two-prime exact check used \(1+2^b\) instead of \(2+2^b\) in (6). At \(n=15\) that expression would give 9 instead of 13. I corrected it and reran the search. The coefficient drops out of the low-residue check throughout its actual search range. The sparse script checks (6) against explicit bit positions for \(3\le K\le15,\ 2\le i\le j<K,\ 1\le a,b\le4\), with \(c=0\) for \(j=i\) and \(1\le c\le4\) otherwise. All 24,752 checks passed. A separate initial assertion in the general enumeration wrongly required popcount equality after a 32-bit match and a length match. I changed this to rejection and reran the affected squarefree range \(K=50,51\). The completed rows through 49 were unaffected. The default script reproduces all rows in order.

**(a) Analytic checks.** A final gap of 1 means the top two ones belong to one run, which only decreases the run count used in (5). The first signed prefix has normalized height zero, so the height majorant must use \(\max(1,D_j)\). The logarithmic form is never applied at the full sum, where it would vanish. The stopping argument counts possible terminations at internal nodes. Ignoring them would discard short words.

## 7. Exact missing step

**(c) Balanced factorization conjecture.** Let \(K\ge45\), \(e_2,\ldots,e_K\ge0\) be integers, \(e_K>0\), \(s=\sum e_i\ge9\), and \(r=\#\{i:e_i>0\}\ge2\). Require (1), and impose \(K>16384\) if \(r=2\), \(K>512\) if \(r=3\), and \(K>51\) if all exponents are at most one. Put \(E_i=\sum_{h=2}^{i-1}e_h\). The remaining assertion is
\[
 \prod_{i=2}^K p_i^{e_i}
 +1+\sum_{i=2}^{K-1}2^{i-1+E_i}(2^{e_i}-1)
 \ne 2^{K-2+E_K}(2+2^{e_K}). \tag{7}
\]

**(a)** The lower block through bit \(c_{K-2}\) would be all ones except for zero blocks beginning at \(i-1+E_i\) of length \(e_i\), \(2\le i<K\). Summing this block and the top bit gives the right side of (7) minus 1 and the indicated sum. Thus equality is exactly fixedness. The other cases are covered by the analytic exclusions and the declared finite computations. No assumption of independence between digits and prime factors is needed for this reduction.

**(c) Evidence and limits.** The scarcity of balanced residue matches, the interval estimate and the distinct-factor lower bound all favor uniqueness. The divisibility and fifth-power examples show why those tests individually cannot force it. Even for two distinct primes the gap between the explicit finite bound and the verified range is unresolved. I have neither a counterexample nor a proof of (7).
