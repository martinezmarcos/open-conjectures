# A402360 · intermediate prime supports

**Outcome. Partial proof.** Every smaller witness now requires $r\ge22$ and $8\le m\le r-7$. Deficits one through six are closed for all indices. Modulo eight excludes additional infinite families outright, while the periodicity construction below rules out a fixed-modulus solution on the whole price-constrained domain. The intermediate region still contains unresolved cases.

## Step 0. Adversarial review and novelty check

I repeated the search and rederived the earlier results before applying them. Throughout, $P_r=\prod_{i=1}^r p_i$, $B_r$ counts set partitions, $m$ is the number of distinct primes, $N$ is their total multiplicity, and $d=r-m$. Write $K(e)=\prod p_i^{e_i}$ for a decreasing exponent vector and $f(e)$ for its squarefree-factorization count.

**Audit findings.** No fatal issue surfaced. One **major premise correction** affects the follow-up instructions. Balancing maximizes $f$ at fixed $m,N$. The minimum concentrates all extra occurrences on one color. The earlier proof has the correct direction. Two **minor certificate issues** affected failure reporting. The orbit program's largest-endpoint check was inside a loop that could run off the end if the endpoint were accidentally omitted. It now asserts both endpoints explicitly. The deficit certificate printed the number of equalities but did not assert zero. It now does both. Neither fix changes the output. [Orbit program](audit.py) · [Deficit certificate](deficits.py)

**Reconstruction of the prior proof.**

1. A block is a nonempty set of prime colors. A factorization is completely determined by the vector of its block-type multiplicities. Permuting the colors is a bijection. Using the first $m$ primes minimizes the integer, and a transposition places the larger of two exponents on the smaller prime at lower cost. Thus a cheaper witness has a canonical representative with $m<r$. The zero vector contributes one empty multiset. The all-ones vector of length $r$ contributes $B_r$ at the equality endpoint. Temporary individual labels on occurrences give a surjection from admissible set partitions. For $N<r$ even all $B_N$ partitions are too few. For $N=r$ and $m<r$ at least the one-block partition is inadmissible. Hence $N\ge r+1$ is necessary. Adjoining singleton blocks supplies the injection for coordinatewise monotonicity.
2. Trim to $r+1$ occurrences without losing a color. If the excesses over one are $v_i$, their sum is $d+1$. Merging two excesses $u,v$ into $u+v,0$ increases the sum of same-color pairs by $uv$ and weakly increases the product of the exponent factorials, by successive unit transfers. At the extreme these quantities are $\binom{d+2}{2}$ and $(d+2)!$. Contracting a prescribed same-color pair counts exactly $B_r$ bad partitions. The union bound and the maximum label-orbit size therefore give a strict lower bound above $B_r$ when $B_{r+1}/B_r>(d+2)!+\binom{d+2}{2}$. Orbit sizes may be smaller because a permutation can stabilize a partition.
3. For a uniform partition on $r$ points let $X$ be one plus its block count. It has $X$ one-point extensions and $X^2+1$ two-point extensions. Thus $R_r=B_{r+1}/B_r=E[X]$ and $R_{r+1}=E[X^2+1]/E[X]>R_r$. Requiring $M$ fixed labels to anchor distinct blocks gives $B_r\ge M^{r-M}$ for $r\ge M$. This forces the increasing ratios to diverge.
4. For the finite deficits subtract one from every positive exponent. The remaining signature has length at most $m$ and integer value **at most** $P_r/P_m-1$. A multiplicity of $P_j$ in that integer is the difference of its consecutive exponents. This gives an independent enumeration, including extra product 1. To count a core $c$ with $s$ singleton colors, first partition the singleton colors into $b$ blocks. Each core color independently chooses a subset of those distinguishable blocks. Count the leftovers on the core. Alternatively remove the block of one specified singleton, select its other colors, and recurse on the remainder. These decompositions have unique inverses, including when the remaining core is empty. The replay gives 153 pairs below the $d=1$ cutoff and 12,683 below the $d=2$ cutoff, with zero hits. The cutoff itself belongs to the analytic range. Together with $m<r$ and the empty case this gives $m\le r-3$. [Output](deficits.txt)
5. For small support, the multiplicities of the $D=2^m-m-1$ nonsingleton block types determine the singletons. Each multiplicity is bounded by $\log_2 k$. Every integer through $4^i$ has a square part and a squarefree kernel, giving $4^i\le2^i2^{\pi(4^i)}$. Consequently $\log_2 P_r\le r(r+1)$. For $m\le3$ the upper bound $(1+r(r+1))^4$ is already below $B_{20}$ at $r=20$. Its successive ratio is at most $(1+2/r)^4<9$, whereas $R_r>9$ from there on. The small exact search handles earlier indices. More generally, if $r\ge21$ and $2^m\le r/8$, the upper bound $(3r^2)^{r/8}$ falls below $(r/3)^{r/2}\le B_r$ by the anchor argument with $\lfloor r/2\rfloor$ anchors. [Base-case arithmetic](examples.txt)
6. For balancing, distinguish colors $x,y$. Fix the blocks containing both or neither and, for each subset $T$ of the remaining colors, the number $h_T$ containing $T$ and exactly one of $x,y$ with no other colors. A fiber is a product of chains $0,\ldots,h_T$ specifying how many blocks have $x$. Its rank counts are symmetric and increase toward the center. Indeed a symmetric unimodal polynomial is a nonnegative sum of centered interval polynomials, and multiplying two interval polynomials counts interval overlaps, again symmetric and unimodal. All fibers with the given total have the same center, shifted by the fixed number of blocks containing both colors. Moving a unit from $a$ to $b$ for $a\ge b+2$ moves toward the center. The minimum therefore has exponents $(N-m+1,1^{m-1})$. No strict monotonicity is assumed.

