# Proposed edit to OEIS A193574

Edit at https://oeis.org/edit?seq=A193574 (logged in). Change only COMMENTS and LINKS. Each block below is one line (no line breaks inside).

## 1. COMMENTS: add one line at the end

Add it after the last existing line, David A. Corneth's comment ending "... or a perfect square <= 121. - _David A. Corneth_, May 10 2017". Do not modify Hoft's signed block.

```
Conjecture (4) above is true: if a(n) > n then a(n) = sigma(n). Consequently a(n) > n if and only if sigma(n) is prime, i.e., if and only if n = 2 or n = p^(2k) with p prime, 2k+1 prime and sigma(p^(2k)) prime. See Martinez Jaime link for a proof. - _Marcos Martinez Jaime_, Dec 12 2026
```

## 2. LINKS: add one line after the existing b-file line

The existing line is: `Reinhard Zumkeller, <a href="/A193574/b193574.txt">Table of n, a(n) for n = 2..10000</a>`.

```
Marcos Martinez Jaime, <a href="https://github.com/martinezmarcos/open-conjectures/blob/main/results/oeis-a193574-sigma-divisor/paper/sigma-divisor-en.pdf">On the smallest divisor of sigma(n) that does not divide n</a>, preprint, 2026.
```

## 3. Reason for change (box at the bottom)

```
Proof of Hoft's conjecture (4): a(n) > n implies a(n) = sigma(n). Elementary proof: a(n) = p is then prime; p divides sigma(q^e) for some prime power q^e exactly dividing n, and sigma(q^e) < 2*q^e, so n = q^e; then sigma(n) < 2n < 2p gives sigma(n) = p. Consequently a(n) > n iff sigma(n) is prime iff n = 2 or n = p^(2k) with 2k+1 prime and sigma(p^(2k)) prime. Checked numerically for n <= 10^8 by two independent programs. Editors may prefer to change "Conjecture:" in comment (4) to point to the proof; I left the signed comment untouched.
```
