# The Bagchi–Zhou-Zheng triangular-triple conjecture is a case of the regularity conjecture

**Status: partial result.** The conjecture is neither proved nor refuted here. We show it is *equivalent* to an open special case of the Arkin–Hoggatt–Strauss regularity conjecture. Combined with a recent preprint, this gives finiteness of counterexamples. We also verify the conjecture exhaustively for indices up to 2·10⁵.

## The conjecture

Let $T_k=k(k+1)/2$. A *triangular D(1) triple* is a set $\{T_a,T_b,T_c\}$ of three distinct positive triangular numbers in which the product of any two, plus 1, is a perfect square. Bagchi and Zhou-Zheng [BZ, Thm. 6] define
$$S=\{\{T_n,T_{n+4},T_{4n^2+20n+8}\}:n\ge1\}\cup\{\{T_1,T_2,T_{15}\}\},\qquad
L(\{T_a,T_b,T_c\})=\{T_a,T_b,T_{4ab+2a+2b-c}\},$$
with $L$ applied to any of the three positions. They conjecture [BZ, abstract and §2] that the family generated from $S$ by repeated applications of $L$ contains **every** triangular D(1) triple.

A D(1) quadruple $\{a,b,c,d\}$ is *regular* if $(a+b-c-d)^2=4(ab+1)(cd+1)$. This condition is symmetric in $a,b,c,d$.

## Theorem

The Bagchi–Zhou-Zheng conjecture holds **if and only if** every D(1) quadruple containing $8$ is regular.

### Key observation
$8x+1$ is a square $\iff$ $8x+1=(2k+1)^2$ $\iff$ $x=T_k$. Hence $\{X,Y,Z\}$ is a triangular D(1) triple $\iff$ $\{8,X,Y,Z\}$ is a D(1) quadruple. (Note $8$ is not triangular.)

### Lemma 1 ($L$ is the Vieta involution)
Fix the triple $\{8,X,Y\}$ with $X=T_a$, $Y=T_b$. Put $p=2a+1=\sqrt{8X+1}$, $q=2b+1=\sqrt{8Y+1}$ and $w=\sqrt{XY+1}$. The two regular extensions are
$$d_\pm=8+X+Y+16XY\pm2pqw,\qquad 8d_\pm+1=(8w\pm pq)^2 .$$
This is the classical identity $ad_\pm+1=(at\pm rs)^2$. Write $Z=T_c$ with $2c+1=k$. The index of $L(Z)$ is $c'=4ab+2a+2b-c$, so $2c'+1=2pq-k$. Therefore:
- If $k=8w+pq$ (that is, $Z=d_+$), then $2c'+1=pq-8w=\pm\sqrt{8d_-+1}$, and $T_{c'}=d_-$, using $T_{-n}=T_{n-1}$ when $c'\lt 0$.
- If $Z=d_-$, the same computation gives $T_{c'}=d_+$.

So on regular quadruples, $L$ swaps $d_+\leftrightarrow d_-$.

### Proof of "⇒" (an irregular quadruple refutes the conjecture)
- Every seed in $S$ gives a regular quadruple: $\{8,T_n,T_{n+4}\}$ is the regular triple with $T_{n+4}=8+T_n+2(2n+1)$, and $T_{4n^2+20n+8}$ is its Euler extension $d_+$. Also $\{1,3,8,120\}$ is regular.
- By Lemma 1 and the symmetry of the regularity equation, $L$ preserves regularity in every position.
- So every genuine triple in the family yields a regular quadruple $\{8,X,Y,Z\}$.

Consequently, an irregular D(1) quadruple $\{8,X,Y,Z\}$ would give a triangular triple $\{X,Y,Z\}$ outside the family. ∎

### Proof of "⇐" (descent)
Assume every D(1) quadruple containing 8 is regular. Take a triangular triple $X\lt Y\lt Z$.
1. **$Z$ is the largest of the four.** The triangular numbers below 8 are $1,3,6$, and $\{1,3,6\}$ is not a triple ($1\cdot6+1=7$). Hence $Z>8$.
2. **$Z=d_+(8,X,Y)$.** The quadruple $\{8,X,Y,Z\}$ is regular, and for a triple with largest element $m$ one has $d_-\lt m\lt d_+$ [Du; R, §1].
3. **Descent step.** Let $Z'=d_-(8,X,Y)\ge0$; by Lemma 1, $Z'=L(Z)$.
   - Case $Z'=0$. The triple $\{8,X,Y\}$ is regular, and there are two subcases:
     - If $Y>8$, then $Y=8+X+2\sqrt{8X+1}$, so $X=T_n$ and $Y=T_{n+4}$, and $Z=d_+=T_{4n^2+20n+8}$. This is a seed.
     - If $Y\lt 8$, then $\{X,Y\}=\{1,3\}$ and $Z=120=T_{15}$. This is the seed $\{T_1,T_2,T_{15}\}$.
   - Case $Z'>0$. Then $\{8,X,Y,Z'\}$ is a D(1) quadruple with distinct elements ($Z'=X$ would force $X^2+1$ to be a square). So $\{X,Y,Z'\}$ is a triangular triple, and its maximum is less than $Z$.
     - If $Y>8$, then $Z'\lt Y\lt Z$.
     - If $Y\lt 8$, then $Z'\lt 8$ forces $Z'=6$, which is impossible.
