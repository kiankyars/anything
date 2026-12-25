/-
OEIS A114213: A generalized Pascal triangle modulo 2.
Conjecture (Paul Barry, Nov 17 2005), verbatim from the entry:
  "Row sums of inverse are 0^n (conjecture)."
Result: PROVED
Idea of the proof: Write T for the lower triangular matrix of the triangle; its diagonal entries are 1, so T has an
inverse. The first column of T consists of ones, which says that T maps the vector (1,0,0,...) to (1,1,1,...).
Applying the inverse, T^(-1) maps (1,1,1,...) to (1,0,0,...), and the entries of T^(-1)*(1,1,1,...) are
precisely the row sums of the inverse. Since T is lower triangular, its first N rows and columns determine the
first N rows and columns of the inverse, so the statement is given for every finite size N.
-/
import Mathlib

namespace A114213

/-- The triangle, by the formula of the entry (with zeros above the diagonal):
`T(n,k) = (Sum_{j=0..n-k} C(k,j)*C(n-k,j)*(1+(-1)^j)/2) mod 2`. -/
def T (n k : ℕ) : ℤ :=
  if k ≤ n then
    (∑ j ∈ Finset.range (n - k + 1), (k.choose j : ℤ) * ((n - k).choose j : ℤ) * ((1 + (-1) ^ j) / 2)) % 2
  else 0

-- agreement with the OEIS data (triangle read by rows)
#guard (List.range 13).flatMap (fun n => (List.range (n + 1)).map (T n)) =
  [1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,0,0,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,
  1,1,1,1,0,1,0,1,0,1,1,1,1,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,1,1,1,1,1,
  1,1,0,0,0,0,1,1,1,1,1,1,0,1,1,0,0,0,1,1,0,1,1]

/-- The first `N` rows and columns of the triangle as a matrix. -/
def M (N : ℕ) : Matrix (Fin N) (Fin N) ℚ := Matrix.of fun i j => ((T i j : ℤ) : ℚ)

theorem T_zero (n : ℕ) : T n 0 = 1 := by
  unfold T
  rw [ite_eq_left (Nat.zero_le n), Finset.sum_eq_single 0]
  · norm_num
  · intro j _ hj
    rw [Nat.choose_eq_zero_of_lt (Nat.pos_of_ne_zero hj)]
    simp
  · intro h; simp at h

theorem T_self (n : ℕ) : T n n = 1 := by
  unfold T
  simp

theorem T_above {n k : ℕ} (h : n < k) : T n k = 0 := by
  unfold T
  rw [ite_eq_right (by omega)]

/-- The matrix is invertible (its determinant is 1). -/
theorem det_M (N : ℕ) : (M N).det = 1 := by
  rw [Matrix.det_of_isLowerTriangular]
  · simp [M, T_self]
  · intro i j hij
    have : (i : ℕ) < (j : ℕ) := by simpa using hij
    simp [M, T_above this]

/-- The conjecture: for every size `N`, the matrix is invertible and the sum of row `i` of its inverse is `0 ^ i`,
that is, 1 for the first row and 0 for all others. -/
theorem conjecture (N : ℕ) :
    M N * (M N)⁻¹ = 1 ∧ ∀ i : Fin N, ∑ j, (M N)⁻¹ i j = (0 : ℚ) ^ (i : ℕ) := by
  have hu : IsUnit (M N).det := by rw [det_M]; exact isUnit_one
  refine ⟨Matrix.mul_nonsing_inv _ hu, ?_⟩
  have h1 : (M N).mulVec (fun j : Fin N => (0 : ℚ) ^ (j : ℕ)) = fun _ => 1 := by
    funext i
    simp only [Matrix.mulVec, dotProduct]
    have hN : 0 < N := i.pos
    rw [Finset.sum_eq_single (⟨0, hN⟩ : Fin N)]
    · simp [M, T_zero]
    · intro j _ hj
      have : (j : ℕ) ≠ 0 := fun h => hj (Fin.ext h)
      rw [zero_pow this, mul_zero]
    · intro h; exact absurd (Finset.mem_univ _) h
  have h2 : (M N)⁻¹.mulVec (fun _ => 1) = fun j : Fin N => (0 : ℚ) ^ (j : ℕ) := by
    rw [← h1, Matrix.mulVec_mulVec, Matrix.nonsing_inv_mul _ hu, Matrix.one_mulVec]
  intro i
  have h3 := congrFun h2 i
  simpa [Matrix.mulVec, dotProduct] using h3

end A114213

#print axioms A114213.conjecture
