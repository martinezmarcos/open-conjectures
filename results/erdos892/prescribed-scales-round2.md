STATUS: NOT RESOLVED — strongest result: Uniform positive peaks force every interval of H exponents to contain at most \(H\exp(-c\sqrt{\log H}\log\log H)\) requested peaks for all sufficiently large H.

# Erdős 892. Density peaks in translated intervals

11 December 2026

**(d) Status check.** On 11 December I read the [statement](https://www.erdosproblems.com/892), [two comments](https://www.erdosproblems.com/forum/thread/892), [proof claims](https://www.erdosproblems.com/forum/thread/892/proof-claims), [history](https://www.erdosproblems.com/history/892) and [database](https://github.com/teorth/erdosproblems/blob/main/data/problems.yaml). The comments discuss the gcd convention. There were zero proof claims, the last displayed edit was 6 April 2026 and the YAML status was open. Reproducible check in PowerShell for that snapshot (live results may change):

~~~powershell
foreach ($path in '892','forum/thread/892','forum/thread/892/proof-claims','history/892') {
  curl.exe -Ls "https://www.erdosproblems.com/$path"
}
curl.exe -Ls https://raw.githubusercontent.com/teorth/erdosproblems/main/data/problems.yaml |
  Select-String 'number: "892"' -Context 0,14
~~~

**(a) Notation.** Let \(E\subset\mathbb N\) be infinite, \(N(H)=\sup_{u\ge0}|E\cap[u,u+H)|\) for integral \(u,H\), and use natural logs unless a base is indicated. Put
\[
 R(H)=\sqrt{\log H}\log\log H,\qquad
 T(H)=R(H)\sqrt{\log\log\log H}
\]
for sufficiently large \(H\). Write \(P(E)\) for the existence of a primitive \(A\) with \(A(2^s)\ge c2^s\) for every \(s\in E\), for one \(c>0\). Here \(A(x)=|A\cap[1,x]|\).

**(b) Main partial theorem.** For an absolute sufficiently large \(C\),
\[
 N(H)\le H e^{-C T(H)}\ \text{eventually}
 \quad\Longrightarrow\quad P(E)
 \quad\Longrightarrow\quad
 N(H)\le H e^{-\eta R(H)}\ \text{eventually for some }\eta>0.
\]
The right implication holds uniformly over primitive sets with the same peak height. The left implication also holds under the weaker summability test in Section 2. Neither direction asserts an equivalence. The only external number theory used in the two proofs is the prime number theorem \(\pi(x)\sim x/\log x\) and Mertens' estimate \(\sum_{p\le x}1/p=\log\log x+O(1)\) (classical forms, e.g. Hardy and Wright, *An Introduction to the Theory of Numbers*, 6th ed., Chapters I and XXII).

## 1. Necessity

**(a) Reduction to shells.** Write \(I_s=(2^{s-1},2^s]\), \(\mu(b)=1/(b\log 2)\). Fix \(D\) with \(2^{-D}<c/2\). Each peak \(s>D\) gives some \(i\in[s-D+1,s]\) with \(\mu(A\cap I_i)\ge c/(2D)\), by counting the elements above \(2^{s-D}\). Each \(i\) serves at most \(D\) peaks. If the proposed upper bound fails for all \(\eta>0\), there are intervals of lengths \(H\to\infty\) with \(\log(H/N(H))=o(R(H))\). Enlarge the shifted intervals to lengths \(2^L\) by rounding up, starting at a positive integer. Thus we need only rule out sets \(S\) of shell indices in any such interval with
\[
 M=|S|,\quad \Delta=\log(2^L/M)=o(\sqrt L\log L),\qquad
 \mu(A\cap I_s)\ge\alpha>0\quad(s\in S).
 \tag{1}
\]
We can discard \(s<2^{0.9L}\), losing \(o(M)\) and preserving (1) with the new \(M\). All little-oh estimates below concern this putative sequence of examples.

**(a) Dyadic averaging.** Bisect the interval recursively. Let \(J_h(s)\) be the cell of length \(2^h\) containing \(s\), \(M_h(s)=|S\cap J_h(s)|\), and \(d_h(s)=2^{-h}M_h(s)\). Use the even heights \(L/2\le h\le3L/4\), of which there are \(m\asymp L\). At each height send mass \(1/(m M_h(s))\) from each \(s\in S\) in the first quarter of its cell to each \(t\in S\) in the last quarter of the same cell. Both the outgoing and incoming totals per point tend to \(\lambda=1/16\) in mean absolute deviation over uniform \(S\).

Indeed the uniform point has \(L\) binary digits relative to the left endpoint. The sum of the expected conditional entropy deficits from \(\log4\) for the successive pairs of digits (read from the top, with a leading singleton if needed) is at most \(\Delta\), by multiplying conditional probabilities along each path and taking logarithms. For four probabilities \(p_i\), the deficit is at least \(\frac12\sum(p_i-1/4)^2\) by convexity with second derivative \(1/x\ge1\) for \(x\log x\). Thus replacing quarter proportions by \(1/4\) costs \(O(\sqrt{\Delta/m})\) on average. The indicators of visiting a specified quarter minus their conditional means are orthogonal by conditioning on earlier digits, so their average has mean absolute value at most \(1/\sqrt m\). This proves both assertions.

**(a) Control of smaller cells.** Fix any large constant \(K\), let \(B=\lceil K\sqrt L\rceil\), and fix \(\epsilon=1/16\). For a point \(s\) let \(D_i(s)\) be the count in its height \(i\) cell and its two neighbors combined, divided by \(2^i\), ignoring cells outside the root. Call \((s,h)\) good if for every \(1\le r\le\lceil h/B\rceil\),
\[
 D_{\max(0,h-rB)}(s)\le d_h(s)L^{\epsilon r}.
 \tag{2}
\]
Only \(o(Mm)\) pairs fail. To see this, group all positive heights by residue modulo \(B\), descending in steps of \(B\) and appending zero to each list. At each step \(i\to j\) charge
\[
 X_i=(\log(d_j/d_i))_++\log(D_j/d_j).
\]
The expected negative part of \(\log(d_j/d_i)\) is at most 1 since the conditional mean of \(d_i/d_j\) within the parent is at most 1 by counting occupied children. Also \(\mathbb E(D_j/d_j)\le3\) by summing neighbor counts. The signed log increments telescope to at most \(\Delta\) per list in expectation, since the expected log density at the top is at least \(-\Delta\) by the same conditional inequality and Jensen. Hence the total expected charge is at most \(B\Delta+4L\). For each point, a failed starting height begins a segment of \(r\) steps charged more than \(\epsilon r\log L\). Scanning each list downwards, take the first such segment and skip its steps, then repeat. This covers all failed starts and bounds their expected number by \((B\Delta+4L)/(\epsilon\log L)=o(L)\). Delete all transfers with a bad source at that height. Each loses at most \(1/m\) per source and height. The two mean deviations still tend to zero.


**(b) Implementing a transfer by multiplication.** For height \(h\) use \(k=\lfloor h/B\rfloor-2\) lower primes \(p_j\), one in each band
\[
 h-(j+1)B\le\log_2\log_2 p_j<h-jB,\quad 1\le j\le k.
\]
Give them independent weights \(w_j(p)=1/(p Z_j)\), where \(Z_j\) is the reciprocal prime sum in the band, \(\asymp B\) by Mertens. Add a top prime \(p\) with \(2^{h-2}\le\log_2 p<2^{h+1}\). For \(q=p\prod p_j\) put
\[
 W_h(q)=(\log_2 p)\prod_j Z_j^{-1}.
\]
The roles are unique at fixed height. For an integer \(a\in I_s\) send mass
\(\mu(a)W_h(q)/(q m M_h(s))\) to \(b=aq\in I_t\) whenever the transfer \(s\to t\) survives. Uniformly for each such pair and each \(a\), the sum of \(W_h(q)/q\) is \(1+o(1)\). The same holds fixing a real \(b\in I_t\) and requiring \(b/q\in I_s\). In either case \(t-s\in[2^{h-1},2^h]\), the lower primes contribute at most \(k2^{h-B}=o(2^h)\) to \(\log_2 q\), and the top prime runs over a full factor-two interval inside its range. Partial summation of the prime number theorem gives \(\sum_{x<p\le2x}(\log_2 p)/p=1+o(1)\), also for either endpoint convention. The lower weights sum to one.

**(a) Incoming mass.** For real \(b\in I_t,\ t\in S\), define \(c_h(q,b)=W_h(q)/(mM_h(t))\) if \(b/q\) belongs to an allowed source shell for \(t,h\), and zero otherwise. Write
\[
 F(b)=\sum_{h,q}c_h(q,b)/q,\qquad
 G(b)=\sum_{h,q}c_h(q,b)\mathbf1_{q\mid b}\quad(b\text{ integral}).
\]
The actual incoming mass at \(b\) is \(\mu(b)G(b)\). By the preceding estimates \(F\le1+o(1)\) and the shellwise suprema of \(|F-\lambda|\) average to \(o(1)\). For \(d\nu=db/(b\log 2)\), on each target shell
\[
 \sum_{b\in I_t}\mu(b)G(b)=\int_{I_t}F\,d\nu+o(1),\qquad
 \sum_{b\in I_t}\mu(b)G(b)^2
 =\int_{I_t}\sum_{h,q,h',q'}\frac{c_h(q,b)c_{h'}(q',b)}{[q,q']}\,d\nu+o(1).
 \tag{3}
\]
Here brackets denote lcm. On any subinterval the harmonic sum over multiples of \(d\) differs from \(1/d\) times the integral by \(O(2^{-t})\) by monotonicity. Each coefficient is constant on at most three pieces inside a shell since \(b/q\) spans a factor two. Each is \(O(2^L)\), all products are \(\le 2^{3\cdot2^{3L/4}}\), and \(t\ge2^{0.9L}\), so even the sum of all errors tends uniformly to zero.

**(b) Shared primes.** Uniformly for fixed \(b\) and a first product \(q\) of nonzero coefficient, we claim
\[
 \sum_{h',q'}\frac{c_{h'}(q',b)}{q'}(q,q')
 \le F(b)+O(K^{-2})+o(1),
 \tag{4}
\]
where parentheses denote gcd and the implied constant is absolute. Each lower band of the second product contains at most three primes of the first, since the bands have equal width \(B\) on the double-log scale. At a lower position the total weight for a shared prime, including the gcd factor, is thus at most \(C_0/B\). The unrestricted weight including sharing is at most \(1+C_0/B\).

If the second top prime is unshared, the terms with no sharing cost at most \(F(b)\). For the others, sum the top prime first for fixed lower choices. Each possible source shell costs at most 2 before division by \(mM_{h'}(t)\), by the factor-two estimate. Summing over at most \(M_{h'}(t)\) sources and bounding the lower choices with at least one shared position by the binomial expansion gives at most
\(2((1+C_0/B)^{L/B}-1)=O(K^{-2})\) after averaging heights.

If the second top prime is shared, there are at most \(O(1+L/B)\) choices of (height, top prime) since any prime fits at most four top ranges. Write \(h=h'\) in the rest of this estimate, \(d=d_h(t)\). After the gcd cancels that prime, the top factor including normalization is at most \(2/(md)\). Suppose the first unshared lower position is \(j\). The preceding positions cost at most \((C_0/B)^{j-1}\). Fix all the other lower primes and sum the prime at \(j\). With \(\ell=\lfloor\log_2\log_2 p_j\rfloor\), possible source indices lie in an interval of length at most \(2^\ell+2\). Partition it by cells of height \(i=h-(j+1)B\le\ell\). Each cell containing a permitted source contains at most \(2^i d L^{\epsilon(j+1)}\) points of \(S\) by (2), since the parent at height \(h\) is fixed. There are \(O(2^{\ell-i})\) cells. For each source the prime varies over at most a factor two, costing \(O(2^{-\ell}/B)\) in normalized reciprocal weight by the prime number theorem. Summing the \(B\) choices of \(\ell\) costs \(O(d L^{\epsilon(j+1)})\). The later positions cost at most \((1+C_0/B)^{L/B}=O(1)\). If all \(k\) positions are shared, existence of a good source forces \(1/d\le L^{\epsilon(k+3)}\) by (2) at zero. Thus the entire shared-top contribution is bounded by
\[
 \ll \frac{1+L/B}{m}
 \left(\sum_{j=1}^{\lfloor L/B\rfloor}(C_0/B)^{j-1}L^{\epsilon(j+1)}
 +\max_{L/(2B)-3\le k\le L/B}(C_0/B)^k L^{\epsilon(k+3)}\right)=o(1).
\]
This proves (4).

**(a) Contradiction given the estimates.** Since \(1/[q,q']=(q,q')/(qq')\), (3)–(4) give
\[
 M^{-1}\sum_{t\in S}\sum_{b\in I_t}\mu(b)(G(b)-\lambda)^2
 \le O(K^{-2})+o(1).
\]
Here the implied constants are independent of the fixed choice of large \(K\), while the little-oh terms may depend on it. The corresponding mean absolute error is \(O(K^{-1})+o(1)\) by Cauchy–Schwarz. The outgoing mass divided by \(\mu(a)\) has mean absolute error \(o(1)\) from \(\lambda\) by dyadic averaging and the top-prime estimate. Let \(U\) consist of all multiples of members of \(A\), including themselves. Every transfer from \(U\) lands in \(U\setminus A\) since the multiplier is greater than one. With \(V=\bigcup_{s\in S} I_s\) and measures on integers, this gives
\[
 \lambda\mu(U\cap V)-o(M)
 \le\lambda\mu((U\setminus A)\cap V)+O(M/K)+o(M).
\]
By (1), \(\lambda\alpha\le O(1/K)+o(1)\). First let \(L\to\infty\) at fixed \(K\), then \(K\to\infty\), a contradiction.


## 2. Sufficiency

**(b) Prime-count increments.** For uniform \(n\le X\), \(3\le X\), any interval of primes \(P\subset[2,X]\), \(Y=\sum_{p\in P}v_p(n)\), \(u=\sum_{p\in P}1/p\), uniformly for \(0<z\le3/2\),
\[
 \mathbb E z^Y\ll e^{(z-1)u}.
 \tag{5}
\]
Here and below an interval may be empty. For \(f(n)=z^Y\), the Euler product gives \(\sum_{n\le X}f(n)/n\ll(\log X)e^{(z-1)u}\) by Mertens and the uniformly bounded quadratic remainder. Complete multiplicativity gives
\[
 \sum_{n\le X} f(n)\log n
 =\sum_{m\le X} f(m)\sum_{p^a\le X/m} f(p)^a\log p
 \ll X\sum_{m\le X} f(m)/m.
\]
Indeed the inner sum up to \(y\) is \(O(y)\) by the prime number theorem for \(a=1\), and for \(a\ge2\) by summing \(O((3/2)^a y^{1/a})\). The maximum on \(2\le a\le\log_2 y\) occurs at an endpoint by log convexity and is \(O(y^{0.6})\). The contribution below \(\sqrt X\) to the unweighted sum of \(f\) is at most \(\sqrt X\sum f(m)/m\) with the same cutoff \(X\). This proves (5). Taking \(z=e^{\pm v}\), \(0<v\le1/4\), and minimizing the exponential Markov bound with \(v=\min(1/4,y/(4(1+u)))\) gives
\[
 \Pr(|Y-u|>y)\ll\exp(-c_0\min(y^2/(1+u),y)).
 \tag{6}
\]

**(b) Simultaneous bound from (6).** Put \(x=\log\log w\) for \(3\le w\le X\) and \(g(x)=\sqrt{(1+x)\log\log(e^e+x)}\). Except for at most \(X/32\) integers up to \(X\), simultaneously
\[
 |\Omega(n;w)-x|\le D g(x),\qquad \Omega(n;w)=\sum_{p\le w}v_p(n),
 \tag{7}
\]
for an absolute \(D\), using the Mertens estimate already specified. Here are the details of the maximal estimate. On \([0,2^r]\), \(r\ge1\), take every dyadic subinterval of length \(2^{r-l}\), \(0\le l\le r\). Use prime cutoffs \(\min(X,\exp(\exp x))\) and center counts by their reciprocal prime sums. Each increment has \(u\le2^{r-l}+O(1)\). With \(v_l=\log(r+2)+l\), require deviations at most
\[
 D_0\big(\sqrt{2^{r-l}v_l}+v_l\big).
\]
By (6) the total exceptional probability is at most
\(\sum_{r\ge1}\sum_{l=0}^r C2^l e^{-c D_0 v_l}<1/64\)
for large \(D_0\). Control the initial primes up to \(e\) by a fixed constant with failure probability below \(1/64\) by (6). Every integral prefix decomposes into at most one interval at each level. The sum of the bounds is
\(O_{D_0}(\sqrt{2^r\log(r+2)}+(r+1)^2)=O_{D_0}(\sqrt{2^r\log(r+2)})\).
Bracket nonintegral endpoints by consecutive integers and use monotonicity and Mertens, taking the smallest \(r\ge1\) with \(x\le2^r\). This gives (7).

**(b) Construction.** A sufficient test, for a sufficiently large absolute \(C_1\) and fixed large \(j_0\), is
\[
 \sum_{j\ge j_0}2^{-j}N(2^j)\exp(C_1 T(2^j))<\infty.
 \tag{8}
\]
For \(m<n\), take candidates satisfying (7) in \(I_m,I_n\) with \(X=2^m,2^n\) respectively. If \(a\mid b\) across these shells, set \(s=\min(m,n-m)\), \(w=2^{s/2}\), \(Q=2^{n-m+1}\). For large \(s\) the quotient \(q=b/a\le Q\) has \(\Omega(q;w)\le2Dg(x)\). By (5) at \(z=(1+x)^{-1/2}\) and Mertens, at most
\[
 \ll Q\exp(-x+zx+2Dg(x)\log(1/z))
 \ll Q\,2^{-j}\exp(C_1 T(2^j))
\]
quotients occur if \(2^j\le s<2^{j+1}\). Multiplication by \(2^m\) bounds the pair count. There are at most \(2N(2^j)\) possible earlier exponents in this range of \(s\), from the two alternatives for the minimum.

Choose \(J\) sufficiently large that the tail cost in (8), including the absolute constants above, is below \(1/16\). Greedily select the first exponent at least \(2^J\), then always the first at distance at least \(2^J\) from the preceding selection. In each selected shell remove all candidates divisible by a candidate in any earlier selected shell. At least \((1/2-1/32-1/16)2^n\) survive. One shell is primitive by itself. To handle the finite initial segment, reserve 2 and use only odd survivors, still at least \((1/4-1/32-1/16)2^n\) per selected shell for large \(J\). Every skipped later peak lies within \(2^J\) above a selection, and 2 supplies a positive minimum ratio on the initial segment. This proves (8), hence the left implication by comparison with \(\sum_j e^{-c\sqrt j}\).

## 3. Checks and limits

**(b) Examples and consequences of the bounds.** The necessary estimate implies \(\sum_{n\in E}1/n<\infty\) by grouping into \([2^j,2^{j+1})\), and excludes runs of any fixed step \(d\) and unbounded length \(m\), since \(N(dm)/(dm)\ge1/d\). Geometric sequences after removing duplicates have \(N(H)=O_\theta(1+\log H)\) for \(\theta>1\), by geometric growth of differences. For \(\lfloor i^p\rfloor\), \(p>1\), concavity of the inverse gives \(N(H)\le1+(H+1)^{1/p}\). Both pass (8). For \(p=1\) necessity fails, as it does for \(0<p<1\) after deduplication. Any finite pattern of \(k\) offsets translated to starts \(2^j\) beyond its diameter has \(N(H)=O_k(1+\log(H+1))\) by summing the \(k\) geometric bounds. More generally the same proof works for starts with ratio bounded away from one. If the Q1 input consists of these translated integers, its enumeration grows at least geometrically up to constants, so the primes suffice by the prime number theorem. If the pattern specifies Q3 peaks encoded as Q1 demands, use the reduction below.

**(a) Ford test and repair.** The proposed Ford tail test implies (8) directly. Fix a tail whose supremum is at most one. In any interval of length \(H\) use the last tail point as \(n_i\). Each earlier tail point there contributes at least \(w(H)\) by monotonicity, so \(N(H)\le O(1)+1/w(H)\), where \(w(H)=H^{-\delta}(\log(2H))^{-3/2}\) and \(\delta=1-(1+\log\log2)/\log2<1\). This checks the implication independently of [Ford's divisor estimates](https://arxiv.org/pdf/math/0401223). For the repair assertion, if the deleted larger endpoints form \(D'\) with \(\sum_{a\in D'}1/a<\infty\), then \(D'(x)/x\le Y/x+\sum_{a\in D',a>Y}1/a=o(1)\) by successive limits. Deleting all larger endpoints leaves a primitive set. This preserves asymptotic peaks. If the original set met all peaks, its least element survives, giving a positive minimum ratio over the finitely many initial peaks.

**(a) Finite tags.** Suppose a primitive set has eventual peaks of height \(c\) at \(2^s\). Discard integers divisible by \(2^r,3^r\) or \(5^r\), choosing \(r\) with \(2^{-r}+3^{-r}+5^{-r}<c/4\). Strip these three primes. Within each of the \(r^3\) original valuation triples the resulting cores are distinct and primitive. For any fixed positive integer \(l\), assign the \(lr^3\) pairs (triple, copy number) distinct tags \(3^i5^{lr^3-i}\), \(0\le i<lr^3\). Multiply each core by its tags. Tags are incomparable and coprime to all cores, so the union is primitive, odd, and has at least \(lc2^s/2\) elements by \(5^{lr^3}2^s\). Thus \(P(E)\) implies Q1 domination for the enumeration of \(\bigcup_{s\in E}I_s\) (integer points). Take \(lc/2\ge1\). For \(b_i\in I_s\), \(i\le 2^s\) and \(2^s\le2b_i\), so the \(i\)-th constructed element is at most \(2\cdot5^{lr^3}b_i\) eventually. Increase the constant for finitely many indices. Conversely any such domination gives peaks at \(C2^s\) of relative height \(1/(2C)\) by counting the shell. Rounding \(C\) up to a power of two translates all peak indices equally, so the necessary bound applies unchanged. This argument does not assert that translated peaks can always be moved back.

**(b) Window lemma and priority.** The [ESS short-interval paper, pp. 38–39](https://combinatorica.hu/~p_erdos/1970-09.pdf), as identified in [Cinna Davis's discussion](https://itsdavis.com/solved-conjectures/docs/research-results/erdos-primitive-sequence/), already gives the stronger order \(O(\log t/\sqrt{\log\log t})\) on \((x,xt]\) for large \(t\). For independence here is a proof of W using only Mertens. Fix a prime cutoff \(P\) and put \(\rho=\prod_{p\le P}(1-1/p)\). Under probability \(\rho/r\) on \(P\)-smooth numbers the valuations are independent geometric variables with \(\Pr(v_p\ge k)=p^{-k}\). Expose each valuation as a fair bit with probability \(2(1-1/p)/p\), and otherwise sample the residual law, obtained by subtracting equal masses \((1-1/p)/p\) at 0 and 1. The number of bits tends to infinity in probability by Mertens and the variance bound by its mean. Conditional on the other data, an antichain in \(k\) fair bits has probability at most \(2^{-k}\binom{k}{\lfloor k/2\rfloor}=o(1)\), by counting its intersections with chains formed by random permutations and the central binomial estimate. Thus the maximum smooth antichain mass \(\eta_P\to0\). Write each integer as smooth \(r\) times rough \(m\). The terms \(r>R\) contribute at most \((1+\log(Y/X))\sum_{r>R,\ \mathrm{smooth}}1/r\) by harmonic comparison. For \(r\le R\), sum first at fixed \(m\), obtaining at most \(\eta_P/\rho\) times the rough harmonic sum over \((X/R,Y]\). Inclusion-exclusion bounds the latter by \(\rho\log(Y/X)+O_{P,R}(1)\). Choose \(P\) then \(R\) to obtain W. The elementary central binomial estimate also follows by comparing the middle \(\lfloor\sqrt k\rfloor\) coefficients, whose ratios are bounded by multiplying consecutive ratios.

**(b) General domination and smooth profiles.** Put \(B(x)=\#\{i:b_i\le x\}\). Q1 is equivalent to \(A(Cx)\ge B(x)\) for all \(x\), by evaluation at \(b_i\) and monotonicity. For necessity use Erdős's 1935 convergence theorem \(\sum_{a\in A,a>1}1/(a\log a)<\infty\) (also [Martin–Pomerance, equation (1)](https://arxiv.org/pdf/1009.1014)) and [ESS 1967, Theorem 1](https://www.renyi.hu/~p_erdos/1967-09.pdf), \(\sum_{a\in A,a\le x}1/a=o(\log x/\sqrt{\log\log x})\) for an infinite primitive set. Termwise comparison for \(a_i\le Cb_i\) gives the two corresponding conditions on \(b_i\), with cutoff \(Cx\) for the second. These apply also under the Q2 hypothesis. For Q3 the window estimate here is stronger for counts of fixed-height peaks.

For completeness, [Martin–Pomerance, Theorem 1](https://arxiv.org/pdf/1009.1014) states that for positive increasing \(L\) on \([2,\infty)\) with \(L(2t)\sim L(t)\) and \(\int_2^\infty dt/(t\log t\,L(t))<\infty\), some primitive set has counting function comparable to
\[
 F(x)=x/(\log_2^{*} x\,\log_3^{*} x\,L(\log_2^{*} x)),
\]
where \(\log_j^{*}\) denotes the \(j\)-fold iterated natural log. Thus for \(B\asymp F\) convergence suffices, since \(F(Cx)/F(x)\to C\) for fixed \(C\) by monotonicity and slow variation. It is necessary by partial summation of the Erdős weight (equivalently integrate \(B(x)/(x^2\log x)\) and put \(t=\log\log x\)). This is a smooth Q1 statement. For smooth Q3 sequences the two implications here give, for example, an exact split for \(n_i=\lfloor i\exp((\log i)^a)\rfloor\), \(0<a<1\), with existence precisely for \(a>1/2\). Indeed the real function is eventually convex since its derivative is \(e^{v^a}(1+av^{a-1})\), \(v=\log i\), increasing eventually. Thus a window with \(k\) terms has length at least the increase over \(k-1\) steps starting at a fixed sufficiently large index, up to rounding and finitely many exceptions. The prefix count is consequently comparable to \(N(H)\) up to constants and bounded errors. Solving \(v+v^a=\log H\) gives \(v\sim\log H\), hence \(\log(H/N(H))\sim(\log H)^a\). No general smooth Q3 classification is assumed.

## 4. Adversarial checks and the missing implication

**(a) Necessity checks.** The sensitive step is the shared top in (4). Treating two quotients as independent would omit a factor as large as their gcd. First try an interval translated beyond \(2^{2^L}\), so all global reciprocal constraints can be tiny. With \(H=2^L\) consecutive points its reciprocal cost is at most \(H2^{-2^L}\), but \(\Delta=0\) before shell extraction and \(O_c(1)\) afterwards. The discretization error in (3) only decreases under this translation. Second try a progression with gap \(g=\lceil e^{\sqrt{\log H}}\rceil\) filling the interval. Its density is \((1+o(1))/g\) and \(\Delta\sim\sqrt{\log H}\) up to the bounded shell losses. Thus the bad fraction in (2) is \(O_K(1/\log L)\). Even the completely shared product costs at most \(L^{3/16}(C_0 L^{-7/16})^k\) inside the maximum in (4). Both examples are excluded. Repeating the second example at starts \(2^{H^2}\) for \(H=2^j\) gives convergent reciprocal sum and gaps tending to infinity, yet fails Q3.

**(a) Sufficiency checks.** The sensitive step is uniform control over all earlier scales. First try isolated spikes \(E=\{2^{2^i}:i\ge1\}\). Even though \(n-m\) can dwarf \(m\), the shell cost is controlled with \(s=m\) and \(N(2^j)\le O(1+j)\), giving a summable \(2^{-j+o(j)}\) bound. Second try a full counting dimension sequence as above with \(a=3/5\). The logarithm of the summand in (8) is \(-(1+o(1))(j\log2)^{3/5}+O(\sqrt j\log j\sqrt{\log\log j})\), eventually below \(-c j^{3/5}\). In neither case is a union bound over individual integer cutoffs in (7) needed.

**(b) Update.** Corollary 2 in the [follow-up report](peak-gaps.md) refutes the following proposed implication. It also gives an exact series criterion under a gap hypothesis.

**(c) Original conjecture, since refuted.** For every \(\eta>0\), if \(N(H)\le H\exp(-\eta R(H))\) for all sufficiently large integral \(H\), then \(P(E)\). Coupled with Section 1 this would give a criterion using only translated counts. At a fixed length the maximum is attained by starting at a requested point or at zero, so direct counting on a finite prefix takes polynomially many operations. One could equivalently test dyadic lengths up to a change of constant.

**(a) Exact break and evidence.** For \(n_i=\lfloor i\exp(\beta\sqrt{\log i}\log\log i)\rfloor\) eventually, any fixed \(\beta>0\), the same inverse calculation gives \(\log(H/N(H))\sim\beta R(H)\). Indeed with \(f(v)=\beta\sqrt v\log v\), \(f'=o(1)\), \(f''=o(f')\), so \(e^f(1+f')\) increases eventually and \(f(v)\sim f(\log H)\) at \(v+f(v)=\log H\). This meets the conjectural hypothesis while the terms of (8) tend to infinity. In favor of the proposed scale, the proof of (2) spends \(O(B\Delta+L)\) against a budget of order \(L\log L\), and (4) spends order \(L/B^2\). Balancing these costs produces exactly \(R\). Against inferring sufficiency from this balance, (7) pays a growing factor for simultaneous cutoffs, and even deleting that factor in the quotient estimate would require a sufficiently large coefficient instead of every \(\eta>0\). No step here supplies the needed construction. Q1 for varying heights and the universal gcd-restricted Q2 remain unresolved.

**(b) Priority and dependencies.** The prime-factor construction and the weaker sufficient estimate with loss \(O(\sqrt{\log H}(\log\log H)^{3/2})\) appear in [Cinna Davis's prescribed-scales report](https://itsdavis.com/solved-conjectures/docs/research-results/erdos-primitive-sequence/prescribed-scales/), which credits ESS for regular quotients. Section 2 changes the simultaneous estimate by dyadic chaining. The dyadic transfers, density control and shared-prime estimates of Section 1 are the proposed contribution here. I found no matching bound in the sources checked. Priority for these estimates and the chaining refinement is unverified. Entropy averaging, second moments, finite tagging, the repair observation and the counting reductions are elementary devices for which no priority is claimed. The classical window and smooth theorems are credited above. The external web reports serve for comparison, with the two main implications proved independently of them.

