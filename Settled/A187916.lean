/-
OEIS A187916: a(n) = C(n) if n is odd, else C(n) - C(n/2); C(n) are Catalan numbers.
Conjecture (R. J. Mathar, Jul 21 2015), verbatim from the entry:
  "Conjecture: -(n-2)*(n+2)*(n+1)*a(n) +8*(n+1)*(n^2-3*n+1)*a(n-1) +4*(-3*n^3+18*n^2-22*n+2)*a(n-2) -32*(n-2)*(n^2-3*n+1)*a(n-3) +16*(2*n-7)*(n-3)*(2*n-3)*a(n-4)=0."
Result: PROVED   (for every n >= 5, that is, whenever all five terms belong to the sequence, whose offset is 1)
Idea of the proof: Catalan numbers satisfy (n+2) C(n+1) = 2(2n+1) C(n). The five Catalan numbers C(n), ..., C(n-4) are
therefore explicit rational multiples of C(n-4), and their contribution to the left side vanishes identically as a rational
function of n. The correction terms C(n/2), C(n/2-1), C(n/2-2) (for even n) or C((n-1)/2), C((n-3)/2) (for odd n) are
handled in the same way with the same two-term rule, and their contribution vanishes as well.
-/
import Mathlib

namespace A187916

/-- `a n = C(n)` if `n` is odd, else `C(n) - C(n/2)`, with `C` the Catalan numbers. -/
def a (n : ℕ) : ℤ := if Odd n then (catalan n : ℤ) else (catalan n : ℤ) - catalan (n / 2)

-- agreement with the OEIS data (offset 1)
#guard (List.range 12).map (fun i => a (i + 1)) = [1,1,5,12,42,127,429,1416,4862,16754,58786,207880]

/-- The two-term rule for Catalan numbers. -/
lemma cat_succ (n : ℕ) : (catalan (n + 1) : ℚ) = 2 * (2 * n + 1) / (n + 2) * catalan n := by
  have h1 := succ_mul_catalan_eq_centralBinom n
  have h2 := succ_mul_catalan_eq_centralBinom (n + 1)
  have h3 := Nat.succ_mul_centralBinom_succ n
  rw [← h1, ← h2] at h3
  have h4 : ((n : ℚ) + 1) * (((n : ℚ) + 1 + 1) * catalan (n + 1)) = 2 * (2 * n + 1) * ((n + 1) * catalan n) := by
    exact_mod_cast h3
  have h5 : (n : ℚ) + 1 ≠ 0 := by positivity
  have h6 : (n : ℚ) + 2 ≠ 0 := by positivity
  field_simp
  apply mul_left_cancel₀ h5
  linear_combination h4

