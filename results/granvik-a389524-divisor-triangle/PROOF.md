# Granvik’s divisor-triangle conjectures (OEIS A389524)

[OEIS A389524](https://oeis.org/A389524) (Mats Granvik, Oct 2025) is the triangle defined by
```math
T(1,1)=1,\qquad T(n,k)=[n\ge k]\Bigl(1+\sum_{i=1}^{k-1}T(n-i,k-1)-\sum_{i=1}^{n-1}T(n-i,k)\Bigr),
```
with $`T(m,k)=0`$ whenever $`m\lt k`$ or $`k\le0`$. The entry states three conjectures. Here $`d=`$ [A000005](https://oeis.org/A000005) is the number of divisors, $`h=`$ [A274628](https://oeis.org/A274628) is Nathanson’s orphan-counting function, and [A049820](https://oeis.org/A049820) is $`n-d(n)`$.
1. $`\sum_k T(n,k)=d(n)`$.
2. $`\sum_k k\,T(n,k)=h(n)`$.
3. $`T(2n,n)=n-d(n)`$.

**Theorem.** All three conjectures hold for all $`n\ge1`$.

Throughout, $`D(n)`$ is the set of partitions of $`n`$ into distinct parts. For $`\pi\in D(n)`$, write $`\#\pi`$ for its number of parts, $`s(\pi)`$ for its smallest part and $`\ell(\pi)`$ for its largest part. Also $`(a;x)_r=\prod_{t=0}^{r-1}(1-ax^t)`$.

## 1. Column generating functions

Fix $`k\ge1`$ and let $`n\ge k`$. The recurrence says that $`T(n,k)+\sum_{i=1}^{n-1}T(n-i,k)=\sum_{m\le n}T(m,k)`$ equals $`1+\sum_{i=1}^{k-1}T(n-i,k-1)`$. For $`n\lt k`$ the prefix sum is zero. Let $`C_k(x)=\sum_n T(n,k)x^n`$ and multiply by $`1/(1-x)`$. In the term $`T(n-i,k-1)`$ the condition $`n\ge k`$ is automatic for $`i\ge1`$. Hence
```math
\frac{C_k}{1-x}=\frac{x^k}{1-x}+\frac{x-x^k}{1-x}\,C_{k-1},
\qquad\text{so}\qquad C_k=x^k+(x-x^k)\,C_{k-1},\quad C_0=0 .
```
By induction this unrolls to
```math
C_k(x)=x^k\sum_{j=1}^{k}\ \prod_{m=j}^{k-1}(1-x^m). \tag{1}
```
Indeed, $`x^k+x(1-x^{k-1})\cdot x^{k-1}\sum_{j\le k-1}\prod_{m=j}^{k-2}(1-x^m)`$ is exactly (1); the term $`j=k`$ is the empty product.

## 2. Combinatorial meaning of $`T`$

**Lemma.**
```math
T(n,k)=\sum_{\substack{\pi\in D(n)\\ \ell(\pi)=k}}(-1)^{\#\pi-1}\,s(\pi).
```
*Proof.* Expand $`\prod_{m=j}^{k-1}(1-x^m)=\sum_{S\subseteq[j,k-1]}(-1)^{|S|}x^{\Sigma S}`$ in (1).
- A nonempty $`S\subseteq[1,k-1]`$ occurs for exactly the $`\min S`$ values $`j=1,\dots,\min S`$.
- $`S=\varnothing`$ occurs $`k`$ times.

So $`C_k=\sum_{S\subseteq[1,k-1]}(-1)^{|S|}c(S)\,x^{k+\Sigma S}`$, with $`c(\varnothing)=k`$ and $`c(S)=\min S`$ otherwise. The map $`S\mapsto\pi=S\cup\{k\}`$ is a bijection onto the distinct partitions with largest part $`k`$. Under it $`c(S)=s(\pi)`$ and $`(-1)^{|S|}=(-1)^{\#\pi-1}`$. ∎

## 3. Conjecture 1

By the Lemma, $`\sum_kT(n,k)=\sum_{\pi\in D(n)}(-1)^{\#\pi-1}s(\pi)`$. Group by the smallest part $`s`$. The rest of $`\pi`$ is an arbitrary set of distinct parts larger than $`s`$, so
```math
\sum_{n}\Bigl(\sum_kT(n,k)\Bigr)x^n=\sum_{s\ge1}s\,x^s\,(x^{s+1};x)_\infty=\sum_{n\ge1}\frac{x^n}{1-x^n}=\sum_{n\ge1}d(n)x^n .
```
The middle equality is **Uchimura’s identity** [U]. Equivalently, by telescoping $`1-(x^j;x)_\infty=\sum_{s\ge j}x^s(x^{s+1};x)_\infty`$, the row-sum series equals $`\sum_{j\ge1}\bigl(1-(x^j;x)_\infty\bigr)`$. ∎

## 4. Conjecture 3

By the Lemma, $`T(2n,n)`$ is a sum over $`\pi=S\cup\{n\}\in D(2n)`$. Here $`S`$ runs over $`D(n)`$ with every part less than $`n`$, that is, over $`S\in D(n)\setminus\{\{n\}\}`$, and $`s(\pi)=s(S)`$. Hence
```math
T(2n,n)=\sum_{S\in D(n),\,S\ne\{n\}}(-1)^{|S|}s(S)=-\Bigl(\sum_{S\in D(n)}(-1)^{|S|-1}s(S)-n\Bigr)=n-d(n),
```
using Section 3 for the full sum. The removed partition $`\{n\}`$ contributes $`n`$. ∎

## 5. Conjecture 2

By the Lemma, $`\sum_k k\,T(n,k)=W(n):=\sum_{\pi\in D(n)}(-1)^{\#\pi-1}s(\pi)\ell(\pi)`$. Write $`\varepsilon(\pi)=(-1)^{\#\pi-1}`$ and $`\sigma(n)=\sum_{d\mid n}d`$. Let $`c(n)=\sum_{k=1}^{n-1}d(k)d(n-k)`$.

**Lemma A (window identity).** For every sequence $`(a_i)`$,
```math
\sum_{\pi\in D(n)}\varepsilon(\pi)\sum_{\ell(\pi)-s(\pi)\lt i\le\ell(\pi)}a_i=\sum_{d\mid n}a_d .
```
*Proof.* It suffices to show, for each fixed $`i\ge1`$, that $`E_i(x):=\sum_\pi\varepsilon(\pi)[\ell-s\lt i\le\ell]\,x^{|\pi|}=x^i/(1-x^i)`$. The condition says that $`\ell\ge i`$ and that every part lies in $`(\ell-i,\ell]`$. Fix $`\ell=i+u`$ with $`u\ge0`$. The other parts form an arbitrary subset of $`[u+1,u+i-1]`$, so $`E_i=x^i\sum_{u\ge0}x^u(x^{u+1};x)_{i-1}`$. For $`v\ge1`$ one checks $`x^v(x^{v+1};x)_{i-1}=\bigl((x^{v+1};x)_i-(x^{v};x)_i\bigr)/(1-x^i)`$. Telescoping,
```math
\sum_{u\ge0}x^u(x^{u+1};x)_{i-1}=(x;x)_{i-1}+\frac{1-(x;x)_i}{1-x^i}=\frac{1}{1-x^i}.\qquad\blacksquare
```
(Taking $`a_i\equiv1`$ recovers Uchimura’s identity. Lemma A is Corollary 1 of R. Cruz-Simbron [CS]; we include the short proof to be self-contained.)

**Lemma B (squared smallest part).** $`\sum_{\pi\in D(n)}\varepsilon(\pi)s(\pi)^2=\sigma(n)+c(n)`$.

*Proof.* Grouping by the smallest part and using Euler’s identity $`\sum_{s\ge0}t^s/(x;x)_s=1/(t;x)_\infty`$ with $`t=zx`$:
```math
U(z):=\sum_\pi\varepsilon(\pi)z^{s(\pi)}x^{|\pi|}=\sum_{s\ge1}(zx)^s(x^{s+1};x)_\infty=(x;x)_\infty\Bigl(\frac1{(zx;x)_\infty}-1\Bigr),
```
an identity in $`\mathbb Z[z][[x]]`$. Apply $`\theta=z\,\partial_z`$, use $`\theta\log\frac1{(zx;x)_\infty}=\sum_t\frac{zx^t}{1-zx^t}`$, and set $`z=1`$:
- $`\theta U|_{z=1}=\sum_t\frac{x^t}{1-x^t}=\sum d(n)x^n`$, which is Uchimura again;
- $`\theta^2U|_{z=1}=\bigl(\sum_t\frac{x^t}{1-x^t}\bigr)^2+\sum_t\frac{x^t}{(1-x^t)^2}=\sum_n\bigl(c(n)+\sigma(n)\bigr)x^n`$. ∎

**Combination.** Apply Lemma A with $`a_i=2i-1`$. The window sum is $`\ell^2-(\ell-s)^2=2s\ell-s^2`$, so $`\sum\varepsilon(\pi)(2s\ell-s^2)=2\sigma(n)-d(n)`$. With Lemma B,
```math
W(n)=\tfrac12\bigl(3\sigma(n)-d(n)+c(n)\bigr).
```

**Identification with $`h`$.** Han et al. [H, Prop. 3] prove that Nathanson’s orphan-counting function satisfies $`h(n)=\nu_2(n)+2\sigma(n)-d(n)`$, where $`\nu_2(n)`$ is the number of partitions of $`n`$ with exactly two distinct part sizes. It remains to show $`\nu_2(n)=\tfrac12(c(n)-\sigma(n)+d(n))`$. We have $`\sum_n\nu_2(n)x^n=\sum_{i\lt j}\frac{x^i}{1-x^i}\frac{x^j}{1-x^j}`$. This is half of $`\bigl(\sum_i\frac{x^i}{1-x^i}\bigr)^2-\sum_i\frac{x^{2i}}{(1-x^i)^2}`$. The last sum is $`\sum_n(\sigma(n)-d(n))x^n`$. Hence
```math
W(n)=\nu_2(n)+2\sigma(n)-d(n)=h(n).\qquad\blacksquare
```
The same count also matches the generating function $`\sum_{i,j}x^{ij}/((1-x^i)(1-x^j))`$ recorded in A274628. Indeed, its coefficient counts $`(i,c,j,b)`$ with $`ic+bj=n`$, $`1\le j\le c`$ and $`b\ge0`$. The case $`b=0`$ gives $`\sigma(n)`$. When $`b\ge1`$, the symmetry $`(i,c)\leftrightarrow(b,j)`$ gives $`\tfrac12(c(n)+\sigma(n)-d(n))`$.

## Verification

`verification/verify_conjectures.py` builds $`T`$ from the literal recurrence. It checks Conjecture 1 for $`n\le400`$, Conjecture 2 for $`n\le400`$ against $`h(n)=\nu_2(n)+2\sigma(n)-d(n)`$ with $`\nu_2`$ counted directly, Conjecture 3 for $`n\le200`$, and the column recurrence of §1. `verification/verify_partitions_uchimura.py` checks the Lemma for $`n\le60`$ by enumerating distinct partitions. It also checks Uchimura’s identity to $`x^{200}`$.

`verification/verify_conj2_lemmas.py` checks, for $`n\le70`$ and by direct enumeration, each piece of §5 separately: Lemma A (for every $`i`$ and for random sequences), Lemma B, the combination, and the counting identity for the generating function in A274628.

## References
- [CS] R. L. Cruz-Simbron, *Fine’s like theorems in sum over the partitions into distinct parts*, preprint (2024).
- [H] S. Han et al., *Orphans in forests of linear fractional transformations*, Electron. J. Combin. 23(3) (2016), #P3.6, Proposition 3.
- [U] K. Uchimura, *An identity for the divisor generating function arising from sorting theory*, J. Combin. Theory Ser. A 31 (1981), 131–135.
- M. Granvik, [OEIS A389524](https://oeis.org/A389524), Oct 2025.
