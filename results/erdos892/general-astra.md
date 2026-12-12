# Erdős #892 — limits of convergence tests and a moment criterion for dense scales

11 December 2026

**(b) Scope.** Theorem 1 gives the structural impossibility result in option 2 of the brief. It rules out even countably many simultaneous convergence conditions with the locality specified below. The bad examples can have gaps between successive demanded exponents tending to infinity. This leaves open an affirmative arithmetic characterization of Q1 outside this class.

**(a) Scope.** Theorem 2 gives a separate exact arithmetic test for Q3. It is expensive. The universal assertion in Q2 remains unresolved here.

## 1. The class excluded

**(a) Definitions.** Work with positive integers. For an infinite set of exponents \(S\subseteq\{1,2,\ldots\}\), put
\[
 D(S)=\bigcup_{s\in S}(2^{s-1},2^s]\cap\mathbb N.
\]
Q1 for \(D\) means \(A(Cx)\ge D(x)\) for all \(x\ge1\) for some primitive \(A\) and integer \(C\ge1\), by taking \(x=b_n\) in one direction and counting in the other. Q3 means \(A(2^s)\ge c2^s\) for every \(s\in S\) with one \(c>0\).

**(a) Test specification.** A test is convergence of \(\sum_{k\ge1} f_k(S)\) in a complete normed space. Each term is continuous in the bits of \(S\), including at finite inputs. Require that for every fixed \(h\)
\[
 \lim_{K\to\infty}\ \sup_{U\triangle V\subseteq[1,h]}
 \ \sup_{v\ge u\ge K}
 \left\|\sum_{k=u}^v(f_k(U)-f_k(V))\right\|=0. \tag{1}
\]
For a test on general counting data impose these requirements only on its restriction to \(D(S)\). A limit requirement \(g_k\to0\) can be included by testing the series with terms \(g_k e_k\) in \(c_0\) when (1) holds for those terms.

**(a) Examples.** Arbitrary signed or nonlinear statistics on finite windows of dyadic increments qualify if the left endpoints tend to infinity. There is no bound on window length. This includes windows from \(x\) to \(x^{1+\delta}\) with arbitrary finite scale-dependent \(\delta>0\), and arbitrary interactions inside each window. For terms Lipschitz in \(D(2^k)/2^k\) with constants \(L_k\), the sufficient condition \(\sum L_k2^{-k}<\infty\) follows by bounding a prefix change by \(2^{h-k}\). The ESS normalized reciprocal-sum limit qualifies in \(c_0\) since a finite prefix changes the numerator by a bounded amount. Testing that limit at dyadic points suffices by monotonicity and asymptotic equivalence of consecutive denominators.

**(b) Theorem 1.** Fix any countable list of these tests, each necessary for Q1, or each necessary for Q3, or a mixture. There exists one \(S\) passing all the tests for which both Q1 on \(D(S)\) and Q3 on \(S\) fail. Successive gaps in \(S\) can tend to infinity. In particular no conjunction of such tests characterizes either problem. The assertion does not cover arbitrary Boolean combinations, uniform boundedness of signed partial sums, or tests with persistent dependence on initial data.

### Two ingredients

**(b) Sparse repetitions.** Every fixed finite nonempty pattern \(F\subseteq[0,L]\) with minimum zero can be repeated along a subsequence of any unbounded set of starting positions so that both problems have positive answers. The same holds with any prescribed finite initial pattern.