The earlier two full computations and the direct integer check were replayed. The Euler recurrence distinguishes a least exponent $h$ and extracts the coefficient of $x_i\partial_i F$ from $F=\prod_{S\ne\varnothing}(1-x_S)^{-1}$. The orbit computation instead labels the $h$ blocks containing that color. For a slot permutation each other color selects whole cycles, and averaging its fixed assignments gives the number of orbits. Both arguments include repeated block types. The results agree at every index and on the digest of sorted integer/count pairs. [Original report and derivations](REPORT.md) · [Original results](results.txt)

**Novelty re-check, 2026-12-07.** The live OEIS JSON retained the conjecture, the public history showed its most recent revision on December 3, and the draft page had no pending changes. I searched OpenWitness's public feed and posts page, site-restricted and general web results, Zenodo, GitHub issues and commits, and the requested Lean repositories. The matching open-math-agents path was a MathOverflow question about free metabelian groups. After a GitHub API rate limit I searched both paths and contents in the other two repository archives. The literature-search-arXiv utility returned no records for the identifier or the conjunction of “squarefree factorizations” and “primorial”. I found no prior resolution. The searches cover public material visible through those interfaces. The results and limitations are recorded in the logs. [OEIS entry](https://oeis.org/A402360) · [History](https://oeis.org/history?seq=A402360) · [Draft](https://oeis.org/draft/A402360) · [First search log](search-round2.txt) · [Supplement](search-supplement.txt)

## Step 1. Congruences

**Proved. A Touchard congruence with repeated colors.** Let $F_c(s)=f(c,1^s)$ for any fixed list of core exponents. For a prime $p$,
$$
 F_c(s+p)\equiv F_c(s+1)+
 \sum_{T\subseteq\{i:c_i\ge p\}} F_{c-p{\bf1}_T}(s)\pmod p .
$$
Drop zero entries and keep distinct core colors distinct when equal exponents occur. Rotate the $p$ new singleton labels. Orbits have size one or $p$. In a fixed factorization the induced partition of the new labels is invariant under translations on $\mathbb Z/p$. Its classes are cosets of the class of zero, a subgroup, so either all labels are together or all are separate. In the first case contraction gives $F_c(s+1)$. In the second, rotation permutes their $p$ blocks transitively. Each of these blocks must have the same set $T$ of old colors. This consumes $p$ of every selected color and leaves an arbitrary residual factorization. An old singleton cannot occur in $T$. Both constructions reverse uniquely. This also proves the ordinary Bell congruence by taking the core empty.