4. **Conclusion.** By strong induction on the maximum, every triangular triple descends to a seed through $L$-moves. Since $L$ is an involution, every triple lies in the family. ∎

## Corollaries

1. **Finitely many exceptions.** He and Togbé [HT] prove that every irregular D(1) quadruple $\{a\lt b\lt c\lt d\}$ satisfies $c\lt 10^{338}$ and $d\lt 10^{10^{24}}$. Hence the Bagchi–Zhou-Zheng conjecture fails for at most finitely many triples. Any counterexample $\{X\lt Y\lt Z\}$ has $Y\lt 10^{338}$ and $Z\lt 10^{10^{24}}$. (Caveat: [HT] is a 2026 preprint.)
2. **Known cases.** Known regularity theorems, indexed by the two smallest elements of the quadruple (as summarized in [HT, Table 1]), prove the conjecture for every triple $\{T_a\lt T_b\lt T_c\}$ with $a\in\{1,2,3,4,5,7,8,15,16\}$. In the quadruple $\{8,T_a,T_b,T_c\}$ the two smallest elements are then:
   - $a=1$: $\{1,3\}$ (Dujella–Pethő 1998) or $\{1,8\}$ (pairs $\{1,b\}$ with $b-1=7$ a prime power; He–Pintér–Togbé–Yang 2018);
   - $a=2$: $\{3,8\}$, since $8\lt 3+4\sqrt3$ (Filipin–Fujita–Togbé 2014, pairs with $b\lt a+4\sqrt a$);
   - $a=3,4$: $\{6,8\}$ and $\{8,10\}$, pairs $\{k-1,k+1\}$ (Bugeaud–Dujella–Mignotte 2007; Fujita 2008); this recovers the $u=1$ case of [R, Thm. 2.3];
   - $a=5$: $\{8,15\}$, since $15\lt 8+4\sqrt8$ (Filipin–Fujita–Togbé 2014);
   - $a=7,8$: $\{8,28\}$ and $\{8,36\}$, pairs $\{k,4k\pm4\}$ with $k=8$ (Filipin–Fujita–Togbé 2014; He–Pu–Shen–Togbé 2018);
   - $a=15,16$: $\{8,120\}$ and $\{8,136\}$, pairs $\{KA^2,4KA^4\pm4A\}$ with $K=A=2$ (Cipu–Filipin–Fujita 2020).

   The remaining open cases are the triples with smallest index $a=6$ or $a\in\{9,\dots,14\}\cup\{17,18,\dots\}$. For those, the regularity of quadruples whose two smallest elements are $\{8,T_a\}$ is not known in general.
3. **Computation.** We enumerated all triangular D(1) pairs with indices up to $2\cdot10^5$ (200,579 pairs) and all 291 triples they form. Every triple descends to a seed, every quadruple $\{8,X,Y,Z\}$ is regular, and Lemma 1 holds in all 873 (triple, position) cases. See `verification/`.

## Reproduce
```
gcc -O3 -march=native -fopenmp -o pairs verification/pairs.c -lm
./pairs 200000 | sort -n -k1 -k2 > pairs200k.txt               # ~1 min on 12 cores
python3 verification/triples.py pairs200k.txt 200000             # descent + regularity
python3 verification/identities.py pairs200k.txt                 # Lemma 1, d- < c < d+, Euler seeds
```

## References
- [BZ] S. Bagchi, C. Zhou-Zheng, *Diophantine m-tuples of Triangular Numbers*, arXiv:2608.27697 (2026).
- [HT] B. He, A. Togbé, *There are only finitely many irregular Diophantine quadruples*, arXiv:2610.18912 (2026).
- [R] P. Radić, *On some D(u²)-triples and quadruples of triangular numbers*, arXiv:2609.28018 (2026).
- [Du] A. Dujella, *Diophantine m-tuples and elliptic curves* / standard theory of regular extensions $d_\pm$; see also Dujella's survey and reference list, https://web.math.pmf.unizg.hr/~duje/ref.html.
- Arkin, Hoggatt, Strauss (1979): the regularity conjecture for D(1) quadruples.

*Work done with Claude (Anthropic). No peer review or formal verification has been done.*
