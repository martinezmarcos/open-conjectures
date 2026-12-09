# Least number with exactly B_r squarefree factorizations (OEIS A402360)

**Status: 🟡 partial result. The conjecture is neither proved nor disproved.**

OEIS [A402360](https://oeis.org/A402360) conjectures that a(B_r) = p_r# for all r ≥ 2: the least positive integer with exactly B_r (Bell number) unordered factorizations into squarefree parts is the product of the first r primes.

What is established here:
- **Exact verification for 2 ≤ r ≤ 21**, by two independent programs (Euler-product recurrence and orbit counting) agreeing on a checksum of all counts. At r = 21, 13,096 of the 529,050 smaller canonical integers have counts above B₂₁ and none equals it.
- **For every r**, any counterexample must have r ≥ 22 and between 8 and r − 7 distinct prime factors. In particular all supports m ≤ 7 and all deficits d = r − m ≤ 6 are excluded, via an analytic threshold on Bell ratios, congruence obstructions (e.g. every signature (a, 1ˢ) with a ≥ s ≥ 2 has count ≡ 6 mod 8, a residue no Bell number attains) and finite certificates.
- **Limitation theorem**: no fixed modulus can finish the proof; for every modulus and deficit, infinitely many signatures below the primorial match the Bell residue.
- **Rigidity theorem**: for a fixed core c of total multiplicity greater than t, the equality f(c, 1ˢ) = B_{s+t} holds for at most t + 1 values of s. This excludes, at deficit d = 7, every signature with exactly one repeated prime.
- **Heuristic**: under an explicit model of accidental coincidences, the expected number of counterexamples over all r ≥ 22 is below 2.55 × 10⁻⁸.

Open: deficit d = 7 with at least three repeated primes (or two with small exponents), in the range 22 ≤ r < 4,646,024, and all larger deficits.

**Review status.** Research notes, unrefereed. The proofs were audited adversarially by the AI that produced them but have **not yet been independently reviewed**. Treat them as a draft.

## Files
- [`REPORT.md`](REPORT.md): first round (novelty search, support and deficit bounds, verification to r = 20).
- [`FOLLOWUP.md`](FOLLOWUP.md): proof audit, congruence obstructions, deficits 3–6, verification to r = 21.
- [`IDEAS.md`](IDEAS.md), [`STRUCTURE.md`](STRUCTURE.md): strategy brainstorm, rigidity and single-crossing theorems, two-prime analysis, heuristic.
- `*.py`, `*.sh`: scripts; `*.txt`, `*.tsv`: their outputs.
