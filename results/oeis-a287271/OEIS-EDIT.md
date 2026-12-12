# Proposed edit to OEIS A287271

How to submit: log in at oeis.org, open https://oeis.org/edit?seq=A287271, apply the changes below, and in "Reason for change" paste the text at the end of this file. Lines are given in the internal format (`%C`, `%H`, `%F`); in the web editor each block goes in the matching field (Comments, Links, Formula). Do not delete other contributors' signed lines; the edits below only add lines or correct the range of Barker's formula block.

## 1. Comments (%C): add after Robert Israel's comment

```
%C A287271 For n >= 17, a(n) = 3 if n == 1 (mod 4) and a(n) = 4 otherwise. The range in the previous comment must start at 17: a(12) = 3 and a(16) = 5 are exceptions. The threshold 17 is sharp, and the proof is elementary (see Martinez Jaime link). Equivalently, for n >= 17, B(n,x) has two zeros in [0,1) and has one zero in (-1,0) if n == 1 (mod 4) and two otherwise. - _Marcos Martinez Jaime_, Dec 12 2026
```

## 2. Links (%H): add, keeping alphabetical order by author

```
%H A287271 H. Delange, <a href="https://doi.org/10.5802/aif.1257">Sur les zéros réels des polynômes de Bernoulli</a>, Annales de l'Institut Fourier 41 (1991), 267-309.
%H A287271 Marcos Martinez Jaime, <a href="https://github.com/martinezmarcos/open-conjectures/blob/main/results/oeis-a287271/paper/bernoulli-zeros-en.pdf">The real zeros of the Bernoulli polynomials in (-1,1): a sharp threshold for a conjecture in the OEIS</a>, preprint, 2026.
%H A287271 <a href="/index/Rec#order_04">Index entries for linear recurrences with constant coefficients</a>, signature (0,0,0,1).
```

(Editors often prefer a local copy of the PDF. If asked, upload `paper/bernoulli-zeros-en.pdf` as `a287271.pdf` and point the link to `/A287271/a287271.pdf`.)

## 3. Formula (%F): replace Barker's block

Current:

```
%F A287271 Conjectures from _Colin Barker_, Jan 22 2020: (Start)
%F A287271 G.f.: x*(1 + 2*x + 2*x^2 + 3*x^3 + 2*x^4 + 2*x^9 + 2*x^10 + 2*x^15 - x^19) / ((1 - x)*(1 + x)*(1 + x^2)).
%F A287271 a(n) = a(n-4) for n>16.
%F A287271 (End)
```

Proposed:

```
%F A287271 From _Colin Barker_, Jan 22 2020: (Start)
%F A287271 G.f.: x*(1 + 2*x + 2*x^2 + 3*x^3 + 2*x^4 + 2*x^9 + 2*x^10 + 2*x^15 - x^19) / ((1 - x)*(1 + x)*(1 + x^2)).
%F A287271 a(n) = a(n-4) for n > 20.
%F A287271 (End)
%F A287271 The g.f. and the recurrence for n > 20 are proved in the Martinez Jaime link. The recurrence as originally conjectured, for n > 16, fails at n = 20 since a(20) = 4 and a(16) = 5. - _Marcos Martinez Jaime_, Dec 12 2026
```

## Reason for change (paste in the editor)

```
Proof of the corrected conjecture: for n >= 17, a(n) = 3 if n == 1 (mod 4), else 4. The threshold is sharp (a(12) = 3, a(16) = 5 are the only exceptions to Israel's range n >= 13). Barker's recurrence holds for n > 20 but fails at n = 20; his g.f. is correct. The proof is elementary (sign structure of B(n,x) on [0,1], the leading Fourier term, and B(n,x+1) = B(n,x) + n*x^(n-1)); values for n <= 16 are checked by two independent exact root-isolation methods, which agree with the data for all n <= 200. Preprint and code linked.
```
