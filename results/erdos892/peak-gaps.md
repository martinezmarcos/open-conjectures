STATUS: NOT RESOLVED — strongest result: For eventually nondecreasing exponent gaps, a convergent series characterizes Q3 and gives a sharp transition including the endpoint.

# Prescribed peaks with nondecreasing gaps

11 December 2026. Follow-up to the [translated-window report](prescribed-scales-round2.md). Its Section 1 is unnecessary here. The conjecture in its Section 4 is false by Corollary 2 below.

**(a) Setup.** Write \(P(E)\) for the existence of a primitive set \(A\) and a constant \(c>0\) with \(A(2^n)\ge c2^n\) for every \(n\in E=\{n_1<n_2<\cdots\}\subset\mathbb N\). Let \(g_i=n_{i+1}-n_i\). For integers \(h\ge 8\) set
\[
 H=2^h,\quad L=\log H,\quad
 D_h=\min\big(\{H\}\cup\{g_i:H\le n_i<2H\}\big),\qquad
 a_h=\frac{2\log D_h}{\sqrt L\log L}.
\]
Logs are natural except for \(\log_2\). Define
\[
 b_r=\min\big(\{r\}\cup\{a_h:2^r\le h<2^{r+1}\}\big),\qquad
 \mathcal S:\quad \exists C\ge0\quad
 \sum_{r\ge3}\exp\big(-(b_r+C)^2/2\big)<\infty.
 \tag{1}
\]

**(b) Theorem 1.** For arbitrary \(E\), \(\mathcal S\) implies \(P(E)\). If \(g_i\) is eventually nondecreasing, \(P(E)\) implies \(\mathcal S\). The latter implication only needs the following weaker assumption. For every sufficiently large \(h\) with \(a_h\le 2\sqrt{\log_2 h}\), there are \(\gg H/D_h\) points of \(E\) in \([H/2,H]\) separated pairwise by at least \(D_h\). Constants in this assumption are uniform.

**(a) Arithmetic size.** Only counts, gaps and scalar sums occur. To evaluate \(D_h\), knowledge through \(3H\) suffices since gaps are capped. One can avoid transcendental comparisons altogether. Write \(d_h=\lfloor\log_2 D_h\rfloor\), \(u_r=\sum_{i=1}^r(-1)^{i+1}/i\). Replace \(b_r/\sqrt{2\log 2}\) by the minimum over the same block of
\[
 \min\left(r,\left\lfloor\frac{\sqrt{2}\,d_h}{r\sqrt h\,u_r}\right\rfloor\right).
\]
Call the result \(z_r\). Then (1) is equivalent to convergence of \(\sum_r 2^{-(z_r+J)^2}\) for some nonnegative integer \(J\). Indeed before truncation the relative change in the denominator is \(O(1/r)\), since \(\log L=r\log 2+O(1)\) and \(u_r=\log 2+O(1/r)\). Rounding the numerator and the result costs \(O(1)\). On indices where either untruncated minimum is below half of its cap the difference in normalized values is bounded, absorbed by the existential shift in either direction. All other terms are \(O(e^{-c r^2})\) in both series. Squaring compares rational numbers, and the powers of two in the series have polynomial bit cost for fixed \(J\). Computing all completed blocks up to a given input horizon is polynomial in the largest exponent.

## 1. Basic estimates

**(b) Inputs.** We use the prime number theorem \(\pi(x)\sim x/\log x\), Mertens' estimates \(\sum_{p\le x}1/p=\log\log x+O(1)\) and \(\prod_{p\le x}(1-1/p)\sim e^{-\gamma}/\log x\) (Hardy and Wright, *An Introduction to the Theory of Numbers*, 6th ed., Chapters I and XXII), and the Erdős–Kac theorem for distinct prime factors (Erdős and Kac, *The Gaussian law of errors in the theory of additive number theoretic functions*, Amer. J. Math. **62** (1940), 738–742, [standard formulation](https://arxiv.org/abs/2405.06860)). For uniform \(n\le X\), \((\omega(n)-\log\log X)/\sqrt{\log\log X}\) converges in distribution to a standard normal. We use this last theorem only for a fixed positive tail probability.

