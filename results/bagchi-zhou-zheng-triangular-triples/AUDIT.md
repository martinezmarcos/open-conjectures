# Scope and audit

**Source.** The conjecture appears in [Bagchi–Zhou-Zheng, arXiv:2608.27697v1 (27 Aug 2026)](https://arxiv.org/abs/2608.27697), in the abstract and in §2 after Theorem 6. It states that the family generated from $S$ by the map $L$ contains all triangular D(1) triples. The authors themselves write that "it is not obvious that all triangular D(1) triples are obtained from the algorithm."

**Status check (27 Nov 2026).** We searched arXiv, the web and Dujella's Diophantine m-tuples reference list. We found no proof or refutation. The MATHSOLVE project (grandchallenge/MATHSOLVE, FIGURATE work packages) lists triple completeness as unproved. Radić ([arXiv:2609.28018](https://arxiv.org/abs/2609.28018)) classifies triangular $D(u^2)$-triples whose smallest element is $T_{4u-1}$ or $T_{4u}$ by adjoining $8u^2$. For $u=1$ this is the special case of smallest index 3 or 4 of the result here. He–Togbé ([arXiv:2610.18912](https://arxiv.org/abs/2610.18912)) is a preprint and has not been peer reviewed.

**What was checked.**
- The equivalence proof. It uses the standard identities $ad_\pm+1=(at\pm rs)^2$ and $0\le d_-\lt c\lt d_+$, and the symmetry of the regularity equation.
- The identification of $L$ with the Vieta involution $d_+\leftrightarrow d_-$. This was checked algebraically and numerically in all 873 (triple, position) cases with indices up to $2\cdot10^5$.
- The case list in Corollary 2. It relies on [HT, Table 1] as a summary of the cited theorems. The primary papers were not re-read.

**What is not claimed.** No full proof, no refutation, no Lean formalization, no external review and no absolute priority claim. The finiteness corollary is only as strong as He–Togbé's preprint.

Work by [martinezmarcos](https://github.com/martinezmarcos) with Claude (Anthropic).