If $\max c_i<p$, both $F_c$ and $B$ obey $u_{s+p}=u_{s+1}+u_s\bmod p$. A common period divides $H_p=(p^p-1)/(p-1)$. In the polynomial quotient by $X^p-X-1$, Frobenius gives $X^{p^j}=X+j$. Multiplying for $0\le j<p$ gives $X^{H_p}=\prod_{j=0}^{p-1}(X+j)=X^p-X=1$. Apply the resulting identity to the forward shift. This proves the period bound used here without needing a claim about a least period.

For the certificate, let $H_b(c)$ count a residual core factorization together with placements of core colors into $b$ distinguished slots, each slot accommodating a subset. Then
$$
 H_0(c)=f(c),\quad H_{b+1}(c)=\sum_{T\subseteq\operatorname{supp}(c)}H_b(c-{\bf1}_T),
 \qquad F_c(s)=\sum_b S(s,b)H_b(c).
$$
The last identity partitions the singleton colors first. Thus only the initial $p$ values and modular additions are needed for an arbitrarily long interval in $s$. All finite certificates using the homogeneous recurrence check the strict condition $\max c_i<p$.

**Proved obstruction on an infinite subfamily.** With seven repeated exponents all equal to two and $d=6$, a possible equality requires $s\bmod13\in\{0,6,10,11\}$. Here $m=s+7$ and $r=s+13$. The recurrence over $\mathbb F_3$ reduces the proof to one period, evaluated from exact initial terms. Modulo five, 156 of the 781 positions match. Both tests leave infinitely many positions because their certified periods are coprime. These statements concern the residue tests themselves. [Period certificates and exact examples](congruence_checks.txt)

**Proved parity obstruction for a large exponent.** Suppose one exponent $a$ is at least the sum of all the other exponents, including a singleton color. Remove the color of multiplicity $a$. For each block type of multiplicity $v$ in the residual factorization, choose how many of its $v$ copies receive that color. All choices are feasible since there are at most $a$ residual blocks, and all unused occurrences stand alone. The number of extensions is the product of the factors $v+1$. The block containing the distinguished singleton has multiplicity one, so the product is even. Consequently this family is impossible whenever $r$ is zero or one modulo three, by the ordinary Bell recurrence modulo two with initial values $1,1$.

**Proved. A modulus that excludes entire signature families at every index.** No Bell number is $0$ or $6$ modulo eight. This has a short exhaustive proof. Aggregate $S(n,b)$ modulo eight by $b\bmod 8$, starting at $(1,0,\ldots,0)$. Update component $j$ to $jV(j)+V(j-1)$ with cyclic indices. The sum of the components is $B_n\bmod8$. After 48 updates the initial vector returns, and the readouts over the full orbit are exactly $\{1,2,3,4,5,7\}$. The script checks the return of the **entire vector**, which certifies every future index. [Period computation](saturated.py) · [Output](saturated.txt)

Now take $(a,1^s)$ with $a\ge s\ge2$. If the singleton colors span $b$ blocks, each can independently receive the repeated color. Thus $f=\sum_b S(s,b)2^b\equiv 2+4S(s,2)=6\bmod8$, since $S(s,2)=2^{s-1}-1$ is odd. These signatures never give **any** Bell number, even without a price restriction.

More generally let the signature be $(a,c,1^s)$ with $s\ge2$ and $a\ge s+\sum c_i$. Write $G(x)=\prod_{\varnothing\ne T}(1-x_T)^{-1}$ on the remaining core colors $c$, and put $J_b(c)=[x^c]G(x)^2\prod_i(1+x_i)^b$. After partitioning the singleton colors into $b$ blocks, the saturated color has two choices on each block and each other core color chooses its destinations. A residual nonempty core type can occur with or without the saturated color, giving two geometric factors per type. Leftovers of the saturated color are forced singleton blocks. All choices are feasible under the saturation inequality. Consequently the exact count is $\sum_b S(s,b)2^bJ_b(c)$ and its residue is
$$
 2J_1(c)+4J_2(c)\pmod8.
$$
It depends on the residual core alone. An answer of zero or six excludes the entire family. For one residual exponent $b\ge1$, coefficient extraction from $(1-x)^{-2}$ gives $J_1=2b+1$ and $J_2=4b$, hence residue $4b+2$. This excludes every odd $b$. Two further examples are $c=(2,2)$ with residue zero and $c=(2,2,2)$ with residue six. [Coefficient and direct count checks](saturated.txt)