For an interval of primes \(P\) up to \(X\), put \(\Omega_P(n)=\sum_{p\in P}v_p(n)\) and \(U=\sum_{p\in P}1/p\). We need
\[
 X^{-1}\sum_{n\le X} z^{\Omega_P(n)}\ll \exp((z-1)U)
 \quad(0<z\le3/2).
 \tag{2}
\]
Here is the proof for clarity. For \(f(n)=z^{\Omega_P(n)}\), the Euler product and Mertens give \(\sum_{n\le X}f(n)/n\ll\log X\exp((z-1)U)\) for \(X\ge3\). By complete multiplicativity,
\(\sum_{n\le X} f(n)\log n=\sum_{m\le X} f(m)\sum_{p^j\le X/m}f(p)^j\log p\).
The inner sum up to \(y\) is \(O(y)\) by the prime number theorem for \(j=1\), and for \(j\ge2\) by summing \(O((3/2)^j y^{1/j})\), each \(O(y^{0.6})\) by log convexity on \([2,\log_2 y]\). Divide by \(\frac12\log X\) above \(\sqrt X\), and use \(\sqrt X\sum f(n)/n\) below. This proves (2). Taking \(z=e^{\pm t}\) with \(t=\min(1/4,y/(4(1+U)))\) gives the two-sided tail
\[
 \Pr(|\Omega_P-U|>y)\ll \exp[-c_0\min(y^2/(1+U),y)].
 \tag{3}
\]

## 2. Necessity by disjoint increments of the set of multiples

**(a) Obtaining separated shells.** Suppose \(P(E)\) holds. We need only consider \(r\) with \(b_r\le\sqrt r\) since the remaining terms are summable even at \(C=0\). Choose a minimizing \(h\) and write \(j=\lfloor b_r\rfloor\), \(D=D_h\), so
\[
 \log D < \tfrac12(j+1)\sqrt L\log L,\qquad 0\le j\le\sqrt r.
 \tag{4}
\]
If the gaps are eventually nondecreasing, \(D<H\) for these indices and a point in \([H,2H)\) has following gap \(D\). Every preceding gap in the eventual range is at most \(D\). Thus in \([H/2,H]\) a greedy selection with separation \(D\) advances at most \(2D\) each time, yielding \(\gg H/D\) points. This is exactly where the structural hypothesis is used.

Write \(I_s=(2^{s-1},2^s]\). Each selected peak at \(n\) yields an \(s\in[n-d+1,n]\) with \(\sum_{a\in A\cap I_s}1/a\ge\alpha=c/(2d)\) by taking \(2^{-d}<c/2\). Thin the selected peaks by retaining every \(2d+2\)-nd before this step. The resulting set \(S\) of indices has separation at least \(D\), lies in \([H/3,H]\), and has \(M=|S|\gg H/D\). Also \(M\ll H/D\).

**(b) The increment estimate.** Put \(F_j=(j+2)^2\). For a finite set of integers \(V\), denote the set of all their multiples by \(\mathcal M(V)\), with natural density \(\delta\) understood for these periodic sets. We will show
\[
 \delta\left(\mathcal M(A\cap[1,2^H])\setminus
 \mathcal M(A\cap[1,2^{H_0}])\right)
 \gg \exp(-j^2/2-O_A(j+1)),
 \qquad H_0=\lfloor\exp(L/F_j)\rfloor.
 \tag{5}
\]
The constants may also depend on the separation hypothesis. A positive density gain independent of \(H\) at fixed \(j\) is important here.

Use primes with
\[
 L/F_j+2<\log\log p<L-4\log L.
\]
Their logarithms to base two exceed \(H_0\), and are at most \(H/(L^4\log 2)\). Put \(k=\lceil(j+2)\sqrt L\rceil\), divide this double-log interval into \(k\) equal bands, and choose one prime per band. Write \(q\) for their product, \(Z_i\) for the sum of reciprocals in band \(i\), \(W=\prod_i Z_i^{-1}\), \(U=\sum_i Z_i\). By Mertens,
\[
 U=L(1-1/F_j)+O(\log L),\quad
 Z_i=U/k+O(1),\quad
 \sum_q W/q=1,\quad \log_2 q=o(H).
 \tag{6}
\]
Use disjoint half-open bands, with either endpoint convention at the outer boundaries. All estimates below are uniform for \(j\le\sqrt r\). In particular \(k^3/U^2=o(1)\).

