/-
OEIS A379907: Triangle read by rows: T(n, k) = Sum_{i=0..n-k} (-1)^(n - k - i) * binomial(n - k, i)
* binomial(k + 2*i, i) * (k + 1) / (k + 1 + i).
Conjecture (Werner Schulte, Jan 05 2025), verbatim from the entry:
  "Conjecture: T(n, k) = T(n, k-1) + T(n-1, k-1) - T(n-1, k-2) - T(n-2, k-2) for 2 <= k <= n."
Result: PROVED
Idea of the proof: Put m = n-k and b(i,k) = binomial(k+2i,i)*(k+1)/(k+1+i) (a ballot number). Column k of
the triangle is the m-th alternating binomial sum S(m,k) of the numbers b(0,k), b(1,k), ... By Pascal's
rule S(m+1,k) + S(m,k) is the same alternating sum applied to the shifted numbers b(1,k), b(2,k), ...
So the claimed recurrence follows, summand by summand, from b(i,k) = b(i+1,k-1) - b(i+1,k-2), which is
an identity between binomial coefficients that is checked by clearing denominators.
-/
import Mathlib

namespace A379907

open Finset

/-- T(n,k) exactly as in the name of the entry (the quotient is taken in ℚ; it is an integer). -/
def T (n k : ℕ) : ℚ :=
  ∑ i ∈ range (n - k + 1), (-1 : ℚ) ^ (n - k - i) * (n - k).choose i * (k + 2 * i).choose i
    * (k + 1) / (k + 1 + i)

#guard ((List.range 8).map fun n => (List.range (n + 1)).map fun k => T n k) =
  [[1], [0,1], [1,1,1], [1,2,2,1], [3,4,4,3,1], [6,9,9,7,4,1], [15,21,21,17,11,5,1],
   [36,51,51,42,29,16,6,1]]

/-- the ballot numbers occurring in the sum -/
def b (i k : ℕ) : ℚ := (k + 2 * i).choose i * (k + 1) / (k + 1 + i)

/-- alternating binomial sum of the column `b · k` -/
def S (m k : ℕ) : ℚ := ∑ i ∈ range (m + 1), (-1 : ℚ) ^ (m - i) * m.choose i * b i k

lemma T_eq (m k : ℕ) : T (m + k) k = S m k := by
  unfold T S b
  rw [Nat.add_sub_cancel]
  refine sum_congr rfl fun i _ => ?_
  ring

lemma b_rec (i q : ℕ) : b i (q + 2) = b (i + 1) (q + 1) - b (i + 1) q := by
  unfold b
  have e1 : q + 1 + 2 * (i + 1) = (q + 2 + 2 * i) + 1 := by ring
  have e2 : q + 2 * (i + 1) = q + 2 + 2 * i := by ring
  rw [e1, e2, Nat.choose_succ_succ]
  have h := Nat.choose_succ_right_eq (q + 2 + 2 * i) i
  have e3 : q + 2 + 2 * i - i = q + 2 + i := by omega
  rw [e3] at h
  have h' : ((q + 2 + 2 * i).choose (i + 1) : ℚ) * (i + 1) = (q + 2 + 2 * i).choose i * (q + 2 + i) := by
    exact_mod_cast h
  have hi : (i : ℚ) + 1 ≠ 0 := by positivity
  have h'' : ((q + 2 + 2 * i).choose (i + 1) : ℚ)
      = (q + 2 + 2 * i).choose i * (q + 2 + i) / (i + 1) := by
    rw [eq_div_iff hi]; exact h'
  push_cast
  rw [h'']
  have d1 : (q : ℚ) + 2 + 1 + i ≠ 0 := by positivity
  have d2 : (q : ℚ) + 1 + 1 + (i + 1) ≠ 0 := by positivity
  have d3 : (q : ℚ) + 1 + (i + 1) ≠ 0 := by positivity
  field_simp
  ring

lemma S_shift (m k : ℕ) :
    S (m + 1) k + S m k = ∑ i ∈ range (m + 1), (-1 : ℚ) ^ (m - i) * m.choose i * b (i + 1) k := by
  unfold S
  rw [sum_range_succ' _ (m + 1)]
  have h2 : ∑ i ∈ range (m + 1), (-1 : ℚ) ^ (m - i) * m.choose i * b i k
      = (∑ i ∈ range (m + 1), -((-1 : ℚ) ^ (m - i) * m.choose (i + 1) * b (i + 1) k))
        + (-1 : ℚ) ^ m * b 0 k := by
    rw [sum_range_succ (n := m) (f := fun i => -((-1 : ℚ) ^ (m - i) * m.choose (i + 1) * b (i + 1) k))]
    rw [sum_range_succ']
    simp only [Nat.choose_succ_self, Nat.cast_zero, mul_zero, zero_mul, neg_zero, add_zero,
      Nat.choose_zero_right, Nat.cast_one, mul_one, Nat.sub_zero]
    congr 1
    refine sum_congr rfl fun i hi => ?_
    have hi' : i < m := mem_range.mp hi
    have : m - i = (m - (i + 1)) + 1 := by omega
    rw [this, pow_succ]; ring
  rw [h2]
  have h3 : ∀ i ∈ range (m + 1), (-1 : ℚ) ^ (m + 1 - (i + 1)) * (m + 1).choose (i + 1) * b (i + 1) k
      = (-1 : ℚ) ^ (m - i) * m.choose i * b (i + 1) k
        + (-1 : ℚ) ^ (m - i) * m.choose (i + 1) * b (i + 1) k := by
    intro i _
    rw [Nat.choose_succ_succ, Nat.add_sub_add_right]
    push_cast; ring
  rw [sum_congr rfl h3, sum_add_distrib, sum_neg_distrib]
  simp only [Nat.choose_zero_right, Nat.cast_one, mul_one, Nat.sub_zero, pow_succ]
  ring

/-- the conjecture -/
theorem conjecture (n k : ℕ) (h2 : 2 ≤ k) (hk : k ≤ n) :
    T n k = T n (k - 1) + T (n - 1) (k - 1) - T (n - 1) (k - 2) - T (n - 2) (k - 2) := by
  obtain ⟨q, rfl⟩ : ∃ q, k = q + 2 := ⟨k - 2, by omega⟩
  obtain ⟨m, rfl⟩ : ∃ m, n = m + (q + 2) := ⟨n - (q + 2), by omega⟩
  have e1 : q + 2 - 1 = q + 1 := by omega
  have e2 : q + 2 - 2 = q := by omega
  have e3 : m + (q + 2) - 1 = m + (q + 1) := by omega
  have e4 : m + (q + 2) - 2 = m + q := by omega
  rw [e1, e2, e3, e4, T_eq m (q + 2)]
  have t1 : T (m + (q + 2)) (q + 1) = S (m + 1) (q + 1) := by
    rw [← T_eq]; congr 1; ring
  have t2 : T (m + (q + 1)) q = S (m + 1) q := by
    rw [← T_eq]; congr 1; ring
  rw [t1, t2, T_eq, T_eq]
  have : S (m + 1) (q + 1) + S m (q + 1) - S (m + 1) q - S m q
      = (S (m + 1) (q + 1) + S m (q + 1)) - (S (m + 1) q + S m q) := by ring
  rw [this, S_shift, S_shift, ← sum_sub_distrib]
  unfold S
  refine sum_congr rfl fun i _ => ?_
  rw [b_rec]; ring

end A379907

#print axioms A379907.conjecture