**Proved limitation for every fixed modulus.** For every $q\ge2$ and every fixed $d\ge1$, infinitely many canonical signatures with $K<P_r$, $N>r$ and $m=r-d$ have $f\equiv B_r\bmod q$. The modulus may itself be a product of any finite list. To prove it, fix a core with largest exponent $a$ and put $L=q\,a!$. For $u\le a$, $\binom{b+L}{u}\equiv\binom bu\bmod q$ by Vandermonde, since $\binom Lj=(L/j)\binom{L-1}{j-1}$ is divisible by $q$ for $1\le j\le a$. The slot formula
$$
 H_b(c)=\sum_{v\le c}f(c-v)\prod_i\binom b{v_i}
$$
therefore depends only on $b\bmod L$ modulo $q$. Aggregate the Stirling row $S(s,b)$ modulo $q$ by $b\bmod L$, obtaining a vector $V_s$. Its update at index $j$ is $jV_s(j)+V_s(j-1)$ with cyclic indices, since $q\mid L$. This linear map is invertible. Its determinant is a signed unit: in its determinant expansion the only possible permutations are the identity and the full cyclic shift, and the diagonal product contains zero. Thus the finite orbit starting at $V_0$ returns periodically to $V_0$. Both $F_c(s)$ and $B_s$ are linear readouts of this same state.

Take $t=d+2$, $a=B_t-1$ and $c=(a,a)$. At $s=0$, $F_c(0)=a+1=B_t$ because the number of mixed pairs can range from zero to $a$. At every return time, $F_c(s)\equiv F_c(0)$ and $B_{s+t}\equiv B_t$. Now set $r=s+t$. The signature $(a,a,1^s)$ has cost $P_{s+2}6^{a-1}$, eventually below $P_{s+t}$ because the last $d$ primes grow without bound. Also $N=s+2a>r$ since $t\ge3$ and $B_t\ge2^{t-1}$ (choose the block of one label, leaving all other blocks singleton). This proves the limitation. The construction does not assert that these signatures pass the analytic ratio cutoff. It explains why a uniform residue-only exclusion and a finite sieve combined with a cutoff have different prospects.

**Verified and failed patterns.** The all-signature table gives matches separately for each requested modulus at each $2\le r\le21$. At $r=20$, 312 signatures match modulo 2520 and 13 match modulo 27720. Even after requiring the old intermediate region, $N>r$, and an affordable cell straddling the target, 12 and one respectively survive. Residues also fail to be functions just of the multiset of exponents reduced modulo $q$. For example $(12,4,1^6)$ and $(10,6,1^6)$ have the same $m,N$, repeat count, and multiset of exponent parities, but opposite count parities. Both satisfy the price constraint at $r=21$. The supplied tests give analogous failures modulo three and four, and directly check the general rotation identity including its correction terms. [All residue counts](residues.txt) · [Counterexamples to residue-only patterns](congruence_checks.txt)

## Step 2. Cost, shape and count bounds

**Proved. Exact shape cells under the price constraint.** Fix $(m,N,h)$, where $h$ counts exponents greater than one. The squarefree case $h=0$ is immediate. Otherwise $1\le h\le m$ and $N\ge m+h$. Put $w=N-m-h$. The cheapest signature in this cell, also a minimizer of $f$, is
$$
 (2+w,2^{[h-1]},1^{[m-h]}),\qquad K_{\min}=P_mP_h2^w.
$$
Brackets denote repetition. Moving any free unit to the first coordinate lowers the price and reverses a balancing step. Hence the cell is nonempty **exactly** when $P_mP_h2^w<P_r$. This gives the exact upper bound on $N$ for fixed $m,h$ by an integer floor logarithm.

Balancing among the $h$ repeated coordinates gives an upper bound, attained without a price constraint when those coordinates differ by at most one. To obtain the exact **affordable** maximum, keep the affordable shapes with no affordable move that takes one unit from $e_i$ to $e_j$ for $i<j\le h$ and $e_i\ge e_j+2$. Choose the last index of the donor's equal run and the first of the recipient's run to preserve sorting. The move costs a factor $p_j/p_i$. Starting anywhere, such moves weakly increase $f$ and strictly reduce $\sum e_i^2$, so an affordable maximum occurs on this terminal list. Taking the largest $f$ there gives the exact upper endpoint even if the globally balanced shape is too expensive. A cell survives the interval test precisely when its minimum is at most $B_r$ and this maximum is at least $B_r$. Counts inside a cell can skip integers between the endpoints.

