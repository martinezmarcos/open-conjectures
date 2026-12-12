STATUS: NOT RESOLVED — strongest result: Two exponent sets have identical maximum counts at every interval length, but only one admits primitive density peaks.

# Direction matters for Erdős 892

A follow-up to [Translated windows](prescribed-scales-round2.md) and [Nondecreasing gaps](peak-gaps.md). The general Q3 criterion remains open. Theorem 1 gives a necessary condition for arbitrary exponent sets. Theorem 2 makes it sufficient for a class of separated blocks with no monotonicity requirement on their gaps. Section 5 uses reflection to rule out *every* criterion depending only on the function of maximum interval counts.

## 1. Statements

**(a) Definitions.** Use natural logs except for \(\log_2\). Write \(P(E)\) if some primitive set \(A\) and \(c>0\) satisfy \(A(2^s)\ge c2^s\) for all \(s\in E\subset\mathbb N\), and put
\[
 N_E(X)=\sup_{u\in\mathbb Z_{\ge0}} |E\cap[u,u+X)|,\qquad X\in\mathbb N.
\]
Fix constants \(K\ge2\), \(0<\kappa\le1\). For a positive integer \(t\) consider all witnesses \((u,H,D)\) with integer parameters satisfying
\[
 \begin{gathered}
 H=2^h,\quad h\ge8,\quad L=\log H,\quad 1\le D\le H,\quad u\ge16H,\\
 3H/2\le t-u\le KH,\\
 E\cap[u,u+H]\text{ contains at least }\kappa H/D
 \text{ points mutually separated by at least }D.
 \end{gathered}
 \tag{1}
\]
Their scores are \(a(H,D)=2\log D/(\sqrt L\log L)\). For \(r\ge3\) let \(b_r(t)\) be the minimum of \(r\) and all scores at \(t\) with \(2^r\le h<2^{r+1}\). The test is
\[
 \exists C\ge0:\qquad
 \sup_{t\ge1}\sum_{r\ge3}\exp(-(b_r(t)+C)^2/2)<\infty.
 \tag{2}
\]
The cap \(r\) gives a fixed summable contribution at empty indices.

**(b) Theorem 1.** If \(P(E)\) holds, (2) holds for every fixed \(K,\kappa\). In particular it holds if only a specified subfamily of witnesses is used.

**(b) Theorem 2.** Suppose, apart from a finite prefix, \(E\) is a union of successive nonempty finite blocks \(B_i\subset[u_i,u_i+H_i]\) with \(H_i=2^{h_i}\), \(u_i\ge16H_i\), and integers \(1\le D_i\le H_i\). Assume the following for some fixed \(K\ge2,\ \kappa>0,\ 0<\epsilon\le1\).

* Each \(B_i\) is \(D_i\)-separated and has at least \(\kappa H_i/D_i\) points.
* \(u_{i+1}\ge u_i+3H_i/2\). For any point \(n\) of a later block, either \(n-u_i\le KH_i\), or \(\min(u_i,n-u_i)\ge H_i^{1+\epsilon}\).
* For each \(h\) there are \(O(2^{\epsilon h/4})\) blocks of length parameter \(2^h\).

Then \(P(E)\) holds if and only if
\[
 \liminf_i a(H_i,D_i)>0
 \quad\text{and (2) holds using only the given blocks as witnesses.}
 \tag{3}
\]
A given block contributes at every integer \(t\) in its range (1), regardless of whether \(t\in E\). In particular the gaps inside different blocks can vary in either direction.

**(a) Computation.** At a fixed \(t\) all witnesses use exponents at most \(t\). The maximum size of a \(D\)-separated subset is obtained greedily from the left, since replacing the first chosen point by the leftmost one preserves all later choices, and induction applies. Enumeration of \(u,H,D\) is polynomial in \(t\). One may restrict \(K,\kappa\) in Theorem 1 to integers and reciprocal integers respectively by monotonicity. For rational arithmetic in (2) use the rounded base-two scores in Section 1 of [Nondecreasing gaps](peak-gaps.md) (under “Arithmetic size”). The same bounded-shift comparison there is uniform in \(t\) and hence also valid under the supremum. For given blocks one need only test their range endpoints and the following integers on a finite prefix, since the active family is constant between changes.

## 2. Transferring mass to a specified later shell

**(b) Inputs and notation.** We use the prime number theorem, Mertens' reciprocal prime estimate and equations (2), (3), (11) of [Nondecreasing gaps](peak-gaps.md), with proofs and references there. In particular for any interval \(P\) of primes up to \(X\), with \(Y(n)=\sum_{p\in P}v_p(n)\), \(U=\sum_{p\in P}1/p\),
\[
 X^{-1}\sum_{n\le X} z^{Y(n)}\ll e^{(z-1)U}\qquad(0<z\le3/2).
 \tag{4}
\]
The same upper bound up to an absolute factor holds for harmonic mass on \((X/2,X]\). Let \(I_s=(2^{s-1},2^s]\), \(d\mu(b)=1/(b\log 2)\) on integers and \(d\nu(x)=dx/(x\log 2)\) on reals. Write \(\mathcal U\) for all multiples of members of \(A\) and \(f(s)=\mu(I_s\cap\mathcal U)\).

