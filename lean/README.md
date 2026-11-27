# Lean 4 formalizations

| Result | File | Status |
| :--- | :--- | :---: |
| Hadjicostas’s gcd formula (OEIS A334958) | [LeanProofs/A334958.lean](LeanProofs/A334958.lean) | ✅ fully formalized, no `sorry` |

The main theorem is `A334958.main : Int.gcd (X n) (X (n+1)) = n ! / (H n).den`. Rewriting `n!/den(H n)` as the p-adic product of the conjecture (step 3 of the proof, which is just the factorization of the denominator) is not formalized. It depends only on the standard axioms `propext`, `Classical.choice` and `Quot.sound`. The toolchain is Lean `v4.37.0-rc1` with Mathlib (see `lake-manifest.json`).

```
lake exe cache get
lake build
```
