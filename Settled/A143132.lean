/-
OEIS A143132: Binomial transform of [1, 5, 15, 35, 70, 0, 0, 0, ...].
Conjecture (in the comments of the entry by Gary W. Adamson, Jul 27 2008), verbatim from the entry:
  "Conjecture: rightmost digit of terms is cyclic: (1, 6, 6, 6, ... repeat)."
Result: PROVED
Idea of the proof: The transform is a(n) = 1 + 5*C(n,1) + 15*C(n,2) + 35*C(n,3) + 70*C(n,4). Expanding the binomial
coefficients of n+4 with Pascal's rule shows that a(n+4) - a(n) is a multiple of 10. So the last digit has period 4,
and the first four terms 1, 6, 26, 96 give the digits 1, 6, 6, 6.
-/
import Mathlib

open Finset

namespace A143132

/-- The finite sequence `1, 5, 15, 35, 70, 0, 0, 0, ...`. -/
def s (k : ℕ) : ℕ := [1, 5, 15, 35, 70].getD k 0

/-- The binomial transform `a(n) = Sum_{k=0..n} binomial(n,k) * s(k)`. -/
def a (n : ℕ) : ℕ := ∑ k ∈ range (n + 1), n.choose k * s k

-- agreement with the OEIS data (offset 0)
#guard (List.range 34).map a = [1,6,26,96,321,876,2006,4026,7321,12346,19626,29756,43401,61296,84246,
  113126,148881,192526,245146,307896,382001,468756,569526,685746,
  818921,970626,1142506,1336276,1553721,1796696,2067126,2367006,2698401,3063446]

theorem a_eq (n : ℕ) :
    a n = 1 + 5 * n + 15 * n.choose 2 + 35 * n.choose 3 + 70 * n.choose 4 := by
  have h1 : a n = ∑ k ∈ range (n + 6), n.choose k * s k := by
    unfold a
    apply Finset.sum_subset
    · intro x hx; simp only [Finset.mem_range] at *; omega
    · intro x _ hx
      simp only [Finset.mem_range] at hx
      rw [Nat.choose_eq_zero_of_lt (by omega), zero_mul]
  have h2 : ∑ k ∈ range 5, n.choose k * s k = ∑ k ∈ range (n + 6), n.choose k * s k := by
    apply Finset.sum_subset
    · intro x hx; simp only [Finset.mem_range] at *; omega
    · intro x _ hx
      simp only [Finset.mem_range] at hx
      have : s x = 0 := by
        unfold s
        rw [List.getD_eq_default]
        simp; omega
      rw [this, mul_zero]
  rw [h1, ← h2]
  simp [Finset.sum_range_succ, s]
  ring

theorem a_add_four (n : ℕ) : a (n + 4) % 10 = a n % 10 := by
  rw [a_eq, a_eq]
  have h2 : (n + 4).choose 2 = n.choose 2 + 4 * n + 6 := by
    simp [Nat.choose_succ_succ']; ring
  have h3 : (n + 4).choose 3 = n.choose 3 + 4 * n.choose 2 + 6 * n + 4 := by
    simp [Nat.choose_succ_succ']; ring
  rw [h2, h3]
  omega

/-- The conjecture: the last digits are `1, 6, 6, 6` repeated with period 4. -/
theorem conjecture (n : ℕ) :
    a (4 * n) % 10 = 1 ∧ a (4 * n + 1) % 10 = 6 ∧ a (4 * n + 2) % 10 = 6 ∧ a (4 * n + 3) % 10 = 6 := by
  induction n with
  | zero => decide
  | succ n ih =>
    obtain ⟨h0, h1, h2, h3⟩ := ih
    refine ⟨?_, ?_, ?_, ?_⟩
    · rw [show 4 * (n + 1) = 4 * n + 4 by ring, a_add_four, h0]
    · rw [show 4 * (n + 1) + 1 = 4 * n + 1 + 4 by ring, a_add_four, h1]
    · rw [show 4 * (n + 1) + 2 = 4 * n + 2 + 4 by ring, a_add_four, h2]
    · rw [show 4 * (n + 1) + 3 = 4 * n + 3 + 4 by ring, a_add_four, h3]

end A143132

#print axioms A143132.conjecture