**(a) Sources.** Assume \(P(E)\). At a witness choose the separated points of (1). Fix \(d\) with \(2^{-d}<c/2\), and retain every \((2d+2)\)-nd starting with the first. As in the earlier reports, each retained \(n\) yields \(s\in[n-d+1,n]\) with \(\mu(I_s\cap A)\ge\alpha=c/(2d)\). The resulting set \(S\) lies in \([u-d,u+H]\), is \(D\)-separated, and \(M=|S|\asymp_{c,\kappa} H/D\). We use the same \(S\) for every destination of a given source block. Write \(\bar f_S=M^{-1}\sum_{s\in S}f(s)\).

**(b) Transfer lemma.** Suppose \(u\ge8(K+2)H\), \(j=\lfloor a(H,D)\rfloor\le\sqrt r\), and let \(y\) be a destination index satisfying
\[
 H/4\le y-s\le (K+1)H\qquad(s\in S).
 \tag{5}
\]
In particular \(y\ge16H\) for large \(H\). For each fixed \(\delta>0\) there is a nonnegative function \(G^*\) on the integers in \(I_y\) such that, uniformly for large \(r\),
\[
 \begin{aligned}
 \int G^*\,d\mu&\ge1-\delta,\qquad
 \int_{\mathcal U\setminus A}G^*\,d\mu\ge\bar f_S-\delta,\\
 \int (G^*)^2\,d\mu&\le \exp(j^2/2+C_\delta(j+1)).
 \end{aligned}
 \tag{6}
\]
Constants may depend on \(c,\kappa,K\). All integrals in this lemma are restricted to \(I_y\). For two such transfers into the same shell whose prime ranges below are disjoint, \(\int G_1^*G_2^*\,d\mu\le1+o(1)\) as the smaller \(r\) grows.

