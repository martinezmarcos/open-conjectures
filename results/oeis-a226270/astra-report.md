STATUS: PROVED — Bala’s recurrence, both continued fractions and the A000698 identity for A226270, with a convolution formula for every active-family size.

## Ideas considered

**(c) Direct insertion.** This looked most promising for establishing the meaning of the table. The obstacle was that a fixed family admits fewer exits than its size. Counting predecessors for a prescribed *final* coloring resolves that discrepancy.

**(c) Partial matchings.** This looked most promising for the convolution. The double factorial suggests pairing labels, but complete matchings lose the active labels. Keeping the unpaired labels and cutting at a low height gives a candidate denominator independent of the final size.

**(c) Continued fractions.** First returns naturally give weights increasing by one. They do not immediately explain Bala’s alternating weights. A change of series via rising factorials looked more promising for that part.

**(c) Forest substitution.** Expanding the buds into arbitrary child nodes might recover a series for all permutations. A naive product fails because a bud and its child share two labels and the remaining labels interleave. I did not pursue a full substitution formula once the local construction sufficed.

**(c) Logarithmic differentiation.** Xu and Yang’s normalization suggested checking a logarithmic derivative. It gives an efficient algebraic test, but by itself gives no interpretation of a bud.

## 1. Status and literature audit

**(a)** The proof below is self-contained. The key result is
\[
 \boxed{\displaystyle
 P_k(x)=\frac{\sum_{n\ge0}\frac{(2n+k)!}{2^n n!\,k!}x^n}
                  {\sum_{n\ge0}(2n+1)!!\,x^n}}\qquad(k\ge2),
\]
where one fixes **any one** positive split of the \(k\) active labels into red and blue counts. In particular \(P_3=A\). Summing over all splits would multiply the answer by \(k-1\).

**(d) Scope of the search (12 December 2026).** The following are source observations and search limits. I found no explicit prior proof of Bala’s statements in the material reviewed. This is a bounded search, with no claim of priority.

