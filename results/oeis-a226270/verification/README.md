# Verification

Run each script from this folder with Node.js (tested with v22). Each one finishes in under a minute.

| Script | What it checks | Output |
| :--- | :--- | :--- |
| `enumerate.cjs` (Astra) | Brute-forces Ocneanu's recursive definition for n ≤ 5, k ≤ 6 and every red/blue split, and reproduces his table (A167872, A226270, A226297–A226299). Then extends every row to n = 100 by a state DP and checks the convolution formula and Bala's recurrence. | `output.txt`, `rows.csv` |
| `independent.cjs` | A separate brute force of the same definition for n ≤ 4, k ≤ 6, sharing no code with `enumerate.cjs`; also checks that no word arises twice. Verifies Bala's recurrence, both continued fractions and the A000698 identity to x^24 in exact integer arithmetic. | `independent-output.txt` |
| `paths.cjs` | Checks the weighted-path model (Corollary 2) and the convolution identity for 2 ≤ k ≤ 8, n ≤ 40. | `independent-output.txt` |
| `crosscheck.cjs` | Checks that the b-files `b226270.txt` and `b226297.txt`–`b226299.txt` (n ≤ 100) satisfy the convolution formula. | `crosscheck-output.txt` |
