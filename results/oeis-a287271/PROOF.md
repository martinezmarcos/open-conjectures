STATUS: PROVED for n ≥ 17

# The first two unit intervals for the Bernoulli polynomials

## 1. Status and literature audit

**(a)** The cutoff 17 is sharp. Section 3 proves both the infinite assertion and its failure at 16 without using a published zero-count theorem or a computer. The letters (a)–(d) apply to each labelled block through the next label. Search observations are recorded as (d), with their scope specified below.

**(d)** I read the [OEIS entry](https://oeis.org/A287271), its revision history ([latest](https://oeis.org/history?seq=A287271), [middle](https://oeis.org/history?seq=A287271&start=10), [earliest](https://oeis.org/history?seq=A287271&start=20)) and its [data](https://oeis.org/A287271/b287271.txt). The offset is 0. The May 2017 revisions include Israel's warning about rounding at degree 35 and his proposed cutoff 13. Barker added the recurrence and generating function in January 2020. I found no proof in the entry or changes.

**(b)** The closest result I located is K. Inkeri, *The real roots of Bernoulli polynomials*, Ann. Univ. Turku. Ser. A I **37** (1959), 3–19, as stated by H. Delange, [*Sur les zéros réels des polynômes de Bernoulli*](https://aif.centre-mersenne.org/item/10.5802/aif.1257.pdf#page=4), Ann. Inst. Fourier **41** (1991), 267–309, §1.1.2(a), pp. 268–269. I read Delange's introductory statements, selected estimates and parts of §5, including §5.1.1, and his bibliography. I did not obtain Inkeri's original text. Here is the relevant specialization of Delange's statement. Let \(M\) be the largest integer strictly below the largest real root.

* In \((1,2)\) there is one root for \(n\equiv1\pmod4,\ n\ge5\), and there are two for \(n\equiv3\pmod4,\ n\ge11\).
* For even \(n\ge8\), if \(M\ge2\) there are two simple roots in \((1,2)\). If \(M=1\), degree \(2\bmod4\) allows two simple roots or one double root. Degree \(0\bmod4\) gives one simple root and possibly two more simple roots or one double root.

Thus the odd count is classical. The even statement leaves a condition to check. In particular one cannot apply the two-root conclusion to every even degree by ignoring the last interval.

**(d)** I also consulted the real-zero statements in [DLMF §24.12(i)](https://dlmf.nist.gov/24.12#i) and the abstracts of [Veselov–Ward](https://arxiv.org/abs/math/0205183) and [Edwards–Leeming](https://doi.org/10.1016/j.jat.2012.02.004). I did not inspect the original Brillhart or Dilcher monographs/articles or the 1986 note. The searches covered A287271 and the phrase “zeros of Bernoulli polynomials” with “(-1,1)” on arXiv and GitHub repository search (zero hits for both queries on each), a broader arXiv search for “Bernoulli polynomials” and “real zeros” (two hits, including Veselov–Ward), and web searches for unit intervals, Inkeri and later results. Google Scholar returned HTTP 403 on both direct queries. GitHub code search required login. Site-restricted web searches did not recover a proof. I did not replicate the claimed registry and repository census. I found no explicit sharp-cutoff statement in the material read. This audit cannot establish priority.

## 2. Statement and exceptions

**(a) Theorem.** Define \(B_n\) by
\[
 \frac{ze^{xz}}{e^z-1}=\sum_{n\ge0}B_n(x)\frac{z^n}{n!}.
\]
For the number \(a(n)\) of distinct real roots in \((-1,1)\),
\[
 a(n)=\begin{cases}3&n\equiv1\pmod4,\\4&\text{otherwise}\end{cases}
 \qquad(n\ge17).
\]
This is the least possible starting index.

**(d)** Both exact counts in §4 give the following table, read across each row.

| First index | +0 | +1 | +2 | +3 | +4 | +5 | +6 | +7 | +8 | +9 |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
|0|0|1|2|2|3|3|2|2|3|3|
|10|4|4|3|3|4|4|5|3|4|4|
|20|4|3|4|4|4|3|4|4|4|3|
|30|4||||||||||

**(d)** The full exception list is \(0,1,2,3,4,6,7,8,12,16\). The first two polynomials are \(1,x-1/2\). From degree 2 onward the contribution of \([0,1)\) is always two, as proved below. Degrees \(2,3,6,7\) have no negative root. Degrees \(4,8,12\) have just one, and 16 has three. In particular 12 lies outside Israel's proposed range. Degree 16 contradicts it.

**(a)** Barker's recurrence with \(n>16\) fails at 20 since \(a(20)=4\ne5=a(16)\). It holds for every \(n\ge21\) by the theorem.

**(d)** Barker's generating function does survive. Taking differences four places apart in the table through 20 and using the recurrence thereafter gives
\[
(1-x^4)\sum_{n\ge0}a(n)x^n=x+2x^2+2x^3+3x^4+2x^5+2x^{10}+2x^{11}+2x^{16}-x^{20}.
\]

## 3. Proof

**(a) Reduction.** Differentiating the generating function in \(x\), subtracting its value at \(x\) from that at \(x+1\), and replacing \(z\) by \(-z\), respectively, give
\[
 B'_n=nB_{n-1},\qquad B_n(x+1)-B_n(x)=nx^{n-1},\qquad
 B_n(1-x)=(-1)^nB_n(x)
\]
(the first two for \(n\ge1\)). Thus \(\int_0^1 B_n=0\) for \(n\ge1\) by integrating the derivative of \(B_{n+1}\). Odd degrees \(n\ge3\) vanish at \(0,1/2,1\) by symmetry and equal endpoint values.

On \((0,1/2)\), \(B_1=x-1/2<0\). If \(B_{2j-1}\) has constant strict sign there, \(B_{2j}\) is strictly monotone there and has mean zero on that half by symmetry. It crosses zero exactly once, with nonzero endpoint values. Hence \(B_{2j+1}\) has just one turning point there and vanishes at both ends, so its interior sign is that of \(B_{2j}(0)\), opposite to the sign of \(B_{2j-1}\). Induction and reflection give exactly two roots in \([0,1)\) for every \(n\ge2\). In particular \(B_{4j+1}<0\) and \(B_{4j+3}>0\) on the first open half, with signs reversed on the second.

For \(x=-t\), put
\[
 F_n(t)=(-1)^n B_n(-t)=B_n(1+t)=B_n(t)+nt^{n-1}.
\]
We count its zeros in \(0<t<1\). Take \(\delta=1/2\), so the half next to \(x=-1\) is \(1/2<t<1\). The key identity is \(F'_n=nF_{n-1}\).

**(a) Sign estimates.** Put \(A_n=2n!/(2\pi)^n\). For \(n\ge2\),
\[
 F_n(t)=-A_n\cos(2\pi t-\pi n/2)+R_n(t),\qquad
 |R_n(t)-nt^{n-1}|\le A_n 2^{-n}\left(1+\frac2{n-1}\right).
\]
In particular the absolute remainder is bounded by the right side plus \(nt^{n-1}\). For \(B_n(-t)\) multiply the decomposition by \((-1)^n\).

**(b)** The Fourier expansion itself is classical ([DLMF 24.8.1–24.8.2](https://dlmf.nist.gov/24.8)); the sketch below is included only for completeness. Indeed, integration by parts for \(k\ne0\) gives the Fourier coefficient
\(\int_0^1B_n(u)e^{-2\pi iku}\,du=-n!/(2\pi ik)^n\)
by recursion from \(B_1\), whose endpoint jump is 1. The constant coefficient vanishes. To see convergence directly, extend \(B_n\) periodically as \(f\), continuous for \(n\ge2\). Summing the finite geometric series for frequencies \(-m,\ldots,m\) and subtracting \(f(t)\) gives the error
\[
 \int_{-1/2}^{1/2}\frac{f(t-u)-f(t)}{\sin(\pi u)}
 \sin((2m+1)\pi u)\,du .
\]
The quotient is piecewise smooth with bounded one-sided values and derivatives, since on either side of zero the polynomial numerator vanishes at zero. Integration by parts on each piece gives convergence to zero. Pairing opposite frequencies and bounding the tail by \(2^{-n}+\int_2^\infty s^{-n}\,ds\) proves the estimate.

For \(n\ge16\) the tail factor is at most \(2^{-16}(1+2/15)<1/1000\). We use
\[
 7<2(16!)(7/44)^{16}<A_{16}<2(16!)/6^{16}<15,\qquad
 A_{17}>2(17!)(7/44)^{17}>19 .
\]
These are integer comparisons after clearing denominators. For completeness, \(3<\pi\) follows from the inscribed regular hexagon in the unit circle, and polynomial division gives
\(\int_0^1 u^4(1-u)^4/(1+u^2)\,du=22/7-\pi>0\).
Since \((A_{n+1}/(n+1))/(A_n/n)=n/(2\pi)>1\) for \(n\ge17\), we have
\[
 (999/1000)A_n>n\qquad(n\ge17).
\]
Consequently at any point with cosine \(1\) or \(-1\), \(F_n\) has the sign of the negative cosine.

**(a) Odd degrees.** On the half where \(B_n>0\), also \(F_n>0\). On the other half \(B_{n-2}>0\) by the alternating signs proved above, so
\(F_n''=n(n-1)F_{n-2}>0\) for odd \(n\ge5\). Strict convexity permits at most two zeros including endpoints.

* If \(n\equiv1\pmod4,\ n\ge5\), the convex half is the first. We have \(F_n(0)=0\), \(F'_n(0)=nB_{n-1}(0)<0\) by the preceding sign induction, and \(F_n(1/2)>0\). Thus there is exactly one interior zero there. The half next to \(-1\) contributes none.
* If \(n\equiv3\pmod4,\ n\ge19\), the convex half is the second. Both \(F_n(1/2)\) and \(F_n(1)=n\) are positive, whereas \(F_n(3/4)<0\) by the estimate. Exactly two zeros lie in this half, one on either side of \(3/4\).

**(a) Even degrees.**

* If \(n\equiv2\pmod4,\ n\ge18\), the preceding \(1\bmod4\) case gives a single minimum of \(F_n\) in the first half, with strict decrease before it and strict increase afterwards. The signs at \(0,1/2,1\) are \(+,-,+\). There is exactly one zero in each half.
* If \(n\equiv0\pmod4,\ n\ge20\), write \(u<v\) for the two zeros of \(F_{n-1}\), both in the second half. Then \(F_n\) increases, decreases and increases on the successive intervals cut out by \(u,v\). Its signs at \(0,1/2,1\) are \(-,+,-\). Hence there is one zero before \(1/2\), one between \(u\) and \(v\), and none on \([v,1]\) because even the right endpoint is negative.

This proves the asserted pattern with \(N_0=17\). The strict inequalities at \(t=1\) control the last monotone segment even for a zero arbitrarily close to that endpoint.

**(a) Sharpness.** At degree 16 the signs of \(F_{16}\) at \(0,1/2,7/8,1\) are \(-,+,-,+\). Indeed the first two follow from the central signs, and
\[
 F_{16}(7/8)<-7(1/2-1/1000)+16(7/8)^{15}<0,\qquad
 F_{16}(1)>16-15(1+1/1000)>0,
\]
using \(\cos(7\pi/4)>1/2\) and \(16(7/8)^{15}<3\). Thus there are at least three zeros. There are at most three by Rolle's theorem since \(F_{15}\) is positive on the first half and strictly convex on the second. This proves \(a(16)=5\). The third negative root is on the final increasing segment, whose endpoint sign changes by degree 20. \(\square\)

## 4. Finite verification

**(d)** The self-contained [Node.js script](verification/check.cjs) uses only built-in modules and integer arithmetic for polynomial data. Run from this report's directory with Node.js 22.24.0 using


```sh
node verification/check.cjs
```

The [full output](verification/counts.csv) gives both counts for \(0\le n\le200\), including the requested \(0\le n\le100\) and the finite range \(0\le n<17\). The [OEIS comparison file](verification/b287271.txt) is read only after both computations. All 201 triples (negative, zero, positive) agreed, and all 87 reference values agreed. In compact form the common output is
\[
 (0,1,2,2,3,3,2,2,3,3,4,4,3,3,4,4,5),
 \quad (3,4,4,4)^{46},
\]
where the exponent denotes concatenation. Through 100 use 21 copies.

**(a) Why the certificates work.** Both methods scale by \(D=201!\). Every division used to construct coefficients is checked for exactness. The first uses \(b_j=DB_j(0)\), \(b_0=D\) and
\[
 b_n=-\frac1{n+1}\sum_{j<n}\binom{n+1}{j}b_j,\qquad
 DB_n(t)=\sum_{j=0}^n\binom nj b_j t^{n-j}
\]
by multiplication of the defining series. For each of \(P(t)=DB_n(\pm t)=\sum p_jt^j\) it constructs
\[
 c_i=\sum_{j\le i}p_j\binom ij j!(n-j)!,
 \qquad n!P(t)=\sum_i c_i\binom ni t^i(1-t)^{n-i}.
\]
The identity follows by expanding \(t^j(t+1-t)^{n-j}\). Under \(y=t/(1-t)>0\) the signs are those of the coefficients of the transformed polynomial after multiplication by \((1+y)^n\). Zero variations exclude roots. One variation gives exactly one root since division by \(y^r\), with \(r\) the last index of the first sign block, makes the sum strictly monotone with opposite limiting signs. Zero coefficients are ignored.

Larger variation counts trigger bisection. Repeated adjacent averaging gives the left and reversed right Bernstein ordinates from the two edges of the averaging triangle. Indeed the left ordinate of index \(i\) is \(2^{-i}\sum_{j\le i}\binom ij c_j\), by substituting \(t=s/2\) and expanding \(1-s/2=(1-s)+s/2\). Reflection gives the right edge. The code clears the common denominator \(2^n\). Each split counts an exact midpoint root once and both children use open intervals.

**(a)** The second method constructs \(DB_n\) independently by integrating \(nDB_{n-1}\) and choosing the constant to give mean zero. For negative roots it uses the translated polynomial \(DB_n(t)+Dnt^{n-1}\). On a dyadic interval \([a/h,b/h]\subset[0,1]\), a Horner accumulator in \([l,u]\) has product bounds
\[
 \frac{l}{h}\begin{cases}b&l<0\\a&l\ge0\end{cases},
 \qquad
 \frac{u}{h}\begin{cases}a&u<0\\b&u\ge0\end{cases}.
\]
Rounding down and up respectively preserves inclusion. An enclosure excluding zero discards the interval. If the derivative enclosure excludes zero, strict monotonicity makes opposite endpoint signs necessary and sufficient for one interior zero. Ambiguous point signs are evaluated exactly after clearing denominators. Otherwise the routine bisects with the same open-interval convention. Neither method needs a general termination assumption for multiple roots. Each completed run certifies its own finite subdivision. Both count zero separately by the constant term, and neither includes \(1\) or \(-1\).

## 5. Self-check

**(a)** A deliberate stress test is to move the even \(0\bmod4\) argument back one step. At 16 the amplitude is below 15, and the translation at \(t=1\) adds 16. The last increasing segment then crosses zero, as proved in §3. Thus an argument based only on critical-point counts would fail. For \(3\bmod4\), positivity at \(t=1\) and negativity at \(3/4\) force the second root strictly inside even when numerical rounding suggests an endpoint root.

**(a)** At the join, 17 uses only the first odd case, 18 uses that case at 17, 19 uses the second odd case, and 20 uses it at 19. No estimate for 15 or 16 is needed to start the induction on signs or the infinite count. The root at zero in odd degrees belongs to the central contribution only.

**(d)** The independent subdivisions give negative counts \(3,1,2,2,2\) at degrees 16 through 20. Degree 35 gives two negative roots and four in total, contradicting Lagneau's odd-degree rule in its stated range.
