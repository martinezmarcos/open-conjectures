STATUS: NOT RESOLVED — main new idea: A tree of interval capacities prices the loss of prime choices at different resolutions and detects an obstruction missed by the previous capped-cell tests.

# Prime bands and cuts in the exponent tree

## 1. Ideas considered

**(c) Codes from reserved primes.** One could assign a different collection of primes to every depth of a hierarchy and insist that different branches have incompatible valuations. A fixed finite collection implements disjoint labels. At unbounded depth, requiring one of two equiprobable labels at every split costs \(2^{-d}\) at depth \(d\). This does not give uniform peaks. I did not pursue independent labels.

**(c) Random record times.** Give each prime a random priority and stop an integer at its first record satisfying a scale constraint. A prefix rule on sorted factors is attractive because the surviving prefixes are disjoint in a random factorization. But a divisor can skip any factor. For example the prefixes \(2,5\) and \(2,3,5\) can stop on different branches even though \(10\mid30\). I found no way to turn prefix incomparability alone into primitivity.

**(c) A scalar potential on exponents.** The harmonic fraction of a shell covered by earlier multiples increases under well-mixed transfers. Iterating this scalar quantity could detect directional crowding. It discards the information about which factors are shared by two multipliers. The transfer argument below uses the scalar only after estimating that dependence.

**(c) Adaptive cuts.** Give each occupied interval a capacity and allow a separating cover to stop at different depths on different branches. A cheap cut is an obstruction to spreading the source mass. A large minimum cut pays for a family of prime multipliers. This is the main discrete idea pursued below.

**(c) A Gaussian obstacle problem.** An arm of exponents can lose entropy in several stages. A multiplier has to pay the early losses with its larger prime factors before the smaller ones can help. Minimizing the squared cost subject to these deadlines leads to a concave majorant. This gives a solvable continuous model and a prediction that can be tested on actual integers.

**(c) Upper sets specified by rough divisors.** Instead of comparing candidate integers pair by pair, place an entire block behind an increasing event that any multiple of a qualifying source must satisfy. A large-prime projection and a full projection supply two simultaneous constraints. I use this to match the Gaussian prediction for a nested family. Within a single progression I still use a regularity estimate.

