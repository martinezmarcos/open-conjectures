STATUS: THEOREM 2 VERIFIED — paper written

# Verification of the nested family in Erdős Problem 892

## 1. Step 0. Date, problem status and literature

**(d) Snapshot.** The workspace clock at the start of the check read 2026-12-11 23:07:17 −03:00 in Buenos Aires and 2026-12-12 02:07:17 UTC. The site itself printed “accessed 2026-12-12”. This confirms the UTC/site date used in the previous report. It was still **11 December locally**. I checked the [statement](https://www.erdosproblems.com/892), [discussion](https://www.erdosproblems.com/forum/thread/892), [claims](https://www.erdosproblems.com/forum/thread/892/proof-claims), [history](https://www.erdosproblems.com/history/892) and [teorth database](https://github.com/teorth/erdosproblems/blob/main/data/problems.yaml). The questions were unchanged. The two comments, on 15 and 16 February 2026, concerned the gcd convention. Zero proof claims, zero proof expositions. The history listed 6 April 2026 and 20 October 2025. GitHub listed 892 as open, last status update 2025-08-31. No resolution of Q3 or Q1 appeared in those checks. The live-page check was:

~~~powershell
Get-Date -Format o
[DateTime]::UtcNow.ToString('o')
foreach ($p in '892','forum/thread/892','forum/thread/892/proof-claims','history/892') {
    curl.exe -Ls "https://www.erdosproblems.com/$p"
}
curl.exe -Ls https://raw.githubusercontent.com/teorth/erdosproblems/main/data/problems.yaml |
    Select-String 'number: "892"' -Context 0,14
~~~

**(d) Scope of the search.** I searched for “primitive sets prescribed Erdos 892 dyadic primitive sequences counterexample”, “primitive sets large counting functions primitive sequences prescribed upper density logarithmic windows” on arXiv, and titles and authors of the ESS papers in public mathematical indexes. I used the [Rényi bibliography](https://users.renyi.hu/~p_erdos/Erdos.html) and public MR references (ESS 1967, MR 35 #148; ESS 1968, MR 37 #183; Debrecen, MR 43 #4790). Direct MathSciNet search access was restricted. This was not a search of all subscription reviews. The source under review was [prime-cuts.md](../prime-cuts.md), commit 6072852, SHA-256 BB559F3805819F5D0EDF275F95C63854351A9CB21F678AFB122720B380FE8CC6. I also checked the definitions in [reflected-peaks.md](../reflected-peaks.md), §§1, 6–7, and the translated bound in [prescribed-scales-round2.md](../prescribed-scales-round2.md), §1.

**(b) Prior results and novelty assessment.** Erdős explicitly poses the dyadic question on [p. 101 of the 1980 survey](https://combinatorica.hu/~p_erdos/1980-03.pdf). The [1967 ESS paper](https://combinatorica.hu/~p_erdos/1967-09.pdf), Theorem 1, gives \(\sum_{a\in\mathcal A,\ a\le X}1/a=o(\log X/\sqrt{\log\log X})\) for an infinite primitive set. The [1968 ESS paper](https://combinatorica.hu/~p_erdos/1968-14.pdf) treats equations in sequences of positive upper logarithmic density. I used the 1980 survey as the direct reference for Q3. In the [Debrecen survey](https://combinatorica.hu/~p_erdos/1970-09.pdf), pp. 37–39, ESS already record insufficiency of two global conditions for the domination question and state the short-interval estimate \(\sum_{x<a\le xt,\ a\in\mathcal A}1/a\ll\log t/\sqrt{\log\log t}\) for large \(t\); pp. 40–41 discuss restricting multipliers by small-prime counts. [Martin and Pomerance](https://arxiv.org/abs/1009.1014), Theorem 1, address smooth counting functions. [Davis's discussion](https://itsdavis.com/solved-conjectures/docs/research-results/erdos-primitive-sequence/) gives a **prior Q3 counterexample to reciprocal convergence alone**, the union of the intervals \([2^{j^2},2^{j^2}+j]\). The reciprocal sum is bounded by \(\sum(j+1)2^{-j^2}\), but the runs violate even the ESS window estimate: summing \(2^{-n}\mathcal A(2^n)\) on a run gives at most \(2+2\sum_{2^u<a\le 2^{u+j}}1/a=o(j)\) by geometric summation. The [accompanying construction](https://itsdavis.com/solved-conjectures/docs/research-results/erdos-primitive-sequence/prescribed-scales/) gives sufficient translated count bounds. The present paper concerns failure **despite** the specified stronger window and both cell bounds, and the exact transition for this particular family. It makes no claim to the first insufficiency result, no claim about all conceivable window statistics, and no claim of exhaustive priority verification.

## 2. Phase 1. Verdicts

| Item | Verdict | Label | Check |
|---|---|---|---|
| 1. Parameters | Correct | (a) | The log width exceeds the log step by \(L/2-o(L)\). Different groups are disjoint but can have divisibility conflicts. |
| 2. Obstruction | Correct | (b) | Direct transfer with a fixed lower cutoff fraction suffices below the threshold. |
| 3. Table and energy | Correct | (a) | Three bounds follow from periods, spacing and cardinality. Rounding the energy changes it by \(o(1)\). |
| 4. Gaussian model | Correct | (a) | The least concave majorant gives both bounds. Neither is required for the integer endpoint. |
| 5. Upper sets | Correct | (b) | The large-prime quotient pays the loss between periods. The extra linear exponent persists at equality. |
| 6. Source probability | Correct | (b) | Fixed-degree moments have exponentially small comparison errors, uniformly over the group. |
| 7. Assembly | Correct | (b) | Chaining controls all needed cutoffs. Count conflicts before making any deletions. |
| 8. Three comparison tests | Correct | (a) | For any destination only one block can escape the occupied-cell estimate. |
| 9. Rounding and thresholds | Correct | (a) | Explicit sufficient geometric cutoff below. Subsequent estimates use separate eventual thresholds. |

**(b) Verification standard.** “Verified” here means I obtained a complete argument for the stated family in the two attached manuscripts. It is not a formal proof or independent peer review. The only external analytic inputs to the arithmetic proof are Hardy and Wright, *An Introduction to the Theory of Numbers*, 4th ed. (1960), Theorem 6, \(\pi(X)\sim X/\log X\), and Theorem 427, \(\sum_{p\le X}1/p=\log\log X+c+o(1)\), and Billingsley, *Probability and Measure*, 3rd ed. (1995), Theorem 29.1 and the multivariate continuity theorem on p. 383. The latter implies that pointwise convergence of characteristic functions to that of a given law yields convergence on its continuity sets. The moments-to-characteristic-functions step and the multiplicative mean estimate are proved directly. The detailed checks below use the notation of the [English paper](paper/nested-clusters-en.tex) and refer to the original numbers (12)–(17) only when identified as such.

### 2.1. Parameters and geometry

**(a) Item 1.** With \(H=2^{2^r}, L=\log H, P=\sqrt H, a=Az_r,b=Bz_r\), write \(w_0=P e^{-aR(H)/2}\), \(D_0=e^{bR(H)/2}\), \(w=\lfloor w_0\rfloor,D=\lceil D_0\rceil\). Then \(P=2^{2^{r-1}}\) exactly and \(\log(w_0/D_0)=L/2-(a+b)R(H)/2=L/2-o(L)\). Since \(w_0/P\to0\), \(D=o(w)\) and \(P-w>D\) eventually. Each period contributes exactly \(\lceil w/D\rceil\) points, including offset zero, excluding \(w\). The offsets lie in \([H,2H)\), so the exponents lie in \((T_i-2H,T_i-H]\). The next smaller \(H\) is \(\sqrt H\), giving a gap at least \(H-2\sqrt H\ge H/2\). Across groups \(T_{i+1}=T_i^4\), and the next group starts above \(T_{i+1}-2T_{i+1}^{1/8}\ge2T_i\). There are infinitely many nonempty groups. The separation is geometric, not automatic independence of divisibility. The latter issue is covered in item 7.

### 2.2. Core counterexample first

**(a) Item 8, exact tests.** For \(N_E(X)=\sup_{u\in\mathbb Z_{\ge0}}|E\cap[u,u+X)|\), the window condition is \(N_E(X)\le X\exp(-\eta R(X))\) eventually for some \(\eta>0\), \(R(X)=\sqrt{\log X}\log\log X\). For the other tests use \(X=2^h,\ 2^j\le h<2^{j+1},\ j\ge3,\ W=\lfloor X^{1/(j+2)^2}\rfloor\). Starting at integer \(u\), partition the **inclusive** integer interval \([u,u+X]\) into cells of \(W\) integers with a possibly shorter last cell. For \(1\le d\le X\) integral put
\[
 C_h(u,d)=\sum_J\min(|E\cap J|,\lceil W/d\rceil),\qquad \sigma=2\log d/R(X).
\]
Fix \(K\ge2,0<\kappa\le1\). The minimum \(b_j(t)\) is taken over \(j\) itself and all scores with \(u\ge16X,\ 3X/2\le t-u\le KX,\ C_h(u,d)\ge\kappa X/d\). The origin minimum \(b_j^0\) uses \(u=X\) and only the cell inequality. The bounds for every fixed \(K,\kappa\) are
\[
 \exists C\ge0:\quad \sup_{t\in\mathbb N}\sum_{j\ge3}e^{-(b_j(t)+C)^2/2}<\infty,
 \qquad
 \exists C\ge0:\quad\sum_{j\ge3}e^{-(b_j^0+C)^2/2}<\infty .
\]
The score cap handles the empty case. The labels \(j,d,X\) avoid confusing test scales with construction scales.

**(a) Item 8, attack by translating a cell grid through period boundaries.** Each level occurs in at most \(r+1\) groups. Summing all point counts for \(H\le\sqrt X\) gives \(O(\sqrt X(1+\log\log X)^2)\). In the range \(\sqrt X<H\le4X\) spacing gives total \(O(X(1+\log\log X)^2e^{-cR(X)})\), and at most one larger block can meet a length \(X\) window, contributing \(\le1+Xe^{-c'R(X)}\). Taking a smaller exponent constant absorbs all three terms. For cell tests the only potentially dangerous scores are \(\sigma\le\sqrt j\). Then \(d=X^{o(1)}=o(W)\) uniformly since \((j+2)^2\sqrt j\log\log X/\sqrt{\log X}\to0\). At the origin a meeting group has \(T_i\asymp X\), hence at most \(2H_{2i}=O(X^{1/8})=o(X/d)\) points, and there is at most one such group.

**(a) Item 8, fixed destination.** The last block starting before or at \(t\) is fixed **before** summing over \(j\). Every other contributing block has \(H\le2KX\) by the gap after that block. For \(\sqrt X<H\le2KX\), even if runs straddle grid boundaries, at most \(P(2+w/W)\) cells are touched. Divide the capped count by \(X/d\) to get \(O(PW/X+(H/X)e^{-aR(H)/2})\). The sum over \(O_K((1+\log\log X)^2)\) such blocks tends to zero. The smaller blocks also give \(o(1)\) in this normalization. Capping a sum is subadditive. Thus the distinguished block alone must have at least \(\kappa X/(2d)\) contributing points, forcing its parameter \(H_*\ge\sqrt X\) and \(d\ge\kappa D_*/4\) eventually from \(1+X/D_*\ge\kappa X/(2d)\). Its level \(r_*\) satisfies \(j\le r_*+1\), and \(b_j(t)\gg 2^{(r_*-j)/2}\). The resulting series is bounded by a constant plus \(\sum_{l\ge-1} e^{-c2^l}\), independent of \(t\). Both tests pass with \(C=0\). The separated version also passes since a \(d\)-separated selection contains at most \(\lceil W/d\rceil\) points per cell. These arguments work in both regimes.

**(b) Item 2, direct obstruction.** The negative proof in §4 of the paper is independent of the general tree theorem. The issue is to force an increase of covered harmonic mass, not merely to find some multiples. In each required shell move its exponent back by less than a fixed \(d_0\) with \(2^{-d_0}<c/2\). Pigeonholing the top \(d_0\) shells gives \(\mu(\mathcal A\cap I_s)\ge\alpha=c/(2d_0)\) at the new index, where \(\mu(n)=1/(n\log2)\). These choices are fixed once per block. Their normalized masses \(\lambda_s\) satisfy the three bounds in item 3 by enlarging intervals by \(2d_0\).

**(b) Item 2, choice of ranges.** Let \(x=\max(a,(a+b)/2), y=a+b-x\). Write \(x_0=x/z_r,y_0=y/z_r\). For the constant regime any fixed \(0<\delta<1/4\) works. For the growing regime below the threshold choose \(\delta\) so
\[
 q_\delta^2=2x_0^2+y_0^2/(1/2-\delta)<1.
\]
The limit at zero equals \(Q^2\). Split the two ranges \([L/2,L-\log64)\) and \([\delta L,L/2)\) of \(\log\log_2 p\) into respectively \(\lceil(x+2)\sqrt L\rceil,\lceil(y+2)\sqrt L\rceil\) equal parts. This is a replacement proof, not an application of the rounded trial definition. The reciprocal prime sums \(Z_l\) equal their widths plus uniform \(o(1)\) by Mertens. Consequently for \(\theta_l=1/Z_l\), \(V=\sum\theta_l=q_\delta^2 z_r^2+O(1+z_r)\) and \(\sum\theta_l^2\ll(1+z_r)^3/\sqrt L=o(1)\). Choosing one prime per part contributes at most \(H/32\) to the base-two logarithm, by summing a geometric series. The auxiliary top prime with \(H/8\le\log_2 p\le4H\) therefore has room for a full factor-two interval both forward and backward, even after shell shifts. Partial summation gives logarithmically weighted reciprocal mass \(1+o(1)\) there.

**(b) Item 2, second moment and failure modes.** I checked the following four risks separately. The full calculation is in the paper's transfer lemma.

1. **(b) Weight normalization.** A lower product \(q_0\) has probability \(\prod_l Z_l^{-1}/q_0\). The incoming coefficient at \(d\) for \(q=pq_0\mid d\) includes \((\log_2 p)\prod_l Z_l^{-1}\sum_s\lambda_s\mathbf1_{d/q\in I_s}\). It does not contain another \(1/q\), since \(\mu(a'q)=\mu(a')/q\). The sum of coefficients divided by \(q\) is \(1+o(1)\) pointwise on the real destination interval. Forward summation gives outgoing mass \((1+o(1))\lambda_s\mu(a')\) from each \(a'\in I_s\).
2. **(b) Joint divisibility.** For a fixed first product, a shared lower prime in position \(l\) costs \(\rho_l=e^{\theta_l}/Z_l\), after the gcd cancels its denominator. A repeated top costs \(O(H)\). For the first unequal position \(l\), fix all other primes. In the slice \(2^v\le\log_2 p'<2^{v+1}\) each second index has a bounded log interval costing \(O(2^{-v})\) by the prime number theorem. The available index interval has length \(2^v+O(1)\). Its mass is \(O(2^v/H)\) in range one and \(O(2^v e^{aR(H)/2}/H)\) in range two. Enlarge to length \(P\) in range one if needed, since \(2^v\ge P/2\). Range two has \(2^v\ge H^\delta/2>D\). Summing the \(O(Z_l)\) slices and dividing by \(Z_l\) cancels the top loss up to the indicated exponential. The product of preceding penalties through the first range is at most \(e^{-(x+1)R(H)/2}\). If **all** choices coincide, only \(O(1)\) second indices remain, of mass \(O(e^{(a+b)R(H)/2}/H)\); the product of all penalties is at most \(e^{-(a+b+2)R(H)/2}\). This covers the case with no free prime. The remaining shared-position sum is bounded by \(\prod_l(1+\rho_l)\).
3. **(b) Sharp exponent.** Write \(T=\sum_l\theta_l(Y_l-Z_l)\) for the lower-band counts. On the source shells the centered moment at \(1/(1+z_r)\) is bounded by the paper's multiplicative estimate, since \(\sum\theta_l^2 Z_l=V\). Truncate the incoming density at \(T\le V+C_\varepsilon(1+z_r)\). The source loss is arbitrarily small for fixed \(\varepsilon\), as multiplication adds precisely \(V\). In the square weighted by \(e^{-T}\), the centered residual on the lcm progression costs at most \(V/2\) in its logarithm. The two inserted products give \(-2V\), shared primes cost \(\log\prod(1+\rho_l)\le V+o(1)\), and removing the weight costs \(V+O_\varepsilon(1+z_r)\). The total is \(V/2+O_\varepsilon(1+z_r)\). Without this weighting there would be no proof of the claimed threshold.
4. **(b) Averaging.** Taking levels at a fixed step \(b_0\) with \(2^{-b_0}<\delta/2\) gives disjoint prime ranges including the top, with \(\asymp i\) retained levels. For destination \(n\) every product is at most \(2^{5H}\le2^{n/8}\), since \(n\asymp T_i\). Each real coefficient is piecewise constant on at most three subintervals of \(I_n\). Replacing sums over common multiples by harmonic integrals thus costs \(O(n^2 2^{-3n/4})\) in total, and the mixed moments are at most \(1+o(1)\). The diagonal bound is \(O(1)\) for constant \(z_r\) and at most \(i^{q_\delta^2+o(1)}=o(i)\) in the growing negative case. Average over batches of \(M_i=o(i)\) levels, with \(M_i\) much larger than that bound. The averaged density has mean-square distance \(\le2\varepsilon+o(1)\) from one. All transfers from multiples of \(\mathcal A\) land among multiples outside \(\mathcal A\). The next batch therefore has average covered mass greater by at least \(\alpha/2\) for sufficiently small \(\varepsilon\). There are unboundedly many batches and the mass is at most two. This contradiction proves the core negative result, including all \(A,B>0\) when \(z_r=1\), and the strict negative part of (ii).

**(a) Item 3, original mass table, energy and series.** For an interval of length \(V'\ge P\), count at most \(2+V'/P\) periods and divide by \(P\lceil w/D\rceil\). For \(D\le V'<P\) count at most \(1+V'/D\). A unit interval has at most one point eventually. Multiplying the normalized counts by \(H/V'\) yields respectively \(O(1),O(e^{aR(H)/2}),O(e^{(a+b)R(H)/2})\), as in (16). The constants remain bounded when the cap exponents are rounded up. For the original schedule with \(k_1,k_2\) as in item 2, the available widths in natural log units are \(L/2+O(1)\) and \(L/2-L/(K(j+2)^2)+O(1)\). Rounding endpoints changes the proxy widths by \(O(1)\), including the replacement of \(\log2\) by \(c_h=\sum_{l\le h}2^{-l}/l\), since \(h(\log2-c_h)=o(1)\). All widths are \(\gg\sqrt L/(1+z_r)\). With \(k=k_1+k_2\), the errors in reciprocal widths and in the extra \(4/z_l^2\) sum are \(O(k^3/L^2)=o(1)\). Energy ceilings add \(O(k/h^2)\). Thus
\[
 \sum_l e_l=\frac{2k_1^2}L+\frac{k_2^2}{L(1/2-1/(K(j+2)^2))}+o(1)
 \le Q^2 z_r^2+O_{A,B}(1+z_r)
\]
for \(j\ge Qz_r\), since the second range shortening costs \(O((1+z_r)^2/(j+2)^2)=O_{A,B}(1)\). Each position pays at least \((\log L)/2-O(\log(2+z_r))\) in negative log penalty. The spare \(2\sqrt L\) positions per range dominate the errors because \((1+z_r)\log(2+z_r)=o(\log L)\). All resulting cap sums are geometric after including the bounded first cap and choosing \(K\) large enough. For fixed sufficiently large \(C_1\), \(j=\lceil Qz_r+C_1\rceil\) is legal eventually. At \(T_i\) and any fixed shift \(C\), the original sum in the growing case is at least
\[
 (i+1)\exp(-(Q\sqrt{2\log(2i)}+C_1+1+C)^2/2)=i^{1-Q^2-o(1)} .
\]
For constant \(z_r\) it is \(\gg i\). This check of the specialized trial is separate from the direct proof.

### 2.3. Threshold and construction

**(a) Item 4, Gaussian model.** Let \(v_l=t_l-t_{l-1}>0\). Joining to the last point of greatest slope gives nonnegative decreasing slopes \(s_l\) (constant within segments), contact at every drop, and the least concave majorant since any competitor dominates the chords. With \(s_{m+1}=0,\ I=\sum v_ls_l^2\), summation by parts gives \(\sum s_l X_l\ge z\sum(s_l-s_{l+1})d_l=zI\). The minimum of \(\sum X_l^2/v_l\) is \(z^2 I\), attained at \(X_l=zv_ls_l\), by Cauchy–Schwarz. If \(I=0\), the zero vector suffices. For independent centered normals of variances \(v_l\), the exponential moment yields the upper bound \(e^{-z^2I/2}\). Adding a positive box of side \(1/(1+z\sqrt I)\) in standardized coordinates to the minimizer increases the squared norm by at most \(2\sqrt m+m\). Thus \(c_m=(2\pi)^{-m/2}e^{-\sqrt m-m/2}\) works in (12). For two equal timespans the slopes are \(2A,2B\) when \(A>B\), and \(A+B,A+B\) otherwise. This proves (13). The lower bound plays **no role** in the arithmetic proof. At equality and \(m=2\), the lower bound is of order \(1/(r\log r)\), whose sum actually diverges. It would be wrong to use this as an endpoint summability argument. Polynomial factors in \(\sqrt{\log r}\) are harmless once the arithmetic proof supplies \(e^{-c\sqrt{\log r}}\) at equality, or against a strict power gap.

**(b) Item 5, upward events and (17).** The first divisor lives in the part of the target supported on primes above \(2^w\), and the second can use all primes. Both witnesses survive multiplication, since stripping all small primes preserves divisibility. The two witnesses need not have the same index or be comparable. Mertens gives \(U_2=\log w+O(1)=L/2-aR(H)/2+O(1)\), \(U_1=L/2+aR(H)/2+O(1)\), and \(U_1+U_2=L+O(1)\). The expected log base two of the small part is \(\le\sum_{p\le2^w}(\log_2 p)/(p-1)\ll w\) by partial summation. A loss \(O(L^{-2})\) makes its log at most \(wL^2\).

**(b) Item 5, counting the possible quotients.** The log of the large-prime quotient differs from \(n-m\) by at most \(2+wL^2\). The centers in a given period span less than \(w\), so the union takes \(O(PwL^2)\) unit intervals even when rounded outwards. Since \(wL^2=o(H)\) and \(n-m\ge H/2\), all their upper endpoints exceed \(H/4\) on this scale. For an interval of log length one, use (4) in harmonic form. Weight zero on the small primes imposes the required roughness, while \(L^{-1/2}\) on the upper band bounds the harmonic cost with \(Y_1(q)\le(a-2)\sqrt L\) by
\[
 \ll \exp(-U_1-U_2+U_1/\sqrt L+(a-2)R(H)/2).
\]
If the threshold is negative, that exceptional case is empty. The unit-interval count cancels \(e^{-L}\) and the term with \(a\), leaving \(\ll L^2 e^{-R(H)+O(\sqrt L)}\). The full divisor uses \(O(|S|)\) intervals, both bands weighted \(L^{-1/2}\), and threshold \((a+b-2)\sqrt L\), giving the analogous saving. These are union bounds on multiples using \(1/q\); no independence of the two witnesses is needed.

**(b) Item 5, critical coefficient.** Outside these exceptions \(X_1\ge a+2,\ X_1+X_2\ge a+b+2\). If \(A>B\), then \(x=a,y=b\) and \((x-y)a+y(a+b)=a^2+b^2\). If \(A\le B\), \(x=y=(a+b)/2\) and \(y(a+b)=2y^2\). In both cases the offset contributes \(2(x-y)+2y=2x\). Apply (4) to the centered exponential with coefficients \(2x/\sqrt L,2y/\sqrt L\) on the two prime counts. Its log is at most \(x^2+y^2+O(1)\). Replacing the means by \(L/2\) in the quadratic term and summing the cubic remainders costs \(O((1+z_r)^3\log L/\sqrt L)=o(1)\). The resulting upper probability is \(\ll e^{-Q^2z_r^2/2-4x_0z_r}\). At \(Q=1\), its sum over \(i\le r\le2i\) is \(\ll e^{-4x_0\sqrt{2\log i}}\sum_{i\le r\le2i}1/r=o(1)\). The whole infinite tail converges as well by the substitution \(u=\sqrt{\log r}\). Both other errors in (17) are summable. There is no missing factor for the number of targets because the estimate is uniform **per target shell**.

**(b) Item 6, positive mass.** In the odd portion of \(I_m\) the count of multiples of a product of distinct odd primes gives the reciprocal product plus \(O(2^{-m})\) in probability, uniformly in that product. A scalar moment of fixed degree \(k\) involves at most \(2^{kH/4}\) prime tuples. After reducing repeated indicators the comparison error is \(O_{k,t_1,t_2}(2^{kH/4-m})\) before scaling. This tends uniformly to zero since \(m\ge T_i-2H_{2i}\), \(H\le H_{2i}\). Dropping 2 changes the centering by at most \(1/2\). The expected extra multiplicities are at most \(4\sum_p\sum_{l\ge2}p^{-l}<\infty\); this error is passed through characteristic functions after scaling, without claiming high-moment control from a first moment. For the independent Bernoulli comparison the centered singletons vanish, and any block of at least two repetitions gives a summed moment \(O_k(L)\). At degree \(2l\) only pairings survive, yielding
\[
 \frac{(2l)!}{2^l l!}\big((t_1^2+t_2^2)/2\big)^l .
\]
Repeated pair indices can be discarded since \(\sum_p p^{-2}\) converges. Odd moments vanish in the limit. Taylor's remainder and the cited continuity theorem give the joint limit with variances \(1/2,1/2\) and independent components. The fixed event \(X_1>5,X_2>1\) has positive limiting probability. The small-part restriction costs \(O(L^{-2})\) even after the factor four for conditioning on odds in \(I_m\). The integer and its large-prime part give the two required divisors. This supplies a common \(\rho>0\) without invoking a central limit theorem at moving thresholds.

**(b) Item 7, maximal estimate.** The paper proves (4) for arbitrary completely multiplicative weights \(0\le f(p)\le3/2\) by Euler product and the log-weight identity. In that proof the maximum of \((3/2)^kY^{1/k}\) over \(2\le k\le\log_2Y\) is at an endpoint by convexity of its log. Both endpoints are \(O(Y^{0.6})\), so summing the higher powers is \(O(Y)\). For an interval of cutoff length \(V\), centered moments at \(\pm t\) have bound \(O(\exp(C t^2(1+V)))\) for \(t\le1/4\). The choice \(t=\min(1/4,y/(2C(1+V)))\) proves the two-sided exponential tail with exponent \(-c\min(y,y^2/(1+V))\). At dyadic level \(l\) of a prefix of length \(L\), set \(V=L2^{-l}\) and use \(C'(\sqrt{V(u+l)}+u+l)\) for a large absolute \(C'\). Until \(\lceil\log_2 L\rceil\) one has \(V\ge1/2\), so a union costs \(O(\sum_l2^l e^{-2(u+l)})\). Binary expansion of endpoints and monotonicity between them give \(O(\sqrt{Lu}+u\log(2L)+\log^2(2L))=O_u(\sqrt L)\). For the second bound include the final, possibly nonintegral endpoint \(\log\log X\) as well as all integer cutoffs; this avoids evaluating beyond the available range. Its tail is \(O(\sum_{l\ge l_0}e^{-c l^{1/3}})\).

**(b) Item 7, assembly.** Choose the two regularity bounds for joint exceptional mass below \(\rho/4\). Excluding the earlier blocks' upward events in the group costs at most another \(\rho/4\) eventually. For a same-block source at distance \(s\), subtraction at \(2^{s/2}\) permits at most \(2C'\sqrt L\) factors in the quotient below this cutoff. Its size is at most \(2^{s+1}\), and (4) at \(L^{-1/2}\), followed by multiplication by the number \(\le2^{n-s}\) of potential smaller integers, gives relative cost \(\ll s^{-1}\exp(O(\sqrt L)+C'R(H))\). There are at most \(3\cdot2^l/D\) sources in an occupied range \(2^l\le s<2^{l+1}\). The sum tends to zero since \(b=B\sqrt{2\log r}\to\infty\). For a previous group use \(2^{m/2}\) as cutoff, permitted since \(n\ge2m\). The factor count is \(O((\log m)^{2/3})\); weight \((\log m)^{-1/2}\) gives \(m^{-1+o(1)}\le m^{-1/2}\). The earlier groups' tail is bounded by a constant times \(\sum_{j\ge i_1}H_{2j}^{-3}\). Take both remaining losses together below \(\rho/4\). Delete every larger endpoint of a divisibility pair in the entire candidate set simultaneously. No later choice can restore a pair; within a shell the ratio is strictly below two. Survivors have proportion at least \(\rho/4\), are odd and exceed two. Adjoining 2 handles all omitted peaks even if 1 is among the exponents.

### 2.4. Rounding and thresholds

**(a) Item 9.** One sufficient geometric starting condition for either regime is
\[
 r\ge8,\qquad 32(A+B)^2r^3\le2^r,\qquad A^22^{r-1}\ge4 .
\]
Both inequalities persist by monotonicity of \(2^r/r^3\) there. Indeed \(z_r\le\sqrt{2r}, R(H)\le r2^{r/2}\) give \((a+b)R(H)\le2^r/4\le L/2\). Hence \(w_0/D_0\ge e^{L/4}\) and \(aR(H)\ge2\) gives \(w\le P/e\). The floor and ceiling each change the corresponding real by less than one, so \(w\ge D,\ P-w>D\). The log errors are \(O(1/w_0+1/D_0)\). In particular \(wL^2=o(H)\). The bands in the direct proof have real boundaries and are half open. Single boundary primes do not affect the uniform Mertens estimate.

**(a) Item 9, dependencies of eventual statements.** The following is the order of quantifiers, in addition to the rounding of the original \(e_l\) in item 3.

- Geometry, the gap to the next level and the separation \(n\ge2m\) across groups follow from \(H_{r+1}=H_r^2,\ T_{i+1}=T_i^4\) and the preceding inequalities. The bounded shell shifts are fixed after the hypothetical peak height is fixed.
- For the cell tests fix \(K,\kappa\) first. All small-score errors are uniform in the destination since \(W=X^{o(1)}\), \(d=o(W)\), and the growth of \(R(\sqrt X)\) absorbs powers of \(\log\log X\). For the earlier trial calculation \(K\) is chosen large before \(r\); \(j=\lceil Qz_r+C_1\rceil\le\sqrt r\) eventually.
- For the direct proof choose \(\delta\) first, then the fixed stride. The shortest band width tends to infinity, the smallest possible log prime exceeds \(D\) because \(\delta L\gg bR(H)\), and \(n/H\to\infty\) uniformly. The inequalities for weight sizes, the common-multiple error and the \(o(1)\) energy errors follow from these limits and \((1+z_r)^3\log L=o(\sqrt L)\). Fix the truncation loss after the peak height, then let \(i\to\infty\). The batch size is rounded up by at most one.
- In the growing positive case \(w,D\to\infty\), \(L\le\log\log(2^m)\) and the common cutoffs for same-block quotients lie in \([0,L]\) in double-log coordinates. For distant groups the cutoff exceeds the fixed lower regularity endpoint. First fix the normal event, then its positive density margin, then the regularity constants, then the first retained group. The series tails and \(b\to\infty\) allow one common choice. No explicit computational cutoff for these analytic statements is claimed.

## 3. Errors outside Theorem 2

**(a) Scope.** I found no mathematical error outside Theorem 2 in the portions needed for this argument. In particular the sign in the supporting functional and the direction of the inequality in the atom comparison (19) are correct. At zero bands the expression \(k\log(L/k)\) is interpreted by continuity as zero, as the text stipulates for the empty sum. In the second deterministic comparison the height lower bound uses fixed \(K\) and sufficiently large \(r\) so \(K(j+2)^2\le(r+2)^2\) for \(j\le\sqrt r\). I did not verify the general conjecture or certify all claims of Theorem 1. The direct proof makes them unnecessary. The date discrepancy is explained in §1.

## 4. Computation

**(d) Execution.** [Source](verification/nested-audit.cjs) and [saved output](verification/nested-audit.out). Run from the repository root, Windows x64, Node.js v22.24.0, no external packages:

~~~powershell
node results/erdos892/nested-clusters/verification/nested-audit.cjs
~~~

**(d) Range.** Integer arithmetic finds the first \(r\ge8\) satisfying the two sufficient inequalities of item 9 for the five printed rational pairs. This is not the least possible geometric starting index. The independent quadratic program minimizes \(\sum u_j^2/(t_j-t_{j-1})\) subject to \(\sum_{j\le l}u_j\ge d_l\). It enumerates active sets, solves the Gram system with entries \(\min(t_i,t_j)\), checks nonnegative multipliers and all primal inequalities with tolerance \(10^{-9}\), and compares the objective with the chord algorithm. The generator is Mulberry32, seed 892042. For each dimension 1–8 there are 200 lists of time increments uniform on integers 1–20, normalized by their sum, and deficit increments uniform on \(0,0.1,\ldots,0.5\). The maximum error is divided by \(\max(1,\text{QP objective})\). The Monte Carlo runs use the continuing generator, Box–Muller normals, 250,000 paths per combination, \(z=0.5,1,2\). Nonzero times are \((0.5,1)\) for the first three lists and \((0.15,0.55,1)\) for the fourth. Columns give the analytic lower bound, empirical probability, binomial standard error and analytic upper bound. These finite tests say nothing about uniformity of prime estimates. No finite sampling of the original exponent set was used to infer asymptotic success or failure.

~~~text
v22.24.0 win32 x64
A,B = 1/2 1/2 geometry bound r >= 18
A,B = 7/10 2/10 geometry bound r >= 17
A,B = 2/10 7/10 geometry bound r >= 17
A,B = 1/100 1/100 geometry bound r >= 17
A,B = 9/1 5/1 geometry bound r >= 27
QP cases 1600 max scaled error 6.016956422146695e-16
d 0.7,0.9 z 0.5 hits 51908 lo,p,se,hi 0.00543371 0.207632 0.000811224 0.875903
d 0.7,0.9 z 1 hits 23747 lo,p,se,hi 0.00203404 0.0949880 0.000586397 0.588605
d 0.7,0.9 z 2 hits 2544 lo,p,se,hi 0.000182575 0.0101760 0.000200723 0.120032
d 0.2,0.9 z 0.5 hits 64181 lo,p,se,hi 0.00611832 0.256724 0.000873652 0.903707
d 0.2,0.9 z 1 hits 38031 lo,p,se,hi 0.00262993 0.152124 0.000718282 0.666977
d 0.2,0.9 z 2 hits 8111 lo,p,se,hi 0.000359308 0.0324440 0.000354352 0.197899
d 0.5,1 z 0.5 hits 55342 lo,p,se,hi 0.00558305 0.221368 0.000830335 0.882497
d 0.5,1 z 1 hits 27008 lo,p,se,hi 0.00215841 0.108032 0.000620842 0.606531
d 0.5,1 z 2 hits 3611 lo,p,se,hi 0.000214047 0.0144440 0.000238624 0.135335
d 0.4,0.45,1.1 z 0.5 hits 30221 lo,p,se,hi 0.000461957 0.120884 0.000651985 0.814328
d 0.4,0.45,1.1 z 1 hits 10024 lo,p,se,hi 0.0000927694 0.0400960 0.000392369 0.439741
d 0.4,0.45,1.1 z 2 hits 422 lo,p,se,hi 0.00000207088 0.00168800 0.0000821012 0.0373929
~~~

## 5. What the paper proves

**(b) Result and exclusions.** [English source](paper/nested-clusters-en.tex) · [English PDF](paper/nested-clusters-en.pdf) · [Spanish source](paper/nested-clusters-es.tex) · [Spanish PDF](paper/nested-clusters-es.pdf). Theorem 1 of each paper is Theorem 2 of the source report. It proves all three parts for every fixed \(A,B>0\), including the equality case \(Q=1\). The exact family uses \(w=\lfloor\sqrt H e^{-aR(H)/2}\rfloor\) and \(D=\lceil e^{bR(H)/2}\rceil\). No part was weakened. The paper presents the three counting bounds as candidates for sufficiency and makes **no claim of their general necessity**. It omits the general invariant and unrelated statements because a fixed two-range transfer and a stride independent of the group suffice. No general answer to Problem 892 is claimed.

**(d) Build check.** A temporary Tectonic 0.17.0 executable compiled the two article sources. The English PDF has 15 pages and the Spanish PDF 16. I checked both logs for missing characters, unresolved references, underfull and overfull boxes, compared the mathematical displays and checked PDF text extraction. The final builds had no such diagnostics. An intermediate bilingual edit dropped a truncation definition in both drafts; it was restored and the outgoing identity was made explicit before the final builds. No files from the previous reports are inputs to either LaTeX build.

## 6. First checks for a human referee

1. **(b) Shared primes in §4.2.** Check the switch from the lcm to the gcd, the first unequal position when the top prime is repeated, and full coincidence. In particular the \(H\) from the repeated top must be canceled exactly once. Confirm the net log cost \(V/2\) after the tilt is removed.
2. **(b) Uniform accumulation in §4.3.** Check the disjoint support of the multipliers at the fixed stride, the error when replacing common-multiple counts by integrals, and the use of the same shifted source weights as destinations in the next batch. Without uniformity in those choices a single large second moment would not force a contradiction.
3. **(b) Endpoint in §§5–6.** Check that the first quotient is taken after stripping small primes, the two divisor witnesses need not coincide, and the displacement \(+2\) in both constraints yields \(-4x\) after exponential Markov. Check that the fixed source probability margin is chosen before the summable tails are removed.