At $r=20$ the old intermediate region restricted to $N>r$ contains 327,863 shapes. Exactly 430 cells straddle $B_r$, containing 26,267 shapes altogether. At $r=21$ the corresponding counts are 513,025 shapes, 531 cells and 43,471 shapes. Every computed endpoint was checked against the full list of counts in its cell. The TSV gives every surviving signature through $r=21$ after the interval test and the modulus 2520, with its cell, both endpoints, cost and exact count. It uses the original region so that further support or deficit exclusions can be applied to its columns. [Cell and residue program](residues.py) · [Statistics](residues.txt) · [Surviving shapes](residual-cells.tsv)

**Proved. A support-sensitive upper bound.** Group nonsingleton block types by their largest color index $j$. There are $t_j=2^{j-1}-1$ types in that group and their nonnegative multiplicities sum to at most $e_j$. Stars and bars gives
$$
 f(e)\le U(e)=\prod_{j=2}^m\binom{e_j+t_j}{t_j}.
$$
Counting the groups independently relaxes their shared smaller-color constraints. This is an upper bound even when $e_1$ is arbitrarily large.

For each small $m$ the earlier polynomial bound $A(r)=(1+r(r+1))^D$ eventually suffices. The script finds a starting $r$ with $B_r>A(r)$ and $B_r/B_{r-1}>(1+2/r)^D$. Since $A(r+1)/A(r)\le(1+2/r)^D$, the Bell ratio increases and the bound on the right decreases, this proves the whole tail. Before that starting index, use the full verification through 21, then enumerate inexpensive tails $(e_2,\ldots,e_m)$ as follows. Fix coordinates from $m$ downward. If the unfixed prefix has common lower bound $h$, give its coordinates baseline $h$. Let $J$ be the integer budget left after dividing $P_r-1$ by the baseline product, rounding down. Each unfixed $e_i$ is at most $h+\lfloor\log_{P_i}J\rfloor$. Inserting these upper caps into $U$ allows whole branches to be discarded. Increasing the next prefix of length $j$ by one spends the factor $P_j$. Thus every affordable tail whose upper bound can reach $B_r$ is visited.

At such a tail, $f$ is nondecreasing in $e_1$, and constant for $e_1\ge\sum_{i>1}e_i$: after deleting color one there can be at most that many blocks to decorate. Test the affordable endpoints of this interval and, when needed, find the first value at least $B_r$ by binary search. A stronger upper bound prunes the remaining tails. Split indices into consecutive groups $\{1\},\{2,3\},\{4,\ldots,m\}$. Assign a nonsingleton block to the group containing its largest index. For a group with $k$ earlier indices, a specified nonempty intersection $T$ with the group has $2^k$ possible earlier parts, except that for singleton $T$ the empty earlier part is forbidden. Permit slack in each group coordinate to discard constraints imposed by later groups. Its geometric series supplies precisely the missing singleton type at that coordinate. Thus the number of relaxed choices in the group is the coefficient for the group's exponents in $F^{2^k}$, where $F=\prod_{T\ne\varnothing}(1-x_T)^{-1}$. Multiply the group bounds. The first group's coefficient is one, making this independent of $e_1$. The logarithmic-derivative recurrence for $F^{2^k}$ is the ordinary one with its right side multiplied by $2^k$.

This computation closes $m=4,5,6,7$ for every $r$. For $m=7$, the polynomial tail starts at 389. Among the earlier indices beyond 21, only 317 tails require exact endpoint evaluations after both bounds. The independent orbit and Euler evaluations agree. The output records the numbers of branches reaching each case. [Support certificate](support.py) · [Orbit evaluation](support.txt) · [Euler evaluation](support-euler.txt)

## Step 3. Effective deficit thresholds and complete families

**Proved. An explicit cutoff for every $d$.** Put $T=(d+2)!+\binom{d+2}{2}$ and $M=2T$. A sufficient index is
$$
 b= M\bigl(1+\lfloor\log_2 M\rfloor\bigr)+1.
