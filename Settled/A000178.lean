/-
OEIS A000178: Superfactorials: product of first n factorials.
Conjecture (John M. Campbell, Dec 13 2016), verbatim from the entry:
  "Empirical: a(n-1) is the determinant of order n in which the (i,j)-th entry is the (j-1)-th
   derivative of x^(x+i-1) evaluated at x=1."
Result: PROVED
Idea of the proof: Near x = 1 we have x^(x+i-1) = f(x)*x^(i-1) with f(x) = x^x and f(1) = 1. By
Leibniz' rule the matrix of derivatives of the products f*g_i is the matrix of derivatives of the g_i
times an upper triangular matrix with f(1) = 1 on the diagonal, so the factor f does not change the
determinant. What is left is the matrix of derivatives of the powers x^(i-1) at x = 1, which is lower
triangular with the factorials 0!, 1!, ..., (n-1)! on the diagonal.
-/
import Mathlib

namespace A000178

open Finset Matrix
open scoped ContDiff Nat

/-- the superfactorials: the product of the first `n` factorials -/
def a (n : ℕ) : ℕ := ∏ k ∈ range n, (k + 1)!

-- agreement with the OEIS data
#guard (List.range 9).map a = [1, 1, 2, 12, 288, 34560, 24883200, 125411328000, 5056584744960000]

/-- multiplying all functions by the same smooth function `f` multiplies the Wronskian type
determinant by a power of `f x0` -/
lemma det_mul_left (n : ℕ) (f : ℝ → ℝ) (g : ℕ → ℝ → ℝ) (x0 : ℝ) (hf : ContDiffAt ℝ ∞ f x0)
    (hg : ∀ i, ContDiffAt ℝ ∞ (g i) x0) :
    (Matrix.of fun i j : Fin n => iteratedDeriv j (fun x => g i x * f x) x0).det =
      (Matrix.of fun i j : Fin n => iteratedDeriv j (g i) x0).det * f x0 ^ n := by
  set U : Matrix (Fin n) (Fin n) ℝ := Matrix.of fun k j =>
    ((j : ℕ).choose k : ℝ) * (if (k : ℕ) ≤ j then iteratedDeriv ((j : ℕ) - k) f x0 else 0) with hU
  have hdet : U.det = f x0 ^ n := by
    rw [Matrix.det_of_upperTriangular]
    · simp [hU]
    · intro k j hkj
      have h : ¬ k ≤ j := not_le.2 hkj
      simp [hU, h]
  rw [← hdet, ← Matrix.det_mul]
  congr 1
  ext i j
  rw [Matrix.mul_apply]
  simp only [hU, Matrix.of_apply]
  have hj : (((j : ℕ) : ℕ∞) : WithTop ℕ∞) ≤ ∞ := by exact_mod_cast le_top
  rw [iteratedDeriv_fun_mul ((hg i).of_le hj) (hf.of_le hj)]
  rw [Fin.sum_univ_eq_sum_range (fun k => iteratedDeriv k (g i) x0 *
    (((j : ℕ).choose k : ℝ) * (if k ≤ (j : ℕ) then iteratedDeriv ((j : ℕ) - k) f x0 else 0))) n]
  refine Eq.trans ?_ (sum_subset (s₁ := range ((j : ℕ) + 1)) ?_ ?_)
  · refine sum_congr rfl fun k hk => ?_
    have : k ≤ (j : ℕ) := by have := mem_range.1 hk; omega
    simp only [this, ite_true]
    ring
  · intro k hk
    have := mem_range.1 hk
    have := j.2
    rw [mem_range]; omega
  · intro k _ hk
    have : ¬ k ≤ (j : ℕ) := by rw [mem_range] at hk; omega
    simp [this]

/-- the conjecture; the row and column indices `i, j` run from `0` here, so the entry in row `i+1` and
column `j+1` is the `j`-th derivative of `x^(x+(i+1)-1)` at `1` -/
theorem conjecture (n : ℕ) (hn : 1 ≤ n) :
    (a (n - 1) : ℝ) = (Matrix.of fun i j : Fin n =>
      iteratedDeriv j (fun x : ℝ => x ^ (x + ((i : ℕ) + 1 : ℝ) - 1)) 1).det := by
  have h1 : ∀ i j : ℕ, iteratedDeriv j (fun x : ℝ => x ^ (x + ((i : ℕ) + 1 : ℝ) - 1)) 1 =
      iteratedDeriv j (fun x : ℝ => x ^ i * x ^ x) 1 := by
    intro i j
    apply Filter.EventuallyEq.iteratedDeriv_eq
    filter_upwards [lt_mem_nhds (zero_lt_one (α := ℝ))] with x hx
    rw [show x + ((i : ℕ) + 1 : ℝ) - 1 = (i : ℝ) + x by ring, Real.rpow_add hx, Real.rpow_natCast]
  simp_rw [h1]
  rw [det_mul_left n (fun x : ℝ => x ^ x) (fun i x => x ^ i) 1
    (ContDiffAt.rpow contDiffAt_id contDiffAt_id one_ne_zero) (fun i => contDiffAt_id.pow i)]
  rw [Real.one_rpow, one_pow, mul_one, Matrix.det_of_lowerTriangular]
  · simp only [Matrix.of_apply, iteratedDeriv_pow, one_pow, mul_one, Nat.descFactorial_self]
    obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 := ⟨n - 1, by omega⟩
    rw [Fin.prod_univ_eq_prod_range (fun k => (k ! : ℝ)) (m + 1), prod_range_succ']
    simp only [Nat.factorial_zero, Nat.cast_one, mul_one, a, Nat.add_sub_cancel, Nat.cast_prod]
  · intro i j hij
    have : (i : ℕ) < j := hij
    simp only [Matrix.of_apply, iteratedDeriv_pow, one_pow, mul_one]
    exact_mod_cast Nat.descFactorial_of_lt this

end A000178

#print axioms A000178.conjecture
