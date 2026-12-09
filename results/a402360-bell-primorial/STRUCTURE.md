# A402360 · rigidity under adding singleton primes

**Outcome — partial proof.** For the first open deficit $d=7$, **every signature with just one repeated prime is excluded**, regardless of its price. With two repeated primes, every affordable signature whose largest exponent is at least the number of singleton primes is also excluded. The unrestricted conjecture remains open. Neither result required enumerating the indices up to the previous cutoff.

**Proved in general.** Fix a core $c$ of total multiplicity greater than $t$. Among all nonnegative integers $s$, at most $t+1$ satisfy $f(c,1^s)=B_{s+t}$. The bound is independent of the sizes of the core exponents. With a single repeated color and $t\ge2$, at most one $s$ can give equality. A different result describes precisely how counts change when two exponents increase together. They form a convex integer sequence with explicitly described slope changes and an exactly affine tail.

**Heuristic.** A specified model of accidental coincidences gives an upper bound below $2.55\cdot10^{-8}$ on the expected number at all remaining indices combined. This is a statement about the model. A systematic Bell identity need not obey its randomness assumption.

## Novelty check and phase one

**Verified search observation, 2026-12-07.** Before doing the mathematics I reopened the live OEIS entry in JSON, its revision history and its draft. The published comment still calls the assertion a conjecture and the draft has no pending edits. I repeated the OpenWitness feed and posts searches, the GitHub issue and commit searches, and the checks of the three specified repository trees. I also searched the current archives of formal-conjectures and fc-palomar-proofs by path and content. The matching open-math-agents filename opens to a MathOverflow problem about automorphism groups. The Zenodo identifier search, the literature-search-arXiv query and the general web searches by identifier and description yielded no resolution. The arXiv query was **all:"A402360" OR (all:"squarefree factorizations" AND all:"primorial")**. No arXiv paper was used. This search covers the public material accessible through those interfaces. [OEIS JSON](https://oeis.org/search?q=id:A402360&fmt=json) · [History](https://oeis.org/history?seq=A402360) · [Draft](https://oeis.org/draft/A402360) · [Opened GitHub match](https://raw.githubusercontent.com/lefttosolve2/open-math-agents/HEAD/statements/mo-402360.lean) · [Search log](search-round3.txt) · [Archive and service checks](search-round3-supplement.txt)

**Speculative, recorded before the experiments.** The separate notebook ranks nine proposals, gives a failure test and subjective chance of success for each, and records the selection of the first three. [Phase-one brainstorm](IDEAS.md)

Write $P_r=\prod_{i=1}^r p_i$. A color represents a prime. A block is a nonempty set of colors, and a factorization is an unordered multiset of blocks. The vector $c$ specifies multiplicities of core colors; the $s$ additional colors are distinct and each occurs once. If the core has $h$ colors, then $m=s+h$ and $t=r-s=d+h$. All indices below are integers unless specified otherwise.

## Idea one · interpolation by marked blocks

### Proved: a uniform bound on the number of exact coincidences

Let $S(s,b)$ be the Stirling number of the second kind and set
$$
 M_{sj}=\sum_b S(s,b)\binom bj .
$$
This counts partitions of the singletons with an unordered selection of $j$ blocks. Define $D_j(c)$ as the number of ways to fill $j$ **distinguished, required nonempty** slots with subsets of the core colors, and partition all remaining core occurrences into ordinary blocks. The slots are distinguishable even when their contents agree. Put $C=\sum c_i$. Removing the core from a factorization leaves a singleton partition. Exactly $j$ of its blocks carried core colors, and all the other core occurrences were in core-only blocks. Reversing the operation gives
$$
 F_c(s):=f(c,1^s)=\sum_{j=0}^{C}D_j(c)M_{sj}.
$$
For every $j\le C$ there is a filling: assign one occurrence to each slot and leave the remainder as singletons. Applying the identity to $t$ new distinct colors gives $B_{s+t}=\sum_{j=0}^t E_j(t)M_{sj}$, where $E_j(t)=D_j(1^t)$.

**Theorem.** If $C>t$, then for any $s_0<\cdots<s_{t+1}$ the determinant with rows
$$
 \big(M_{s_i,0},\ldots,M_{s_i,t},\,F_c(s_i)-B_{s_i+t}\big)
$$
is strictly positive. In particular, at most $t+1$ different singleton counts can give equality.

**Proof.** The matrix $M$ is the Stirling matrix times the Pascal matrix. Both have all minors nonnegative. Here is a finite proof valid up to any chosen row index $n$. Factor the leading Stirling matrix as $\operatorname{diag}(1,S_{n-1})L_n$, with indices starting at zero. The diagonal of $L_n$ is one and its only other nonzero candidates are $(L_n)_{j+1,j}=j$. This is exactly the Stirling recursion. For Pascal use the same factorization with subdiagonal entries one. Every minor of a nonnegative lower bidiagonal matrix is nonnegative: any nonzero matching of rows to columns preserves their order. Induction and the Cauchy–Binet formula prove the assertion for both matrices and their product.

Expand the last determinant column by linearity. All terms of degrees $j\le t$ vanish through a repeated column. Each term with $j>t$ is a nonnegative multiple of a minor in increasing column order. The term $j=t+1$ is strictly positive. In Cauchy–Binet for that minor choose the intermediate indices $s_0,\ldots,s_{t+1}$. The Stirling determinant is one by triangularity. The Pascal determinant is the Vandermonde product $\prod_{i<k}(s_k-s_i)/\prod_{j=0}^{t+1}j!$, because the column polynomials have degrees $j$ and leading coefficients $1/j!$. Finally $D_{t+1}(c)>0$. The determinant cannot have a last column of zeros. ∎

**Scope.** For $t\ge2$ and $C<t$, labeling occurrences already gives a strict deficit. For $C=t$ a repeated color makes at least one labeled partition inadmissible; a squarefree core gives the tautological equality at every $s$. The theorem above treats $C>t$, including arbitrarily large $C$. Its limitation is precise: zeros at isolated indices are consistent with a strictly positive determinant.

### Proved: a single transition for one repeated color

For $c=(a)$, the number of ways to decorate $b$ old blocks is $H_a(b)=\sum_{j=0}^a\binom bj$. For $t$ new distinct colors the corresponding number is $G_t(b)=\sum_{j=0}^t E_j(t)\binom bj$. If $t\ge2$, $E_0(t)=B_t>1$ and all $E_j(t)\ge1$ for $j\le t$. Write $D(b)=H_a(b)-G_t(b)$.

For $a\le t$, $D(b)<0$ for every $b$. For $a>t$, $D(b)<0$ through $b=t$. For $b\ge t$ divide by $\binom bt$. The ratios $\binom bj/\binom bt$ decrease for $j<t$, and their coefficients are nonpositive. Those for $j>t$ are nondecreasing, strictly increasing after they first become positive, and their coefficients are positive. The $j=0$ term already gives strict increase. The ratio goes to infinity because $a>t$. Thus the signs in $b$ are negative, possibly a single zero, then positive.

Define $(Lu)(b)=bu(b)+u(b+1)$. By constructing singleton partitions one label at a time,
$$
 F_{(a)}(s)-B_{s+t}= (L^sD)(0)=\sum_b S(s,b)D(b).
$$
On $b\ge1$ the operator preserves a negative segment followed by at most one zero and a positive segment, allowing an empty negative segment. Only a pair of neighbors on opposite sides can give an undetermined sign, and there is at most one such pair. A neighbor equal to zero causes no ambiguity. For $s\ge1$, if $(L^sD)(0)=(L^{s-1}D)(1)\ge0$, then $(L^{s-1}D)(2)>0$, so $(L^{s+1}D)(0)>0$. The sequence starts negative and is eventually positive. Indeed if $k$ is the first index with $D(k)>0$, the term $S(s,k)D(k)$ grows at least as $k^{s-k}$ by anchoring the first $k$ labels, while all negative terms together have magnitude $O((k-1)^s)$ at fixed $a,t$. This proves the single transition, including strict positivity at every index after a tie. The same argument works for $H_\infty(b)=2^b$: at each $b$ its binomial sum is finite.

**Effective consequence for arbitrary $t\ge2$.** Let $S_*(t)$ be the first positive index of the saturated sequence $\sum_b S(s,b)2^b-B_{s+t}$. There is no preceding tie. At $s=0,1$ the difference is negative, and for $s\ge2$ the saturated count is six modulo eight, which no Bell number attains, as proved in the previous round. If $a\ge S_*(t)$, all values up to $S_*(t)$ equal the saturated values, and single crossing handles the entire future. Each of the remaining exponents $t<a<S_*(t)$ has only one transition to inspect. This reduction has no price hypothesis. [Earlier modulus-eight proof](FOLLOWUP.md) · [Period certificate](saturated.txt)

One can bound the **number of exponent families** in this reduction by $O(t\log^2 t)$. Set $L_0=\lceil\log_2(2t)\rceil$, $k=8tL_0$. A partition with $b$ old blocks has at most $(b+t)^t$ extensions. For $b\ge k$, $2^b>(b+t)^t$. At $k$ this follows from $8L_0+1\le2^{4L_0}$ and $t\le2^{L_0}$, and the ratio increases thereafter since $(1+1/(b+t))^t\le1/(1-t/(b+t))<2$. All negative terms together have magnitude at most $k^s(k+t)^t$: partitions with fewer than $k$ blocks inject into functions to $k$ labels by ordering blocks by their least element. The positive term with $2k$ blocks contributes at least $(2k)^{s-2k}$. It dominates when
$$
 s=1+2k\lceil\log_2(2k)\rceil+t\lceil\log_2(k+t)\rceil .
$$
This bounds $S_*(t)$. It does not bound the location of the transition for an individual small $a$ by that same number.

### Verified consequence: the entire one-repeated-prime family at deficit seven

Here $t=8$. The first positive saturated index is 154. Exponent 28 already gives a positive difference there, so every larger exponent crosses at the same index. For exponents 9 through 27 the certificate isolates the transition by opposite **strict** signs at consecutive integers. For example the first positive singleton counts at exponents 9, 10 and 11 are 4,646,016, 14,570 and 2,108. The full list is short. The cheapest signature with $N=r+1$ at $d=7$ has exponent 9 by the earlier balancing lemma; its transition is exactly at $r=4,646,024$. Its price is $2^8 P_{r-7}$, affordable on both sides of that transition. Thus the previous uniform lower-bound cutoff really encounters a cheaper count below the target at the immediately preceding index. [All transitions](crossing.txt) · [Certificate](crossing.py)

**How the large-index signs are certified.** The exponential generating function of $M_{sj}$ in $s$ is $\exp(e^z-1)(e^z-1)^j/j!$, by choosing marked and unmarked sets of singleton labels. Expand both factors. With $(k)_i$ the falling factorial, the sign being tested for $s>0$ is the sign of
$$
 \sum_{k\ge1}\frac{k^s}{k!}\left[
 \sum_{i=0}^a (k)_i\sum_{j=i}^a(-1)^{j-i}\binom ji\,a!/j!
 -a!k^t\right].
$$
Call the bracket $Q(k)$ and write $w_k=k^s/k!$. For $a>t$, $|Q(k)|\le C_0 k^a$ for $k\ge1$, taking $C_0$ to be $a!$ plus the sum of the absolute falling-factorial coefficients before the target is subtracted. The code normalizes by one central weight. It encloses successive weight ratios with outward integer rounding of $w_{k-1}/w_k=k((k-1)/k)^s$. On a window $[l,u]$ it adds signed interval products. To the left, use $C_0 l^a$ and a geometric tail bound from $w_{l-1}/w_l$. To the right, bound $k^aw_k$ directly by its successive ratio $(1+1/u)^{s+a}/(u+1)$. Both outward ratios decrease farther into their tails. The code checks that the geometric denominators are positive before declaring either sign. The floating estimate of a center affects runtime only. The two boundary evaluations per transition certify the skipped indices by the theorem. Independent checks are described below.

## Idea two · manufacture a collision by solving for an exponent

**Proved: an exact decomposition for every pair of exponents.** Hold an arbitrary residual core $c$ fixed, write the two variable exponents as $(b+u,b)$ with $u\ge0$, and let $L=\sum c_i$. Remove these two colors and discard empty blocks. Given the residual factorization, decorate each block with neither color, the first color, the second, or both. When residual blocks coincide, only the multiplicities of their four decorations matter. Let $i,l$ be the respective numbers of occurrences spent on these decorations. The blocks containing only the two variable colors consist of singletons and mixed pairs. There are exactly
$$
 \bigl(b+1-\max(i-u,l)\bigr)_+
$$
ways to complete the factorization, where $x_+=\max(x,0)$. This includes infeasible decorations with weight zero. Let $w_v$ count the decorations with $\max(i-u,l)=v$, summed over residual factorizations. Then
$$
 f(b+u,b,c)=\sum_{v=0}^L w_v(b+1-v)_+ .
$$
This is a convex integer sequence in $b$. Its second backward difference at $b=v$ is exactly $w_v$, setting the two initial negative-index values to zero. Its eventual slope is $\sum_v w_v$. The slope is positive and the formula is affine by $b=L$. This explains both where affine inversion works and the correction required below that point.

For $c=1^s$, a partition into $j$ distinguishable blocks has $\binom ji\binom jl$ decorations using $i,l$ occurrences. Put $T_s(x)=\sum_j S(s,j)x^j$. For $b\ge s$ the inverse equation is
$$
 b+1=\frac{B_r+C_s(u)}{T_s(4)},\qquad
 C_s(u)=\sum_j S(s,j)\sum_{i,l}\binom ji\binom jl\max(i-u,l).
$$
Thus each offset asks for a single integer division. For $u\ge s$ the penalty is constant; using $u=s$ gives the cheapest representative of that entire ray. More generally the cumulative number of decorations through threshold $v$ is
$$
 \sum_j S(s,j) H_{v+u}(j)H_v(j), \qquad H_h(j)=\sum_{i=0}^h\binom ji .
$$
Summing this over $v=0,\ldots,b$ evaluates the exact increasing function to invert below the affine threshold. No extrapolation of the affine formula is justified there.

**Verified attack at $d=7$.** Here $r=s+9$. The affine inversion gives one integral solution class in the cost-tested range, $s=0$ and $b=21146$. It gives exact equality and fails the price test. The cheapest representative costs $6^{21146}$. Larger offsets give the same equality at even higher cost. The more general formula excludes all affordable $(a,b,1^s)$ with $a\ge b\ge2$ and $a\ge s$, including cases with $b<s$. [Inverse experiment and witnesses](inverse.txt) · [Program](inverse.py)

For completeness, the termination and coverage arguments are as follows. The primorial budget for the extra occurrences is $J=P_r/P_{s+2}$, and the exact test is $6^{b-1}2^u<J$. We use $p_i\le4i^2$: the central binomial coefficient $\binom{2n}{n}$ is at least $2^n$ by its product formula, and at most $(2n)^{\pi(2n)}$. Each prime contributes at most $2n$ by the factorial valuation formula, whose floor differences at each prime power are zero or one. Substituting $n=2i^2$ gives the stated bound because $4i^2\le2^{2i}$ for $i\ge1$. Therefore $J\le(4r^2)^7$. In the affine chamber, $b\ge s$ forces extra cost at least $6^{s-1}$, which rules out all $s\ge37$. For the broader condition $a\ge s$, the corresponding bound $2^{s-1}$ rules out all $s\ge112$. The script checks each starting inequality and the successive ratio, which only improves. For smaller $s$, paying for $a\ge\max(2,s)$ gives an upper cap $b_{\max}$ from $3^{b-1}2^{\max(2,s)-1}<J$. Already $(b_{\max}+1)T_s(4)<B_r$ excludes all except singleton counts 40 through 57. In those cases the exact formula leaves 119 affordable offset intervals; none brackets the target. Representative $u=s$ covers every larger offset. The two cutoffs concern different hypotheses.

**Verified attempted counterexample inside the remaining region.** At $s=40$ set the repeated exponents equal and allow both to be smaller than $s$. Inverting now gives
$$
 f(19,19,1^{40})<B_{49}<f(20,20,1^{40}).
$$
Both integers are affordable. The script prints the three exact counts. This is an actual missed Bell value between adjacent permissible steps. Convexity explains the increasing step sizes but offers no general reason that a later step at a different $s$ must miss.

## Idea three · how likely is an accidental equality?

**Heuristic model.** For each $r$ attach one random multiplier to each *distinct* affordable count, uniform in logarithm between $1/2$ and $2$, and round the product to the nearest integer. The center is the actual count, so a count far from $B_r$ cannot contribute. This is an explicit local-noise model, not a sampling description of the true integers. For any center the probability of rounding to $B=B_r$ is at most
$$
 \frac{\log((B+1/2)/(B-1/2))}{\log 4}<\frac{2}{B}.
$$
Correlations between multipliers do not affect the expectation bound.

**Proved conditional estimate.** Write $C_r$ for the number of canonical signatures cheaper than $P_r$. Their unique representations as products of primorials give
$$
 C_r\le P_r^{1/8}Z,\qquad Z=\prod_{j\ge1}(1-P_j^{-1/8})^{-1}.
$$
This follows by charging each candidate of cost $K$ the weight $(P_r/K)^{1/8}\ge1$. To bound $Z$, the script encloses the first 32 factors with integer eighth roots. For subsequent terms use $P_{32+i}^{-1/8}\le P_{32}^{-1/8}(23/25)^i$, since $2(23/25)^8>1$. If the tail sum of these upper bounds is $v<1$, the tail product is at most $1/(1-v)$ by $\prod(1-x_j)\ge1-\sum x_j$. The result is $Z<1471$.

The Bell ratios $R_r=B_{r+1}/B_r$ increase: a partition with $X-1$ blocks has $X$ one-label and $X^2+1$ two-label extensions, so $R_{r+1}>R_r$ by nonnegative variance. Anchoring $M=\lfloor r/2\rfloor$ separate blocks gives $R_r\ge B_r^{1/r}\ge (M^{r-M})^{1/r}\ge\sqrt M$. Consequently the successive ratio of $P_r^{1/8}/B_r$ is at most $(4(r+1)^2)^{1/8}\sqrt{2/(r-1)}<5/6$ for $r\ge22$. The bound decreases and its initial comparison is checked with rational arithmetic. Summing the geometric majorant gives
$$
 \mathbb E[\text{accidental hits at }r\ge22]\ \le\
 \frac{2ZP_{22}^{1/8}}{B_{22}(1-5/6)}
 \ <\ 2.55\cdot10^{-8}.
$$
The same bound applies to the model probability of at least one hit by the union bound. The computation includes all affordable signatures, overcounting distinct centers and allowing probability even to centers too far away. [Arithmetic and calibration](accidents.txt) · [Script](accidents.py)

**Heuristic interpretation and failure test.** I favor truth over an accidental disproof. To check only the coarse spacing assumption, at the already verified indices 10, 11 and 12 the numbers of distinct counts in $[B/2,2B]$ were 42, 77 and 129. In $[0.9B,1.1B]$ the observed counts were 9, 8 and 21, versus log-flat predictions of 6.08, 11.15 and 18.67. That small comparison cannot test randomness at unit precision. Uniform noise on the *ordinary* interval $[n/2,2n]$ also gives an upper bound $2/B$ for these targets; the estimate is primarily about sparsity. A deterministic identity producing a Bell value with positive probability in a model mixture would contribute that probability separately. In particular, the exact, expensive solutions in the inverse experiment would be real hits if one dropped the price constraint. I do not assign the conjecture the numerical confidence obtained from the noise model.

## Phases three and four · attacks on the arguments and independent review

- **Proved failure of general single crossing.** Set $t=9$, $a=B_t$, and use the core $(a,a)$. At $s=0$ its count $a+1$ exceeds $B_t$. At $s=1$ the count is $4a+1<B_{t+1}$, by the four placements of the singleton's two possible companion colors. For large $s$ the difference becomes positive again. One can inject the factorizations with core $(a)$ by adjoining $a$ singleton blocks of the second color, and the one-color theorem eventually beats $B_{s+t}$ since $a>t$. Thus even the sign can reverse twice. This example attacks a price-independent generalization; its early signs are not affordable counterexamples. [Exact signs](inverse.txt)
- **Independent determinant argument.** Represent $S(n,b)$ by paths from $(-n,0)$ to $(0,b)$ with horizontal edge weight equal to the current height and upward-diagonal edge weight one. For Pascal take both weights one. Expanding a minor as a signed sum of path families, switching tails at a first intersection pairs intersecting families with opposite sign and the same edge product. One can choose the first vertex in a fixed topological order and the least two source indices there, so the switch is an involution. An inversion of the source-to-sink order forces an intersection by the ordering of heights from the time both paths are present. Only order-preserving disjoint families remain. This yields the nonnegative minors independently of the bidiagonal factorization. The positive Vandermonde term remains valid for nonconsecutive singleton indices and for $s_0=0$.
- **Independent single-crossing argument.** Nonnegative two-row Stirling minors make $S(s+1,b)/S(s,b)$ nondecreasing across the common positive support $1\le b\le s$. After a nonnegative weighted sum of $D(b)$ is reached, these ratios weight its positive terms at least as heavily as its negative ones, relative to the ratio at the first positive term. A positive term is necessary since $S(s,1)>0$ and $D(1)<0$. The new term at $b=s+1$ is strictly positive. This gives the strict sign after a tie without iterating $L$ on signed functions.
- **Independent check of the exponent-family bound.** The saturated count has the moment expansion $e^{-2}\sum_k2^kk^s/k!$ by its exponential generating function. Subtracting $B_{s+t}$ gives weights proportional to $2^k-e k^t$. These are at least one above a cutoff $K=O(t\log t)$, for instance the $k$ used in the constructive bound above. Below $K$ the total possible negative part before normalization is at most $e^2 K^{s+t}$. A single positive term at $2K$ contributes at least $(2K)^{s-2K}$. It dominates for $s=O(t\log^2 t)$ with a sufficiently large absolute constant. This recovers the order of the cutoff without using dominant Stirling rows.
- **Independent large-index review.** The review program reads the claimed transition locations as hints. For smaller endpoints it rebuilds the counts by the recurrence $M_{s+1,j}=M_{s,j-1}+(j+1)(M_{s,j}+M_{s,j+1})$ and uses $M_{s,0}=B_s$. The recurrence follows by applying $L$ to $\binom bj$. For the two largest transitions it derives a different expansion: express $a!H_a(b)$ in the monic basis $1,L1,\ldots,L^a1$ by leading finite differences, then subtract $a!L^t1$. Averaging gives an integer linear combination of $B_s,\dots,B_{s+a}$. Integral enclosures of the Bell ratios at both ends, using the earlier independently checked centered-ratio routine, bound each $B_{s+i}/B_s$ between the corresponding powers of the lower and upper endpoints. This certifies **coarse** opposite signs without the signed-polynomial moment routine. Only inside these brackets, the ordinary Bell shift modulo small primes checks that no integer is a zero. The single-crossing theorem excludes the outside. This separate check establishes noncollision; the narrower transition locations come from the primary strict-sign certificate. [Independent code](crossing_review.py) · [Output](crossing_review.txt)
- **Independent diagonal argument.** In the block generating function, separate the types containing no residual-core color. Their factor is $1/((1-x)(1-y)(1-xy))$. After extracting the fixed residual exponents, the other factors give a polynomial in $x,y$ with nonnegative coefficients, since each of those blocks consumes at least one core occurrence. Its coefficient at $(i,l)$ counts the decorations above. Coefficient extraction from the displayed denominator gives exactly the positive part in the formula. Dropping that positive part predicts 703 for $(2,2,1^4)$ where the actual count is 734. The small review computes counts directly by block-type coin change on individual coordinates, and checks strict determinants, second differences and slopes beyond the last knot. [Independent tests](structure_review.txt) · [Code](structure_review.py)

## Remaining problem and reproduction

**Unresolved.** A smaller witness still requires $r\ge22$ and $8\le m\le r-7$, along with the cost, interval and residue conditions from the previous report. At $d=7$ the remaining range is $22\le r<4,646,024$. In that range the core must have at least three repeated colors, or exactly two with both exponents smaller than the number of singleton colors. For larger deficits the new determinant and single-transition theorems constrain exact equalities without eliminating every isolated one. There is no complete proof or certified counterexample in this round. [Previous general restrictions](FOLLOWUP.md)

All mathematical experiments use standard-library Python and default-enabled assertions. Run the commands below in this directory. The second command uses the deposited primary transition list. The first command regenerates it for comparison. The other output files have the matching script basenames.

~~~sh
python3 crossing.py | diff -u crossing.txt -
python3 crossing_review.py | diff -u crossing_review.txt -
python3 inverse.py | diff -u inverse.txt -
python3 structure_review.py | diff -u structure_review.txt -
python3 accidents.py | diff -u accidents.txt -
~~~

For the time-dependent search logs, use the earlier search scripts.

~~~sh
python3 search.py
python3 search-supplement.py
~~~
