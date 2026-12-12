# Proposed OEIS edits (A226270, A226297, A226298, A226299, A167872)

How to submit: log in at oeis.org and open https://oeis.org/edit?seq=AXXXXXX for each sequence. Each sequence is a separate edit. Start with A226270, which is the main one.

The lines below use the internal format (`%S`, `%C`, `%H`, `%F`, `%K`). In the web editor, each block goes in the matching field: Data, Comments, Links, Formula or Keywords. Do not change other contributors' signed lines; these edits only add lines, extend Data and drop the keyword "more".

All new terms satisfy the proved formula and were checked by two independent programs (see `verification/`). The b-files `verification/b226270.txt` and `b226297.txt`–`b226299.txt` (n = 0..100) can be uploaded separately if the editors want them; that is optional.


---

## A226270 (k = 3)

### Data (%S): replace the whole field with (n = 0..18)

```
1,7,69,843,12081,197127,3595509,72393003,1594224801,38123341767,984142175589,27288125196363,809174445719121,25561226788731207,857203236793650069,30421790283050468523,1139318949296316299841,44909169710810124621447,1858744245500849845750149
```

### Comments (%C): add

```
%C A226270 The conjectures of _Peter Bala_ in the Formula section (the recurrence, both continued fractions and the relation with A000698) are true. More generally, if P(k,n) is the number of primitive permutations with n buds and k red or blue elements (k = 2..6 give A167872, this sequence, A226297, A226298, A226299), then Sum_{j=0..n} (2*n-2*j+1)!!*P(k,j) = (2*n+k)!/(2^n*n!*k!), and P(k,n) does not depend on which split of the k elements into red and blue is fixed. See the Martinez Jaime link. - _Marcos Martinez Jaime_, Dec 12 2026
```

### Links (%H): add

```
%H A226270 Marcos Martinez Jaime, <a href="https://github.com/martinezmarcos/open-conjectures/blob/main/results/oeis-a226270/paper/primitive-permutations-en.pdf">Counting Ocneanu's primitive permutations: proof of Bala's conjectures for OEIS A226270</a>, preprint, 2026.
```

### Formula (%F): add (after Bala's lines)

```
%F A226270 Sum_{j=0..n} A001147(n-j+1)*a(j) = (2*n+3)!/(6*2^n*n!) = binomial(2*n+3,3)*A001147(n). - _Marcos Martinez Jaime_, Dec 12 2026
%F A226270 G.f.: (Sum_{n>=0} binomial(2*n+3,3)*A001147(n)*x^n) / (Sum_{n>=0} A001147(n+1)*x^n). - _Marcos Martinez Jaime_, Dec 12 2026
%F A226270 a(n) = A167872(n+1)/3. - _Marcos Martinez Jaime_, Dec 12 2026
```

### Keywords (%K): change `nonn,more` to

```
nonn
```

### Reason for change (paste in the editor)

```
Proof of Bala's conjectures (recurrence, both continued fractions, relation with A000698). Main theorem: Sum_{j=0..n} (2n-2j+1)!! P(k,j) = (2n+k)!/(2^n n! k!) for the number P(k,n) of primitive permutations with n buds and k active elements, for every k >= 2; for k = 3 this is exactly Bala's recurrence, and the continued fractions and the A000698 identity follow by formal power series algebra. The proof reduces Ocneanu's recursive definition to weighted lattice paths staying at height >= 2 and compares them with partial matchings by a last-passage decomposition. Two independent brute-force enumerations of Ocneanu's definition reproduce all six known terms (and all known terms of A167872, A226297-A226299, for every red/blue split). Data extended using the proved formula; preprint and code linked.
```

---

## A226297 (k = 4)

### Data (%S): replace the whole field with (n = 0..18)

```
1,12,159,2388,40221,751032,15401619,344261448,8335166841,217443037572,6083924667399,181827517532508,5783425862893461,195129889106864112,6962545143167379579,262013394611791223568,10372803215730293930481,431004184092104867971452,18756656196238427190805359
```

### Comments (%C): add

```
%C A226297 The number does not depend on which split of the 4 elements into red and blue is fixed. See the Martinez Jaime link. - _Marcos Martinez Jaime_, Dec 12 2026
```

### Links (%H): add

```
%H A226297 Marcos Martinez Jaime, <a href="https://github.com/martinezmarcos/open-conjectures/blob/main/results/oeis-a226270/paper/primitive-permutations-en.pdf">Counting Ocneanu's primitive permutations: proof of Bala's conjectures for OEIS A226270</a>, preprint, 2026.
```

### Formula (%F): add

```
%F A226297 Sum_{j=0..n} A001147(n-j+1)*a(j) = (2*n+4)!/(24*2^n*n!) = binomial(2*n+4,4)*A001147(n). - _Marcos Martinez Jaime_, Dec 12 2026
%F A226297 G.f.: (Sum_{n>=0} binomial(2*n+4,4)*A001147(n)*x^n) / (Sum_{n>=0} A001147(n+1)*x^n). - _Marcos Martinez Jaime_, Dec 12 2026
```

### Keywords (%K): change `nonn,more` to

