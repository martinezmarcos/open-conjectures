import Mathlib

/-!
# OEIS A334958: Hadjicostas's gcd formula

`H n = ∑_{k=1}^n (-1)^(k+1)/k` is the alternating harmonic number and
`X n = n! * H n` (OEIS A024167). A334958 is `gcd (X n) (X (n+1))`.
We prove `gcd (X n) (X (n+1)) = n! / den (H n)`, which is the conjectured formula
`n! * ∏_{p ≤ n} p^min(0, v_p(H n))` (the denominator of `H n` is `∏ p^max(0, -v_p(H n))`).
-/

open Finset

namespace A334958

/-- Alternating harmonic number `H'(n) = ∑_{k=1}^n (-1)^(k+1)/k`. -/
def H (n : ℕ) : ℚ := ∑ k ∈ range n, (-1 : ℚ) ^ k / (k + 1)

/-- `X n = n! * H'(n)` as an integer sequence (OEIS A024167). -/
def X : ℕ → ℤ
  | 0 => 0
  | n + 1 => (n + 1) * X n + (-1) ^ n * (n.factorial : ℤ)

theorem X_eq (n : ℕ) : (X n : ℚ) = n.factorial * H n := by
  induction n with
  | zero => simp [X, H]
  | succ n ih =>
    rw [X, H, sum_range_succ, ← H, Nat.factorial_succ]
    push_cast
    rw [ih]
    field_simp

theorem gcd_consecutive (n : ℕ) :
    Int.gcd (X n) (X (n + 1)) = Int.gcd (X n) (n.factorial : ℤ) := by
  have h : X (n + 1) = (n + 1) * X n + (-1) ^ n * (n.factorial : ℤ) := rfl
  rw [h, mul_comm ((n : ℤ) + 1), Int.gcd_mul_left_add_right]
  simp [Int.gcd, Int.natAbs_mul, Int.natAbs_pow]

/-- Main theorem: `a(n) = gcd (X n) (X (n+1)) = n! / den (H n)`. -/
theorem main (n : ℕ) :
    Int.gcd (X n) (X (n + 1)) = n.factorial / (H n).den := by
  rw [gcd_consecutive]
  set q := H n with hq
  have hpos : 0 < q.den := q.den_pos
  -- q = X n / n!
  have hfac : (n.factorial : ℚ) ≠ 0 := by exact_mod_cast (Nat.factorial_pos n).ne'
  have hq' : q = Rat.divInt (X n) (n.factorial : ℤ) := by
    rw [Rat.divInt_eq_div, X_eq]; push_cast; field_simp; exact hq
  -- den q ∣ n!
  have hdvd : (q.den : ℤ) ∣ (n.factorial : ℤ) := by rw [hq']; exact Rat.den_dvd _ _
  obtain ⟨m, hm⟩ := hdvd
  have hm0 : 0 ≤ m := by
    have : (0 : ℤ) < n.factorial := by exact_mod_cast Nat.factorial_pos n
    rw [hm] at this
    exact (pos_of_mul_pos_right this (by exact_mod_cast hpos.le)).le
  -- X n = m * num q
  have hX : X n = m * q.num := by
    have h1 : (X n : ℚ) = (n.factorial : ℚ) * q := by rw [X_eq]
    have h2 : (n.factorial : ℚ) = (q.den : ℚ) * m := by exact_mod_cast hm
    have h3 : (q.den : ℚ) * q = q.num := Rat.den_mul_eq_num q
    have : (X n : ℚ) = (m : ℚ) * q.num := by
      rw [h1, h2, ← h3]; ring
    exact_mod_cast this
  have hF : (n.factorial : ℤ) = m * q.den := by rw [hm]; ring
  rw [hX, hF, Int.gcd_mul_left]
  have hcop : Int.gcd q.num (q.den : ℤ) = 1 := by
    have := q.reduced
    simpa [Int.gcd] using this
  rw [hcop, mul_one]
  -- n! / den = m
  have hFn : n.factorial = m.toNat * q.den := by
    have : ((n.factorial : ℕ) : ℤ) = ((m.toNat * q.den : ℕ) : ℤ) := by
      push_cast; rw [Int.toNat_of_nonneg hm0]; exact hF
    exact_mod_cast this
  rw [hFn, Nat.mul_div_cancel _ hpos]
  omega

end A334958