/-- The conjecture. -/
theorem conjecture : ∀ n : ℕ, 5 ≤ n →
    -((n : ℤ) - 2) * (n + 2) * (n + 1) * a n + 8 * (n + 1) * (n ^ 2 - 3 * n + 1) * a (n - 1)
      + 4 * (-3 * n ^ 3 + 18 * n ^ 2 - 22 * n + 2) * a (n - 2)
      - 32 * (n - 2) * (n ^ 2 - 3 * n + 1) * a (n - 3)
      + 16 * (2 * n - 7) * (n - 3) * (2 * n - 3) * a (n - 4) = 0 := by
  intro n hn
  obtain ⟨N, rfl⟩ : ∃ N, n = N + 4 := ⟨n - 4, by omega⟩
  rw [show N + 4 - 1 = N + 3 by omega, show N + 4 - 2 = N + 2 by omega, show N + 4 - 3 = N + 1 by omega,
    show N + 4 - 4 = N by omega]
  have c1 := cat_succ N
  have c2 := cat_succ (N + 1)
  have c3 := cat_succ (N + 2)
  have c4 := cat_succ (N + 3)
  rcases Nat.even_or_odd' N with ⟨j, hj | hj⟩
  · have o0 : ¬ Odd N := by rw [Nat.not_odd_iff_even]; exact ⟨j, by omega⟩
    have o1 : Odd (N + 1) := ⟨j, by omega⟩
    have o2 : ¬ Odd (N + 2) := by rw [Nat.not_odd_iff_even]; exact ⟨j + 1, by omega⟩
    have o3 : Odd (N + 3) := ⟨j + 1, by omega⟩
    have o4 : ¬ Odd (N + 4) := by rw [Nat.not_odd_iff_even]; exact ⟨j + 2, by omega⟩
    unfold a
    rw [if_neg o0, if_pos o1, if_neg o2, if_pos o3, if_neg o4, show (N + 4) / 2 = j + 2 by omega,
      show (N + 2) / 2 = j + 1 by omega, show N / 2 = j by omega]
    have d1 := cat_succ j
    have d2 := cat_succ (j + 1)
    have hN : (N : ℚ) = 2 * j := by exact_mod_cast hj
    have goal : ∀ z : ℤ, (z : ℚ) = 0 → z = 0 := fun z hz => by exact_mod_cast hz
    apply goal
    push_cast at c1 c2 c3 c4 d1 d2 ⊢
    rw [show N + 1 + 1 = N + 2 by ring] at c2
    rw [show N + 2 + 1 = N + 3 by ring] at c3
    rw [show N + 3 + 1 = N + 4 by ring] at c4
    rw [show j + 1 + 1 = j + 2 by ring] at d2
    rw [c4, c3, c2, c1, d2, d1, hN]
    have p1 : (2 * (j : ℚ) + 2) ≠ 0 := by positivity
    have p2 : (2 * (j : ℚ) + 1 + 2) ≠ 0 := by positivity
    have p3 : (2 * (j : ℚ) + 2 + 2) ≠ 0 := by positivity
    have p4 : (2 * (j : ℚ) + 3 + 2) ≠ 0 := by positivity
    have p5 : ((j : ℚ) + 2) ≠ 0 := by positivity
    have p6 : ((j : ℚ) + 1 + 2) ≠ 0 := by positivity
    field_simp
    ring
  · have o0 : Odd N := ⟨j, by omega⟩
    have o1 : ¬ Odd (N + 1) := by rw [Nat.not_odd_iff_even]; exact ⟨j + 1, by omega⟩
    have o2 : Odd (N + 2) := ⟨j + 1, by omega⟩
    have o3 : ¬ Odd (N + 3) := by rw [Nat.not_odd_iff_even]; exact ⟨j + 2, by omega⟩
    have o4 : Odd (N + 4) := ⟨j + 2, by omega⟩
    unfold a
    rw [if_pos o0, if_neg o1, if_pos o2, if_neg o3, if_pos o4, show (N + 3) / 2 = j + 2 by omega,
      show (N + 1) / 2 = j + 1 by omega]
    have d2 := cat_succ (j + 1)
    have hN : (N : ℚ) = 2 * j + 1 := by exact_mod_cast hj
    have goal : ∀ z : ℤ, (z : ℚ) = 0 → z = 0 := fun z hz => by exact_mod_cast hz
    apply goal
    push_cast at c1 c2 c3 c4 d2 ⊢
    rw [show N + 1 + 1 = N + 2 by ring] at c2
    rw [show N + 2 + 1 = N + 3 by ring] at c3
    rw [show N + 3 + 1 = N + 4 by ring] at c4
    rw [show j + 1 + 1 = j + 2 by ring] at d2
    rw [c4, c3, c2, c1, d2, hN]
    have p1 : (2 * (j : ℚ) + 1 + 2) ≠ 0 := by positivity
    have p2 : (2 * (j : ℚ) + 1 + 1 + 2) ≠ 0 := by positivity
    have p3 : (2 * (j : ℚ) + 1 + 2 + 2) ≠ 0 := by positivity
    have p4 : (2 * (j : ℚ) + 1 + 3 + 2) ≠ 0 := by positivity
    have p6 : ((j : ℚ) + 1 + 2) ≠ 0 := by positivity
    field_simp
    ring

end A187916

#print axioms A187916.conjecture