For the union \(P\) of the bands write \(Y=\Omega_P\). In each source shell, (3) allows us to keep harmonic mass at least \(\alpha/2\) from \(A\) with \(Y(a)\le U+C_A\sqrt L\), taking \(C_A\) large. Indeed the exceptional harmonic mass in the shell is at most twice the exceptional fraction up to its upper endpoint. Define, on positive integers \(b\),
\[
 G(b)=W\sum_q\mathbf1_{q\mid b}\mathbf1_{\{b/q\in\bigcup_{s\in S}I_s\}}.
\]
Let \(B\) consist of the products \(aq\) from the retained members. Then \(b\le 2^{2H}\) on \(B\), \(Y(b)\le U+C_A\sqrt L+k\), and \(\sum_{b\in B}G(b)/b\ge M\alpha/2\). Each such \(b\) belongs to the new multiples and avoids all the old ones. Indeed any old divisor would be coprime to \(q\) and would divide \(a\), contradicting primitivity.

**(b) Second moment with a change of weight.** Set \(v=k/U\). We claim
\[
 \sum_{b\ge1}\frac{G(b)^2 e^{-vY(b)}}b
 \ll \frac M D\exp\left((e^{-v}-1)U-2vk+\frac{k^2}{U}+o(1)\right).
 \tag{7}
\]
Expand the square with products \(q,q'\), and put \(\ell=[q,q']\). If \(I\) is the set of bands in which their primes coincide, then \(Y(\ell)=2k-|I|\). For each first source shell \(s\), a second shell \(t\) can contribute only if
\[
 |s+\log_2 q-t-\log_2 q'|\le 1.
 \tag{8}
\]
For \(b=\ell m\), the first shell restricts \(m\) to a factor-two interval with upper endpoint \(2^s q/\ell\ge 2^{H/4}\) for large \(H\). Thus all primes of \(P\) are below the endpoint. By (2), the sum of \(e^{-vY(m)}/m\) on that interval is \(O(\exp((e^{-v}-1)U))\). We may ignore the second shell restriction on \(m\) after imposing existence of \(t\) in (8).

