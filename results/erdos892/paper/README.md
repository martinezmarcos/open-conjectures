# Prime powers and thresholds for quasi-primitive sets

Research draft · December 3, 2026.

For a set $`B`$ of integers greater than one, write $`f(B)=\sum_{n\in B}1/(n\log n)`$. We call $`B`$ quasi-primitive if the greatest common divisor of any two elements incomparable under divisibility lies outside $`B`$. Erdős and Zhang conjectured that $`f`$ attains its maximum on the set $`Q`$ of all prime powers. We prove the conjectured bound under two restrictions on the support. For translated weights, the class with least prime factor 2 is the first to change its maximizer, yet the prime powers remain globally optimal on the restricted support for an interval beyond that transition.

**Prior work.** The structural step in Theorem 1 is a corrected version, valid on this support, of Lemma 4 of Erdős–Zhang (1993). Clark (1998) showed that Lemma 4 fails in general. The method of a unique threshold in $`h`$ follows Lichtman (2022), who treated primitive sets. We did not find the per-class thresholds, the limit $`e-2`$, or the persistence result of Theorem 3 in the literature we reviewed. Priority is not settled, because two papers by Laib and coauthors could not be read in full. Details are in [AUDIT.md](AUDIT.md).

### Theorem 1. Prime powers at zero shift

Let $`B`$ be quasi-primitive and let $`X\ge2`$, allowing $`X=\infty`$.

1. If $`B\subseteq Q\cup\{pq^j:p<q\text{ prime},\ j\ge1\}`$, then $`f(B\cap[2,X])\le f(Q\cap[2,X])`$.

2. If every element of $`B`$ has at most two prime factors counted with multiplicity, the same inequality holds with $`Q`$ replaced by the set of primes and prime squares.

In both cases, equality holds exactly when the two sets agree up to $`X`$.

**Proof.**

Write $`w(n)=1/(n\log n)`$. For each prime $`p`$ we will use the estimate
``` math
R_p=(\log p)\sum_{q>p\ {\rm prime}}\frac1{(q-1)\log(pq)}<1.
```
Group the integers by their least prime factor $`p\le X`$. If $`p`$ belongs to $`B`$, elements in two distinct branches above $`p`$ would have greatest common divisor $`p`$. Thus the remaining elements of the class belong either to the powers of $`p`$ or to a single chain $`pq^j`$ with fixed second prime. If a mixed term occurs, then $`p^2<pq\le X`$, and the entire chain has weight at most $`1/[p(q-1)\log(pq)]<w(p^2)`$. If $`p`$ is absent, all mixed terms together have weight at most $`w(p)R_p<w(p)`$. The prime powers present can be compared term by term with those allowed up to $`X`$. The same argument applies when the allowed powers are restricted to $`p,p^2`$. Summing over classes gives a strict deficit whenever a class differs from its maximizer. The reference sum converges by the Rosser–Schoenfeld bound for the primes and geometric comparison for the higher powers. Both reference sets are quasi-primitive.

To prove the estimate, set $`a=\log p`$ and $`g(t)=1/[t\log(pt)]`$. Partial summation gives $`\sum_{q>p} g(q)=\int_p^\infty(\pi(t)-\pi(p))(-g'(t))\,dt`$. Formula (3.6) of Rosser and Schoenfeld gives $`\pi(t)<1.25506t/\log t`$ for $`t>1`$. Since $`q/(q-1)\le1+1/p`$, substituting $`y=\log t`$ yields
``` math
R_p<1.25506(1+1/p)a\int_a^\infty
 \frac{y+a+1}{y(y+a)^2}\,dy
=1.25506(1+1/p)\left(\log 2+\frac{\log2-1/2}{a}\right).
```
For $`p\ge31`$ the expression is less than $`1.25506(32/31)(23/30)<1`$.