$$
The anchor bound gives $B_b\ge M^{b-M}>T^b$ because $2^b>M^M$. The increasing ratios imply $R_b\ge B_b^{1/b}>T$. Equivalently $r_0(d)=\sum_{n=0}^{b-1}{\bf1}\{B_{n+1}\le T B_n\}$. Binary search in $[0,b]$, using strict comparisons and $R_0=1$, gives the **least** such index $r_0(d)$ for any input $d$. A direct implementation could compare Bell integers throughout. The supplied implementation speeds up those certified comparisons. The table lists the least indices, not the sufficient upper bounds. [Algorithm](thresholds.py) · [Exact crossings and sufficient bounds](thresholds.txt)

| $d$ | $T$ | Least $r_0(d)$ |
|---:|---:|---:|
| 1 | 9 | 20 |
| 2 | 30 | 102 |
| 3 | 130 | 633 |
| 4 | 735 | 4851 |
| 5 | 5061 | 43167 |
| 6 | 40348 | 427903 |
| 7 | 362916 | 4646024 |
| 8 | 3628845 | 54811617 |

For completeness, the fast comparison uses $w_k=k^n/k!$. Expanding $k^n=\sum_j S(n,j)(k)_j$ by fibers of a map into $k$ targets gives $\sum_k w_k=e B_n$ after summing over $k$. Thus the sign of $R_n-T$ is the sign of $\sum_k(k-T)w_k$. For $n>0$ put $H_k=\sum_{j\le k}(j-T)w_j/w_k$. Then $H_1=1-T$ and $H_k=k-T+\beta_k H_{k-1}$ with $\beta_k=k((k-1)/k)^n$. The code encloses $\beta_k$ by squaring with outward integer rounding, and propagates lower and upper bounds on $H_k$. A positive lower bound at $k\ge T$ certifies a positive sign. Conversely, if $\beta_{k+1}\ge B>1$, all subsequent ratios $w_{j+1}/w_j$ are at most $1/B$, because $(1+1/j)^n/(j+1)$ decreases. The remaining positive sum, normalized by $w_k$, is at most $(k-T)/(B-1)+B/(B-1)^2$. A strict negative upper bound certifies the other sign. An inconclusive interval falls back to rational partial sums with a geometric tail estimate, then an exact Bell triangle if needed. Equality never requires guessing a rounding direction.

A second implementation centers the signed sum at $k=T$ and normalizes by $w_T$. It separately encloses $w_{T+h}/w_T$ and $w_{T-h}/w_T$ by multiplying or dividing by consecutive ratios. On either side the outward ratios decrease. When the next outward ratio is at most $\rho<1$, the tail beyond distance $h$ has magnitude at most its current normalized weight times $h\rho/(1-\rho)+\rho/(1-\rho)^2$. Thus a lower bound on the partial sum exceeding the negative-tail bound proves positivity, and the corresponding upper bound proves negativity. This check agrees on the first six crossings and supplies the next two rows. The first four threshold pairs were also checked by direct Bell integers on both sides. [Centered comparison](ratio_audit.py) · [Output](ratio_audit.txt) · [Direct audit](audit_round2.txt)

**Proved. Trimming at more than one total.** For any integer $j\ge1$ and $N\ge r+j$, trim to exactly $r+j$. There are now $d+j$ excess occurrences. With $a=d+j+1$ the label and collision bounds from Step 0 give
$$
 f(e)\ \ge\ \frac{B_{r+j}-\binom a2 B_{r+j-1}}{a!}
$$
whenever the numerator is positive. If $R_r>T$ and $T^{j-1}(T-\binom a2)\ge a!$, increasing Bell ratios show that the right side strictly exceeds $B_r$. This rules out every extra total $N-m\ge d+j$ simultaneously. The strict ratio comparison matters when the polynomial test gives equality. For $j=1$ it is exactly the earlier criterion.

**Finite certificates.** Write $v_i=e_i-1$ and drop zeros. The extra product $K(v)$ must be strictly less than the product of the last $d$ primes of $P_r$. For fixed $d$ this price budget strictly increases with $r$. Each extra signature gives a core $c$ by incrementing its positive entries and leaves $s=r-d-\ell(c)$ singleton colors, where $\ell(c)$ denotes the number of core colors. Only $s\ge0$ and $\sum v_i>d$ need be tested. The programs enumerate all nonincreasing positive extra signatures satisfying the price and total caps. When an entire interval is affordable at total cap $C$, they can use $K(v)\le P_C$: splitting a repeated occurrence off onto a new larger prime increases the product until all $C$ exponents are one. The product of the last $d$ primes at the interval's first $r$ is at least $(r-d+2)^d$.

