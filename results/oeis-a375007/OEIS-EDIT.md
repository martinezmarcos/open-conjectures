# Proposed OEIS contribution for A375007

A375007 has a pending edit (revision #11, status "proposed") by Malcolm McBratney, from Dec 10 2026. While it is pending, the OEIS normally does not let a second user open a new edit. The right channel is to **add a note to the discussion of the pending edit**, at https://oeis.org/draft/A375007 or through the "discussion" link on https://oeis.org/history?seq=A375007. The editor reviewing it can then merge the proof into the comment.

## Text for the discussion

```
Proof of the first conjecture (and of the comment that terms > 3 are divisible by 4). Write q = floor(t/k), r = t mod k; the condition reads r == q - 1 (mod k). If t+1 = A*B with 2 <= A < B, then k = B-1 works: t = A*(B-1) + (A-1). If t+1 = p^2 with p prime >= 7, then k = p-2 works: t = (p-2)*(p+2) + 3, and q-1 = p+1 == 3 (mod p-2). Hence every term t has t+1 prime or t in {3, 8, 24}, i.e., a(n)+1 is prime for n > 6. If t+1 = p is prime with p == 3 (mod 4) and p >= 7, then k = 2 works, so every term > 3 is divisible by 4. This closes the remaining case t = p^2-1 of the reduction in this draft for all p. Details: https://github.com/martinezmarcos/open-conjectures/blob/main/results/oeis-a375007/PROOF.md - Marcos Martinez Jaime, Dec 12 2026
```

## If the system lets you edit directly (no pending edit)

Use the same text as a new line at the end of COMMENTS, starting with "The first conjecture is true:" and ending with the signature `- _Marcos Martinez Jaime_, Dec 12 2026`. Add this line to LINKS:

```
Marcos Martinez Jaime, <a href="https://github.com/martinezmarcos/open-conjectures/blob/main/results/oeis-a375007/PROOF.md">Proof that a(n)+1 is prime for n > 6</a>, 2026.
```
