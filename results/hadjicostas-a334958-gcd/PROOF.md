# Hadjicostas’s gcd formula (OEIS A334958)

Let $`H'(n)=\sum_{k=1}^n(-1)^{k+1}/k`$ and $`X(n)=n!\,H'(n)`$ (OEIS [A024167](https://oeis.org/A024167)). [A334958](https://oeis.org/A334958) is $`a(n)=\gcd(X(n),X(n+1))`$. Petros Hadjicostas (2020) conjectured that
```math
a(n)=n!\prod_{p\le n}p^{\min(0,\,v_p(H'(n)))}.
```

**Theorem.** The conjecture holds for all $`n\ge1`$.

*Proof.*
1. **Reduction to $`\gcd(X(n),n!)`$.** We have $`X(n+1)=(n+1)X(n)+(-1)^n n!`$. Hence $`\gcd(X(n),X(n+1))=\gcd(X(n),n!)`$; this is also Lemma 2 of Hadjicostas’s note at [A075829](https://oeis.org/A075829/a075829.pdf).
2. **Computing that gcd.** Write $`H'(n)=A/B`$ in lowest terms. Since $`X(n)=n!A/B`$ is an integer and $`\gcd(A,B)=1`$, we have $`B\mid n!`$. Then
```math
\gcd\bigl(\tfrac{n!}{B}A,\ \tfrac{n!}{B}B\bigr)=\tfrac{n!}{B}\gcd(A,B)=\tfrac{n!}{B}.
```
3. **The denominator.** Every prime factor of $`B`$ is at most $`n`$, and $`v_p(B)=\max(0,-v_p(H'(n)))`$. So $`n!/B=n!\prod_{p\le n}p^{\min(0,v_p(H'(n)))}`$. ∎

**Verification.** `verification/verify.py` checks the formula exactly for $`n\lt 1500`$. The proof is also fully formalized in Lean 4: [`lean/LeanProofs/A334958.lean`](../../lean/LeanProofs/A334958.lean), theorem `A334958.main`.

**Scope.** This is elementary: it is Hadjicostas’s own gcd lemma plus the observation in step 2. Neither the OEIS entry nor the A075829 note records it as proved. We claim no priority beyond that.