Use [Ford, Annals of Mathematics 168 (2008), Theorem 1(v)](https://arxiv.org/pdf/math/0401223). For \(100\le y\le\sqrt x\), \(x>100000\), the number \(H(x,y,2y)\) of integers up to \(x\) with a divisor in \((y,2y]\) satisfies
\[
 H(x,y,2y)/x\ll(\log y)^{-\delta}(\log\log y)^{-3/2},
 \qquad \delta=1-(1+\log\log2)/\log2>0.
\]
For Q3 choose the interval \((2^{t-1},2^t]\) at start \(t\). For Q1 use \((2^{t+L+2},2^{t+L+3}]\). For each construction discard multiples of every earlier interval. Choose the starts successively so each lower endpoint \(y\) gives the displayed bound at most \(2^{-j-5}\) for interval number \(j\) and each new upper endpoint exceeds all previous squared lower endpoints. The remaining portion has at least a quarter of the upper endpoint in each construction. Within each interval no distinct elements divide one another. This proves Q3 with \(c=2^{-L-2}\), and Q1 with \(C=2^{L+4}\) since even the entire demand through \(2^{t+L}\) is at most \(2^{t+L}\) and the first new deadline exceeds \(2^{t-1}\).

For a finite initial pattern in Q3 include \(2\) and keep only odd numbers in later intervals, starting sufficiently far out. Their remaining count is at least one eighth of the endpoint. For Q1 put enough integers for the initial demand into a single sufficiently large dyadic interval meeting the first Ford bound, enlarge \(C\) to accommodate it, and start the other intervals beyond it. The infinite tail after any finite pattern is thus available.

**(a) Uniform short-scale obstruction.** For every \(\epsilon>0\) there is a finite \(K_\epsilon\) such that for all primitive \(A\) and \(1\le X<Y\)
\[
 \sum_{X<a\le Y,\ a\in A}1/a\le\epsilon\log(Y/X)+K_\epsilon. \tag{2}
\]
Here is an elementary proof to make uniformity in the starting point explicit. Fix the primes up to \(P\), write \(a=rm\) with \(r\) supported on these primes and \(m\) coprime to their product \(Q\), and set \(\rho=\prod_{p\le P}(1-1/p)\). For fixed \(m\) the allowed \(r\)'s are an antichain. The probability law \(\rho/r\) on smooth \(r\) assigns every antichain mass at most \(\eta_P\to0\).

Indeed the exponents are independent geometric variables with probabilities \((1-1/p)p^{-j}\) at \(j\ge0\). Split off a fair choice of 0 or 1 with probability \(2(1-1/p)/p\), leaving the residual distribution otherwise. The number \(M\) of fair choices tends to infinity in probability since its variance is at most its diverging mean. Divergence follows from \(\prod_{p\le P}(1-1/p)^{-1}\ge\sum_{n\le P}1/n\) and \(-\log(1-1/p)\le2/p\). Conditional on the choices of active coordinates and the other values, an antichain has probability at most \(2^{-M}\binom M{\lfloor M/2\rfloor}\). A uniformly permuted maximal chain meets it at most once, and hits each particular \(j\)-set with probability \(1/\binom Mj\). The bound tends to zero by the even-index product \(\prod_{i=1}^{M/2}(1-1/(2i))\) and monotonicity. Taking expectations proves the assertion.

For \(r>R\) the contribution is at most \((1+\log(Y/X))\sum_{r>R,\ r\ {\rm smooth}}1/r\) by integral comparison. For \(r\le R\) sum first over \(X/R<m\le Y\) coprime to \(Q\), using the antichain bound \(\eta_P/\rho\) for the inner reciprocal sum. The outer reciprocal sum is at most \(\rho\log(YR/X)+O_Q(1)\) by inclusion-exclusion and harmonic sum comparison, also for \(X/R<1\). Choose \(P\) first and \(R\) next to make the two coefficients at most \(\epsilon/2\) each. This proves (2).

**(a) Consequence.** For any fixed \(j\ge1\) a sufficiently long pattern
\[
 F_j=\{0,j,2j,\ldots,(m_j-1)j\}
\]
at any positive start \(t\) precludes \(A(2^s)\ge2^s/j\) throughout that pattern. Indeed with \(X=2^t\), \(Y=2^{t+(m_j-1)j}\), partial summation bounds the left side of (2) below by \((m_j-1)(1-2^{-j})/j-1\), integrating \(A(u)/u^2\) on each step. Use \(\epsilon=(1-2^{-j})/(2j^2\log2)\) and then choose \(m_j\) large enough. The obstruction is unchanged by translating all exponents by any nonnegative integer. If \(S\) contains one such pattern for every \(j\), Q3 fails. Q1 would give \(A(2^{s+d})\ge2^{s-1}\) for \(d=\lceil\log_2 C\rceil\), contradicted by \(j\ge2^{d+1}\).

### Diagonal argument

**(b) Proof of Theorem 1.** For a finite initial set \(E\), fixed pattern \(F\), and any one necessary test, the series on \(E\) converges. Otherwise there are arbitrarily late finite intervals of terms with sums of norm greater than some fixed \(\alpha>0\). Choose one, then place a copy of \(F\) so far out that this sum changes by less than \(\alpha/4\) for every continuation agreeing with \(E\) up to that point, by continuity at \(E\). For the next interval use (1) to make the effect of all already placed copies less than \(\alpha/4\) and continuity at the new finite set to protect the sum from future copies. Repeat, imposing the sparse repetition bounds at each placement. This gives a feasible infinite input violating the Cauchy criterion.

In fact, writing \(T_I(U)=\sum_{k\in I}f_k(U)\) for finite intervals,
\[
 \sup_I\|T_I(E\cup(t+F))-T_I(E)\|\longrightarrow0. \tag{3}
\]
Otherwise along unbounded starts the difference exceeds \(\alpha>0\) on some interval. Any fixed initial segment contributes uniformly \(o(1)\) by continuity, so intervals witnessing a difference \(>\alpha/2\) may be taken arbitrarily late. Select such starts successively under the sparse repetition bounds. Take each interval late enough that the sum on \(E\) is smaller than \(\alpha/8\) and the effect of all previously selected copies is smaller than \(\alpha/8\) by (1). Require all later copies to be far enough to change this interval sum by less than \(\alpha/8\) by continuity at the current finite input. The resulting feasible input has arbitrarily late interval sums of norm at least \(\alpha/8\), a contradiction.

At stage \(j\) append \(t_j+F_j\) to the current finite set, with gap at least \(j\), using (3) to make the change on every interval less than \(2^{-j}\) for each of the first \(j\) tests. For any fixed test and stage \(J\) beyond its index, the final input differs from stage \(J\) on every interval sum by at most \(2^{-J}\), by telescoping and continuity for that interval. Stage \(J\) has a convergent series. Letting \(J\) grow proves convergence on the union. The consequence of (2) finishes the proof.

## 2. An arithmetic test at exact Q3 deadlines

**(a) Theorem 2.** Write \(X_i=2^{n_i}\) with positive increasing integer exponents. Choose an integer \(2\le b\le X_1\). For each prefix ending at \(N=X_m\) and rational \(0<c<1/4\), form the following rational numbers. Put \(M=N^2,\ h=1/(16M)\). Take the least positive integer \(r\) satisfying
\[
 h^N(1-1/(16M))^r>(1-1/M)^r.
\]
It exists by geometric growth of the ratio. For variables \(z_1,\ldots,z_N\), define
\[
 E_N(z)=\sum_{d k\le N,\ k\ge2}\frac{z_d z_{dk}}{dk},\qquad
 P=\{z\in[0,1]^N:\ \sum_{a\le X_i,\ b\nmid a}z_a\ge c X_i-1\ (i\le m)\}.
\]
Then Q3 holds **if and only if** there exists one fixed pair \((b,c)\) for which at every prefix
\[
 \boxed{\displaystyle \int_P (1-E_N(z)/M)^r\,dz>(1-1/M)^r.} \tag{4}
\]

**(a) Arithmetic evaluation.** Expand by the binomial theorem. The term of degree \(2l\) uses ordered lists of \(l\) pairs \((d,dk)\) with repetitions, weight \(\binom rl(-1/M)^l\prod (dk)^{-1}\), and monomial exponents \(e_a\) equal to endpoint multiplicities. Compute its integral by starting with \(G_0(u)=\mathbf1_{u\le0}\) and iterating
\[
 G_j(u)=\int_0^1 t^{e_j}G_{j-1}(\max(u,q_j)-t\mathbf1_{b\nmid j})\,dt,
 \qquad q_j=\begin{cases}cj-1& j\in\{X_i:i\le m\},\\0&\text{otherwise}.\end{cases}
\]
Use \(G_N(0)\). Conditioning on the last variable proves the recursion for the weighted volume with partial sum at least \(u\) at step \(j\). The functions are piecewise polynomial with rational breakpoints and coefficients by splitting at the previous breakpoints and their translates by 1, and at \(q_j\). Thus (4) uses only arithmetic on the deadlines and unrestricted lists of multiplication pairs. It neither enumerates primitive sets nor optimizes over them. The degree and dimension make this a theoretical test.

**(a) Proof.** If \(A\) witnesses density \(\alpha>0\), take \(b=\min A\), which exceeds 1 since \(A\) is infinite, and choose rational \(c<\min(\alpha/2,1/4)\). The box of side \(h\) starting at \(\mathbf1_A/2\) lies in \(P\). Every product along a proper divisibility pair is at most \(h\), so \(E_N\le Mh=1/16\) on it. Its volume proves (4).

Conversely \(0\le E_N\le M\) on the cube. If (4) holds then some point in \(P\) has \(E_N<1\), since the cube has volume one. Extend such points by zeros and extract a coordinatewise convergent subsequence as \(m\to\infty\) by successive bisection in each coordinate and diagonal selection. Every prefix inequality survives, and every finite partial energy is at most one by nonnegativity. For the limit put \(T=\{a:b\nmid a,\ z_a\ge c/2\}\). Then \(T(X_i)\ge c X_i/2-1\). Delete from \(T\) every number with a distinct smaller divisor in \(T\). The deleted set \(R\) satisfies
\[
 \sum_{a\in R}1/a\le 4/c^2
\]
by charging one pair per deletion. Consequently \(R(x)=o(x)\), since \(R(x)/x\le R(H)/x+\sum_{a\in R,\ a>H}1/a\). The survivors are primitive and work for all sufficiently late cutoffs.

Delete the finitely many survivors at most \(b\) and adjoin \(b\). All remaining larger elements were counted only on nonmultiples of \(b\). Thus primitivity is preserved, and each of the finitely many early density ratios is positive. This proves (4).

**(a) Why the relaxation matters.** The energy budget allows infinitely many conflicts. For instance adding \(2p\) to a set containing primes \(p\) from an arbitrarily sparse subsequence can give arbitrarily small positive energy on those pairs by taking \(\sum 1/p\) small. A thresholded point need not be a primitive prefix. The repair uses the linear size of the required counts. A loss \(o(x)\) can swallow a general Q1 demand.

## 3. Checks, special cases and the remaining question

**(b) Classical tests.** [Erdős (1935), displayed theorem, pp. 126–128](https://users.renyi.hu/~p_erdos/1935-04.pdf) gives \(\sum_{a\in A}1/(a\log a)<\infty\) for primitive sets of integers greater than one. [Erdős, Sárközy and Szemerédi (1967), Theorem 1](https://users.renyi.hu/~p_erdos/1967-09.pdf) gives \(\sum_{a<x,\ a\in A}1/a=o(\log x/\sqrt{\log\log x})\) for infinite primitive sets. If \(a_i\le Cb_i\), then for \(b_i\ge2\),
\[
 (b_i\log b_i)^{-1}\le C(1+\log C/\log 2)(a_i\log a_i)^{-1},
 \qquad
 \sum_{b_i<x}1/b_i\le C\sum_{a_i<Cx}1/a_i.
\]
This recovers both necessary tests. For Q3, integrate \(A(t)/(t^2\log t)\) over the disjoint interiors \([2^s,2^{s+1}]\). Each contributes at least \(c/(2(s+1)\log2)\), and the full integral is at most the Erdős sum by summing the individual integrals from \(a\) to infinity. Thus \(\sum_{s\in S}1/s<\infty\). Theorem 1 defeats all three conditions simultaneously since the two Q1 tests and this Q3 series meet (1). In fact (2) rules out any Q3 example with arbitrarily long runs of consecutive exponents, however sparse the runs are.

**(b) Smooth case.** Let \(L>0\) be increasing on \([2,\infty)\), \(L(2u)/L(u)\to1\), and set \(g(x)=\log_2 x\,\log_3 x\,L(\log_2 x)\) for large \(x\), where subscripts denote iterated natural logarithms. For \(b_n\asymp n g(n)\) the answer is yes exactly when
\[
 \int_2^\infty\frac{du}{u\log u\,L(u)}<\infty.
\]
Indeed eventual doubling by at most 2 gives \(L(u)=O(u)\) by iteration, so \(\log b_n\sim\log n\). Integral comparison for the decreasing summand \(1/(n\log n\,g(n))\) and \(u=\log_2 n\) give necessity. For sufficiency [Martin and Pomerance (2011), Theorem 1](https://arxiv.org/pdf/1009.1014) gives a primitive \(A\) with \(A(x)\asymp x/g(x)\) under exactly the stated regularity and integral hypotheses. For fixed \(K\ge1\), \(\log_2(Kng(n))=\log_2 n+o(1)\), so monotonicity and doubling give \(g(Kng(n))/g(n)\to1\). Choose \(K\) larger than twice the reciprocal of the lower counting constant. Then \(A(Kng(n))\ge n\) eventually, and finitely many indices can be absorbed in the dilation. Constant \(L\) gives divergence and \(L(u)=(\log u)^\epsilon\), \(\epsilon>0\), gives convergence. This uses the published construction. Theorem 1 concerns arbitrary input and does not supply a new smooth construction.

**(b) A quantitative sufficient condition for Q3.** Put \(w(t)=t^{-\delta}(\log(2t))^{-3/2}\) for \(t\ge1\) with Ford's \(\delta\) above. A sufficient condition is
\[
 \lim_{J\to\infty}\sup_{i>J}\sum_{J\le j<i}
 w(\min(n_j,n_i-n_j))=0. \tag{5}
\]
In particular \(n_i\ge i^p\) with gaps \(n_{i+1}-n_i\ge i^p\) eventually suffices for \(p\delta>1\), by comparison with \(\sum_{j\ge J}j^{-p\delta}\).

To prove (5) sufficient, let \(x=2^{n_i}\), \(y=2^{n_j-1}\). For \(y\le\sqrt x\) use Ford as above, with \(n_i-n_j\ge n_j-2\). For \(y>\sqrt x\) the complementary divisor belongs to \([1,x/y)\) and, for multiples in \((x/2,x]\), exceeds \(x/(4y)\). Cover by two dyadic intervals with lower endpoints \(x/(4y),x/(2y)\), both below \(\sqrt x\). Ford bounds the lost proportion in either case by an absolute constant times the summand in (5), using the trivial bound for bounded arguments. Start sufficiently late that losses total less than \(1/8\). Take 2 and all odd elements of each tail interval avoiding multiples from earlier tail intervals. This preserves at least \(x/8\) at each tail cutoff and covers the finite beginning.

**(a) Q2, a restricted positive result.** Suppose the divisibility chains in \(B\) have length at most \(H\) and two fixed distinct primes \(p,q\) have valuations at most \(V\) throughout \(B\). Partition by the two valuations and the longest chain length ending at each element. Each of at most \(K=H(V+1)^2\) classes is primitive. In class \(i\), \(0\le i<K\), strip the common \(p,q\) powers and multiply the result by \(p^i q^{K-1-i}\). Different classes are incomparable on these two coordinates, and within a class the map preserves divisibility in both directions. This gives distinct images bounded by \(\max(p,q)^K b\), which suffice after sorting. It applies in particular to Q2 with bounded total number of prime factors, and does not require the gcd hypothesis.

**(c) Missing lemma for Q2.** For every \(B\) such that for each \(b\in B\) the ratios \(\{m>1:bm\in B\}\) are pairwise noncoprime, conjecture that there is a fixed positive integer \(D\) such that for every \(N\) one can assign distinct integers \(u_b\le Db\) to \(b\in B\cap[1,N]\) with neither image dividing the other for any two distinct inputs.

**(a) Exactness and stress test.** Two coprime ratios give precisely a forbidden incomparable gcd pair and conversely. The finite assignment statement is equivalent to Q2 by passing successively to infinite subsequences fixing each coordinate (finitely many choices), then sorting. This is only a formulation of the gap. The bounded case above supports the conjecture. The powers of 2 meet the gcd condition and have unbounded height, defeating the bounded-class proof. They do admit domination. For \(i\ge1\) choose one integer in \((2^{i+3},2^{i+4}]\) avoiding multiples of the earlier choices. The earlier choices have reciprocal sum at most \(1/8\), so their multiples up to the upper endpoint cannot cover this interval. This example is evidence against inferring bounded height from the hypothesis. It supplies no counterexample to Q2.

### A possible affirmative route for Q1

**(c) Uniform rounding conjecture.** Suppose one integer \(C\ge1\) works for all \(m\) in the following linear program on \(1\le d\le Cb_m\). Require \(z_d\ge0\), \(\sum_{d\in L}z_d\le1\) for every divisibility chain \(L\), and \(\sum_{d\le Cb_i}z_d\ge i\) for \(1\le i\le m\). Conjecturally there exists \(D=D(B,C)\) independent of \(m\) giving the finite assignments of the Q2 lemma for this \(B\), without a gcd hypothesis. This single implication would give a positive criterion outside Theorem 1.

**(a) Evidence and limitation.** Indicators give necessity. Chain constraints can be checked by computing \(h_d=z_d+\max_{e\mid d,\ e<d}h_e\) in increasing order with empty maximum zero and requiring \(h_d\le1\). A uniform point in \([0,1)\) selects a primitive set by retaining \(d\) if the point lies in \([h_d-z_d,h_d)\). Comparable intervals are disjoint and every prefix meets its target in expectation. This proves rounding for one target. It fails to prove simultaneous rounding even for two targets. Take \(C=1\), deadlines \(3,66,90\), and weights \(1/2\) on \(2,3,42,60,66,90\), zero elsewhere. The last four numbers are pairwise incomparable multiples of 6. At the three cutoffs the counts are either \((2,2,2)\) or \((0,3,4)\), averaging \((1,5/2,3)\). No threshold attains all three targets \(1,2,3\). This challenges that rounding method alone.

## 4. Self-check and audit

**(a) Attempts to break the arguments.** A test that charges 1 whenever a run reaches length \(k\), for fixed \(k\), might seem to detect the bad inputs. Repeating that fixed run arbitrarily far apart defeats necessity. Conversely the single test that records increases of the historical maximum run length can retain the influence of an old run arbitrarily late, violating (1). For instance compare a prefix containing a run of length 2 with an empty prefix, followed after a long gap by a singleton. The maximum increases only in the second input there. Thus the restriction on memory is substantive. In the moment proof an attempted counterexample is to force a large finite number of early deletions. Finite reciprocal cost controls only the tail. Reserving \(b\) is essential to the given repair, and ignoring multiples of \(b\) in the volume recursion implements that reservation. Merely tagging several primitive sets by fixed factors, as in the Q2 special case, would allow a dilation and would not prove Q3 at its specified cutoffs.

**(b) Fragile points.** In (3) continuity only protects a fixed finite interval of terms. Uniform control of earlier copies uses (1) separately, with the prefix length fixed before choosing the next interval. Ford's estimate in the sparse repetition argument is applied to whole earlier intervals, so no independence or uniformity over selected subsets is assumed. In (5) using the complementary divisor requires the lower half cutoff \(x/2\).

### Source log and priority

The following are reading records, not claims of mathematical priority. No numerical experiment or computation of (4) is used.

- **(a)** Checked the [live statement](https://www.erdosproblems.com/892), [both comments](https://www.erdosproblems.com/forum/discuss/892), [empty proof-claims thread](https://www.erdosproblems.com/forum/thread/892/proof-claims), [revision history](https://www.erdosproblems.com/history/892) and [GitHub YAML entry](https://github.com/teorth/erdosproblems/blob/main/data/problems.yaml). The database lists open, last status update 2025-08-31. The history shows a 2026-04-06 edit. The comments question the meaning of triviality. I used the incomparable convention in the brief. I read extracted text of [ESS 1970](https://users.renyi.hu/~p_erdos/1970-09.pdf) on printed pp. 41–42, including the convention and question. I checked the scan of p. 41 visually to verify both nondivisibility signs. I read the opening theorem of [ESS 1968](https://users.renyi.hu/~p_erdos/1968-14.pdf) on gcd and lcm configurations.
- **(b)** For the works linked in the proofs I read the opening theorem and surrounding text of Erdős 1935 and ESS 1967, the introduction, Theorem 1 and necessity discussion of Martin–Pomerance, and selected definitions and cases of Theorem 1 in Ford. Besicovitch's construction as described in Erdős 1935 is the closest precedent here for sparse repetitions. The finite Behrend bound discussed by ESS is related to (2). The product-measure argument above supplies the needed moving-interval version directly.
- **(a)** I checked the abstract of [Ahlswede–Khachatrian–Sárközy 1999](https://www.math.uni-bielefeld.de/ahlswede/homepage/public/147.pdf), the abstracts of McNew on [gaps](https://arxiv.org/abs/1809.08355) and [finite counting](https://arxiv.org/abs/1808.04923) or their indexed summaries, and the abstract of [Alexeev et al. 2026](https://arxiv.org/abs/2605.00301) on von Mangoldt chains. Finite divisor-graph counting is the closest topic among these to (4). The moment proof uses elementary polynomial integration and deletion. I checked the opening and concluding claims of the [July working report](https://erdosproblemaday.com/report/892). Section 3 independently derives its smooth and reciprocal-scale conclusions. The repository's earlier draft in `paper/` treats weighted quasi-primitive sums on restricted supports.
- **(a)** I searched the web and arXiv-indexed literature by problem number, primitive and quasi-primitive sequences, counting functions, reciprocal sums, and titles and authors including Martin, Pomerance, Lichtman, Sárközy and ESS. Citation-oriented searches did not yield a comprehensive forward citation list. MathSciNet was blocked and the zbMATH search returned no usable entry. I found no prior general resolution in the material checked. The scan does not establish novelty.
