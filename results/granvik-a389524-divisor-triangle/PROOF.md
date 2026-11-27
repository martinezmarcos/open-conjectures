# Granvik’s divisor-triangle conjectures (OEIS A389524)

[OEIS A389524](https://oeis.org/A389524) (Mats Granvik, Oct 2025) is the triangle defined by
```math
T(1,1)=1,\qquad T(n,k)=[n\ge k]\Bigl(1+\sum_{i=1}^{k-1}T(n-i,k-1)-\sum_{i=1}^{n-1}T(n-i,k)\Bigr),
```
with $`T(m,k)=0`$ whenever $`m<k`$ or $`k\le0`$. The entry states three conjectures. Here $`d=`$ [A000005](https://oeis.org/A000005) is the number of divisors, $`h=`$ [A274628](https://oeis.org/A274628) is Nathanson’s orphan-counting function, and [A049820](https://oeis.org/A049820) is $`n-d(n)`$.
1. $`\sum_k T(n,k)=d(n)`$.
2. $`\sum_k k\,T(n,k)=h(n)`$.
3. $`T(2n,n)=n-d(n)`$.

**Theorem.** Conjectures 1 and 3 hold for all $`n\ge1`$. Conjecture 2 is equivalent to the partition identity (P2) below, which remains open.

Throughout, $`D(n)`$ is the set of partitions of $`n`$ into distinct parts. For $`\pi\in D(n)`$, write $`\#\pi`$ for its number of parts, $`s(\pi)`$ for its smallest part and $`\ell(\pi)`$ for its largest part. Also $`(a;x)_r=\prod_{t=0}^{r-1}(1-ax^t)`$.

## 1. Column generating functions

Fix $`k\ge1`$ and let $`n\ge k`$. The recurrence says that $`T(n,k)+\sum_{i=1}^{n-1}T(n-i,k)=\sum_{m\le n}T(m,k)`$ equals $`1+\sum_{i=1}^{k-1}T(n-i,k-1)`$. For $`n<k`$ the prefix sum is zero. Let $`C_k(x)=\sum_n T(n,k)x^n`$ and multiply by $`1/(1-x)`$. In the term $`T(n-i,k-1)`$ the condition $`n\ge k`$ is automatic for $`i\ge1`$. Hence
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

## 5. Conjecture 2 (open)

By the Lemma, Conjecture 2 is equivalent to
```math
\sum_{\pi\in D(n)}(-1)^{\#\pi-1}\,s(\pi)\,\ell(\pi)=h(n),\qquad
\sum_n h(n)x^n=\sum_{i,j\ge1}\frac{x^{ij}}{(1-x^i)(1-x^j)}. \tag{P2}
```
We verified (P2) numerically for $`n\le400`$, but we do not have a proof.

## Verification

`verification/verify_conjectures.py` builds $`T`$ from the literal recurrence. For $`n\le400`$ it checks Conjectures 1–3 and the column recurrence of §1. `verification/verify_partitions_uchimura.py` checks the Lemma for $`n\le60`$ by enumerating distinct partitions. It also checks Uchimura’s identity to $`x^{200}`$.

## References
- [U] K. Uchimura, *An identity for the divisor generating function arising from sorting theory*, J. Combin. Theory Ser. A 31 (1981), 131–135.
- M. Granvik, [OEIS A389524](https://oeis.org/A389524), Oct 2025.