* [A226270](https://oeis.org/A226270), entry and revision history [1–10](https://oeis.org/history?seq=A226270), [11–20](https://oeis.org/history?seq=A226270&start=10), [21–24](https://oeis.org/history?seq=A226270&start=20). Revision 2 supplies the data, 8 the recurrence, 11 the fractions and consequence, 20 the Xu–Yang link. I checked the names, offsets and terms of [A226297](https://oeis.org/A226297), [A226298](https://oeis.org/A226298), [A226299](https://oeis.org/A226299), and the statements and relevant formulas of [A000698](https://oeis.org/A000698) and [A167872](https://oeis.org/A167872).
* A. Ocneanu, [*On the inner structure of a permutation*](https://arxiv.org/pdf/1304.1263), full text, including the appendix captions and references, using extracted PDF text. I did not reconstruct every graphic. The essential prior work is the inductive definition on pp. 26–27, Theorem 7.4, §§8, 10, 11–11.1 and the table on p. 38. The path correspondence is Ocneanu’s. Section 11.2 already states the size-two generating function in terms of the double-factorial series and discusses a bivariate series. Thus much of the structure predates Bala. I rederive the needed facts without assuming the differential equation printed there.
* J. Xu and D. Yang, [*Galilean symmetry of the KdV hierarchy*](https://arxiv.org/pdf/2403.04631#page=5), pp. 5–6, especially Proposition 2 and (28). They define the coefficients in an exponential identity for the NBI class and observe the first five normalized numbers coincide with the OEIS data. Their observation supplies no permutation enumeration. Section 5 below proves the all-orders match with a sign correction to their normalization.
* I screened [arXiv author results](https://arxiv.org/search/?query=Ocneanu&searchtype=author) and [A226270](https://arxiv.org/search/?query=A226270&searchtype=all) at title/result level. I checked the [OpenAlex citing works](https://api.openalex.org/works?filter=cites:W1530324394&select=title,doi) at title and PDF citation-context level. The relevant passages in [2202.11808, p. 23](https://arxiv.org/pdf/2202.11808#page=23), [1810.02255, p. 3](https://arxiv.org/pdf/1810.02255#page=3), [2005.12305, Theorem 2.8](https://arxiv.org/pdf/2005.12305#page=5) and [1710.09507, p. 1](https://arxiv.org/pdf/1710.09507) concern hypersimplicial objects or Eulerian enumeration. I also screened Ocneanu mentions and references in [1709.03686](https://arxiv.org/pdf/1709.03686), [1810.03246](https://arxiv.org/pdf/1810.03246) and [1611.06640](https://arxiv.org/pdf/1611.06640) on permutohedra, blades and plates.
* [Google Scholar for A226270](https://scholar.google.com/scholar?q=%22A226270%22) and [the exact title phrase](https://scholar.google.com/scholar?q=%22On+the+inner+structure+of+a+permutation%22) returned HTTP 403. OpenAlex and ordinary web searches for the title and “A226270 Ocneanu conjecture Bala” served as fallbacks. GitHub public [repository](https://github.com/search?q=A226270&type=repositories), [issue](https://github.com/search?q=A226270&type=issues), [commit](https://github.com/search?q=%22A226270%22&type=commits) and [Ocneanu permutations](https://github.com/search?q=%22Ocneanu%22+%22permutations%22&type=repositories) searches yielded no proof. Signed-out [code search](https://github.com/search?q=A226270&type=code) did not provide usable coverage.

## 2. The objects

**(a) Definitions and convention.** Use words of distinct labels, with standardization replacing labels by their increasing ranks. A nonsingleton family is a word
\[
 r_1\cdots r_p b_q\cdots b_1,\qquad
 b_1<\cdots<b_q<r_1<\cdots<r_p,\quad p,q\ge1 .
\]
The peak ends the red segment. The blue segment follows it. Colors are determined by the family word. A singleton is allowed separately in the forest.

**(a) Canonical forest.** Read a permutation through its cutoffs, obtained by erasing labels above the cutoff. At each step insert the new maximum in its actual place. An append starts a singleton tree. Otherwise its immediate right neighbor, the *friend*, belongs to exactly one current family. Test insertion immediately before the friend in that family’s own subword, ignoring children. A singleton grows to a descending pair. If the test yields a family, update it. Otherwise remove the friend from that family and enclose the new maximum and friend together as a child in their place. This is deterministic. Appending creates a new right-to-left minimum, while inserting a larger label before an existing one preserves all old right-to-left minima and creates none. Thus the outer blocks end at those minima. Each child starts with its two smallest labels, since additions are larger. Retaining only these two labels of each immediate child and the node’s own surviving labels, then standardizing, gives the primitive word of a nonsingleton node. Indeed, deleting subsequent child activity leaves exactly the insertions made in that node, in order.

**(a) Recursive test used here (Ocneanu, pp. 26–27).** Start at \(21\), both labels active. At length \(t\), insert \(t+1\) in the full word immediately before any *active* label \(m\). If insertion before \(m\) in the active subword gives a family, activate \(t+1\). Otherwise freeze the adjacent descending pair \((t+1,m)\) as a **bud**, deactivating \(m\). No later insertion may use either member of a bud as friend. Each bud therefore remains adjacent and all buds are disjoint. Conversely these steps can all be realized in the forest by leaving the children undeveloped. A primitive has length \(2n+k\) for \(n\) buds and \(k\) surviving active labels. Its history is unique since deleting the largest label recovers the previous word and the deleted label’s right neighbor identifies the choice. The base word fixes the entire sequence of active sets by forward replay.

**(a) Local test.** Growth occurs precisely before the largest blue or before the sole red when there is just one red. The former adds a red. The latter makes the old red the largest blue. Before a lower blue there would be a rise after a descent. Before a red with a later red there would also be a rise after a descent. Before the last of several reds the new first blue would exceed the preceding smaller reds. These exhaust the failures. Thus an exit removes either a nonmaximal blue or one of several reds, preserving both colors and the family condition.

**(a) Worked examples.** Fix one red and two blues. With no buds the only word is \(321\). The alternative split gives \(231\). With one bud the seven words for the chosen split, marking the bud, are
\[
 43(52)1,\quad432(51),\quad(53)421,\quad
 3(54)21,\quad532(41),\quad(42)531,\quad52(43)1 .
\]

For instance \(21\to231\to(42)31\to(42)531\). To see completeness and count two buds, write \(U\) for growth and \(D\) for budding after the initial \(21\). For a fixed final split each \(D\) from size \(h\) contributes \(h\) choices in reverse and each \(U\) contributes one, as proved in §5. The size never falls below two. For one bud \(UDU,UUD\) contribute \(3+4\). For two buds the exhaustive list is

| Steps | Sizes before the two exits | Count |
|---|---|---:|
| \(UDUDU\) | \(3,3\) | 9 |
| \(UDUUD\) | \(3,4\) | 12 |
| \(UUDDU\) | \(4,3\) | 12 |
| \(UUDUD\) | \(4,4\) | 16 |
| \(UUUDD\) | \(5,4\) | 20 |

The sum is \(69\). A legal \(UDUDU\) history is
\[
 21\to231\to(42)31\to(42)351\to(42)3(65)1\to(42)73(65)1 .
\]
Here the active family ends at \(731\).

## 3. Formal equivalences

**(a) Framework.** Work over \(\mathbb Q[[x]]\). Let \(d_n=(2n-1)!!\), \(d_0=1\), and put
\[
 D=\sum_{n\ge0}d_nx^n,\quad E=(D-1)/x,\quad F=1+2xA,\qquad
 E_r=\sum_{n\ge0}\prod_{i=0}^{n-1}(r+2i)x^n .
\]
Thus \(D=E_1,\ E=E_3\) and \(E_r=1+rxE_{r+2}\). Every infinite fraction here denotes its coefficientwise limit. Replacing any unit tail with constant term one by another such tail gains at least one order of agreement at every enclosing level, because its dependence on the tail carries a factor \(x\). This proves existence by truncation and uniqueness of the recursions used below. Divisions by \(x\) cancel known zero coefficients.

**(a) (1) \(\Longleftrightarrow F=E_5/E_3\).** Including the constant term, Bala’s recurrence is precisely
\[
 3AE=E',\qquad [x^n]E'=(n+1)d_{n+2}.
\]
The coefficient relation \(d_{n+2}=(2n+3)d_{n+1}\) yields
\[
 2x^2 E'= E-1-3xE .
\]
Consequently the recurrence is equivalent to
\[
 3xEF=E-1,\qquad F=\frac{E_5}{E_3}.
\]
All operations reverse, and the constant coefficient of \(3AE=E'\) forces \(a(0)=1\).

**(a) (3) \(\Longleftrightarrow F=E_5/E_3\).** Subtract the two identities for \(E_r\) and \(E_{r+2}\) to obtain
\[
 E_r=(1+rx)E_{r+2}-(r+2)xE_{r+4}.
\]
Hence \(R_r=E_{r+2}/E_r\) satisfies
\[
 R_r=\frac1{1+rx-(r+2)xR_{r+2}} .
\]
Starting at \(r=3\) gives precisely (3). Its partial numerators are linear in \(x\), so the usual quadratic-numerator Jacobi contraction should not simply be identified with the displayed fraction.

**(a) (2) \(\Longleftrightarrow F=E_5/E_3\).** Write \((u)_j=\prod_{i=0}^{j-1}(u+i)\) and
\[
 H(a,b)=\sum_{j\ge0}\frac{(a)_j(b)_j}{j!}(2x)^j.
\]
Since \((b+1)_j-(b)_j=j(b+1)_{j-1}\) for \(j\ge1\),
\[
 H(a,b+1)-H(a,b)=2ax H(a+1,b+1).
\]
Symmetry now gives
\[
 Q(a,b)=\frac{H(a,b+1)}{H(a,b)}
       =\frac1{1-2axQ(b+1,a)} .
\]
As \(H(1,b)=E_{2b}\), the required ratio is \(Q(1,3/2)\). Two iterations increase both parameters by one, giving the successive pairs of weights \(2+2j,5+2j\) for \(j\ge0\). This proves (2) and the reverse implication by uniqueness.

**(a) Contraction check.** For an S-fraction with successive tails \(S_i=(1-c_ixS_{i+1})^{-1}\), put \(V_i=S_iS_{i+1}\). Then
\[
 S_1^{-1}=1-c_1x-c_1c_2x^2V_2,\qquad
 V_i^{-1}=1-(c_i+c_{i+1})x-c_{i+1}c_{i+2}x^2V_{i+2}.
\]
Indeed \(S_i=1+c_ixV_i\) and \(V_i^{-1}=S_{i+1}^{-1}-c_ix\). Thus (2) has ordinary Jacobi diagonal \(2,9,13,\ldots\) and quadratic weights \(10,28,\ldots\). The two ratio proofs above justify the change to Bala’s linear-numerator form.

**(a) (4) \(\Longleftrightarrow F=E_5/E_3\).** Perfect matchings of \(2n\) ordered points are counted by \(d_n\), by choosing the partner of the first point and recursing. Cut a nonempty matching at its first nonempty closed prefix, meaning no edge leaves that prefix. Its initial component is indecomposable and the remainder arbitrary. With the empty term included in the indecomposable series \(C\), this gives \(D=1+(C-1)D\), the defining recurrence of A000698. Therefore
\[
 C=2-D^{-1}=1+xE/D.
\]
Statement (4) is equivalent to
\[
 D/E=1-2x-6x^2A=1+x-3xF .
\]
Since \(D=1+xE\), this is exactly \(3xEF=E-1\). This completes both directions of every equivalence independently of the permutation model.

## 4. Enumeration and validation

**(a) Algorithm.** [enumerate.cjs](verification/enumerate.cjs) first visits each permissible insertion history individually. The friend array determines the entire word. The algorithm stores the active subword at each depth and tests the defining inequalities after trial insertion, without using the path weights or the conjectured coefficients. A failed trial removes the old friend. With \(b\) buds already made, at most \(5-b\) further deletions are available, so sizes above \(6+5-b\) cannot lead to the validation region. Length 16 is its maximum. By uniqueness of histories this counts each word once. The table assertions run before continuation.

**(a) Extension method.** The second part aggregates histories by length \(t\) and color counts \((p,q)\), starting at \((1,1)\) at length two. By the local test the successor multiplicities are
\[
\begin{array}{c|c|c}
\text{target}&\text{condition}&\text{multiplicity}\\\hline
(p+1,q)&\text{always}&1\\
(1,q+1)&p=1&1\\
(p-1,q)&p>1&p\\
(p,q-1)&q>1&q-1
\end{array}
\]
Here \(b=(t-p-q)/2\), so the same pruning argument works with budget 100. The state key \(1000p+q\) is injective in the length range through 206. This computation uses integer arithmetic and does not assume uniformity across splits. It saves the one-red rows and compares their convolutions independently with the factorial formula.

**(d) Reproduction and output.** From the computational directory run the following with Node.js (tested with v22.24.0). The program also writes [rows.csv](verification/rows.csv), the full output for \(2\le k\le6,\ 0\le n\le100\). The [console transcript](verification/output.txt) includes the seven one-bud words and each individual split.

~~~powershell
node enumerate.cjs | Set-Content -Encoding ascii output.txt
~~~

**(d)** Brute force for \(0\le n\le5\), every \(1\le p<k\), gave the following common row per split. Each equals the corresponding row on Ocneanu p. 38.

| \(k\) | OEIS | \(n=0,1,2,3,4,5\) |
|---:|---|---|
|2|A167872|1, 3, 21, 207, 2529, 36243|
|3|A226270|1, 7, 69, 843, 12081, 197127|
|4|A226297|1, 12, 159, 2388, 40221, 751032|
|5|A226298|1, 18, 309, 5628, 110781, 2361222|
|6|A226299|1, 25, 540, 11760, 268365, 6495345|

**(d)** Continued rows for \(6\le n\le10\) follow. All five predictions for \(k=3\) agree. The program checks the general convolution for \(k=2,\ldots,6\) and the specialized recurrence for \(k=3\) at every \(n=0,\ldots,100\), including the initial value.

| \(k\) | 6 | 7 | 8 | 9 | 10 |
|---:|---:|---:|---:|---:|---:|
|2|591381|10786527|217179009|4782674403|114370025301|
|3|3595509|72393003|1594224801|38123341767|984142175589|
|4|15401619|344261448|8335166841|217443037572|6083924667399|
|5|54373689|1348188408|35863939161|1019956498362|30907878467229|
|6|167321160|4588128720|133752243465|4137325633305|135503794317060|

## 5. Main results

### 5.1. The matching correspondence

**(a) Lemma (Ocneanu’s pairing construction, proved here).** Fix \(k\ge2\) and \(1\le p<k\). Primitive words with \(n\) buds and \(p\) red, \(k-p\) blue active labels are in bijection with partial matchings on \([2n+k]\) with \(n\) edges satisfying the following condition. Scan the vertices in increasing order. A left endpoint or unmatched vertex opens a label and a right endpoint closes its partner. After every prefix of length at least two, the number of open labels is at least two.

**Proof.** Pair the two values in each bud. In the forward construction open labels are precisely the currently active values. The first two labels open, each growth opens another and each bud closes its friend. The local test ensures the height bound.

Conversely the matching determines the open sets at every cutoff. At the last cutoff order the open values, color the largest \(p\) red and arrange the resulting family. Work backwards from the largest label \(t\) down to 3. We need only reconstruct the successive active families and record the friends. At a given step call the current counts \(r,s\).

* If \(t\) opened, it is the largest current red. For \(r>1\) delete it and record the highest blue as friend. For \(r=1\) delete it and turn the largest blue into the unique red, recording that label as friend. In this case \(s\ge2\) because the preceding height is at least two. These are exactly the two possible inverses of growth, distinguished by the current red count.
* If \(t\) closed \(m\), restore \(m\) to the active set. If \(m\) is below the current highest blue, restore it as a blue. Otherwise restore it as a red. In the first case it is a lower blue and in the second there are at least two reds. Thus it is an exit in either case. This color is forced since an exit never removes the highest blue and never changes surviving colors. Record \(m\) as friend.

This reaches \(21\) because the open set at time two is \(\{1,2\}\). Replay the recorded insertions in increasing order in the full word. At each step the friend is active and the local test realizes exactly the recorded update. Each trial was forced in reverse, proving bijectivity. \(\square\)

**(a) Path interpretation.** For a fixed opening and closing pattern, a close at height \(h\) may choose any of the \(h\) open values. These choices leave the same future heights, giving the product of the pre-close heights. In reverse, a close leading to \(r\) reds and \(s\) blues permits \(s\) ranks for a restored lower blue and \(r+1\) ranks for a restored red, totaling \(r+s+1=h\). This also explains why simply assigning \(h\) exits to one given family would be wrong. The matching class is independent of \(p\), proving independence of the final split. Denote its counts by \(P_{k,n}\) and its series by \(P_k\).

### 5.2. The general convolution

**(a) Theorem.** For every \(k\ge2\) and \(n\ge0\),
\[
 \sum_{j=0}^n d_{n-j+1}P_{k,j}
 =\frac{(2n+k)!}{2^n n!\,k!}.
\]

**Proof.** Without the height restriction, choose \(k\) unmatched points and match the rest. This gives \(\binom{2n+k}{k}d_n\), the right side. Encode such a matching as steps of height \(+1,-1\), starting at zero, with each down step decorated by the increasing rank of the open label it closes. The encoding is reversible by keeping the ordered list of open labels. In particular up steps carry no advance decision about whether their labels will eventually close.

The final height is \(k\ge2\). Cut just after the **last visit to height one**. The prefix ends at height one, and is an unrestricted partial matching with one unmatched label when viewed alone. With \(i\) closes it has \(2i+1\) vertices and \((2i+1)d_i=d_{i+1}\) possibilities. The suffix starts at height one, steps up and thereafter stays at least two. Prepend one artificial opening from zero to one, retaining all decorations. This is exactly a matching in the lemma with \(n-i\) closes and final height \(k\).

Conversely remove the artificial first opening and join the suffix to any such prefix. Use the sole open label of the prefix in place of the artificial label. It precedes every new label, so every rank is preserved, even when an edge crosses the cut. The join is necessarily the last visit to height one. Thus the two factors are independent and the cut is unique. Summing over \(i\) proves the theorem. \(\square\)

**(a) Corollary.** Dividing by \(E\) proves the formula in §1 and gives a triangular recurrence for every companion row. At \(k=3\),
\[
 \frac{(2n+3)!}{2^n n!\,3!}=\frac{n+1}{3}(2n+3)!! .
\]
Since \(d_1=1\), isolating \(P_{3,n}\) gives precisely (1), including \(P_{3,0}=1\). Section 3 proves (2), (3) and (4).

### 5.3. The two related sequences and the NBI coefficients

**(a) Excursions.** Let \(T_h\) count rank-decorated excursions starting and ending at height \(h\), never below \(h\), with \(x\) per close. Splitting a nonempty excursion at its first return gives
\[
 T_h=1+(h+1)xT_{h+1}T_h,\qquad
 T_h=\frac1{1-(h+1)xT_{h+1}}.
\]
The first step opens, the interior is an excursion at \(h+1\), the returning close has \(h+1\) ranks and the remainder is an excursion at \(h\). Thus \(T_0=D\) and \(C=1+xT_1\). The lemma gives \(P_2=T_2\), the S-fraction beginning \(3,4,5,\ldots\) of A167872. More generally,
\[
 P_k=T_2T_3\cdots T_k .
\]
Indeed, after the first two openings, split at the last departures from levels \(2,\ldots,k-1\). Before each such departure the segment since arrival is an excursion at that level, and the final segment is an excursion at \(k\). Conversely these excursions joined by up steps have precisely those last departures. In particular \(P_2=1+3xP_3\), so \(C=1+x/(1-2x-6x^2P_3)\) directly. This interpretation uses indecomposability under concatenation only.

**(a) Logarithmic derivative.** Define \(s_j\) as in Xu–Yang (28) by
\[
 \exp\!\left(-\sum_{j\ge1}s_jz^j\right)=E(-z).
\]
Taking the formal logarithm after \(z=-x\), then differentiating and using §3, gives
\[
 P_{3,j-1}=\frac{(-1)^{j+1}j s_j}{3}\qquad(j\ge1).
\]
For clarity, (28) gives \(s_1=3\), so the expression with \((-1)^j\) printed on p. 6 has the opposite sign under that definition. The displayed formula here follows from (28) and yields the positive terms.

## 6. Self-check and interpretation limits

**(a) A counterexample to a tempting reading.** The static wording on pp. 34–35 can be read as testing each cutoff only for a family after deleting buds and a nonfamily after retaining any nonempty subset of complete buds. Under this reading consider \(25(43)1\). The cutoffs through three are \(1,21,231\). At four and five, deleting the bud gives \(21,251\), both families. Keeping it gives \(2431,25431\), both nonfamilies since a blue would exceed the first red. Yet the last insertion was immediately before the frozen \(4\). This violates the explicit recursion on pp. 26–27 and the construction on p. 35. The example shows why the friend test is essential. The theorem concerns the recursive objects of Theorem 7.4 and the table, without assuming that a weaker standalone cutoff test is equivalent.

**(a) Two further checks.** At zero buds, allowing all positive color splits gives \(k-1\) distinct families, so that reading already fails the initial term for \(k=3\). At the matching cut the prefix’s unique open label need not survive. For instance the matching on five labels with sole edge \(\{1,4\}\) has heights \(1,2,3,2,3\). Its last visit to one is at vertex one, whose label closes at four. The rank-based gluing in §5.2 handles this case, whereas insisting on disjoint matching components at the cut would discard it.

**(d) Independent finite check.** The brute-force stage tests actual subwords and uses neither the matching lemma nor the final convolution. The second stage uses only the forward color transitions until its final comparisons. Their agreement on the full validation rectangle is recorded in [output.txt](verification/output.txt). The proof of the infinite identities does not rely on these checks.
