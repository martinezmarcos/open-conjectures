# Fixed points of A243071 / A163511 (OEIS A364294)

**Partial result. The full conjecture remains open.**

Conjecture (Karttunen, A364294, July 2023; restated in A243071, Nov 2026): the fixed points of n ↦ A243071(n), equivalently of n ↦ A163511(n), are exactly the numbers 3·2^k. It suffices to show that 3 is the only odd fixed point.

## Proved here
- Every odd prime power other than 3 is excluded.
- Odd squares and cubes are excluded, along with perfect d-th powers for 21 primes d ≤ 251 and several classes of exponent parity.
- **Effective finiteness for each fixed number of distinct prime factors.** This uses Matveev's lower bound for linear forms in logarithms, as stated in Bugeaud–Mignotte–Siksek 2006, Thm 9.4.
- **Interval bound:** every interval of length N contains O_ε(N^ε) odd fixed points.

## Computed
- No odd fixed point other than 3 below 2⁵².
- None with Ω(n) ≤ 8.
- None with two distinct primes for K ≤ 16384, nor with three for K ≤ 512.

## Prior and parallel work
The problem is listed as open on Left to Solve ([oeis-a364294](https://lefttosolve.com/p/oeis-a364294)). Several pull requests in lefttosolve2/open-math-agents contain partial results:
- exclusion of prime powers and semiprimes;
- an interval bound of order N^(log₃ 2);
- Lean formalizations of some cases of the reduction.

The O(N^ε) bound improves on that interval bound. The other results have not been compared item by item with that work.

## Status of checks
- The report was self-checked by the agent that wrote it, and the A243071 closed form and the prime-power case were checked by hand.
- `powers.cjs` and `sparse.cjs` were rerun and gave identical output.
- The scan to 2³² and the argument using Matveev's theorem were not independently re-verified.

- [Report](report.md)
- [Computational scripts and outputs](computational/)
- [Prompt](../../prompts/oeis-a243071-astra.md)
