# Bell numbers and minimal squarefree factorizations

The [structural investigation](STRUCTURE.md) proves the marked-block rigidity and single-crossing theorems and applies them to the first open deficit.

The [follow-up report](FOLLOWUP.md) contains the subsequent proof audit, congruence obstructions, improved support and deficit bounds, and extended verification. The results below record the first round.

**Outcome, 7 December 2026. Partial proof.** Write $P_r$ for the product of the first $r$ primes, $B_r$ for the Bell number, and $f(k)$ for the number of unordered squarefree factorizations of $k$. Two exact enumerations give $a(B_r)=P_r$ for every $2\le r\le20$. For **every** $r\ge2$, a smaller witness must have at least four and at most $r-3$ distinct primes. More generally, every fixed deficit between $r$ and the number of distinct primes is eventually impossible. The proof and finite certificates follow. The remaining range of support sizes is unresolved.

## Novelty check

Before starting the mathematics, I searched the sequence identifier and combinations of “squarefree factorizations”, “Bell”, “primorial”, “least”, “Huber” and “proof”. The published entry calls the statement a conjecture. Its revision history shows approval on December 3 and its draft page reports no pending changes. [Entry](https://oeis.org/A402360) · [JSON](https://oeis.org/search?q=id:A402360&fmt=json) · [History](https://oeis.org/history?seq=A402360) · [Draft](https://oeis.org/draft/A402360)

I checked OpenWitness's public feed, its posts page and a site-restricted web search. I checked GitHub issues and pull requests, commits, and repository paths in the three specified projects. The issue-search matches were unrelated software pull requests. The matching repository path concerns MathOverflow question 402360 on automorphism groups. I also searched Zenodo by identifier, arXiv by the query below using the literature-search-arXiv utility, and the general web by identifier and by description. I found no prior proof or counterexample. The search covers public material visible through those interfaces. In particular, the GitHub path checks cannot find an identifier mentioned only inside a generically named file. The arXiv utility emitted no paper records. No arXiv paper was used. [OpenWitness](https://openwitness.net/) · [open-math-agents identifier match](https://github.com/lefttosolve2/open-math-agents/blob/3f387d1d82b01252244ddb1b108bb458bdd166e5/statements/mo-402360.lean) · [formal-conjectures](https://github.com/google-deepmind/formal-conjectures) · [fc-palomar-proofs](https://github.com/VictorLiwentao/fc-palomar-proofs) · [Zenodo](https://zenodo.org/search?q=%22A402360%22)

## Canonical representatives and total multiplicity

Let $e=(e_1,\ldots,e_m)$ be the positive exponents of $k$, sorted in decreasing order, and put $N=\sum_i e_i$. A factor is a nonempty subset of the $m$ prime colors. Thus $f(e)$ counts multisets of these subsets whose incidence totals are $e$. Relabeling colors preserves the count. The least integer with these exponents is $K(e)=\prod_i p_i^{e_i}$. Replacing a larger prime with an unused smaller one reduces the product, as does swapping a larger exponent on a larger prime with a smaller exponent on a smaller prime. Hence testing $K(e)<P_r$ is sufficient and forces $m<r$. The empty signature represents 1. At $P_r$ each color appears once, giving precisely the set partitions counted by $B_r$. [Factorization count](https://oeis.org/A050320) · [Canonical integers](https://oeis.org/A025487) · [Bell numbers](https://oeis.org/A000110) · [Primorials](https://oeis.org/A002110)

Label the $N$ individual occurrences temporarily. A labeled partition is admissible when equal colors occupy distinct blocks. Forgetting labels maps the admissible partitions onto the factorizations. If $N<r$, then $f(e)\le B_N<B_r$ for $r\ge2$, including the empty case. If $N=r$ and $m<r$, at least one labeled partition is inadmissible, so again $f(e)<B_r$. A smaller witness therefore requires $N\ge r+1$. Increasing an exponent weakly increases $f$ by the injection that adjoins a singleton block of that color. Several uses below require only this weak inequality.

## Exclusion near full support

**Theorem.** Put $d=r-m\ge1$, $m\ge1$, and $R_r=B_{r+1}/B_r$. If
$$
R_r>(d+2)!+\binom{d+2}{2},
$$
then no signature on $m$ colors has count $B_r$, irrespective of the sizes of its exponents.

**Proof.** For $N\ge r+1$, lower the exponents, keeping each positive, until their sum is $r+1$. This leaves $d+1$ occurrences beyond the first occurrence of each color. In the trimmed signature, the number of pairs of occurrences of the same color is at most $\binom{d+2}{2}$, and the product of the factorials of its exponents is at most $(d+2)!$. To see both, move one occurrence from a color of size $b\ge2$ to a color of size $a\ge b$. The pair sum increases by $a-b+1$, and the factorial product is multiplied by $(a+1)/b$. Continuing concentrates all extra occurrences on one color.

Each specified pair occurs in the same block of exactly $B_r$ labeled partitions, by contraction. The union bound therefore leaves at least $B_{r+1}-\binom{d+2}{2}B_r$ admissible labeled partitions. Each fiber of the forgetful map is an orbit of the permutations of the labels within each color, hence has size at most $(d+2)!$. Under the stated hypothesis the resulting quotient exceeds $B_r$. Monotonicity transfers the strict inequality to the original signature. The previous section covers $N\le r$. ∎

**The threshold persists.** In a uniformly chosen partition of $r$ labels let $b$ count blocks and $X=b+1$. Adding one new label gives $X$ choices. Adding two successively gives $b(b+1)+(b+2)=X^2+1$ choices. Thus $R_r=\mathbb E X$ and $R_{r+1}=\mathbb E(X^2+1)/\mathbb E X>R_r$. The ratios diverge. For any fixed $M$, forming distinct blocks around the first $M$ labels and assigning each remaining label to one of them gives $B_r\ge M^{r-M}$. A uniform bound $R_r\le L$ would give $B_r\le L^r$, which fails for $M>L$ as $r\to\infty$. This proves eventual exclusion for every fixed $d$.

**All indices for deficits one and two.** The exact ratio first clears the theorem's threshold at $r=20$ for $d=1$, and $r=102$ for $d=2$. Below those cutoffs, the canonical integer equals $P_m K(v)$, where $v$ is obtained by subtracting one from every exponent and dropping zeros. The allowable $v$ are exactly the canonical signatures of length at most $m$ with $K(v)<P_r/P_m$. Enumerating these gives 153 and 12,683 signature/index pairs, respectively, with no equality. The certificate checks the list against an independent enumeration by products of primorials. The counts are checked by the two identities below. This finite step, together with the increasing-ratio proof, excludes both deficits for all $r$. [Certificate](deficits.py) · [Output](deficits.txt)

To verify the identities, write the signature as a core $c$ of exponents at least two and $s$ distinct singleton colors. Remove the core colors from every block and drop empty blocks. The singleton colors then form a set partition with $b$ distinguishable blocks in $S(s,b)$ ways, where $S$ denotes the Stirling numbers of the second kind. If $u_i$ occurrences of core color $i$ are placed in these blocks, choose their destinations in $\binom{b}{u_i}$ ways. The remaining blocks have count $f(c-u)$, with zero entries dropped. Consequently
$$
 f(c,1^s)=\sum_{b=0}^s S(s,b)\sum_{0\le u\le c} f(c-u)\prod_i\binom b{u_i}.
$$
Independently one may delete the entire block of a distinguished singleton. Choose any subset of the core colors in that block, and choose the $j$ other singleton colors left outside it in $\binom{s-1}{j}$ ways. Subtract the chosen core occurrences, reclassify any resulting singleton exponents, and recurse on the remainder. These choices have unique inverses. The decorated-block formula uses the orbit count for its residual signatures. The deletion recurrence uses the independent Euler-product count when only a core remains.

## A sharper extremal statement

**Balancing lemma.** At fixed support $m$ and total multiplicity $N$, replacing two exponents $a,b$ with $a-1,b+1$ for $a\ge b+2$ weakly increases $f$. In particular, a minimum occurs at $(N-m+1,1^{m-1})$.

**Proof.** Use the multivariate generating function
$$
 F(x)=\prod_{\emptyset\ne S\subseteq[m]}(1-x_S)^{-1},\qquad x_S=\prod_{i\in S}x_i .
$$
Each geometric series chooses a multiplicity of a block type. Fix two colors with variables $x,y$. For each subset $T$ of the other colors, fix the total multiplicity $h_T$ of blocks of types $Tx$ and $Ty$ together. Also fix separately the multiplicities of every type containing both colors or neither color, omitting the empty type. These data fix all the other exponents. On the line of fixed $x,y$ total, the generating polynomial in $z$ recording the $x$-exponent is
$$
 z^q\prod_T (1+z+\cdots+z^{h_T}),
$$
where $q$ counts blocks containing both colors. Each factor lists the possible divisions between the two types, once each. This polynomial is symmetric and unimodal about $(a+b)/2=q+\sum_T h_T/2$. Indeed, a nonnegative symmetric unimodal coefficient sequence is a nonnegative sum of indicators of nested integer intervals with the same center, using successive differences on its increasing half. Convolving two interval indicators gives a symmetric sequence that rises, possibly stays flat, then falls, since each coefficient counts the overlap of two intervals under translation. Products preserve symmetric unimodality by this decomposition. All feasible fixed data have the same center, so summing preserves the inequality toward the center. Starting with any target signature, successively transferring from a smaller nonsingleton exponent to a largest exponent reverses balancing steps and ends at the claimed minimum. ∎

For $N\ge r+1$, trimming and the lemma give the sharp lower bound $f(d+2,1^{m-1})$, attained at total $r+1$. It is evaluated by
$$
 f(a,1^s)=\sum_{b=0}^s S(s,b)\sum_{j=0}^{\min(a,b)}\binom bj .
$$
Indeed, once $j$ singleton-partition blocks receive the repeated color, its remaining occurrences must stand alone. Whenever this expression at $a=d+2,s=m-1$ exceeds $B_r$, the whole support size is excluded. When it falls below $B_r$, the argument leaves the equality question open. [Evaluations](examples.txt)

## Exclusion at small support

For $m\ge1$ there are $D=2^m-m-1$ nonsingleton block types. Their multiplicities determine all singleton multiplicities and each is at most $\log_2 k$. Hence $f(k)\le(1+\log_2 k)^D$. For an elementary primorial bound take $X=4^i$. Each integer up to $X$ is uniquely the product of a square and a squarefree kernel. There are at most $\sqrt X$ choices of square and at most $2^{\pi(X)}$ choices of kernel. Thus $2^i\le2^{\pi(X)}$, so $p_i\le4^i$ and $\log_2 P_r\le r(r+1)$.

This gives a polynomial upper bound for fixed $m$, whereas $B_r\ge2^{r-2}$ for $r\ge2$ by the two-anchor construction above. For $m\le3$, $D\le4$. At $r=20$, $(1+r(r+1))^4<B_r$. At each later step this polynomial increases by a factor at most $(1+2/r)^4<9$, while the Bell ratio exceeds 9 and increases. This excludes $m\le3$ for $r\ge20$. The full finite check below covers earlier indices.

The same bound gives a growing lower limit on support. For $r\ge21$ and $2^m\le r/8$, the upper bound is at most $(3r^2)^{r/8}$. Taking $M=\lfloor r/2\rfloor$ anchors gives $B_r\ge(r/3)^{r/2}$. Since $3r^2<(r/3)^4$ in this range, equality is impossible.

## Exact computation and adversarial review

The following rows are extracted from the complete run. “Below” counts canonical integers strictly smaller than the primorial, including 1. The last two columns compare their factorization counts with the target.

| $r$ | $B_r$ | Below | Equal | Greater |
|---:|---:|---:|---:|---:|
| 11 | 678570 | 3326 | 0 | 34 |
| 12 | 4213597 | 6019 | 0 | 78 |
| 13 | 27644437 | 10623 | 0 | 158 |
| 16 | 10480142147 | 51147 | 0 | 953 |
| 20 | 51724158235372 | 340885 | 0 | 8113 |

**Euler product.** The first program recursively chooses each positive exponent up to the preceding exponent and stops a branch once its product exceeds the bound. Prefixes themselves are emitted. For any distinguished coordinate $i$ with exponent $h>0$, logarithmically differentiating the product for $F$ gives
$$
 h f(e)=\sum_{S\ni i}\ \sum_{1\le j\le\min_{t\in S} e_t} f(e-j\mathbf1_S).
$$
Indeed $x_i\partial_i\log F=\sum_{S\ni i}\sum_{j\ge1}x_S^j$. Multiplication by $F$ and coefficient extraction give the formula. The program chooses a smallest exponent and keeps the multiplicity of every subset even when residual signatures coincide. It checks exact division. Bell targets are generated by choosing the complement of the block of a distinguished element in a partition of $r+1$ labels. [Program](check.py) · [Output](results.txt)

**Independent orbit count.** The second program enumerates products of primorials in nonincreasing index order. Uniqueness follows because the number of copies of $P_i$ is $e_i-e_{i+1}$, taking the final missing exponent as zero. To count, distinguish a color of multiplicity $h$. Its $h$ blocks can be put in numbered slots, each containing an arbitrary subset of the other colors. Keep all blocks without this color as an ordinary residual factorization. Forgetting the slot numbers gives exactly the orbits under slot permutations. For a permutation with cycle lengths $j_1,\ldots,j_t$, each other color must select a union of cycles. Its ways to occupy $u$ slots are the coefficient of $z^u$ in $\prod_i(1+z^{j_i})$. Choose these unions independently across colors and multiply by the count for the residual exponents. Averaging over permutations gives the orbit count, since in each orbit the sum of stabilizer sizes equals $h!$. For a type with $n_j$ cycles of length $j$, its multiplicity is $h!/\prod_j(j^{n_j}n_j!)$ by ordering symbols and quotienting by cycle rotations and equal-length cycle reorderings.

For two colors only the count of mixed pairs is free, from zero to the smaller exponent. For three exponents $c\le b\le a$, fix the triple count $t$ and the two pair counts $x,y$ incident with the least frequent color. The constraints are $0\le t\le c$ and $x+y\le c-t$ with $x,y\ge0$. The remaining pair count has $1+\min(a-t-x,b-t-y)$ choices and all singleton counts are forced. These formulas supply independent base cases. Bell targets come from the Stirling recurrence, which either puts the new element alone or joins one of the existing blocks. [Program](audit.py) · [Output](audit.txt)

**Checks against possible failure modes.** Both programs include the primorial in the counted data, check its count separately, and exclude it from the equality test. They agree on the table for every index and on the SHA-256 of all sorted lines of the form `integer count`, including the upper endpoint. Thus a discrepancy in an individual count would also have to evade the digest. A third computation takes every integer up to $P_7$ and uses squarefree-factor coin change in increasing factor order. Within a factor pass, ascending multiples permit arbitrarily many copies of that factor. It finds that 360360 already has 980 factorizations, exceeding $B_7=877$ below $P_7=510510$. This tests the strict endpoint and the failure of an upper-bound-only argument without any signature compression. [Program](examples.py) · [Output](examples.txt)

In reviewing the proof, the orbit division is a lower bound because stabilizers can be nontrivial. It is used only with a positive numerator. The balancing proof fixes the *sum* of multiplicities of the two one-color extensions, so it counts repeated indistinguishable blocks once per division. The finite deficit certificate compares the decorated-block formula with block deletion and checks coverage in both directions. The conclusion still permits a witness with intermediate support, total multiplicity greater than $r$, and canonical value below $P_r$.

## Reproduction

From this directory run the following commands with Python 3.10 or later. The mathematics scripts use only the standard library, integer arithmetic and default-enabled assertions. The two full checks can be run separately.

```sh
python3 check.py 20 > /tmp/a402360-check.txt
python3 audit.py 20 > /tmp/a402360-audit.txt
diff -u results.txt /tmp/a402360-check.txt
diff -u /tmp/a402360-check.txt /tmp/a402360-audit.txt
python3 deficits.py | diff -u deficits.txt -
python3 examples.py | diff -u examples.txt -
```

For the time-sensitive search endpoints, run `python3 search.py` and compare with the dated [search output](search.txt). The arXiv query passed to the literature-search-arXiv utility was `all:"A402360" OR (all:"squarefree factorizations" AND all:"primorial")`, with `--max_results 5`. The direct checks and keyword searches establish only that no earlier resolution was located.