```
nonn
```

### Reason for change (paste in the editor)

```
Proved formula Sum_{j=0..n} (2n-2j+1)!! a(j) = (2n+4)!/(2^n n! 4!), the case k = 4 of a general theorem proved together with Bala's conjectures for A226270 (see link). Two independent brute-force enumerations of Ocneanu's definition reproduce all known terms for every red/blue split. Data extended using the proved formula.
```

---

## A226298 (k = 5)

### Data (%S): replace the whole field with (n = 0..17)

```
1,18,309,5628,110781,2361222,54373689,1348188408,35863939161,1019956498362,30907878467229,994850283434868,33913732463626581,1221068381274745902,46318320865748151009,1846696853286795526128,77219002876258948670001,3379582390147515469011042
```

### Comments (%C): add

```
%C A226298 The number does not depend on which split of the 5 elements into red and blue is fixed. See the Martinez Jaime link. - _Marcos Martinez Jaime_, Dec 12 2026
```

### Links (%H): add

```
%H A226298 Marcos Martinez Jaime, <a href="https://github.com/martinezmarcos/open-conjectures/blob/main/results/oeis-a226270/paper/primitive-permutations-en.pdf">Counting Ocneanu's primitive permutations: proof of Bala's conjectures for OEIS A226270</a>, preprint, 2026.
```

### Formula (%F): add

```
%F A226298 Sum_{j=0..n} A001147(n-j+1)*a(j) = (2*n+5)!/(120*2^n*n!) = binomial(2*n+5,5)*A001147(n). - _Marcos Martinez Jaime_, Dec 12 2026
%F A226298 G.f.: (Sum_{n>=0} binomial(2*n+5,5)*A001147(n)*x^n) / (Sum_{n>=0} A001147(n+1)*x^n). - _Marcos Martinez Jaime_, Dec 12 2026
```

### Keywords (%K): change `nonn,more` to

```
nonn
```

### Reason for change (paste in the editor)

```
Proved formula Sum_{j=0..n} (2n-2j+1)!! a(j) = (2n+5)!/(2^n n! 5!), the case k = 5 of a general theorem proved together with Bala's conjectures for A226270 (see link). Two independent brute-force enumerations of Ocneanu's definition reproduce all known terms for every red/blue split. Data extended using the proved formula.
```

---

## A226299 (k = 6)

### Data (%S): replace the whole field with (n = 0..17)

```
1,25,540,11760,268365,6495345,167321160,4588128720,133752243465,4137325633305,135503794317060,4688384433455520,170989748694646965,6559295953763461905,264113909779167383760,11141033276754775789920,491429701009235100173265,22628123068311337064156505
```

### Comments (%C): add

```
%C A226299 The number does not depend on which split of the 6 elements into red and blue is fixed. See the Martinez Jaime link. - _Marcos Martinez Jaime_, Dec 12 2026
```

### Links (%H): add

```
%H A226299 Marcos Martinez Jaime, <a href="https://github.com/martinezmarcos/open-conjectures/blob/main/results/oeis-a226270/paper/primitive-permutations-en.pdf">Counting Ocneanu's primitive permutations: proof of Bala's conjectures for OEIS A226270</a>, preprint, 2026.
```

### Formula (%F): add

```
%F A226299 Sum_{j=0..n} A001147(n-j+1)*a(j) = (2*n+6)!/(720*2^n*n!) = binomial(2*n+6,6)*A001147(n). - _Marcos Martinez Jaime_, Dec 12 2026
%F A226299 G.f.: (Sum_{n>=0} binomial(2*n+6,6)*A001147(n)*x^n) / (Sum_{n>=0} A001147(n+1)*x^n). - _Marcos Martinez Jaime_, Dec 12 2026
```

### Keywords (%K): change `nonn,more` to

```
nonn
```

### Reason for change (paste in the editor)

```
Proved formula Sum_{j=0..n} (2n-2j+1)!! a(j) = (2n+6)!/(2^n n! 6!), the case k = 6 of a general theorem proved together with Bala's conjectures for A226270 (see link). Two independent brute-force enumerations of Ocneanu's definition reproduce all known terms for every red/blue split. Data extended using the proved formula.
```

---

## A167872 (optional, small)

### Formula (%F): add

```
%F A167872 a(n+1) = 3*A226270(n). This is the case k = 2 of the formula Sum_{j=0..n} A001147(n-j+1)*P(k,j) = binomial(2*n+k,k)*A001147(n) for primitive permutations; see A226270. - _Marcos Martinez Jaime_, Dec 12 2026
```

### Links (%H): add

```
%H A167872 Marcos Martinez Jaime, <a href="https://github.com/martinezmarcos/open-conjectures/blob/main/results/oeis-a226270/paper/primitive-permutations-en.pdf">Counting Ocneanu's primitive permutations: proof of Bala's conjectures for OEIS A226270</a>, preprint, 2026.
```

### Reason for change

```
Added the proved relation with A226270 (Ocneanu's primitive permutations with 3 active elements): a(n+1) = 3*A226270(n). Proof in the linked preprint.
```