For the ten remaining primes, set $`N=4096`$ and $`h(m)=\lfloor\log_2(m^{16})\rfloor`$. The sum up to $`N`$ is at most $`\sum_{p<q\le N}(h(p)+1)/[(q-1)h(pq)]`$, taken over primes $`q`$. In the tail we bound the terms by replacing $`\log(pq)`$ with $`\log q`$ and $`q/(q-1)`$ with $`1+1/N`$. Applying the same partial summation to $`1/(t\log t)`$ gives the upper bound
``` math
1.25506(1+1/N)\frac{\log p}{\log N}\left(1+\frac1{2\log N}\right)
\le 1.25506(1+1/N)\frac{h(p)+1}{192}\frac{17}{16}.
```
In increasing order of $`p`$, the rational upper bounds, rounded up and expressed in thousandths, are $`643,614,693,705,791,794,827,818,846,876`$. The accompanying certificate tests primality by trial division up to the square root and computes $`h`$ from the binary length.

## The transition for translated weights

Let $`h\ge0`$, put $`w_h(n)=1/[n(\log n+h)]`$, and let $`\mathcal F`$ be the support in the first part of Theorem 1. For each prime $`p`$, let $`C_p`$ be the subset of $`\mathcal F`$ with least prime factor $`p`$, and put $`T_p=\{p,p^2,\dots\}`$. Define
``` math
D_p(h)=\sum_{q>p}\sum_{j\ge1}
 \frac{\log p+h}{q^j(\log p+h+j\log q)}
 \qquad(q\ \text{prime}).
```
This is the total weight of the mixed terms in $`C_p`$ divided by $`w_h(p)`$.

### Theorem 2. The first local transition

There is a unique positive root $`h_p>0`$ of $`D_p(h_p)=1`$. The prime-power tower $`T_p`$ maximizes the weight in the class $`C_p`$ at every cutoff $`X`$ if and only if $`h\le h_p`$. Moreover,
``` math
\lim_{p\to\infty}\frac{h_p}{\log p}=e-2,\qquad
 \log 2<h_2< H_0:=\tfrac74\log2<h_p\quad(p>2).
```
Thus the first local transition occurs at $`p=2`$.

**Proof.**

If $`p`$ is present, any single mixed chain has weight at most $`1/[p(q-1)(\log(pq)+h)]<w_h(p^2)`$. If $`p`$ is absent, all other members of $`C_p`$ may be included together, since two incomparable members have greatest common divisor $`p`$. Hence $`D_p(h)>1`$ already produces a better competitor at some finite cutoff. If $`D_p(h)=1`$, the only other maximizer in the infinite class is $`C_p\setminus\{p\}`$. Every finite cutoff omits a positive tail of mixed terms. For $`X<p`$ the truncated class is empty.

Each summand increases strictly with $`h`$. On every compact interval $`0\le h\le K`$ it is bounded by its value at zero times $`1+K/\log p`$. It follows that $`D_p`$ is continuous and strictly increasing. The strict estimate in Theorem 1 gives $`D_p(0)<1`$. As $`h`$ tends to infinity, the terms with $`j=1`$ alone yield the divergent series $`\sum_{q>p}1/q`$ by monotone convergence.

Set $`a=\log p`$ and $`h=\lambda a`$ for fixed $`\lambda\ge0`$, and write $`H=(1+\lambda)a`$. The terms with $`j\ge2`$ sum to at most $`\sum_{q>p}1/[q(q-1)]\le1/p`$. For the remaining terms, use partial summation with $`g(t)=1/[t(H+\log t)]`$. The boundary term $`H\pi(p)g(p)`$ is $`O(1/a)`$. By the prime number theorem, we may replace $`\pi(t)`$ by $`t/\log t`$ in the positive integral with relative error $`o(1)`$ uniformly for $`t\ge p`$. The main term is
``` math
H\int_a^\infty\frac{dy}{y(H+y)}
 =\log(2+\lambda);
```
and the additional term has an extra factor $`1/(H+y)`$ and is $`O(1/a)`$. Thus $`D_p(\lambda\log p)\to\log(2+\lambda)`$. Taking $`\lambda`$ on either side of $`e-2`$ and using monotonicity gives the stated limit for $`h_p/\log p`$.