- For $d=3$, 1,138,422 signature/index pairs remain below 633. Moduli 43, 47, 53 and 59 leave 26,490, 553, six and zero. The program independently checks both sides of the analytic crossing by exact Bell integers. [Certificate](third_deficit.py) · [Output](third_deficit.txt)
- For $d=4$, trimming at $r+2$ applies from 367 onward and reduces the extra total to at most five up to the final cutoff of 4851. The two finite ranges contain 1,596,897 and 31,388 pairs after the total cuts. Moduli 53, 59 and 61 leave nine in the first range and zero in the second. Direct exact decoration of singleton partitions excludes the nine. [Certificate](fourth_deficit.py) · [Output](fourth_deficit.txt)
- For $d=5$, using several trimming totals leaves short lists of allowed extra shapes even at large $r$. The homogeneous Touchard sieve eliminates every candidate up to 43166. At 43167 the one-step bound takes over. The output records the total cap and survivor count at every stage of every interval. [Certificate](fifth_deficit.py) · [Output](fifth_deficit.txt)

- For $d=6$, the first finite interval through $r=344$ contains 10,979,019 pairs after trimming. Moduli 79, 83, 89 and 97 leave 139,288, 1,627, 18 and zero. The other intervals also have zero survivors. The last finite index is 427902, immediately before the analytic cutoff. Thus the complete deficit families certified here are exactly $d=1,2,3,4,5,6$. The threshold values for seven and eight certify their infinite tails only. [Certificate](fifth_deficit.py) · [Output](sixth_deficit.txt)

## Step 4. Extended exact verification

**Verified.** At $r=21$, $P_r=40729680599249024150621323470$ and $B_r=474869816156751$. Of 529,050 strictly smaller canonical integers, 515,954 have smaller counts, zero have equal counts and 13,096 have larger counts. Independent enumeration by exponent vectors and by products of primorials agrees on every summary and on the SHA-256 digest of the full sorted list through the endpoint. [Euler output](results21.txt) · [Orbit output](audit21.txt)

## Remaining equality problem

**Conjectural.** The unrestricted assertion $a(B_r)=P_r$ remains open in this investigation. The price constraint and all the proved exclusions leave the following precise necessary conditions for a counterexample.

- $r\ge22$, $8\le m\le r-7$, $2^m>r/8$, $d=r-m$, and $r<r_0(d)$.
- Its sorted signature has $K(e)<P_r$, $N\ge r+1$, and lies in an affordable $(m,N,h)$ cell as characterized in Step 2. Its cell interval contains $B_r$, $U(e)\ge B_r$, and every applicable projected-group upper bound is at least $B_r$.
- For each $1\le j\le N-r$, putting $a=d+j+1$ gives the necessary inequality $B_{r+j}-\binom a2 B_{r+j-1}\le a!B_r$.
- It passes the residue tests, including the modulo-eight exclusions for saturated exponents and the generalized Touchard tests for a core with singleton colors. These tests are necessary. A surviving signature can still have a count on either side of the Bell target.

For example, the first unresolved **deficit family** is $d=7$. Its remaining indices have $22\le r<4646024$ before applying the other cuts. As $d$ varies these are infinitely many finite problems. A proof excluding equality throughout their union, or a certified witness in it, is still missing.

## Reproduction

From this directory, run the following with standard-library Python 3.10 or newer and assertions enabled.

~~~sh
bash verify_round2.sh
~~~

The shell script contains the individual commands and compares their outputs with the deposited logs. The full verifier includes the large $d=6$ enumeration. For just the infinite modulus-eight obstruction and the least cutoff for an individual deficit, for example, run the following.

~~~sh
python3 saturated.py
python3 ratio_audit.py 7
~~~

The updated arithmetic was checked with executable Python certificates. The optional Lean formalization was not attempted. For the time-sensitive search, run the following.

~~~sh
python3 search.py
python3 search-supplement.py
~~~

The original search can encounter GitHub API limits. The supplement uses public repository archives for the two projects listed in its output. The arXiv utility query was **all:"A402360" OR (all:"squarefree factorizations" AND all:"primorial")**, with five results requested. No arXiv paper was used.
