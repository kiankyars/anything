/-
OEIS A355007: Triangle read by rows. T(n, k) = n^k * |Stirling1(n, k)|.
Conjecture (R. J. Mathar, Mar 31 2023), verbatim from the entry:
  "Conjecture: T(n,k) = A056856(n,k)*n."
  A056856 ("Triangle of numbers related to rooted trees and unrooted planar trees") is the triangle with columns
  k = 1, ..., n whose row n consists of the coefficients of the polynomial Product_{j=1..n-1} (j + n*y), as given by the
  formula in that entry. (Column 0 of A355007 has no counterpart in A056856, whose columns start at 1.)
Result: PROVED   (for all n >= 1 and k >= 1)
Idea of the proof: Multiply the factors (1 + N y), (2 + N y), ..., (r + N y) one at a time. The coefficients of the product
obey the recurrence of the unsigned Stirling numbers of the first kind, up to a factor N for each power of y. So the
coefficient of y^(k-1) is N^(k-1) |Stirling1(r+1, k)|. Take N = n and r = n-1 and multiply by n.
-/
import Mathlib

namespace A355007

open Polynomial

/-- `T n k = n^k * |Stirling1(n, k)|`; Mathlib's `Nat.stirlingFirst` are the unsigned Stirling numbers. -/
def T (n k : ℕ) : ℕ := n ^ k * Nat.stirlingFirst n k

/-- A056856: the entry in row `n` and column `k` (`1 ≤ k ≤ n`) is the coefficient of `y^(k-1)` in
`Product_{j=1..n-1} (j + n*y)`. -/
noncomputable def A056856 (n k : ℕ) : ℕ := (∏ j ∈ Finset.Icc 1 (n - 1), (C j + C n * X : ℕ[X])).coeff (k - 1)

-- agreement of `T` with the OEIS data (rows 0 to 6)
#guard (List.range 7).map (fun n => (List.range (n + 1)).map (T n)) =
  [[1], [0, 1], [0, 2, 4], [0, 6, 27, 27], [0, 24, 176, 384, 256], [0, 120, 1250, 4375, 6250, 3125],
   [0, 720, 9864, 48600, 110160, 116640, 46656]]

lemma coeff_prod (N r : ℕ) : ∀ k : ℕ,
    (∏ j ∈ Finset.Icc 1 r, (C j + C N * X : ℕ[X])).coeff k = N ^ k * Nat.stirlingFirst (r + 1) (k + 1) := by
  induction r with
  | zero =>
    intro k
    rcases k with _ | k
    · simp [Nat.stirlingFirst_succ_succ]
    · simp [Nat.stirlingFirst_succ_succ, Polynomial.coeff_one]
  | succ r ih =>
    intro k
    rw [Finset.prod_Icc_succ_top (by omega), mul_add, coeff_add, coeff_mul_C, ← mul_assoc,
      Nat.stirlingFirst_succ_succ (r + 1) k]
    rcases k with _ | k
    · rw [mul_coeff_zero, coeff_X_zero, mul_zero, ih, Nat.stirlingFirst_succ_zero]
      ring
    · rw [coeff_mul_X, coeff_mul_C, ih, ih]
      ring

-- agreement of the second triangle with the data of A056856 (rows 1 to 5)
example : (List.range 5).map (fun i => (List.range (i + 1)).map (fun k => A056856 (i + 1) (k + 1))) =
    [[1], [1, 2], [2, 9, 9], [6, 44, 96, 64], [24, 250, 875, 1250, 625]] := by
  simp only [A056856, coeff_prod]
  decide

/-- The conjecture. -/
theorem conjecture : ∀ n k : ℕ, 1 ≤ n → 1 ≤ k → T n k = A056856 n k * n := by
  intro n k hn hk
  unfold T A056856
  rw [coeff_prod]
  obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 := ⟨n - 1, by omega⟩
  obtain ⟨j, rfl⟩ : ∃ j, k = j + 1 := ⟨k - 1, by omega⟩
  simp only [Nat.add_sub_cancel]
  ring

end A355007

#print axioms A355007.conjecture