The remaining weight is the product probability \((W/q)(W/q')\) times \((q,q')e^{v|I|}\), after factoring out \(e^{-2vk}\). Fix \(q,s,I\). Each shared band of \(q'\) contributes \(e^v/Z_i\) since the gcd cancels its prime. If any band is unshared, fix all other choices and sum over that one. In a slice \(2^u\le\log_2 p<2^{u+1}\) with integer \(u\), (8) allows \(O(1+2^u/D)\) intervals of length two for \(\log_2 p\), by separation of \(S\). Each costs \(O(2^{-u})\) in reciprocal prime sum by the prime number theorem. Uniformly \(2^u\gg D\) by (4) and \(L/F_j\gg\sqrt L(\log L)^{3/2}\). The number of slices is \(O(Z_i)\) by the width of the band and (6). After normalization the cost is \(O(1/D)\). All other unshared positions cost at most one. Summing over proper \(I\) gives at most
\[
 \frac{O(1)}D\prod_i(1+e^v/Z_i)
 \le \frac{O(1)}D\exp(k^2/U+o(1))
\]
by (6) and \(k^3/U^2=o(1)\). For full coincidence the weight is \(\prod_i(e^v/Z_i)\le1/D\), since
\[
 \sum_i(\log Z_i-v)\ge k(\tfrac12\log L-\log(j+2)-O(1))
 \ge \tfrac12(j+1)\sqrt L\log L
\]
eventually, using \((j+2)\log(j+2)=o(\log L)\). Sum over first products and the \(M\) first shells. This proves (7).


**(b) Completion of (5).** Remove the weight on \(B\) by multiplying (7) by \(\exp(v(U+C_A\sqrt L+k))\). The resulting exponent is at most
\[
 k^2/(2U)+O_A(j+1)\le j^2/2+O_A(j+1),
\]
using \(e^{-v}\le1-v+v^2/2\) and \(F_j=(j+2)^2\). Cauchy–Schwarz now gives
\[
 \sum_{b\in B}\frac1b
 \gg M D\,\exp(-j^2/2-O_A(j+1)).
\]
To pass to natural density, the part of an integer supported on primes up to \(2^{2H}\) equals a specified \(b\in B\) with density \(\prod_{p\le2^{2H}}(1-1/p)/b\), by inclusion-exclusion. These events are disjoint and force membership in the difference in (5), since every relevant divisor has all its primes below the cutoff. The product is \(\gg1/H\) by Mertens, and \(MD\gg H\). This proves (5).

**(a) Summing the increments.** For each fixed \(j\), split the eligible \(r\)'s having \(\lfloor b_r\rfloor=j\) by residue modulo \(m_j=\lceil\log_2 F_j\rceil+2\). Within a class, the next \(L\) is at least \(2^{m_j-1}\) times the previous \(L\), so its \(H_0\) exceeds the previous \(H\). Thus the differences in (5) are disjoint. Their densities sum to at most one on every finite subcollection. The number of such \(r\)'s is at most \(O(m_j)\exp(j^2/2+O_A(j+1))\). Multiplying by \(\exp(-(j+C)^2/2)\) and summing over \(j\) proves (1) for sufficiently large \(C\). The discarded \(b_r>\sqrt r\) contribute a convergent series.

## 3. Sufficiency by simultaneous upper cutoffs and a positive lower deviation

**(b) A maximal estimate.** For a uniform integer \(a\le X\), write
\[
 Z(x)=\Omega(a;\exp(\exp x))-\sum_{p\le\min(X,\exp(\exp x))}1/p,\qquad x\ge0,
\]
where \(\Omega(a;w)\) counts prime factors at most \(w\) with multiplicity. Thus beyond \(X\) the process is held constant. For \(R=2^r\log 2\) and \(1\le y\le 2r\), uniformly in \(X\) for large \(r\),
\[
 \Pr\{\exists x\in[R-3,2R+3]: Z(x)>y\sqrt x\}
 \ll (1+y)^4 e^{-y^2/2+O(y+1)}.
 \tag{9}
\]
We also use, for each \(\varepsilon>0\), some \(K_\varepsilon\) with
\[
 \Pr\{\sup_{0\le x\le T}|Z(x)|>K_\varepsilon\sqrt T\}<\varepsilon
 \quad(T\ge 2).
 \tag{10}
\]

Here are details retaining the Gaussian coefficient in (9). On any interval of length \(V\ge1\), for \(u\ge1\), the maximum absolute increment from the left endpoint is at most
\[
 C_0\{\sqrt{Vu}+u\log(2V)+\log^2(2V)\}
 \tag{11}
\]
except with probability \(O(e^{-u})\). Subdivide into \(2^l\) equal intervals at each level \(0\le l\le\lceil\log_2 V\rceil\). By Mertens their reciprocal prime sums are at most \(V2^{-l}+O(1)\). Apply (3) with bounds \(C_2(\sqrt{V2^{-l}(u+l)}+u+l)\), taking \(C_2\) large to make the total exceptional probability \(O(\sum_l2^l e^{-2(u+l)})\). Every prefix ending at a finest grid point is a union of at most one interval from each level. Summing these bounds gives (11). Between adjacent finest endpoints bracket by monotonicity of the two uncentered terms, using an \(O(1)\) increment of the deterministic term. This proves (11), and (10) follows by also bounding \(Z(0)\) using (3).

For (9) partition the indicated interval into \(\lceil(1+y)^4\rceil\) equal pieces, each of length \(V\asymp R/(1+y)^4\). In (11) take \(u=y^2+1\). The bound is \(O(\sqrt R)\) uniformly since \(y\le2r\). Thus an exceedance requires at a left endpoint \(x_0\) a value \(Z(x_0)>(y-C_3)\sqrt{x_0}\), except on the exceptional events. For \(y>C_3\) apply (2) with \(\log z=(y-C_3)/\sqrt{x_0}\). The centering sum is at most \(x_0+O(1)\), so the probability is
\(\ll\exp(-(y-C_3)^2/2+O((1+y)^3/\sqrt R))\).
For bounded \(y\) enlarge the constant. Summing proves (9).

**(b) Candidate shells.** Assume (1). Then \(b_r\to\infty\). Choose a fixed \(B>0\) large enough that (9) at \(y=b_r+B\) is summable over sufficiently large \(r\). This follows by increasing the shift in (1) to absorb the linear error and polynomial factor in (9). Write \(L_m=\log m\). We can select at least \(\rho 2^m\) odd candidates \(a\in I_m\) for every sufficiently large \(m\), for one fixed \(\rho>0\), satisfying all three bounds:
\[
 \begin{aligned}
 \Omega(a;2^{m/2})&\ge L_m+(B+5)\sqrt{L_m},\\
 |\Omega(a;\exp(\exp x))-x|&\le K\sqrt{L_m}
 &&(0\le x\le\log\log(2^m)),\\
 \Omega(a;\exp(\exp x))&\le x+(b_r+B)\sqrt x+O(1)
 &&(R-3\le x\le2R+3,\ x\le\log\log(2^m),\ r\ge r_0).
 \end{aligned}
 \tag{12}
\]
Indeed Erdős–Kac gives a fixed positive fraction of odd integers in \(I_m\) with \(\omega(a)\ge L_m+(B+6)\sqrt{L_m}\). To see the odd restriction explicitly, subtract the count up to \(2^{m-1}\) from that up to \(2^m\), then subtract the even count in the shell by halving and using \(|\omega(2n)-\omega(n)|\le1\). The limiting fraction relative to \(2^m\) is one quarter of the standard normal tail at \(B+6\). At most one prime factor exceeds \(2^{m/2}\). Choose \(K\) large using (10) and Mertens, then \(r_0\) large using the summable tail of (9), so the exclusions together cost less than half that positive fraction. The \(O(1)\) term in (12) is the absolute Mertens error. The order of choices avoids any need for a uniform Gaussian lower bound at moving thresholds.

**(b) Removing pairs.** For \(m<n\) both in \(E\), a candidate \(a\in I_m\) dividing a candidate in \(I_n\) gives a quotient \(q\le Q=2^{n-m+1}\). Put \(s=\min(m,n-m)\), \(w=2^{s/2}\), \(x=\log\log w\). For \(H\le m<2H\), use its \(h,L,r\) as above. We have \(n-m\ge D_h\) and \(D_h\to\infty\). With \(z=L^{-1/2}\), (2) and Mertens show that \(\Omega(q;w)\le u\) permits at most
\[
 \ll Q s^{-1}\exp\big(O(\sqrt L)+\tfrac12 u\log L\big)
 \tag{13}
\]
quotients since \(x\le L+O(1)\) and \(w\le Q\). Multiply by \(2^m\) to bound pairs, then divide by \(2^n\) to measure the excluded fraction.

If \(m\le n/2\), then \(s=m\) and \(x=L_m+\log((\log 2)/2)\in[R-3,2R+3]\). Subtract the first bound in (12) for the source from the third for the target. Since \(b_r\le r\) and \(L_m=L+O(1)\), we get \(u=(b_r-4)\sqrt L\) as a valid upper bound for large \(r\). There are at most \(1+H/D_h\le2H/D_h\) sources in the block, and \(\log D_h\ge b_r\sqrt L\log L/2\). The total excluded fraction for this \(h\) is therefore
\[
 \ll \exp(O(\sqrt L)-2\sqrt L\log L).
\]
If \(n/2<m<n\), use the second bound in (12) at both ends to obtain \(u\le 3K\sqrt L\) after increasing \(K\) if needed. In each range \(2^l\le n-m<2^{l+1}\) containing any such source the count is at most \(1+2^l/D_h\le3\cdot2^l/D_h\). There are \(O(L)\) ranges, so the excluded fraction for this \(h\) is
\[
 \ll L\exp\big(O(\sqrt L)+(3K-b_r)\sqrt L\log L/2\big).
\]
Both bounds are summable in \(h\), since \(L=h\log 2\) and \(b_r\to\infty\). Begin at a sufficiently large \(h\) that the sum of the tails is below \(\rho/2\). Delete candidates divisible by any earlier candidate among these shells. Every shell retains at least \(\rho 2^n/2\) members, and the union is primitive since no two members of one shell divide each other. Include 2 to cover the finite initial segment, using oddness and taking the minimum of finitely many positive ratios. This proves Theorem 1.


## 4. Sharp boundary and counterexamples

**(b) Corollary 2.** Fix \(\beta>0\), and for large \(i\) put
\[
 n_i=\lfloor i\exp(f(\log i))\rfloor,\qquad
 f(v)=\beta\sqrt v\log v\sqrt{\log\log v}.
\]
Then \(P(E)\) holds **if and only if** \(\beta\ge 1/\sqrt2\). For the smaller function \(f(v)=\beta\sqrt v\log v\), \(P(E)\) fails for **every** fixed \(\beta>0\).

Here are the rounding and endpoint details. In either family \(f'=o(1)\), \(f''=o(f')\), as follows by differentiation. Hence the real derivative \(e^{f(v)}(1+f'(v))\), with \(v=\log i\), eventually increases. A floor difference changes a real gap by less than one. Thus every preceding gap in the eventual range is at most \(D_h+2\) when \(D_h<H\), and the same greedy selection as in Section 2 advances at most \(2D_h+2\). This verifies the separation hypothesis even though rounding can spoil monotonicity. The relative real gap tends to zero, so every large block has points. For \(n_i\in[H,2H)\), \(v+f(v)=L+O(1)\), giving \(v\sim L\) and \(v=L+O(f(L))\). The mean value theorem then gives uniformly
\[
 \log D_h=f(L)+O(1+f(L)^2/L)
\]
since \(f'(t)=O(f(L)/L)\) near \(L\), and the floor error in a gap is bounded. In the first family \(b_r=2\beta\sqrt{\log r}+O(1/\sqrt{\log r})\), since \(\log\log L=\log r+O(1)\). Hence for any fixed \(C\ge0\) the summands of (1) are comparable to
\[
 r^{-2\beta^2}\exp(-2\beta C\sqrt{\log r}).
\]
They diverge in sum below the claimed boundary, by comparison with \(r^{-p}\) for \(2\beta^2<p<1\). Above it \(C=0\) suffices. At equality any \(C>0\) works by the integral test with variable \(\sqrt{\log r}\). For the second family \(b_r\to2\beta\), so no shift works.

**(a) Failure of the earlier conjecture given Corollary 2.** Let \(N_E(X)=\sup_u|E\cap[u,u+X)|\), with integer \(u\ge0\). In the smaller family write \(R(X)=\sqrt{\log X}\log\log X\). Eventual convexity of the real function implies that \(k\) consecutive terms span at least as much as the first \(k\) in the convex range up to a rounding error of one. Thus \(N_E(X)\) is within \(O(1)\) of the prefix count (the fixed starting offset changes the count by a bounded amount). Solving \(v+f(v)=\log X+O(1)\) yields
\[
 N_E(X)=X\exp(-(\beta+o(1))R(X)).
\]
Therefore the envelope conjectured in the previous report holds with any \(0<\eta<\beta\), yet the required primitive set does not exist.

**(b) A contrasting translated example.** In fact one can obtain comparable window maxima **within constant factors** on opposite sides of Q3. Use the smaller family above, with \(\beta\) sufficiently large, and let \(F(X)\) denote its prefix count. For large integral \(h\) put \(X_h=2^h\), \(d_h=\lceil X_h/F(X_h)\rceil\), \(t_h=2^{2^h}\), and take the union \(E'\) of
\[
 \{t_h+i d_h: 0\le i d_h<X_h,\ i\in\mathbb Z_{\ge0}\}.
\]
Then \(N_{E'}(X)\asymp F(X)\). Indeed \(F(2X)/F(X)\to2\) by the mean value theorem applied to \(v+f(v)\), whose derivative tends to one. Also \(F(X)/X\) is decreasing up to a bounded factor, since the real inverse divided by \(X\) is \(e^{-f(v)}\) and integer rounding changes its count by \(O(1)\). Blocks of length at most \(X\) together contribute \(O(F(X))\) by geometric summation, and the largest such block gives \(\gg F(X)\). An interval of length \(X\) meets at most one larger block by the spacing of starts. Its contribution is at most \(1+X/d_h\ll F(X)\).

To prove feasibility, keep odd candidates in each \(I_n\) from block \(h\) satisfying
\[
 |\Omega(a;\exp(\exp x))-x|\le K\sqrt{\log X_h}
 \quad(0\le x\le\log X_h)
 \tag{14}
\]
and simultaneously the bound (7) of the [first report](prescribed-scales-round2.md) up to \(2^n\). The latter is the bound \(O(\sqrt{(1+x)\log\log(e^e+x)})\) for \(x\ge\log\log 3\), with exceptional count at most \(2^n/32\). It also follows from (11) by taking \(V=2^l,\ u=C\log(l+2)\) on prefixes and summing over \(l\), controlling \(Z(0)\) by (3). By (10) choose absolute \(K\) so (14) costs at most \(2^n/32\). At least \(3\cdot2^n/16\) remain. For a pair in the same block, \(s=n-m\ge d_h\) and \(w=2^{s/2}\) has \(\log\log w\le\log X_h\). Apply (13) with \(L=\log X_h,\ u=2K\sqrt L\), summing over the \(O(L)\) dyadic ranges of \(s\), with at most \(O(2^l/d_h)\) sources in each occupied range. The excluded fraction is
\[
 \ll L\exp(K\sqrt L\log L+O(\sqrt L))/d_h=o(1)
\]
for \(\beta>K+1\). For a source \(m\) from an earlier block \(i\), \(n\ge2m\), and at \(w=2^{m/2}\) the simultaneous bound gives \(u=O(\sqrt{\log m\,\log\log\log m})\) for large \(m\). Taking \(L=\log m\) in (13) costs \(m^{-1+o(1)}\le m^{-1/2}\) per earlier source. The sum over earlier blocks starting at \(i_0\) is at most \(\sum_{i\ge i_0}2^i t_i^{-1/2}\), arbitrarily small. Delete conflicts and add 2 as before. This proves \(P(E')\). Since each large block supplies gaps \(d_h\) at \(m=t_h\), the normalized gap statistic there is \(O(\sqrt h\log h/(2^{h/2}h))\to0\), violating (1) along infinitely many distinct \(r\). Thus (1) cannot be necessary in general.

## 5. Checks, scope and priority

**(d) Numerical checks.** Run `node results/erdos892/computational/scripts/peak-overlap.cjs` from the repository root. The [script](computational/scripts/peak-overlap.cjs) and [output](computational/results/peak-overlap.out) use Node 22.24.0. For all 15 nonempty subsets of shell indices 3 through 6, all products of one prime from each of \(\{3,5,7\},\{11,13,17\},\{19,23,29\}\), and \(v=0,0.1,0.45\), the direct weighted second moment and its lcm expansion agreed to relative error at most \(2.96\cdot10^{-15}\). The 32,805 ordered product-pair checks include zero through three shared positions. The second test evaluates the leading expression \(2\beta\sqrt{\log\log L}\) at \(L=2^r\log2\), \(r=16,64,256,1024,4096\), for \(\beta=0.6,1/\sqrt2,0.8\). At the last index its square divided by \(2\log r\) is respectively 0.688263, 0.955921, 1.224 (rounded). These finite tests check the identity and the limiting arithmetic only.

**(a) Adversarial audit given the estimates.** In necessity, ignoring full coincidence in (7) could invalidate the estimate for widely separated shells. Its weight relative to \(1/D\) is at most \(\exp[-\sqrt L(\frac12\log L-O((j+2)\log(j+2)))]\to0\) on the retained range. Ignoring the old prime cutoff could count the same multiples repeatedly. At \(j=0\) the removed double-log interval already has length \(L/4\), but \(k^2/(2U)=8/3+o(1)\) stays bounded, and the residue split still supplies disjoint increments. The translated example shows what goes wrong without separated sources.

In sufficiency, taking the positive lower deviation on *all* small-prime cutoffs would be unjustified. Only \(w=2^{m/2}\) needs this deviation for distant pairs, and there is at most one larger factor. For close pairs the loss \(3K\) is fixed and \(b_r\to\infty\), even when \(b_r\) crosses a fixed bound extremely slowly. The endpoint test in Corollary 2 would fail with an unshifted series, since it reduces to \(\sum 1/r\). The fixed positive normal tail is what permits the shift. At the opposite extreme, infinitely many isolated adjacent pairs can violate (1) with \(D_h=1\) while \(P(E)\) holds, for instance \(\{2^i,2^i+1:i\ge2\}\) by the first report's summability test.

**(b) Scope and priority.** The general status and prior work are recorded in the [first report](prescribed-scales-round2.md). [Cinna Davis's prescribed-scales construction](https://itsdavis.com/solved-conjectures/docs/research-results/erdos-primitive-sequence/prescribed-scales/) and the ESS regular-quotient idea cited there underlie the deletion argument. The series test, the lower bound on new multiples by a weighted second moment, the use of a fixed positive normal deviation to obtain the shift, and the sharp smooth transition are proposed results here. I have not established their priority or obtained independent proof review. The prime estimates, Erdős–Kac, and the elementary chaining and inclusion-exclusion arguments carry no novelty claim.

**(a) Remaining obstruction.** The general Q3 problem needs a replacement for the separated-source implication when small gaps occur only inside thin clusters. At height \(H\), the second moment uses both \(M D\gg H\) and separation \(D\). A single small gap need not provide either a large separated family at that spacing or any substantial density gain. The example \(E'\) shows that simply deleting the hypothesis would give a false theorem. No general criterion for irregular clusters, for Q1 with varying requested heights, or for Q2 is claimed.


## 6. Consequence for a class of Q1 inputs

**(b) Corollary 3.** Suppose \(E\) satisfies the separation hypothesis of Theorem 1. Let \(b_i\) enumerate the integers in \(\bigcup_{s\in E}(2^{s-1},2^s]\). There exists a primitive sequence with \(a_i\ll b_i\) exactly when (1) holds.

For sufficiency take \(A\) from Theorem 1. To amplify its peak height \(c\), choose \(d\) with \(2^{-d}+3^{-d}+5^{-d}<c/2\), discard multiples of these three prime powers, and strip the factors \(2,3,5\) from the remaining numbers. Within each original valuation triple the cores are distinct and primitive, since the same factor was removed. Choose \(l\ge 2/c\) integral, and assign the \(ld^3\) pairs of triple and copy index distinct labels \(3^u5^{ld^3-u}\), \(0\le u<ld^3\). Multiply each core by the \(l\) labels of its triple. Incomparability of labels and coprimality with the cores give a primitive union with at least \(2^s\) elements by \(5^{ld^3}2^s\) for every \(s\in E\). Since \(i\le 2^s<2b_i\) in this shell, domination follows.

Conversely if \(a_i\le2^t b_i\) with \(t\ge0\) an integer, then \(A(2^{s+t})\ge2^{s-1}\) for every \(s\in E\). Apply Section 2 using the original \(D_h\) and the same selected peaks translated by \(t\). The extracted shells are now in \([H/3,H+t]\) for large \(H\), with unchanged separation and cardinality bounds. In (5) replace the upper cutoff \(2^H\) by \(2^{H+t}\). The products still lie below \(2^{2H}\) by (6), all estimates are unchanged, and the next \(H_0\) exceeds \(H+t\) in each residue class since the next \(L/F_j\) is at least twice the preceding \(L\). Thus (1) is necessary.