**(d) Status check.** On the 12 December 2026 site snapshot the [statement](https://www.erdosproblems.com/892) was unchanged, the [two comments](https://www.erdosproblems.com/forum/thread/892) concerned the gcd convention, the [claims page](https://www.erdosproblems.com/forum/thread/892/proof-claims) had zero claims and the [history](https://www.erdosproblems.com/history/892) showed 6 April 2026 and 20 October 2025. The [GitHub database](https://github.com/teorth/erdosproblems/blob/main/data/problems.yaml) listed 892 as open, updated 2025-08-31. I found no resolution of Q1 or Q3 there. The check used the four paths above with `curl.exe -Ls` and the 15 lines starting at `number: "892"` in the raw YAML. Dates here refer to the returned site snapshot.

## 2. Innovation ledger

**(a) Reading convention.** The status in each row applies to the mathematical contribution. The comparisons describe the closest work I found, with no assertion of priority.

| Idea | Description | Status | Closest precedent | Difference |
|---|---|---|---|---|
| Schedule and cut | Price every possible first unshared prime band by a tree capacity | (b) | [Reflected peaks, §6](reflected-peaks.md), [Lyons–Peres, Probability on Trees and Networks](https://rdlyons.pages.iu.edu/prbtree/) | A different permitted local density at each band, computed by a minimum over covers of mixed depths |
| Gaussian deadlines | Minimize shift energy under cumulative constraints | (a) | [Order-constrained projection](https://pmc.ncbi.nlm.nih.gov/articles/PMC4662501/) | The deadlines encode loss of occupied exponent cells at successive resolutions |
| Two simultaneous upper sets | Control an entire block using rough divisors and total divisors | (b) | ESS regular quotients and [Davis's construction](https://itsdavis.com/solved-conjectures/docs/research-results/erdos-primitive-sequence/prescribed-scales/) | Only the large-prime part can pay the first deficit, even when the total quotient has enough factors |
| Nested example | Short progressions inside widely spaced periods, approaching a common endpoint | (b) | [Reflected peaks, §5](reflected-peaks.md) | Passes both earlier capped-cell tests and the window bound while failing Q3 |
| General test | Combine the energy of admissible schedules with directed and origin sums | (c) | [Nondecreasing gaps](peak-gaps.md) and [Reflected peaks](reflected-peaks.md) | A proposed replacement for a single gap or a single cutoff |
| Moving missing digits | Compute the least collision cost for regular binary trees with excluded digits | (d) | The earlier shell-overlap scripts | Tests sensitivity to depth at fixed cardinality |

## 3. Main contributions

### 3.1. The discrete invariant

**(a) Notation.** Write \(P(E)\) for the existence of a primitive \(A\) and \(c>0\) with \(A(2^n)\ge c2^n\) for all \(n\in E\subset\mathbb N\). Here \(A(X)=|A\cap[1,X]|\). Write \(N_E(X)=\sup_{u\ge0}|E\cap[u,u+X)|\) for integral \(u,X\). Logs are natural unless marked. Put
\[
 H=2^h,\quad 2^r\le h<2^{r+1},\quad r\ge3,\quad L=\log H,\qquad R(H)=\sqrt L\log L .
\]
Consider the integer leaves of \([u,u+H)\) with their usual binary subdivision. A cell of height \(l\) has \(2^l\) leaves. Fix an integer \(K\ge8\). A trial at integer cost index \(0\le j\le\lfloor\sqrt r\rfloor\) has the following data.

* Choose \(k\ge0\) disjoint bands \([l_i,v_i)\) of integer endpoints, in descending order, with \(v_1\le h-6,\ v_{i+1}\le l_i\) and \(l_i\ge h/(K(j+2)^2)\). Define
\[
 c_h=\sum_{a=1}^h\frac{2^{-a}}a,\quad z_i=\lfloor c_h(v_i-l_i)\rfloor-1\ge2,\quad
 e_i=h^{-2}\left\lceil h^2(1/z_i+4/z_i^2)\right\rceil,\quad
 p_i=(1+2/z_i)/z_i.
\]
Require \(\sum_i e_i\le j^2\). Put \(l_{k+1}=0\).
* Choose integers \(0\le a_1\le\cdots\le a_{k+1}\le h\). Require
\[
 \mathcal C=\sum_{i=1}^{k+1}2^{a_i}\prod_{m<i}p_m\le K. \tag{1}
\]
* Assign capacity \(2^{a_i+l_i-h}\) to each cell of height \(l_i\). At unoccupied leaves the value is zero, at occupied leaves it is their capacity. At each parent sum the values of the children, taking the minimum with the parent's capacity when specified. The trial succeeds if the root value is at least one.

The leaf test ignores indices outside \(E\). Empty schedules are allowed. For an origin trial take \(u=H\). For a trial directed toward integer \(t\), require
\[
 u\ge16H,\qquad 3H/2\le t-u\le KH. \tag{2}
\]
Let \(J_r^0\) and \(J_r(t)\) be the least successful \(j\) over heights in the indicated range and, for (2), eligible starts. Use \(r\) when no trial succeeds. Dependence on \(K\) is implicit.

**(a) Cut duality.** The root value is the minimum cost of a cover of the occupied leaves by specified cells, including individual leaves. It is at least one exactly when one can put probability mass on the occupied leaves with each specified cell carrying at most its capacity. Indeed either a cover uses the current cell or it covers both children separately. This proves the recurrence by induction. Conversely a requested mass up to the value at a node splits into two nonnegative amounts no greater than the child values. Descend from unit mass at the root. Every such distribution has total mass at most the cost of any cover. This proves both directions without an optimization oracle.

**(a) Computational size.** Endpoint subsets and pairings of successive marked endpoints, allowing touching intervals, can be encoded with a bounded alphabet on \(h+1\) positions. There are at most \(2^{h+k+1}\) nondecreasing cap lists by stars and bars. Thus the entire search takes \(2^{O(h)}=H^{O(1)}\) operations, with polynomial bit lengths by rational arithmetic. For fixed \(t\) only \(H\le t\) matter, and a finite prefix suffices. The origin search through a given horizon uses only completed intervals. Empty score indices above the horizon contribute only the fixed default tail. For a purely rational series replace \(\exp(-(J+C)^2/2)\) by \(2^{-\lfloor(J+C)^2/(2c_{2^r})\rfloor}\) with integral \(C\). This changes terms by bounded factors since \(J\le r\) and \(\log 2-c_n\le 2^{-n}\). Real shifts can be rounded up.

**(b) Theorem 1, a general obstruction.** If \(P(E)\) holds, then for every fixed \(K\) there exists \(C\ge0\) such that
\[
 \sum_r e^{-(J_r^0+C)^2/2}+
 \sup_t\sum_r e^{-(J_r(t)+C)^2/2}<\infty. \tag{3}
\]
The scores retain the order of the source and destination and the depth at which concentration occurs.

### 3.2. Proof of Theorem 1

**(b) Prime estimates.** Use the prime number theorem \(\pi(x)\sim x/\log x\) and [Mertens' prime reciprocal theorem](https://arxiv.org/abs/math/0504289), \(\sum_{p\le x}1/p=\log\log x+B+o(1)\). We also use \(\prod_{p\le x}(1-1/p)\asymp1/\log x\), obtained by taking logs in the product. For coefficients \(0<z_p\le3/2\) equal to 1 outside the primes up to \(X\), the following uniform estimate is useful:
\[
 X^{-1}\sum_{n\le X}\prod_p z_p^{v_p(n)}
 \ll \exp\left(\sum_{p\le X}(z_p-1)/p\right). \tag{4}
\]
For the completely multiplicative summand \(f\), the Euler product bounds \(\sum_{n\le X}f(n)/n\) by \(O(\log X)\) times the right side, since the quadratic remainders are summable. The identity
\[
 \sum_{n\le X}f(n)\log n=\sum_{m\le X} f(m)\sum_{p^a\le X/m}z_p^a\log p
\]
bounds this by \(O(X)\sum_{m\le X}f(m)/m\). Indeed the inner sum up to \(y\) is \(O(y)\) by the prime number theorem for \(a=1\) and \(\sum_{2\le a\le\log_2 y}(3/2)^a y^{1/a}=O(y)\) for higher powers, by convexity of the log of each term in \(a\) and the endpoint bounds \(O(y^{0.6})\). Divide by \(\frac12\log X\) above \(\sqrt X\) and use \(\sqrt X\sum f(m)/m\) below. This proves (4), also giving the same upper estimate up to constants for harmonic mass on \((X/2,X]\).

**(a) Extracting weighted shells.** Put \(I_s=(2^{s-1},2^s]\) and \(\mu(b)=1/(b\log 2)\). Take a probability distribution on the leaves from the cut duality. Fix \(d\) with \(2^{-d}<c/2\). Every occupied \(n\) in a large trial yields some \(s\in[n-d+1,n]\) with \(\mu(A\cap I_s)\ge\alpha=c/(2d)\), by counting above \(2^{n-d}\). Move each leaf mass to such an \(s\) and combine, obtaining probabilities \(\lambda_s\). For an interval \(I\) of length \(V\ge2^{l_i}\),
\[
 \sum_{s\in I}\lambda_s\ll_d 2^{a_i}V/H. \tag{5}
\]
Its enlargement by \(d\) meets at most \(O_d(V/2^{l_i})\) cells. In particular \(\max_s\lambda_s\ll_d 2^{a_{k+1}}/H\).

**(b) Pricing the first unequal band.** Band \(i\) consists of primes with \(2^{l_i}\le\log_2 p<2^{v_i}\). Write \(Z_i=\sum 1/p\) over that band, \(Y_i(b)=\sum v_p(b)\) over it. Uniformly \(z_i\le Z_i\le z_i+3\) for all large \(r\), since \(Z_i=(v_i-l_i)\log2+o(1)\), the lowest endpoint tends to infinity and \(h(\log2-c_h)=o(1)\). Choose one prime independently in each band with weights \(1/(pZ_i)\). Write \(q_0\) for the product, \(W=\prod Z_i^{-1}\), so the weights are \(W/q_0\). We have \(\log_2 q_0\le\sum_i2^{v_i}\le H/32\).

Put \(\theta_i=1/Z_i,\ V=\sum_i1/Z_i\le j^2\), and \(T(b)=\sum_i\theta_i(Y_i(b)-Z_i)\). For fixed \(\delta>0\), except for at most \(\delta\) harmonic mass in any source shell,
\[
 T(a)\le C_\delta(j+1).
\]
Indeed (4) at \(z_p=\exp(\theta_i/(2(j+1)))\) gives a bounded centered exponential moment by \(\sum \theta_i^2 Z_i=V\). All these primes are below the source endpoints. The tilt on multiplying by \(q_0\) adds \(V\). Write \(P_i=\prod_{m<i}p_m\), where \(p_m\) denotes the numerical penalty in (1), not a prime. When comparing two products, a shared position in the second product, with its gcd factor and the tilt correction, costs
\[
 e^{\theta_i}/Z_i\le p_i.
\]
An unrestricted collection of such positions costs at most \(\prod_i(1+e^{\theta_i}/Z_i)\). In particular
\[
 \sum_i\{Z_i(e^{-\theta_i}-1+\theta_i)-\theta_i+
           \log(1+e^{\theta_i}/Z_i)\}
 \le \sum_i(1/(2z_i)+2/z_i^2)\le j^2/2. \tag{6}
\]
Here \(e^x\le1+2x\) on \([0,1/2]\).

Suppose the **first** unequal position is \(i\). With all other factors fixed, a condition that \(\log_2 p\) for this position be within a fixed distance (say 3) of a translate or reflection of \(s'\) costs
\[
 \sum_{p\text{ in band }i}\frac1{pZ_i}
 \sum_{s':\,|\log_2 p-(b\pm s')|\le3}\lambda_{s'}
 \ll_d 2^{a_i}/H. \tag{7}
\]
On each slice \(2^a\le\log_2 p<2^{a+1}\), a single \(s'\) costs \(O(2^{-a})\) before normalization by the prime number theorem. The available mass is \(O_d(2^{a_i}2^a/H)\) by (5). There are \(O(Z_i)\) slices. Full coincidence instead costs \(O_d(2^{a_{k+1}}/H)\) for the second source in any bounded interval. Hence the sum of these costs, including the initial forced coincidences and all unrestricted later positions, is at most
\[
 O_d(K/H)\prod_i(1+e^{\theta_i}/Z_i) \tag{8}
\]
by (1). This is where the adaptive tree enters the proof.


**(b) Origin.** In an origin trial define
\[
 G(b)=W\sum_{q_0\mid b}\sum_s\lambda_s\mathbf1_{b/q_0\in I_s}.
\]
Let \(B_*\) be the products \(aq_0\) from \(a\in A\cap I_s\) with \(T(a)\le C_\delta(j+1)\). Then \(\sum_{B_*}G(b)\mu(b)\ge\alpha-\delta\). We claim
\[
 \sum_{B_*}G(b)^2\mu(b)\ll_{K,d} H^{-1}\exp(j^2/2+C_\delta(j+1)). \tag{9}
\]
First insert the weight \(\exp(-T(b))\) and sum over all integers. For a pair of products with lcm \(l\), put \(b=lm\). The first shell restricts \(m\) to a factor-two interval with endpoint \(\ge 2^{H-d-H/32}\). Applying (4) to \(m\) costs the exponential of \(\sum_i Z_i(e^{-\theta_i}-1+\theta_i)\). The lcm contributes \(1/l\) and the factor \(\exp(-2V+\sum_{\rm shared}\theta_i)\) from the selected primes. Since \(1/l=(q_0,q'_0)/(q_0q'_0)\), this is exactly the product probability times the gcd, with the indicated tilt. For simultaneous membership in the shells we need \(|s+\log_2 q_0-s'-\log_2 q'_0|\le1\). Thus (8) applies after fixing the first product and source. Remove the tilt on \(B_*\) by multiplying by \(\exp(V+C_\delta(j+1))\), and use (6). This proves (9).

With \(\delta<\alpha/2\), Cauchy–Schwarz gives \(\sum_{B_*}1/b\gg H\exp(-j^2/2-O(j+1))\). Let \(H_0=\lfloor2^{h/(K(j+2)^2)}/2\rfloor\). All chosen primes exceed \(2^{H_0}\), so no \(b\in B_*\) has a divisor in \(A\cap[1,2^{H_0}]\), by primitivity. Yet every \(b\) has one in \(A\cap[1,2^{2H}]\). The part of an integer supported on primes \(\le2^{3H}\) equals a fixed \(b\in B_*\) with natural density \(\prod_{p\le2^{3H}}(1-1/p)/b\), by inclusion-exclusion since \(b\le2^{3H}\). These events are disjoint. Hence the density of multiples of the latter finite set minus those of the former is
\[
 \gg \exp(-j^2/2-O(j+1)). \tag{10}
\]
Group successful \(r\)'s with least index \(j\) by residue modulo \(m_j=\lceil\log_2(K(j+2)^2)\rceil+4\). Within each class the next \(h\) is at least \(2^{m_j-1}\) times the previous one. Its \(H_0\) exceeds the previous \(2H\), so the increments are disjoint. Thus at most \(O(m_j)\exp(j^2/2+O(j+1))\) such \(r\)'s occur. This implies the origin sum in (3) for large \(C\).

**(b) Directed transfers.** Fix \(t\). Discard \(O_K(1)\) heights where \(u<8(K+2)H\), since then \(t/(9K+16)<H\le t\). For the remaining successful \(r\)'s use one minimizing trial each. For a destination \(y\) with \(H/4\le y-s\le(K+1)H\) for every source, add a top prime \(p\) with \(H/8\le\log_2 p\le(K+2)H\), and write \(q=pq_0\). For \(x\in I_y\) define
\[
 c_q(x)=W(\log_2 p)\sum_s\lambda_s\mathbf1_{x/q\in I_s},\qquad
 G(b)=\sum_{q\mid b}c_q(b),\qquad
 G^*=G\mathbf1_{T(b)\le V+C_\delta(j+1)}.
\]
For fixed \(q_0,s,x\) the allowed top primes fill a factor-two interval wholly within range, since \(\log_2 q_0\le H/32\). Partial summation gives \(\sum_{z<p\le2z}(\log_2 p)/p=1+o(1)\) uniformly as \(z\to\infty\). Therefore \(\sum_q c_q(x)/q=1+o(1)\). Fixing a source integer instead gives outgoing mass \((1+o(1))\lambda_s\mu(a)\) to \(I_y\). Write \(\mathcal U\) for the multiples of \(A\) and \(f(s)=\mu(\mathcal U\cap I_s)\). Every transfer from \(\mathcal U\) lands in \(\mathcal U\setminus A\). By the truncation bound, on \(I_y\),
\[
 \int G^*d\mu\ge1-2\delta,\quad
 \int_{\mathcal U\setminus A} G^*d\mu\ge\sum_s\lambda_s f(s)-2\delta,\quad
 \int (G^*)^2d\mu\le e^{j^2/2+O_\delta(j+1)}. \tag{11}
\]
To check the last estimate, repeat the lcm calculation for (9) with \(b\in I_y\), using \(\sup_{I_y}c_q\) at each position. Here \(q\le2^{(K+2)H}\le2^{y/8}\), so the interval for \(m\) still exceeds the prime cutoffs at its upper endpoint. The first top sum costs \(O(1)\) since taking the supremum widens each factor-two interval to at most factor four. For distinct tops the second top sum also costs \(O(1)\), and the lower positions are unrestricted. For equal tops the gcd leaves \(O_K(H)\) from the second top. The two suprema imply the shell relation used in (8) with tolerance 2 in place of 1. This cancels \(H\), and (6) finishes the estimate.

For disjoint prime ranges the mixed moment \(\int G_1^*G_2^*d\mu\le1+o(1)\). Indeed drop the truncations. On each subinterval of \(I_y\) the harmonic sum over multiples of \(l\) equals \(1/l\) times the integral of \(dx/(x\log2)\) with error \(O(2^{-y})\) by monotonicity. Each coefficient is constant on at most three pieces, bounded by \(O_K(y)\), and there are at most \(2^{y/4}\) pairs. Their lcm is the product. The two pointwise sums of \(c_q(x)/q\) therefore give the claim.

Order the trials at fixed \(j\) and residue modulo \(m_j\) by decreasing \(H\). Their prime ranges are disjoint for large \(r\), because the next \(h'\le h/(8K(j+2)^2)\). Every subsequent source shell \(y\) is a valid destination for each earlier trial by (2), since \(t-y\le KH'+d=o(H)\). Average \(N=\lceil\delta^{-1}\exp(j^2/2+C_\delta'(j+1))\rceil\) earlier transfers into that shell, choosing \(C_\delta'\) to dominate (11). Their average \(G_0\) satisfies \(\int(G_0-1)^2d\mu\le5\delta+o(1)\) by (11) and the mixed bound. Hence
\[
 f(y)\ge \alpha/2+N^{-1}\sum_{\text{earlier trials}}\sum_s\lambda_s f(s)
\]
by Cauchy–Schwarz, taking \(\delta\) sufficiently small and \(r\) sufficiently large, because \(y\) itself carries at least \(\alpha\) mass of \(A\). Divide the ordered list into groups of \(N\). Averaging over the next group with its source probabilities increases the group mean by at least \(\alpha/2\). Since \(0\le f\le2\), at most \(O_\alpha(1)\) full groups occur. Thus the same count as at the origin holds uniformly in \(t\). Summing after the shift proves (3).

### 3.3. A solvable model

**(a) Gaussian deadlines.** Fix \(0=t_0<t_1<\cdots<t_m=1\) and nondecreasing deficits \(0=d_0\le\cdots\le d_m\). Think of \(t\) as the fraction of double-log prime range revealed from the largest primes downward. Let independent \(X_i\) have distributions \(N(0,t_i-t_{i-1})\). For \(z>0\) require \(\sum_{i\le k} X_i\ge z d_k\) for all \(k\). Let \(g\) be the least concave majorant of \((t_i,d_i)\) with the endpoints fixed. Write \(v_i\) for its slopes and \(Q^2=\sum_i (t_i-t_{i-1})v_i^2\). Then the least squared Gaussian shift achieving the constraints is \(z^2Q^2\), and the event probability satisfies
\[
 c_m(1+zQ)^{-m}e^{-z^2 Q^2/2}\le \Pr(\text{event})\le e^{-z^2 Q^2/2}. \tag{12}
\]
Construct \(g\) by joining the current point to the last later point of maximal slope, then repeating. Slopes decrease and are nonnegative. Every drop occurs at equality with a constraint. Summation by parts gives \(\sum v_i X_i\ge z Q^2\) on the event, with equality for the increment vector of \(zg\). Cauchy–Schwarz proves minimality, and the normal exponential moment proves the upper bound. In standardized coordinates integrate over the box obtained by adding \([0,(1+zQ)^{-1}]^m\) to the minimizing vector. All points satisfy the constraints and squared norm increases by at most \(2\sqrt m+m\). This proves the lower bound.

**(a) Two deadlines.** For \((1/2,A)\) and \((1,A+B)\), \(A,B>0\), this gives
\[
 Q(A,B)=
 \begin{cases}
 \sqrt{2(A^2+B^2)},& A>B,\\
 A+B,& A\le B .
 \end{cases} \tag{13}
\]
The order matters. A large early deficit cannot be paid by a later surplus. With one deadline the normalized score \(2\beta\sqrt{\log r}\) has shifted Gaussian series converging exactly for \(\beta\ge1/\sqrt2\), since the summands are constant multiples of \(r^{-2\beta^2}e^{-2\beta C\sqrt{\log r}}\). At equality substitute \(\sqrt{\log r}\) in the integral test.


### 3.4. A nested family with an exact transition

**(b) Theorem 2.** Fix \(A,B>0\). In this section \(A\) denotes a parameter, not a set. Choose either \(z_r=1\) for all \(r\) or \(z_r=\sqrt{2\log r}\). At level \(r\) put
\[
 h=2^r,\quad H=H_r=2^h,\quad L=\log H,\quad P=\sqrt H,\quad
 a=A z_r,\quad b=B z_r,\quad
 w=\lfloor P e^{-aR(H)/2}\rfloor,\quad D=\lceil e^{bR(H)/2}\rceil.
\]
Use the offsets and exponents
\[
 V_r=\{H+lP+kD:0\le l<P,\quad 0\le kD<w,\quad l,k\text{ integers}\},
 \qquad E=\bigcup_{i\ge i_0}\bigcup_{r=i}^{2i}(T_i-V_r),
 \qquad T_i=H_{2i}^8. \tag{14}
\]
Here \(k\) is nonnegative and \(i_0\) is large. Each arm consists of short arithmetic runs repeated once per period. For \(z_r=1\), \(P(E)\) fails for all \(A,B>0\). For \(z_r=\sqrt{2\log r}\),
\[
 P(E)\quad\Longleftrightarrow\quad Q(A,B)\ge1. \tag{15}
\]
In **both** regimes, including the negative cases, the window bound and both capped-cell tests proposed together in [Reflected peaks, §7](reflected-peaks.md) hold. Thus the proposed implication there is false.

**(b) Lower obstruction.** Use the start \(u=T_i-2H+1\) for \(t=T_i\), so the whole arm lies in \([u,u+H)\). Uniform probability on this arm has the following upper bounds for mass per unit length relative to \(1/H\):
\[
 \begin{array}{c|c}
 \text{interval length }V& H\,\Pr(I)/V\\ \hline
 V\ge P&O(1)\\
 D\le V<P&O(e^{aR(H)/2})\\
 V=1&O(e^{(a+b)R(H)/2}).
 \end{array} \tag{16}
\]
Indeed the arm has \(P\lceil w/D\rceil\) points. The first line counts periods and the second uses separation \(D\), since \(P-w>D\) eventually. Rounding affects only absolute factors.

Set \(x=\max(a,(a+b)/2)\), \(y=a+b-x\). Take integers \(k_1=\lceil(x+2)\sqrt L\rceil,\ k_2=\lceil(y+2)\sqrt L\rceil\). For a proposed \(j=\lceil Q(A,B)z_r+C_1\rceil\), divide the heights \([h/2,h-6)\) into \(k_1\) bands and \([\lceil h/(K(j+2)^2)\rceil,h/2)\) into \(k_2\) bands with lengths differing by at most one in each range. The lowest tested cell length before the leaf exceeds \(D\), since \(L/(K(j+2)^2)\gg (a+b)R(H)\). Use the three successive caps in (16), rounding their log base two upwards to obtain the \(a_i\) of (1). They allow unit mass by construction. Every \(z_i\) is \(\gg\sqrt L/(1+z_r)\) and \(\log(1/p_i)\ge\frac12\log L-O(\log(2+z_r))\). Since \((1+z_r)\log(2+z_r)=o(\log L)\), the log of the first \(k_1\) penalties combined is at most \(-(x+1)R(H)/2\), and that of all penalties at most \(-(a+b+2)R(H)/2\). Hence (1) holds with one large fixed \(K\), by geometric summation within each range.

For completeness, rounding band widths and replacing \(z_i\) by their mean width times \(\log 2\) costs \(O((k_1+k_2)^3/L^2)=o(1)\) in the energy, as does \(\sum 4/z_i^2\); ceilings add \(O((k_1+k_2)/h^2)\). Thus
\[
 \sum e_i=\frac{k_1^2}{L/2}+
 \frac{k_2^2}{L/2-L/(K(j+2)^2)}+o(1)
 \le Q(A,B)^2 z_r^2+O_{A,B}(1+z_r).
\]
The error from the shortened second band range is \(O_{A,B}(1)\) for \(j\ge Qz_r\), uniformly in the chosen additive constant. Choose \(C_1\) sufficiently large. The trial succeeds and \(j\le\sqrt r\) eventually. At \(t=T_i\) we now have \(i+1\) such trials. For constant \(z_r\) the sum in (3) is unbounded. For growing \(z_r\) it is at least \(i^{1-Q^2-o(1)}\), unbounded when \(Q<1\).

**(b) A simultaneous upper-set certificate.** We prove the positive direction of (15). For this argument use \(z_r=\sqrt{2\log r}\). Define the two disjoint prime intervals
\[
 P_1=(2^w,2^{H/4}],\quad P_2=[2,2^w],\qquad
 Y_j(d)=\sum_{p\in P_j}v_p(d),\quad U_j=\sum_{p\in P_j}1/p.
\]
Both \(U_j=L/2+O((1+z_r)R(H))\) by Mertens. The large-prime part of \(d\) means \(d\) stripped of **all** primes \(\le2^w\). For a source arm \(S=T_i-V_r\) form the following two increasing events for an integer \(d\).

* Some divisor of \(d\) supported on primes above \(2^w\) has base-two log in \([m-1-wL^2,m]\) for some \(m\in S\), and its \(Y_1\) is at least \(U_1+4\sqrt L\).
* Some divisor of \(d\) has base-two log in \((m-1,m]\) for some \(m\in S\), and its \(Y_1+Y_2\) is at least \(U_1+U_2+4\sqrt L\).

Let \(F_S\) be their intersection. The divisors witnessing these events need not agree. The definition involves no selected primitive set. Any multiple of a member of \(F_S\) belongs to \(F_S\). We claim that for a later shell \(I_n\) in the same group,
\[
 2^{-n}|F_S\cap I_n|\ll L^{-2}+\exp(-Q^2 z_r^2/2-c_{A,B} z_r)
                  +\exp(-cR(H)). \tag{17}
\]
In particular the sum over source levels converges even at \(Q=1\).

*Proof.* Every \(m\in S\) has \(H/2\le n-m\le2H\) eventually. For uniform \(d\le2^n\), the log base two of its part supported on primes \(\le2^w\) has expectation
\(\le\sum_{p\le2^w}(\log_2 p)/(p-1)\ll w\) by partial summation of the prime number theorem. Discard mass \(O(L^{-2})\) for values above \(wL^2\).

If the first event occurs, divide the large-prime part of \(d\) by its witnessing divisor. The resulting integer \(q\mid d\) is free of primes \(\le2^w\), with log base two in
\[
 \bigcup_{m\in S}[n-m-2-wL^2,n-m+2+wL^2].
\]
The number of unit log intervals needed is \(O(PwL^2)=O(H L^2 e^{-aR(H)/2})\), by grouping the \(m\)'s by period. If \(Y_1(d)-U_1<(a+2)\sqrt L\), then \(Y_1(q)\le(a-2)\sqrt L\). On each unit log interval the sum of \(1/q\) over such \(q\) is at most
\[
 \ll H^{-1}\exp\big(O(\sqrt L)+(a-2)R(H)/2\big).
\]
Indeed use (4) with weights tending to zero on \(P_2\), \(L^{-1/2}\) on \(P_1\), and 1 elsewhere. The interval upper endpoint is above \(2^{H/4}\), and \(U_1+U_2=L+O(1)\). The probability of a multiple of any such \(q\) is at most this harmonic sum. Summing costs \(O(e^{-cR(H)})\). For the second event use \(d\) divided by its full witnessing divisor. There are \(O(H e^{-(a+b)R(H)/2})\) unit log intervals, and (4) with \(L^{-1/2}\) on both bands gives the same exceptional bound if \(Y_1(d)+Y_2(d)-U_1-U_2<(a+b+2)\sqrt L\).

Outside these exceptions, writing \(X_l=(Y_l(d)-U_l)/\sqrt L\), we must have \(X_1\ge a+2,\ X_1+X_2\ge a+b+2\). The \(x,y\) of the lower proof satisfy \(x\ge y>0\), and
\[
 xX_1+yX_2\ge x^2+y^2+2x .
\]
Apply (4) with \(\log z_p=2x/\sqrt L,2y/\sqrt L\) on the respective bands. The centered log moment is at most \(x^2+y^2+O(1)\), by the estimates on \(U_l\) and \(z_r=O(\sqrt{\log r})\). Markov therefore costs \(O(\exp(-x^2-y^2-4x))\). As \(2(x^2+y^2)=Q^2 z_r^2\), this proves (17). The same supporting line as in (12) controls both prime projections.

**(b) Positive source mass.** At each \(m\in S\) a fixed positive fraction relative to \(2^m\) consists of odd members of \(F_S\). Indeed on odd integers in \(I_m\) the two centered counts divided by \(\sqrt L\) tend jointly to independent normals of variance \(1/2\). Here is a verification tailored to these cutoffs. Extra multiplicities have bounded expected total by \(\sum_{p,j\ge2}O(p^{-j})\), with \(p\) prime and the second index starting at 2. Drop the prime 2. For any fixed scalar combination of the centered indicator sums, its moment of fixed degree \(d\) differs from that for independent Bernoulli variables of means \(1/p\) by \(O_d(2^{dH/4-m})\) before scaling, with a constant depending on the combination. Joint divisibility by distinct odd primes has the reciprocal product probability up to \(O(2^{-m})\) by counting odd multiples, and \(m/H\to\infty\) uniformly here. In the independent expansion singletons vanish, each group of multiplicity at least two has summed moments \(O(L)\), and only pairings survive after division by \(L^{d/2}\). The variances divided by \(L\) tend to \(1/2\), since \(\sum p^{-2}<\infty\). Thus the moments are the Gaussian moments in the limit. For each scalar combination the Taylor remainder of order \(2d-1\) for its characteristic function is bounded in the limit by the Gaussian \(2d\)-th moment divided by \((2d)!\), tending to zero. The continuity theorem for characteristic functions (Billingsley, *Probability and Measure*, 3rd ed., §29, convergence to a characteristic function continuous at zero implies convergence in distribution) proves the joint assertion. The event \(X_1>5,X_2>1\) therefore has fixed positive limiting mass. The small-prime log bound fails on \(O(L^{-2})\). The source itself and its large-prime part now give both certificates.

**(b) Completing the construction.** We give the regularity details for the remaining pairs. Put \(Z_d(x)=\Omega(d;\exp(\exp x))-x\) where \(\Omega(d;w')\) counts factors up to \(w'\) with multiplicity. For uniform \(d\le X\), uniformly for \(0\le x\le\log\log X\), the centered increment over an interval of length \(V\) has tail at \(y>0\)
\[
 \ll\exp(-c\min(y^2/(1+V),y)).
\]
This follows from (4) at weights \(\exp(\pm\min(1/4,y/(8(1+V))))\) and Mertens, enlarging the constant for bounded \(y\). On a prefix of length \(L\), test every dyadic interval of length \(L2^{-l}\) through \(l=\lceil\log_2 L\rceil\), at deviations \(C(\sqrt{L2^{-l}(u+l)}+u+l)\). The union costs \(O(e^{-u})\) for large \(C\) by summing \(O(2^l e^{-2(u+l)})\). Every grid prefix uses at most one interval per level. Summing the bounds gives \(O(\sqrt{Lu}+u\log(2L)+\log^2(2L))\); consecutive grid endpoints control intermediate points by monotonicity of the count. Control \(Z_d(0)\) by (4). Thus for any fixed small loss we may require \(\sup_{0\le x\le L}|Z_d(x)|\le C'\sqrt L\) on each source shell. We may also require \(|Z_d(x)|\le2x^{2/3}\) above a fixed large constant up to the shell cutoff by summing the tails at integer \(x\) and bracketing. Choose both losses below a quarter of the positive source fraction each.

In each shell retain such odd members of its own \(F_S\) outside every earlier arm's \(F_{S'}\) **in the same group**. By (17) and \(Q\ge1\), these earlier events cost uniformly \(o(1)\) as the starting group tends to infinity. This simultaneous separation is independent of which integers are kept in earlier arms.

For the same arm, let two different exponents have distance \(s\ge D\). At cutoff \(2^{s/2}\) a possible quotient has at most \(2C'\sqrt L\) factors below the cutoff. By (4) at \(L^{-1/2}\), the fraction of target integers excluded by that source is at most \(O(s^{-1}\exp(O(\sqrt L)+C'R(H)))\): the quotient is at most \(2^{s+1}\) and there are at most \(2^{n-s}\) source integers. In each occupied dyadic range of \(s\) there are \(O(s/D)\) sources. Summing gives \(O(L\exp(O(\sqrt L)+C'R(H))/D)=o(1)\) since \(b\to\infty\). For an earlier group and source \(m\), \(n\ge2m\) and the cutoff \(2^{m/2}\) gives a quotient bound \(O((\log m)^{2/3})\) on the small-factor count. The same argument with weight \((\log m)^{-1/2}\) costs \(m^{-1+o(1)}\le m^{-1/2}\) per source. The tail of \(\sum_i 2H_{2i}(T_i/2)^{-1/2}\) tends to zero. Delete conflicts of these two remaining types. A positive fraction survives uniformly, with no divisibility within one shell. Include 2 for any finite initial segment. This proves (15).


**(a) Why the previous necessary conditions miss (14).** Fix either choice of \(z_r\). A single arm of size parameter \(H\) has spacing \(\ge D\ge\exp(cR(H))\) with fixed \(c>0\), and contains \(\le 2H/D\) points. There are \(O(r)\) copies at \(H=H_r\). For a test interval of length \(X\), all arms with \(H\le\sqrt X\) together have \(O(\sqrt X(1+\log\log X)^2)\) points. Those with \(\sqrt X<H\le4X\) contribute \(O(X(1+\log\log X)^2 e^{-c'R(X)})\). At most one larger arm meets the interval, since the gap from such an arm to the next arm is \(\ge H/2\) for large indices. Its contribution is at most \(1+Xe^{-cR(X)}\). This proves the old window bound for some positive exponent constant. It also implies convergence of the reciprocal sum by dyadic summation.

Use \(X=2^{h'}\), \(2^{r'}\le h'<2^{r'+1}\), and the old cell length \(W'=\lfloor X^{1/(r'+2)^2}\rfloor\). The old cut counts at most \(\lceil W'/D'\rceil\) in each such cell, and demands at least \(\kappa X/D'\), for fixed \(\kappa>0\). Scores \(2\log D'/R(X)>\sqrt{r'}\) already give a summable majorant. For the rest \(D'=o(W')\), \(D'=X^{o(1)}\). At the origin \([X,2X]\), any contributing group has \(T_i\asymp X\) and at most \(2H_{2i}=O(X^{1/8})\) points, so no such trial succeeds for large \(X\).

For a directed test toward \(t\), a witness meets only points in \([t-KX,t-X/2]\), for fixed \(K\). Among arms starting at or before \(t\) distinguish the last one, if any. Every other contributing arm has \(H\le 2KX\) for large indices by the gap to the next arm. The arms of size at most \(\sqrt X\) cost \(o(X/D')\) even without capping. For \(\sqrt X<H\le2KX\), the number of test cells touched by a whole arm is at most
\[
 O(P(1+w/W')).
\]
This counts the periods separately and is independent of the test grid's alignment. Its capped contribution divided by \(X/D'\) is
\[
 O\left(\frac{PW'}X+\frac{H}{X}e^{-aR(H)/2}\right).
\]
Even summed over \(O_K((1+\log\log X)^2)\) arms this tends to zero. Thus any successful low-score witness must receive at least \(\kappa X/(2D')\) points from the distinguished arm. If its index is \(r_*\), spacing gives \(D'\gg_\kappa D_{r_*}\) since \(X/D'\to\infty\), and its length must be at least \(\sqrt X\). Hence \(r'\le r_*+1\) and the old score is
\[
 \gg_{B,\kappa} R(H_{r_*})/R(X)\gg 2^{(r_*-r')/2}.
\]
The squared exponential terms therefore sum to \(O_{B,\kappa}(1)\) uniformly in \(t\). Finitely many small \(r'\) do not affect the bound. This checks both old capped-cell tests, and also the weaker separated-witness tests since a separated set of spacing \(D'\) places at most \(\lceil W'/D'\rceil\) points in each cell. It proves the final assertion of Theorem 2.

## 4. The general conjecture

**(c) Conjecture.** For every infinite \(E\subset\mathbb N\), \(P(E)\) holds if and only if (3) holds for every integer \(K\ge8\), with \(C\) allowed to depend on \(K\), and there is an \(\eta>0\) with
\[
 N_E(X)\le X e^{-\eta R(X)}\qquad\text{for all sufficiently large integers }X. \tag{18}
\]
A rational version of (18) uses \(X=2^h\), \(\lfloor\sqrt h\rfloor\lfloor\log_2 h\rfloor\) in the exponent of 2, and a positive rational coefficient. Monotonicity between consecutive dyadic lengths absorbs the change of constants. The old window obstruction is retained separately because a lone crowded interval need not recur along any direction.

**(a) Two deterministic comparisons.** If \(M\) points are available in the root of a successful trial, the leaf cap and the final term of (1) yield
\[
 \log(H/M)\le\log K+\sum_i\log z_i
 \le\log K+k\log(L/k)\le\log K+jR(H)/2. \tag{19}
\]
For \(k=0\) the sum is zero. Otherwise \(\sum z_i\le L\) and Cauchy–Schwarz gives \(k\le j\sqrt L\). The function \(k\log(L/k)\) increases up to \(L/e\), which exceeds \(\sqrt{rL}\) for large \(r\), and \(j\ge1\). In particular the sufficient envelope \(N_E(X)\le X\exp(-C_0R(X)\sqrt{\log\log\log X})\) with \(C_0\) large passes both series by \(j\ge (2C_0-o(1))\sqrt{\log r}\) whenever the index is not default.

Conversely suppose a distribution in the root has atoms \(\le C_0D/H\) and mass \(\le C_0V/H\) on intervals of length \(V\ge H^{1/(r+2)^2}\). Put \(\beta=2\log D/R(H)\ge0\). For \(j=\lceil\beta+C_2\rceil\le\sqrt r\), take \(k=\lceil(\beta+2)\sqrt L\rceil\) nearly equal bands on \([\lceil h/(K(j+2)^2)\rceil,h-6)\). All band heights exceed the stated resolution threshold. Use a common cap factor \(2^{a_i}\in[C_0,2C_0]\) before the leaf and a rounded-up factor \(C_0D\) at the leaf (cap at \(H\) if necessary). For \(K\) large compared with \(C_0\), (1) holds since the initial factors are bounded, \(p_i=o(1)\), and
\[
 \sum_i\log(1/p_i)\ge k(\tfrac12\log L-O(\log(2+\beta)))\ge(\beta+1)R(H)/2.
\]
As in the band calculation following (16), the energy is \((\beta+2)^2/(1-1/(K(j+2)^2))+o(1)\le j^2\) for fixed sufficiently large \(C_2\). If \(\beta+C_2+1>\sqrt r\), the old term is summable after increasing its shift. These comparisons show that (3) implies both previous capped-cell tests. Indeed normalize the capped selection to a probability. Aligned or unaligned intervals of length at least the cell size meet at most \(2+V/W'\) cells and \(D=o(W')\) in the relevant range. An endpoint at \(u+H\) can be discarded since \(H/D\to\infty\). Increase \(K\) to accommodate the fixed density fraction. This explains the strict gain of Theorem 2 over those tests.

**(a) Nondecreasing gaps, comparison of tests.** Let \(D_h\) be the smallest following gap of a point in \([H,2H)\), capped at \(H\), and \(H\) for an empty block. Let \(b_r\) be the minimum of \(r\) and \(2\log D_h/R(H)\) over the heights at \(r\). For eventually nondecreasing gaps the proposed test reduces to convergence of \(\sum e^{-(b_r+C)^2/2}\) for some \(C\).

Indeed a nontrivial small score at \(H\) supplies \(\gg H/D_h\) separated points in \([H/2,H)\), since the preceding gaps are at most \(D_h\) and greedy steps cost at most \(2D_h\). Apply the second comparison at the origin height \(h-1\), changing the score by \(o(1)\). At most two original \(r\)'s map to one new index. In the other direction, a translated interval of length \(H\) has count at most the initial interval's count plus \(O(1)\), by comparing spans of consecutive terms after the finite prefix. We give the needed bound even when the gaps jump. If a low-score tree trial exists at \(h\), (19) forces \(\gg H e^{-jR(H)/2}/K\) initial points. The portion through \(2^{h-\lceil h^{3/4}\rceil}\) is negligible uniformly for \(j\le\sqrt r\). On the remaining dyadic blocks each count is at most \(1+2^l/D_l\), \(h-\lceil h^{3/4}\rceil\le l\le h\). Hence some \(D_l\ll K e^{jR(H)/2}\) by summing their lengths. The corresponding gap score is at most \(j+o(1)\), since \(j h^{-1/4}=o(1)\). Again the index moves by at most one. This bounds both series by the gap series with an enlarged shift, uniformly in \(t\). For (18), convergence makes \(b_r\to\infty\), so the same prefix argument rules out \(N_E(H)\ge H e^{-R(H)}\) eventually. This proves the comparison.

For \(n_i=\lfloor i\exp(\beta\sqrt{\log i}\log\log i\sqrt{\log\log\log i})\rfloor\) the comparison still works with additive two in the earlier-gap bound and a bounded error in the prefix count, by eventual convexity before rounding. In detail let \(f(v)=\beta\sqrt v\log v\sqrt{\log\log v}\). The derivative in \(i\) is \(e^{f(v)}(1+f'(v))\), eventually increasing since \(f''=o(f')\). At height \(h\), \(v+f(v)=L+O(1)\) gives \(\log D_h=f(L)+O(1+f(L)^2/L)\) by the mean value theorem. Thus \(b_r=2\beta\sqrt{\log r}+O(1/\sqrt{\log r})\). Formula (12)'s one-deadline calculation recovers the threshold \(1/\sqrt2\), including equality.

**(b) Separated blocks and reflection.** On the separated-block class of [Reflected peaks, Theorem 2](reflected-peaks.md), the conjectured tests force the block liminf by (18) and the old series by the second deterministic comparison. For clarity, the converse construction used there relies on the following estimates, which I rechecked. A block of length \(H\) and minimum spacing \(D\) has \(\log D\ge10\tau R(H)\) for some fixed \(\tau>0\). On a source shell of index \(n\ge16H\), require the centered small-prime count on \(0\le x\le L\) to follow the line \(Bx/\sqrt L\) within \(\tau\sqrt L\), with \(B\) fixed. The limiting fraction of odd shell integers is bounded below by \(c_\tau e^{-B^2/2-\tau B}\). The moment argument in §3.4 applies on every fixed dyadic grid after removing primes above \(\exp(H/L^2)\), with expected loss \(O(\log L)=o(\sqrt L)\). For the limiting Gaussian increments the centered grid has probability bounded below in the half-width tube: divide into a fixed large dyadic number \(J\) of groups, restart within \(\tau/8\), and require return there and maximal increment \(\le\tau/4\). Each group succeeds with probability at least \(1/3-16/(J\tau^2)>1/4\), using the normal endpoint law and the second moment at first crossing. Translation by the line costs at most the factor \(e^{B^2/2+\tau B/2}\) on this grid. To pass between grid points use the chaining bound from §3.4 on each of \(N\) pieces with \(u=c\tau^2 N\); the loss \(O(N e^{-c\tau^2 N})\) can be made small after \(B\) is fixed.

On a target shell impose the upper threshold \(y=b_r(t)+B-4\tau\) in units of \(\sqrt x\) on \(2^r\log2-10\le x\le2^{r+1}\log2+10\), where \(b_r(t)\) is the old block minimum capped at \(r\). By a grid of \(C_\tau(1+y)^4\) pieces and the same increment bound at \(u=1+y^2\), a crossing costs \(O_\tau((1+y)^4 e^{-y^2/2+\tau y})\): the grid error is at most \(\tau\sqrt x/2\) for large \(r\) and (4) at \(\log z=(y-\tau/2)/\sqrt x\) gives the endpoint bound. Since \(b_r(t)\ge20\tau\) eventually, the ratio to the source lower bound is
\[
 \ll_\tau (1+b_r(t)+B)^4
 e^{-b_r(t)^2/2-(B-5\tau)b_r(t)+6\tau B}.
\]
For large \(B\) this is an arbitrarily small multiple of the old shifted summand uniformly. The remaining costs are \(O(L e^{\tau R(H)+O(\sqrt L)}/D)\) inside a block by the common tube, and \(O(e^{-\tau R(H)+O(\sqrt L)})\) from a preceding block with target distance between \(3H/2\) and \(KH\) from its start, by subtracting at \(2^{H/4}\) and applying (4). Only \(O_K(1)\) such blocks at each \(h\) meet a target. For the far alternative \(s=\min(m,n-m)\gg H^{1+\epsilon}\), the global \(2x^{2/3}\) bound of §3.4 costs \(s^{-1+o(1)}\) per source. With \(O(H^{\epsilon/4})\) blocks per height this costs \(O(H^{-\epsilon/2})\). These summable tails prove the required positive implication. The reverse uses Theorem 1 and the translated bound discussed in §5.

In the old reflection example, inward arms at \(T_i-[H_r,2H_r)\) with step \(\lceil e^{R(H_r)}\rceil\) supply \(i+1\) bounded-score trials by the second comparison, while outward arms have disjoint near ranges for \(K=2\), diverging inter-group distances, and the required positive liminf. The previous proof of equality of window maxima uses the next group's cardinality to dominate every cross-group interval. Indeed such an interval ending in group \(i\) has length \(>T_i/2>2H_{2i+2}\), and the next group has \(\ge H_{2i}^{4-o(1)}\) points against at most \(2iH_{2i}\) so far. This checks the orientation prediction independently of any window-only formula.


**(b) Refutation attempt 1, reverse the deadlines.** The tree might be measuring only total sparsity, since its terminal cap bounds the number of usable sources. In (14) take \(z_r=\sqrt{2\log r}\), first \((A,B)=(0.7,0.2)\), then \((0.2,0.7)\). In both cases the arm cardinality is \((1+o(1))H\exp(-0.9z_rR(H)/2)\). A total-only test predicts divergence in both. Yet (13) gives \(Q^2=1.06\) in the first case and \(0.81\) in the second. In the first case (17) is summable and there is a primitive set, so the necessary series passes. In the second case the trials in (16) force a contribution of at least \(i^{0.19-o(1)}\) at \(T_i\). Thus the attempt fails to refute the proposed test and refutes the total-only alternative. The sign has a structural explanation: a larger *early* loss is harder for a multiplier to pay, making the primitive construction easier.

**(b) Refutation attempt 2, many trials in one index.** The minimum over \(h\) could hide an unbounded number of obstructions. For each large \(i\), take all \(h=2^i+3k<2^{i+1}\) with \(k\ge0\), and inward arms at \(T_i-[2^h,2^{h+1})\), each a progression with step \(\lceil e^{R(2^h)}\rceil\), where \(T_i=2^{8\cdot2^{i+1}}\). There are \(\sim2^i/3\) arms pushing toward \(T_i\). Counting all their bounded scores separately would diverge. But each later arm in that group is at distance between \(3H/2\) and \(2H\) from the earlier start \(T_i-2H+1\) for large \(i\), since the ratio of lengths is at least 8. The next group starts at distance \(\gg H^{3/2}\) and \(u_i\gg H^{3/2}\) for every arm in the current group. There is at most one arm of each height, the normalized spacings tend to 2, and for \(K=2\) the active ranges of distinct groups are disjoint. The separated-block calculation above applies with \(\epsilon=1/2\); the old series charges at most one non-default index per target. Thus \(P(E)\) holds. The one-index minimum survives this attack. The example does not settle the case of many incompatible *shapes* of schedules at one index.

**(c) Why sufficiency remains open.** A cheap cover depends on the chosen prime bands. To convert failure of all affordable schedules into a primitive construction one needs simultaneous control of the upward events for the resulting covers, including covers that stop at different depths in neighboring branches. In (14) there are just two fixed projections and the separating linear functional is the same everywhere. There is no proof that the union over admissible projections for a general tree costs only a bounded shift in (3). An unbounded number of nearly orthogonal directions at one \(r\) could invalidate the conjecture. This is the most serious unresolved objection I found.

## 5. Earlier reports and error checks

**(a) Correction to the round summary.** The two examples in [Reflected peaks, §5](reflected-peaks.md) are reflections *within each finite group*. A single reflection of an unbounded positive set cannot stay positive. The proof there uses the finite-group formulation, which is correct. The conjectural implication in §7 of that report is refuted by (14). That was an open proposal, not a claimed theorem.

**(b) Checks of the earlier arithmetic.** In [Nondecreasing gaps, §§1–2](peak-gaps.md) the factor from full coincidence can be as large as the reciprocal source density before cancellation. The factor is paid by \(k=(j+2)\sqrt L+O(1)\) bands of reciprocal mass \(\asymp\sqrt L/(j+2)\). The spare log budget is at least \(\tfrac12\sqrt L\log L-O((j+2)\sqrt L\log(j+2))\) for \(j\le\sqrt r\). The upper bound on the shortened interval's energy loses \(O(1)\), since \((j+2)^2/(1-1/(j+2)^2)=(j+2)^2+O(1)\). The lower-prime and mixed-moment calculations have been redone in (4)–(11). In [Reflected peaks, §2](reflected-peaks.md) the margin \(u\ge8(K+2)H\) really is required for the simple common-multiple error estimate used there. Its proof discards the exceptional heights before applying the estimate. In the candidate-shell proof the fixed width of the tube must be chosen before its displacement and the mesh after the displacement. The grid argument above checks that order.

For the nondecreasing-gap positive direction, the relevant comparison is the gap series, not a uniform choice of \(B\) at all small cutoffs. To verify the logic, require the centered count at \(2^{m/2}\) to exceed \((B+5)\sqrt{\log m}\) at a source \(m\), and a fixed \(O_B(\sqrt{\log m})\) bound throughout its lower cutoffs. A positive fraction of odd shell integers meets these requirements by the same normal-limit argument as in §3.4, truncating at \(\exp(m/(\log m)^2)\), with expected loss \(O(\log\log m)\), and then choosing the maximal bound sufficiently large. The upper thresholds \(b_r+B\) at targets have summable failure bounds by the grid argument above with a sufficiently large \(B\). Starting sufficiently late pays arbitrarily little of the positive fraction. In a source block \([H,2H)\) and for \(m\le n/2\) the quotient at \(2^{m/2}\) has at most \((b_r-4)\sqrt L\) small factors; (4) at \(L^{-1/2}\) and at most \(2H/D_h\) sources cost \(\ll\exp(O(\sqrt L)-2R(H))\). For \(n/2<m<n\), grouping by dyadic distance costs \(O(L\exp(O_B(R(H)))/D_h)\), summable since \(b_r\to\infty\). This verifies the construction used for the comparison. For the sufficient envelope of the translated-window report the same chaining estimate on prefixes of lengths \(2^l\) with \(u=C\log(l+2)\) gives simultaneous deviations \(O(\sqrt{x\log\log x})\) for large \(x\) at arbitrarily small fixed exceptional probability. At \(s=\min(m,n-m)\), (4) at \((\log s)^{-1/2}\) costs \(s^{-1}\exp(O(R(s)\sqrt{\log\log\log s}))\). There are at most \(2N_E(2^l)\) sources with \(2^l\le s<2^{l+1}\). Hence for sufficiently strong envelope constant the large-\(l\) tail is summable. Greedy thinning to a fixed large separation handles the omitted small distances, since every skipped exponent is within that separation above a kept one. As before use odd numbers and include 2 to handle initial peaks.

**(b) Recheck of the window obstruction.** I also rechecked the potentially delicate use of a typical source instead of a uniformly spaced set in [Translated windows, §1](prescribed-scales-round2.md). Here are details sufficient to recover (18). Failure of (18), after the bounded shell shift above, would give \(M\) good shells in an interval of \(2^l\) indices with \(\Delta=\log(2^l/M)=o(\sqrt l\log l)\). One obtains this by taking successively smaller positive constants in (18), enlarging the interval to the next power of two, and losing at most \(d\) in multiplicity. Discarding indices below \(2^{0.9l}\) loses \(o(M)\). Let \(d_i(s)\) denote the density in the height-\(i\) dyadic ancestor of a uniform selected shell. Average over the \(m\asymp l\) even heights \(l/2\le i\le3l/4\). At each height send from each selected source in the first quarter to each selected destination in the last quarter of the same cell with weight \(1/(m 2^i d_i)\). Incoming and outgoing totals converge in mean absolute deviation to \(1/16\). Indeed the expected conditional entropy deficits of consecutive disjoint digit pairs sum to at most \(\Delta\) by the chain rule; the deficit bounds half the squared Euclidean distance from uniform by convexity of \(x\log x\). Replacing quarter proportions by \(1/4\) thus costs \(O(\sqrt{\Delta/m})\). The centered quarter indicators are orthogonal by conditioning on earlier digits, so their mean costs \(O(m^{-1/2})\).

Fix a large \(D\) and step \(b=\lceil D\sqrt l\rceil\). Remove sources at a height \(i\) if some density at height \(a=\max(0,i-jb)\) exceeds \(d_i l^{j/16}\), \(1\le j\le\lceil i/b\rceil\). Only \(o(Mm)\) pairs are removed. Along each residue list descending by \(b\) to 0, the expected negative part of each log density increment is at most one, since the average ratio of parent to child density over a uniform selected point is at most one. The signed sum telescopes to expected value at most \(\Delta\) by Jensen at the top. Total expected positive charge is thus at most \(b\Delta+l\). For each point scan each list, skipping the first violating segment in full whenever encountered. These disjoint segments cover failed starts, with total length at most 16 times the charge divided by \(\log l\). The lost mean transfer mass is \(o(1)\). This version only needs the density of the cell itself, since only cells containing a surviving source are counted.

Implement these weights as in the directed proof with normalization \(1/(m2^id_i)\), top prime \(\log_2 p\in[2^{i-2},2^{i+1})\) and one lower prime per band \([i-(j+1)b,i-jb)\) in \(\log_2\log_2 p\), \(1\le j\le\lfloor i/b\rfloor-2\). Lower sums are \(\asymp b\). The harmonic comparison is uniform since \(2^{0.9l}\gg2^{3l/4}\). For clarity, at a fixed real destination \(x\) let \(F=\sum c_q(x)/q\), summing over heights also. It is at most \(1+o(1)\) by the top-prime estimate, and its shellwise deviations from \(1/16\) average to \(o(1)\). In the lcm second moment the no-sharing term is at most \(F^2\). For fixed first product, the excess from sharing a lower position but not the second top is \(O((1+C/b)^{l/b}-1)=O(D^{-2})\), since each second band contains at most three first primes. For a shared second top there are \(O(1+l/b)\) choices of height and prime, by the bounded top width. At each choice the top costs \(O(1/(m d_i))\). At the first unshared lower index \(j\) of the second product, (7)'s slice argument costs \(O(d_i l^{(j+1)/16})\): cover the slice by cells of height \(i-(j+1)b\), each containing at most the permitted count if it contains any retained source. The earlier shared positions cost \((C/b)^{j-1}\). Complete sharing costs \((C/b)^k l^{(k+3)/16}/m\) including the top, for \(k=\lfloor i/b\rfloor-2\), by the density at zero. Thus all shared-top terms are \(O((1+l/b)l^{1/8}/m)=o(1)\) by geometric summation. This justifies the second-moment bound without independence of the two products. Incoming mass divided by \(\mu\) differs from \(1/16\) in mean absolute value by \(O(1/D)+o(1)\) by Cauchy–Schwarz. Outgoing mass has error \(o(1)\) by the factor-two estimate. Since all transfers from \(\mathcal U\) land in \(\mathcal U\setminus A\), summing over the shells yields \(\alpha/16\le O(1/D)+o(1)\). Letting \(l\) and then \(D\) tend to infinity gives a contradiction. I found no further error in the steps used here.


## 6. Computation

**(a) Exact reduction for the experiment.** Consider \(2^h\) leaves with binary offsets from zero. Force the bits of a subset \(F\subset\{0,\ldots,h-1\}\) to zero, leaving all other bits free. A height-\(l\) cell fixes the high bits, so there are exactly \(2^{h-l-d(l)}\) occupied cells at that height, with \(d(l)=|\{s\in F:s\ge l\}|\). Any admissible cap needs \(a_i\ge d(l_i)\) by summing over this partition. Uniform leaf mass attains all those minima simultaneously. The minimum cost (1) for these inputs is therefore exactly computable by the following recursion, with no enumeration of the integers up to the peak.

Write \(F_*(u,b)\) for the minimum remaining cost with upper endpoint at most \(u\) and remaining integer energy units \(b\), each worth \(h^{-2}\). Stopping costs \(2^{d(0)}\). For each allowed next lower endpoint \(l<u\), choose upper endpoint \(u\), since extending a band upward can only lower \(p\) and the energy charge while leaving its required cap unchanged. If affordable, the alternative costs
\[
 2^{d(l)}+p(l,u) F_*(l,b-h^2 e(l,u)).
\]
Take the minimum and start at \((h-6,h^2j^2)\). This follows directly by conditioning on the first band. Moving a consecutive group of forced bits upward makes every \(d(l)\) nondecreasing, so the acceptable starting positions form an initial segment.

**(d) Experiment and output.** Run `node results/erdos892/computational/scripts/tree-schedules.cjs` using Node 22.24.0. The [code](computational/scripts/tree-schedules.cjs) and [output](computational/results/tree-schedules.out) use \(h=96,\ K=8,\ j=1,2,3\). At this height \(r=6\), so only \(j=1,2\) are admissible positive indices in the formal invariant. The rows with \(j=3\) are a separate stress test of the recurrence with the index cap relaxed. All inputs have \(2^{84}\) occupied leaves. With bit zero least significant, the five rows of inputs force respectively bits 0–11, 0–5 together with 42–47, 36–47, 72–83, and 84–95. The moving experiment tests the position of a single length-12 run over 0 through 84 inclusive. I first enumerated these positions and then used monotone binary search in the saved version, with the same boundaries. Costs are rational, printed truncated to four decimals. The last field lists the minimizing lower endpoints in order. The acceptance threshold is 8. Integer charges use the ceiling of a quotient of small integers (numerator below a million, denominator below 5000, so division rounding cannot change the ceiling at a noninteger). Cost comparisons use arbitrary-precision integer cross products.

~~~text
fine 1 pass 1.1787 64,48,32,19,6
fine 2 pass 1.1420 65,52,39,26,13,4
fine 3 pass 1.1420 65,52,39,26,13,4
split 1 pass 1.3973 74,61,48,32,16,3
split 2 pass 1.3768 77,64,55,46,30,17,5
split 3 pass 1.3768 77,64,55,46,30,17,5
middle 1 pass 5.6294 77,64,51,40
middle 2 pass 5.5850 77,68,59,50,41
middle 3 pass 5.5850 77,68,59,50,41
high 1 fail 768.0000 77
high 2 fail 768.0000 77
high 3 fail 768.0000 77
top 1 fail 4096.0000 -
top 2 fail 4096.0000 -
top 3 fail 4096.0000 -
moving band 1 accepted 40 last 39
moving band 2 accepted 40 last 39
moving band 3 accepted 40 last 39
~~~

**(d) Interpretation.** In this range forcing bits 39–50 still admits a trial, and forcing 40–51 does not, even with the larger budget. The split pattern and the fine pattern have different minimum costs despite identical cardinality. The result concerns one finite tree, not a test of \(P(E)\) on an infinite input.

## 7. Open questions in order of importance

**(c) 1. Uniform selection across cuts.** If (3) and (18) hold, can one assign each source a collection of upward events such that it retains uniformly positive harmonic mass and the sum of earlier-event losses on each later shell has a uniformly small tail? A complete answer needs to handle stopping heights varying from branch to branch.

**(c) 2. Entropy of shapes.** At one \(r\), can the number of essentially distinct directions of the supporting Gaussian functional force an extra loss unbounded in the score? A test case is a binary tree in which every branch uses the same total number of missing digits, but their locations are chosen according to the preceding free digits.

**(c) 3. More than two deadlines.** For a fixed number of nested periods with logarithmic widths \(H^{1-t_i}\), does the integral of the squared slope of the least concave majorant give the exact transition for inward groups? The model proof covers all finite deadline lists. The integer matching argument here covers the two-deadline family (14).

**(c) 4. Quantitative peaks.** Given the best shifts in (3) and the constant in (18), plus the finite initial data, what lower bounds on the optimal peak height are possible? The normal-tube construction loses an exponentially small fraction in the squared displacement, while the transfer argument also loses mass in the grouping step.

**(c) 5. Variable demands.** Can the same cut recurrence use leaf weights representing required shell densities and produce a useful obstruction for the domination problem Q1? No reduction for general Q1 or conclusion about Q2 is claimed here.