To locate the minimum, we use formulas (3.2) and (3.5) of Rosser and Schoenfeld, which give $`\pi(t)<(t/\log t)(1+3/(2\log t))`$ for $`t>1`$ and $`\pi(t)>t/\log t`$ for $`t\ge17`$. For $`p\ge4096`$, with $`h=H_0`$, partial summation and $`q/(q-1)\le1+1/p`$ give
``` math
D_p(h)\le(1+1/p)(1+3/(2a))(1+1/(2a))\log(2+h/a)<0.973 .
```
Here $`a>8`$, $`h/a\le7/48`$, and $`\log(2+7/48)<0.77`$.

For the remaining primes, set $`N=2^{16}`$ and split the sum at $`q\le N`$. Write $`H=\log p+h`$ and $`u=H/\log N`$. In the finite part, the contribution of each prime $`q`$ is at most $`H/[(q-1)(H+\log q)]`$. The tail is bounded above by
``` math
(1+1/N)(1+3/(2\log N))(1+1/\log N)
\left(u-\frac{u^2}{2(1+u)}\right).
```
This follows by partial summation, dropping the negative boundary term and using $`\log(1+u)\le u-u^2/[2(1+u)]`$. For a lower bound at $`p=2`$, retain the terms with $`1\le j\le4`$ for primes up to $`N`$ and only $`j=1`$ thereafter. By (3.5), the tail contributes at least $`(1-\pi(N)/N)u/(1+u)`$ when we retain the negative boundary term and use $`\log(1+u)\ge u/(1+u)`$. The certificate `E2_umbral_trasladado.py` bounds each base-two logarithm between consecutive multiples of $`1/128`$ using the binary length of $`q^{128}`$. It rounds each finite summand in the required direction in units of $`10^{-9}`$. The resulting bounds are
``` math
D_2(\log2)\le .958,\quad D_2(H_0)\ge1.042,\quad
\max_{3\le p<4096}D_p(H_0)\le .967 .
```

### Theorem 3. The global maximizer persists beyond the first local transition

Let $`h_+=\min(H_0,h_2+1/100)>h_2`$. For every $`0\le h\le h_+`$ and every cutoff $`2\le X\le\infty`$, the prime powers up to $`X`$ are the unique global maximizer among quasi-primitive subsets of $`\mathcal F`$ truncated at $`X`$.

**Proof.**

For $`h<h_2`$, sum the strict local comparisons. Now suppose $`h_2\le h\le h_+`$. In each class with odd least prime factor, the prime-power tower remains the unique maximizer. For $`X<9`$ the only possible mixed term is 6. It weighs less than 2, and if both occur, 4 must be absent and also weighs more than 6. For $`X\ge9`$, if 2 is present, the strict chain comparison above applies. If 2 is absent, the excess of its class over the truncated tower is at most
``` math
w_h(2)(D_2(h)-1)\le\frac{.01}{2(\log 2+h_2)^2}<.003 .
```
Indeed, each summand at $`h`$ is at most its value at $`h_2`$ multiplied by $`(\log2+h)/(\log2+h_2)`$. If 6 is absent, subtract $`w_h(6)>.003`$ from the excess bound, which counted all mixed terms. If 6 is present and 3 is absent, the class of 3 has a deficit of at least $`.033w_h(3)>.004`$, even after truncation. If both 6 and 3 are present, no other member of the class of 3 can occur, since it would be odd and have greatest common divisor 3 with 6. The missing weight of 9 alone exceeds $`.003`$. In every case where 2 is absent, the deficit exceeds the possible excess. The set of prime powers is admissible at every cutoff.

The counterexamples of Laib–Mouli–Rezzoug and of Laib address the global translated inequality at larger parameter values. The thresholds obtained here characterize the local comparison on the restricted support $`\mathcal F`$. The exact location of the first global transition on this support remains open.


[LaTeX manuscript (Spanish)](E2-potencias.tex) · [Threshold proofs (Spanish)](umbral-por-clase.tex) · [Certificate for the original weight](../computational/scripts/E2_certificado_racional.py) · [Certificate for the translated weight](../computational/scripts/E2_umbral_trasladado.py)