*Construction.* Set \(F=(j+2)^2,\ k=\lceil(j+2)\sqrt L\rceil\). Use \(k\) equal-width bands in
\[
 L/F+2<\log\log p<L-4\log L.
\]
Take one prime per band, writing \(q_0\) for the product, \(Z_i\) for the band reciprocal sums, \(W=\prod Z_i^{-1}\), \(P\) for the union, \(U=\sum Z_i\). As in the earlier increment estimate,
\[
 \sum_{q_0}W/q_0=1,\quad U=L(1-1/F)+O(\log L),\quad
 Z_i=U/k+O(1),\quad \log_2 q_0=o(H),\quad k^3/U^2=o(1).
\]
Add a top prime \(p\) with \(H/8\le\log_2 p\le(K+2)H\), forming \(q=pq_0\). For real \(x\in I_y\) set
\[
 c_q(x)=\frac{W\log_2 p}{M}\mathbf1_{\{x/q\in \bigcup_{s\in S} I_s\}},
 \qquad G(b)=\sum_{q\mid b}c_q(b).
\]
By (5), for fixed \(x,q_0,s\) the allowed \(p\)'s fill an entire factor-two interval inside the top range. Hence \(\sum_q c_q(x)/q=1+o(1)\) uniformly, since \(\sum_{z<p\le2z}(\log_2 p)/p=1+o(1)\) by partial summation. Fixing \(a\in I_s\) and imposing \(aq\in I_y\) gives the same factor-two calculation. Thus outgoing weight from each such \(a\) is \((1+o(1))\mu(a)/M\). Every product from \(\mathcal U\) is in \(\mathcal U\setminus A\), by primitivity. Truncate \(G\) to \(G^*=G\mathbf1_{\{Y(b)\le U+k+C'\sqrt L\}}\). Since \(Y(aq)=Y(a)+k\), the loss of total mass is at most \(\delta/2\) for sufficiently large \(C'\), by the exponential tail (3) of the earlier report applied on the source shells. This proves the first line of (6).

*Harmonic comparison.* For nonzero coefficients \(q\le 2^{y-\min S+1}\). In comparing sums over common multiples to integrals, one needs a positive margin between \(y\) and the logarithm of the product of two multipliers. The lower bound \(u\ge16H\) alone does not give that margin if \(K\) is large. We therefore imposed the stronger lower bound in this lemma. Then \(q\le2^{(K+2)H}\le2^{y/8}\). On any subinterval of \(I_y\) the harmonic sum over multiples of \(l\) differs from \(1/l\) times the \(\nu\)-integral by \(O(2^{-y})\). Each \(c_q\) has at most three constant pieces on \(I_y\) and is \(O_K(H)\). Thus even after summing all pair errors we get \(o(1)\). In the disjoint-range case the lcm is the product, so the untruncated mixed integral equals
\[
 \int_{I_y}\Big(\sum_q c_q(x)/q\Big)\Big(\sum_{q'} c'_{q'}(x)/q'\Big)\,d\nu(x)+o(1)=1+o(1).
\]
Truncation only decreases the product.

*Diagonal estimate.* Put \(v=k/U\). We show
\[
 \int G^2 e^{-vY}\,d\mu
 \ll\exp\big((e^{-v}-1)U-2vk+k^2/U+o(1)\big).
 \tag{7}
\]
For \(l=[q,q']\) write \(b=lm\). If the two lower products agree on the positions \(J\), then \(Y(l)=2k-|J|\). On each constant piece of \(c_qc_{q'}\), estimate the harmonic sum over \(m\) by (4) on the entire shell divided by \(l\), that is, on \(I_y/l\). Its upper endpoint exceeds all primes of \(P\). Consequently it suffices to bound
\[
 \sum_{q,q'}\frac{\sup_{I_y} c_q\,\sup_{I_y}c_{q'}}{qq'}
 (q,q')e^{v|J|}.
 \tag{8}
\]
The use of separate suprema enlarges each factor-two top interval to at most factor four per source, so the sum over \(p\) for fixed \(q_0\), with the factor \(\log_2 p/(Mp)\), is \(O(1)\).

Fix the first \(q\) with nonzero coefficient and sum the second. If the top primes differ, each shared lower position contributes \(e^v/Z_i\), and an unshared position costs at most one. The second top sum is \(O(1)\). If the top primes agree, cancellation of that prime in the gcd leaves \(O_K(H/M)=O(D)\). When any lower position is unshared, fix the other choices and sum over this prime. In a slice \(2^a\le\log_2 p'<2^{a+1}\) the second source condition allows \(O(1+2^a/D)\) intervals of length two for \(\log_2 p'\), by the separation of the sources. Each costs \(O(2^{-a})\) in reciprocal prime sum. Here \(2^a\gg D\), since \(\log D<\tfrac12(j+1)\sqrt L\log L\) and \(L/F\gg\sqrt L(\log L)^{3/2}\). There are \(O(Z_i)\) slices, so the normalized cost is \(O(1/D)\), canceling the top loss. For full coincidence,
\[
 D\prod_i(e^v/Z_i)\le1
\]
eventually, since \(\sum_i(\log Z_i-v)\ge k(\tfrac12\log L-\log(j+2)-O(1))\ge\log D\) for \(j\le\sqrt r\). Thus (8) is \(O(\prod_i(1+e^v/Z_i))\ll\exp(k^2/U+o(1))\), proving (7). On removing the tilt on the truncated support the exponent becomes at most \(k^2/(2U)+O_\delta(j+1)\le j^2/2+O_\delta(j+1)\). This proves (6) under the additional margin assumption.


## 3. Necessity for arbitrary exponent sets

**(b) Proof of Theorem 1.** Fix \(t\). Terms with \(b_r(t)>\sqrt r\) have a uniformly summable majorant. For the rest choose one minimizing witness per \(r\). Discard the finitely many small \(r\) needed for the estimates below. Also discard witnesses with \(u<8(K+2)H\). These have \(t/(9K+16)<H\le t\), so cost \(O_K(1)\) terms in total. This justifies the extra margin used in the lemma.

Group the remaining witnesses by \(j=\lfloor b_r(t)\rfloor\), and within each group by residue of \(r\) modulo
\[
 m_j=\lceil\log_2((j+2)^2)\rceil+3.
\]
In one residue class order by **decreasing** \(H\). For a larger scale with \(L=\log H\) and any subsequent scale \(L'\), \(L/F\ge4L'\). All prime ranges are disjoint, including the top ranges since their double logs are \(L+O_K(1)\). Each subsequent source index \(y\) lies between \(t-KH'-d\) and \(t\), so it satisfies (5) for every earlier scale in the list. Indeed \(t-s\ge H/2\) and \(KH'+d=o(H)\).

Take \(\delta>0\) small compared with \(\alpha^2\), and let
\[
 N_j=\left\lceil \delta^{-1}\exp(j^2/2+C_\delta(j+1))\right\rceil.
\]
For any \(N_j\) earlier witnesses and any subsequent destination \(y\), average their \(G^*\)'s on \(I_y\) to obtain \(G_0\). Equations (6) and the mixed estimate give
\[
 \int(G_0-1)^2d\mu\le 3\delta+o(1),
\]
since \(\mu(I_y)=1+o(1)\). Take all retained \(r\) sufficiently large that the last error is below \(\delta\), uniformly. By Cauchy–Schwarz and (6),
\[
 f(y)\ge \alpha+\int_{\mathcal U\setminus A} G_0\,d\mu-3\sqrt\delta
 \ge \alpha/2+\frac1{N_j}\sum_{i=1}^{N_j}\bar f_{S_i}
 \tag{9}
\]
for a sufficiently small fixed \(\delta\). This uses \(y\) from a subsequent source set, so it has the required mass of \(A\).

Divide the list into consecutive groups of \(N_j\). Each source average in the next group exceeds the preceding group mean by at least \(\alpha/2\), by averaging (9) over its destinations. Since \(0\le f(y)\le2\), there are \(O_\alpha(1)\) full groups. The number of retained \(r\)'s at \(j\) is consequently \(O_\alpha(m_j N_j)\). Multiplying by \(\exp(-(j+C)^2/2)\) and summing over \(j\) gives a bound independent of \(t\) once \(C>C_\delta+1\). This proves Theorem 1.

**(b) Necessity in Theorem 2.** Apply Theorem 1 to the supplied blocks. The translated-window upper bound in [Translated windows, Section 1](prescribed-scales-round2.md) says that \(P(E)\) implies \(N_E(X)\le X\exp(-\eta\sqrt{\log X}\log\log X)\) eventually for some \(\eta>0\). Since \(N_E(H_i+1)\ge\kappa H_i/D_i\) and \(H_i\to\infty\), this gives the positive liminf. This is the only step using that earlier upper bound. The reflection counterexample in Section 5 does not require it.

## 4. Sufficiency for separated blocks

**(b) Two probability estimates.** We detail the estimates because an arbitrary fixed loss in the Gaussian coefficient would change (2). For an integer \(a\) put
\[
 Z_a(x)=\Omega(a;\exp(\exp x))-x,\qquad
 \Omega(a;w)=\sum_{p\le w}v_p(a).
\]
All cutoffs below have \(0\le x\le\log\log X\) for uniform \(a\le X\), unless the specified range is intersected with this interval.

First, for \(R=2^r\log 2\), fixed \(C_0,\gamma>0\), and \(1\le y\le2r\),
\[
 \Pr\{\exists x\in[R-C_0,2R+C_0]: Z_a(x)>y\sqrt x\}
 \ll_{\gamma,C_0}(1+y)^4\exp(-y^2/2+\gamma y)
 \tag{10}
\]
for sufficiently large \(r\). To verify the adjustable linear error, use (11) of [Nondecreasing gaps](peak-gaps.md). On a subinterval of length \(V\ge1\), the centered increments have maximum absolute value
\[
 O\big(\sqrt{Vv}+v\log(2V)+\log^2(2V)\big)
\]
outside probability \(O(e^{-v})\), \(v\ge1\). Mertens changes increment centers by \(O(1)\). Divide the full interval into \(\lceil C_\gamma(1+y)^4\rceil\) equal parts, truncating at \(\log\log X\) as needed (one can freeze the prime count and its reciprocal-sum center there). With \(v=1+y^2\) and \(C_\gamma\) large, increments are at most \(\gamma\sqrt R/4\) for large \(r\), as \(y\le2r\). Hence a left endpoint \(x_0\) must exceed \((y-\gamma/2)\sqrt{x_0}\) in centered units. Apply (4) with \(\log z=(y-\gamma/2)/\sqrt{x_0}\) when positive. The exponent is \(-(y-\gamma/2)^2/2+O((1+y)^3/\sqrt R)\). Summing proves (10).

Second, fix \(0<\tau<1\) and \(B>0\). For \(H\to\infty,\ L=\log H,\ n\ge16H\), we have
\[
 2^{-n}\#\{a\in I_n:\ a\text{ odd},\
 \sup_{0\le x\le L}|Z_a(x)-Bx/\sqrt L|\le\tau\sqrt L\}
 \ \ge c_\tau e^{-B^2/2-\tau B}.
 \tag{11}
\]
Here \(c_\tau>0\) is independent of \(B\), and the starting size may depend on \(B,\tau\).

*Proof of (11).* Under uniform sampling from the odd integers of \(I_n\), the vector of \(Z_a(tL)/\sqrt L\) at finitely many fixed \(t\in[0,1]\) converges to the centered Gaussian vector with covariance \(\min(t,t')\). We supply the moment argument. Retain only odd primes up to \(\exp(H/L^2)\). The expected number lost up to \(\exp H\) is \(O(1+\log L)\) by Mertens and the bound \(O(1/p)\) for divisibility. Extra multiplicities have bounded expectation by summing \(O(1/p^j)\), \(j\ge2\). Both errors are \(o(\sqrt L)\) in probability. In any fixed moment of degree \(d\) of a linear combination of the retained centered divisibility indicators, replacing them by independent Bernoulli variables of means \(1/p\) costs \(O_d(\exp(dH/L^2)2^{-n})=o(1)\) for fixed coefficients. Indeed the probability of joint divisibility by the distinct odd primes in a monomial is the reciprocal of their product plus \(O(2^{-n})\) by counting odd multiples. For independent variables, singleton indices vanish, and a group of multiplicity at least two has summed absolute moments \(O(L)\). After normalization only pairings survive, with covariance \(\min(t,t')\) by Mertens and \(\sum p^{-2}<\infty\). Thus all scalar moments tend to the Gaussian ones. The classical method of moments for a moment-determinate Gaussian and the Cramér–Wold theorem give the asserted finite-dimensional convergence (e.g. Billingsley, *Probability and Measure*, 3rd ed., Sections 30 and 29). Equivalently, Taylor expansion of the characteristic function through degree \(2d-1\) has limiting remainder bounded by the Gaussian moment of order \(2d\) divided by \((2d)!\), tending to zero for every fixed scalar combination.

Here is a uniform lower bound on a dyadic grid of \(N\) steps for the Gaussian vector \(W\). Its increments are independent normals of variance \(1/N\). There is a \(p_\tau>0\) independent of large dyadic \(N\) such that \(\max_i |W(i/N)|\le\tau/2\) with probability at least \(p_\tau\). Divide into a fixed large dyadic number \(J\) of groups. Starting within \([-\tau/8,\tau/8]\), the probability of ending there is at least \(\Pr(0\le N(0,1/J)\le\tau/8)\), exceeding \(1/3\) for large \(J\). The probability a partial increment in that group exceeds \(\tau/4\) in absolute value is at most \(16/(J\tau^2)\) by the second-moment maximal inequality (stop at the first crossing and condition on the remaining centered increments). Thus all groups succeed with probability at least \(4^{-J}\) for large \(J\). Translating the grid vector by \(Bt\) multiplies its Gaussian density at a path by \(\exp(-B W(1)-B^2/2)\), so the shifted tube has probability at least \(p_\tau e^{-B^2/2-\tau B/2}\).

Finally take \(N\) dyadic and large **after** \(B\) is fixed. On each subinterval of length \(L/N\) use the increment estimate above with \(v=c\tau^2 N\) for sufficiently small absolute \(c\). For large \(L\) the increment is at most \(\tau\sqrt L/4\) except on a union of probability \(O(N e^{-c\tau^2 N})\), also for odd integers in \(I_n\) by a factor of four. Choose \(N\) so this loss is below one quarter of the grid lower bound and \(B/N<\tau/4\). Finite-dimensional convergence on this fixed grid and the fraction \(1/4\) of odd integers in the shell now prove (11).


**(b) Construction for Theorem 2.** Assume (3). Choose \(0<\tau<1/100\) so that \(a(H_i,D_i)\ge20\tau\) eventually. Discard finitely many blocks for now. Scores \(b_r(n)\) below use the given blocks. For each \(n\in B_j\) choose odd candidates in \(I_n\) with the following properties, writing \(L_j=\log H_j\).

1. The tube of (11) holds with \(L=L_j\) and a common constant \(B\).
2. For every large \(r\), on the range in (10) with \(C_0=10\) up to \(\log\log(2^n)\),
\[
 Z_a(x)\le (b_r(n)+B-4\tau)\sqrt x.
 \tag{12}
\]
3. For all sufficiently large \(x\le\log\log(2^n)\), \(|Z_a(x)|\le 2x^{2/3}\).

There is a common \(\rho>0\) giving at least \(\rho2^n\) candidates per shell. Indeed \(b_r(n)\ge20\tau\) for large \(r\), uniformly. Choose \(\gamma=\tau\) in (10). With \(b=b_r(n)\), the ratio of its upper bound at \(y=b+B-4\tau\) to \(e^{-B^2/2-\tau B}\) is
\[
 \ll_\tau (1+b+B)^4
 \exp\big(-b^2/2-(B-5\tau)b+6\tau B\big).
\]
For \(B\) large this is at most \(o_{B\to\infty}(1)\exp(-(b+C)^2/2)\) uniformly in \(b\ge20\tau\), where \(C\) is the shift in (2). Thus by (2) the total cost can be made less than a quarter of the lower bound (11), choosing \(B\) first and starting at \(r\ge r_0(B)\) so \(y\le2r\). For the third condition sum the tail (3) of [Nondecreasing gaps](peak-gaps.md) over integer cutoffs \(x\) above a sufficiently large constant. The terms are \(O(e^{-c x^{1/3}})\), and monotonicity handles intermediate \(x\). This costs another quarter. The constants are fixed before taking the block tail, so all applications of (11) are valid.

For \(m<n\) in the retained exponent set let \(a\in I_m\) divide \(b\in I_n\), both candidates, and \(q=b/a\le Q=2^{n-m+1}\). Whenever \(w\le Q\) and \(\Omega(q;w)\le z_0\), the fraction of \(I_n\) measured relative to \(2^n\) excluded by this source is at most
\[
 \ll \exp\big(-x+x/\sqrt L+\tfrac12 z_0\log L\big),
 \qquad x=\log\log w,\quad L\ge2.
 \tag{13}
\]
This follows from (4) with \(z=L^{-1/2}\), Mertens, and at most \(2^m\) choices of \(a\) per quotient. We take \(w\) below both shell endpoints.

*Same block.* Write \(H=H_i,L=\log H,D=D_i\). Take \(s=n-m\), \(w=2^{s/2}\). Since \(s\ge D\to\infty\) and \(s\le H\), the common tube gives \(z_0=2\tau\sqrt L\) by subtraction at exactly the same cutoff. In each occupied dyadic range \(2^l\le s<2^{l+1}\) there are \(O(2^l/D)\) earlier points. Summing (13) costs
\[
 \ll L\exp(O(\sqrt L)+\tau\sqrt L\log L)/D=o(1).
\]

*Earlier block with \(n-u_i\le KH_i\).* Here \(s=n-m\ge H_i/2\). Take \(H=H_i,L=\log H,w=2^{H/4}\). Then \(x=L+\log((\log 2)/4)\) lies in the source tube and the target range of (12) at the source index \(r\). The source deviation is at least \((B-2\tau)\sqrt L\) for large \(H\), while the target deviation is at most \((b_r(n)+B-4\tau)\sqrt L\). Thus \(z_0=(b_r(n)-2\tau)\sqrt L\) suffices. Since \(b_r(n)\le a(H,D_i)\) and \(|B_i|\le1+H/D_i\), (13) costs
\[
 \ll \exp(O(\sqrt L)-\tau\sqrt L\log L)
\]
for this block. For fixed \(n\) there are only \(O_K(1)\) such blocks at a given \(h\), because their starts lie in \([n-KH,n]\) and starts at this length are spaced by at least \(3H/2\). The bound is summable over \(h\).

*Remaining earlier blocks.* Now \(s=\min(m,n-m)\ge H_i^{1+\epsilon}/2\) eventually. With \(w=2^{s/2}, L=\log s\), the third condition gives \(z_0=O(L^{2/3})\). Thus (13) costs \(s^{-1+o(1)}\) per point, uniformly. Counting at most \(H_i+1\) points per block gives \(O(H_i^{-3\epsilon/4})\) per block for sufficiently large \(H_i\). By the multiplicity hypothesis the total at height \(h\) is \(O(2^{-\epsilon h/2})\).

Choose a tail on which the combined cost is below \(\rho/2\) uniformly. Delete any candidate with a smaller candidate divisor. No two members of the same shell are comparable, so the survivors are primitive and supply the peaks on this tail. Adjoin 2, using oddness, to handle the finite initial segment. This proves Theorem 2.

## 5. Identical window maxima, opposite answers

**(b) Corollary.** There are infinite \(E_-,E_+\) with \(N_{E_-}(X)=N_{E_+}(X)\) for **every** positive integer \(X\), for which \(P(E_+)\) holds and \(P(E_-)\) fails.

For integers \(r\) sufficiently large put
\[
 H_r=2^{2^r},\quad L_r=\log H_r,\quad
 D_r=\lceil\exp(\sqrt{L_r}\log L_r)\rceil,\qquad
 V_r=\{H_r+kD_r: k\ge0,\ kD_r<H_r\}.
\]
Here \(k\) is integral. For \(i\ge i_0\) define
\[
 P_i=\bigcup_{r=i}^{2i}V_r,\qquad T_i=H_{2i}^{8},\qquad
 E_\pm=\bigcup_{i\ge i_0}(T_i\pm P_i).
\]
The starting index \(i_0\) can be any sufficiently large fixed integer, the same in both sets.

For \(E_-\) use \(t=T_i\), \(u=T_i-2H_r\). Every \(i\le r\le2i\) supplies a witness with \(K=2,\kappa=1\). Its score is \(2+o(1)\), so the sum in (2) is at least \((i+1)\exp(-(3+C)^2/2)\) for large \(i\), impossible uniformly. This uses only Theorem 1.

For \(E_+\) take the blocks \(T_i+V_r\), \(u=T_i+H_r\). The score tends to 2, and there are \(O(r)\) copies at \(h=2^r\). Every later block is far since \(H_{r+1}=H_r^2\) and \(T_{i+1}=T_i^4\), so the hypotheses hold with \(\epsilon=1/2\). For \(K=2\) the witness ranges \([u+3H_r/2,u+2H_r]\) are disjoint for all these blocks. At most one term can improve on the cap at each \(t\), so (2) holds even with \(C=0\). The construction proves \(P(E_+)\).

For exact equality of maxima let \(M(X)=\sup_{i\ge i_0} N_{P_i}(X)\). Each reflected or translated finite set gives the same maximum for integer intervals of length \(X\), since its ordered spans are unchanged by reversal. Equivalently, the least possible length to contain \(k\) points is one plus the least span of \(k\) consecutive points. Thus both maxima are at least \(M(X)\). Consider any interval meeting two or more different groups, and let \(i\) be the largest index met. Its length exceeds \(T_i/2\) for large \(i_0\), since the preceding group ends by \(T_{i-1}+2H_{2i-2}\) and the current one begins no earlier than \(T_i-2H_{2i}\). But the next group fits inside this length since \(2H_{2i+2}=2H_{2i}^4<T_i/2\). Moreover
\[
 |P_{i+1}|\ge H_{2i+2}^{1-o(1)}
 =H_{2i}^{4-o(1)}
 >\sum_{l=i_0}^{i}|P_l|,
\]
the last sum being at most \(2iH_{2i}\) for large \(i\). The interval therefore cannot improve on \(M(X)\). This proves the equality at all lengths, including lengths exceeding any given group size.

**(a) Consequence of the corollary.** No predicate of the entire sequence \((N_E(X))_{X\ge1}\) alone can characterize Q3. This includes arbitrary tests with existential constants based only on that sequence. It does not exclude conditions that retain the window locations or the order of the demands.


## 6. Allowing clustering inside smaller cells

**(b) Theorem 3.** For \(2^r\le h<2^{r+1}\) put
\[
 w_h=\lfloor H^{1/(r+2)^2}\rfloor,\quad
 Q_h(u,D)=\sum_{J}\min\big(|E\cap J|,\lceil w_h/D\rceil\big),
 \tag{14}
\]
where \(J\) ranges over consecutive disjoint cells of \(w_h\) integers starting at \(u\), with the last truncated to end at \(u+H\). In Theorem 1 replace the separated-subset requirement by \(Q_h(u,D)\ge\kappa H/D\). Then the same necessary conclusion holds. Moreover let \(b_r^{\rm orig}\) use the same minimum with cap \(r\) and the same cell condition, but with \(u=H\) and no destination condition. Then \(P(E)\) also implies
\[
 \exists C\ge0:\qquad
 \sum_{r\ge3}\exp(-(b_r^{\rm orig}+C)^2/2)<\infty.
 \tag{15}
\]
These tests use only counts, integer roots, and the same scalar scores. The arbitrary locations in (1) and the fixed locations in (15) serve different purposes.

*Proof.* At the retained scores \(a(H,D)\le\sqrt r\), we have \(D=o(w_h)\) uniformly. Indeed \(L/(r+2)^2\) dominates \(\sqrt r\sqrt L\log L\). Select up to \(\lceil w_h/D\rceil\) points per cell, filling this quota when possible. Their total is between \(\kappa H/D\) and \(O(H/D)\). The same thinning and shell extraction as before produce \(M\asymp H/D\) distinct sources. The fixed shifts by at most \(d\) give
\[
 |S\cap I|\ll |I|/D
 \quad\text{for every interval of length }|I|\ge w_h.
 \tag{16}
\]
Indeed its enlargement by \(2d\) meets \(O(1+|I|/w_h)\) cells. No estimate is asserted on shorter intervals.

The only use of source separation after extraction in the transfer lemma was counting the permitted intervals for a free lower prime. Each slice there has \(2^a\ge w_h\) for large \(r\), because its prime satisfies \(\log\log p>L/(j+2)^2+2\) and \(j\le\sqrt r\). Thus (16) gives exactly the required \(O(2^a/D)\) possible source indices. All other steps in Sections 2 and 3 are unchanged. For (15) apply the argument of [Nondecreasing gaps, Section 2](peak-gaps.md) with these sources in \([H-d,2H]\). In that argument also, separation is used after extraction only for the identical free-prime estimate. For precision, the old upper endpoint for the newly admitted divisors becomes \(2^{2H}\), the products \(aq_0\) are below \(2^{3H}\), and the smooth-part density factor becomes \(\prod_{p\le 2^{3H}}(1-1/p)\gg1/H\). The old cutoff \(2^{\lfloor\exp(L/(j+2)^2)\rfloor}\) is unchanged. The second moment there uses \(s-\log_2 q'_0\ge H/4\), still true. The same residue split separates successive increments since the next \(L/(j+2)^2\) is at least twice the preceding \(L\). This proves (15).

**(a) Example of the extra reach at a fixed scale.** Take \(D=\lceil e^{\sqrt L\log L}\rceil\), \(D'=\lceil\sqrt D\rceil\). In every full cell of (14) place \(\lfloor w_h/D\rfloor\) points starting at its left edge with step \(D'\). Then \(Q_h(u,D)\sim H/D\). A \(D\)-separated subset has at most
\[
 O\left(\frac{H}{w_h}\left(1+\frac{w_hD'}{D^2}\right)\right)=o(H/D)
\]
points. Thus the new hypothesis really can certify a scale where the original spacing test at the same \(D\) cannot. This is a finite comparison, not a claimed strict separation of the infinite tests.

## 7. Checks and remaining question

**(d) Reproducible checks.** Run `node results/erdos892/computational/scripts/peak-reflection.cjs`. The [script](computational/scripts/peak-reflection.cjs) and [saved output](computational/results/peak-reflection.out) use Node 22.24.0. The finite reflection check uses \(H=4,16,256,65536\), steps \(2,4,8,64\), groups consisting of the arms up to each stage, and centers \(H^4\). This toy instance uses nested groups, unlike the moving range \([i,2i]\) of the infinite construction. At each prefix the code computes the least integer span plus one for every attainable count, clipping at \(H^4/2+1\) with exact integer arithmetic. The respective point counts were 2, 8, 46, 1108. Both orientations agreed at every integral length through \(128,32768,2147483648,9223372036854775808\), respectively. The second test compares direct and lcm-expanded unweighted shell moments for all 15 nonempty subsets of source shells 3 through 6 and destination shells 11 through 16 with prime choices from \(\{2,3\},\{5,7\},\{11,13,17,19,23\}\). All 90 cases agreed to relative error below \(2.33\cdot10^{-15}\). A final test used the moving ranges of Section 5 at indices 1 and 2 with steps computed in floating point as (2, 6) and (6, 57, 3020). For the resulting 5 and 35 total points, integer span profiles agreed through lengths \(2^{31}\) and \(2^{127}\), respectively. These small indices are illustrative. The finite computations do not validate the asymptotic prime estimates.

**(a) Adversarial checks given the preceding results.** For necessity, a destination just above a dense source can cause the common-multiple approximation to fail if \(y\le2\log_2 q\). Discarding \(H>t/(9K+16)\) costs at most \(1+\lceil\log_2(9K+16)\rceil\) dyadic heights and restores the margin. Full product coincidence gives no free prime to sum over. Its logarithmic cost after normalization is at most
\[
 -\tfrac12\sqrt L\log L+O((j+2)\sqrt L\log(j+2)),
\]
which tends to minus infinity uniformly for \(j\le\sqrt r\). For sufficiency, if \(b=20\tau\) occurs repeatedly, the coefficient of \(B\) in the probability ratio after (12) is at most \(-14\tau\), leaving a positive candidate fraction. At the other extreme a block can have \(D=H\) and just one point. The estimate \(1+H/D\le2H/D\) still holds, and the same-block exclusion is zero. The comparison of the two reflected sets shows why a local maximum over all translations separately at each length would lose necessary information.

**(b) Follow-up.** Theorem 2 of [Prime bands and cuts](prime-cuts.md) gives a counterexample to the following implication.

**(c) Original proposed extension, since refuted.** One concrete missing implication to test is the following. Suppose \(N_E(X)\le X\exp(-\eta\sqrt{\log X}\log\log X)\) eventually for some \(\eta>0\), and for every fixed \(K\ge2,\ 0<\kappa\le1\) the two capped-cell tests of Theorem 3 hold with shifts allowed to depend on \(K,\kappa\). Do these hypotheses imply \(P(E)\)? An affirmative answer would yield a general criterion. I do not know the answer.

**(a) Exact gap given these theorems.** Theorem 2 supports the implication for its block class. Its proof uses one common tube for all sources in a block and uses the large-distance alternative to pay \(H_i^{-3\epsilon/4}\) per remote block. In general there may be overlapping scales with no single tube, and distances \(s=H_i\exp(o(\sqrt{\log H_i}\log\log H_i))\) where the bound \(s^{-1+o(1)}\) per source gives no summable gain for \(H_i^{1-o(1)}\) sources. Also (14) can discard almost all points if they occupy a vanishing proportion of the cells. The missing step is to control the total deletion loss for such nested concentrations, or exhibit a further obstruction. No general resolution of Q1, Q2, or Q3 follows.

**(b) Priority.** The [problem page](https://www.erdosproblems.com/892) and the earlier reports give the context. The simultaneous prime-count construction develops the ESS regular-quotient approach used in [Cinna Davis's prescribed-scale report](https://itsdavis.com/solved-conjectures/docs/research-results/erdos-primitive-sequence/prescribed-scales/). The disjoint prime ranges, transfers to one later shell, successive averaging in (9), shifted tube estimate, separated-block criterion, reflection example, and capped-cell extension are proposed arguments here. Priority is unverified. The finite-dimensional Gaussian argument is a standard probabilistic number theory technique. No independent review of these proofs has been obtained.

