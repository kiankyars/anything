/-
OEIS A008676: Expansion of 1/((1-x^3)*(1-x^5)).
Conjecture (John W. Layman, Sep 23 2009), verbatim from the entry:
  "Conjecture: a(n) = Floor(2*(n + 3)/3) - Floor(3*(n + 3)/5)."
Result: PROVED
Idea of the proof: Let f(n) be the right-hand side. Raising n by 3 raises floor(2(n+3)/3) by exactly 2, and raising n by
5 raises floor(3(n+3)/5) by exactly 3. In the combination f(n) - f(n-3) - f(n-5) + f(n-8) both floor terms therefore
cancel, and it is 0 for n >= 8. The first eight coefficients are checked by hand. Together this says that the power series
with coefficients f(n), multiplied by (1-x^3)(1-x^5) = 1 - x^3 - x^5 + x^8, gives 1.
-/
import Mathlib

namespace A008676

open PowerSeries

/-- `a n` is the coefficient of `x^n` in the expansion of `1/((1-x^3)*(1-x^5))`. -/
noncomputable def a (n : ℕ) : ℚ := coeff n (((1 - X ^ 3) * (1 - X ^ 5))⁻¹ : ℚ⟦X⟧)

/-- The conjectured formula (integer division by a positive number is the floor). -/
def f (n : ℕ) : ℤ := 2 * ((n : ℤ) + 3) / 3 - 3 * ((n : ℤ) + 3) / 5

-- the formula against the OEIS data
#guard (List.range 78).map f =
  [1,0,0,1,0,1,1,0,1,1,1,1,1,1,1,2,1,1,2,1,2,2,1,2,2,2,2,2,2,2,3,2,2,3,
   2,3,3,2,3,3,3,3,3,3,3,4,3,3,4,3,4,4,3,4,4,4,4,4,4,4,5,4,4,5,4,5,5,4,
   5,5,5,5,5,5,5,6,5,5]
-- the number of pairs (i,j) with 3i+5j = n, which is the coefficient of the product of the two geometric series
#guard (List.range 78).map (fun n => (((List.range (n + 1)).filter (fun i => 3 * i ≤ n && (n - 3 * i) % 5 == 0)).length : ℤ)) =
  (List.range 78).map f

lemma f_rec (n : ℕ) : f (n + 8) - f (n + 5) - f (n + 3) + f n = 0 := by
  unfold f
  push_cast
  have h1 : 2 * ((n : ℤ) + 8 + 3) / 3 = 2 * ((n : ℤ) + 5 + 3) / 3 + 2 := by omega
  have h2 : 2 * ((n : ℤ) + 3 + 3) / 3 = 2 * ((n : ℤ) + 3) / 3 + 2 := by omega
  have h3 : 3 * ((n : ℤ) + 8 + 3) / 5 = 3 * ((n : ℤ) + 3 + 3) / 5 + 3 := by omega
  have h4 : 3 * ((n : ℤ) + 5 + 3) / 5 = 3 * ((n : ℤ) + 3) / 5 + 3 := by omega
  rw [h1, h2, h3, h4]
  ring

theorem series_mul : (mk fun n => (f n : ℚ)) * ((1 - X ^ 3) * (1 - X ^ 5)) = 1 := by
  have h : (mk fun n => (f n : ℚ)) * ((1 - X ^ 3) * (1 - X ^ 5)) =
      (mk fun n => (f n : ℚ)) - (mk fun n => (f n : ℚ)) * X ^ 3 - (mk fun n => (f n : ℚ)) * X ^ 5
        + (mk fun n => (f n : ℚ)) * X ^ 8 := by ring
  rw [h]
  ext n
  simp only [map_add, map_sub, coeff_mul_X_pow', coeff_mk, coeff_one]
  rcases Nat.lt_or_ge n 8 with hn | hn
  · interval_cases n <;> norm_num [f]
  · obtain ⟨k, rfl⟩ := Nat.exists_eq_add_of_le hn
    have h1 := f_rec k
    rw [if_pos (by omega), if_pos (by omega), if_pos (by omega), if_neg (by omega)]
    rw [show 8 + k - 3 = k + 5 by omega, show 8 + k - 5 = k + 3 by omega, show 8 + k - 8 = k by omega,
      show 8 + k = k + 8 by omega]
    exact_mod_cast h1

/-- The conjecture. -/
theorem conjecture : ∀ n : ℕ, a n = ((⌊(2 * ((n : ℚ) + 3) / 3)⌋ - ⌊(3 * ((n : ℚ) + 3) / 5)⌋ : ℤ) : ℚ) := by
  intro n
  have h0 : constantCoeff ((1 - X ^ 3) * (1 - X ^ 5) : ℚ⟦X⟧) ≠ 0 := by simp
  have h1 := (PowerSeries.eq_inv_iff_mul_eq_one h0).2 series_mul
  unfold a
  rw [← h1, coeff_mk]
  have e1 : ⌊(2 * ((n : ℚ) + 3) / 3)⌋ = 2 * ((n : ℤ) + 3) / 3 := by
    have := Rat.floor_intCast_div_natCast (2 * ((n : ℤ) + 3)) 3
    push_cast at this
    exact this
  have e2 : ⌊(3 * ((n : ℚ) + 3) / 5)⌋ = 3 * ((n : ℤ) + 3) / 5 := by
    have := Rat.floor_intCast_div_natCast (3 * ((n : ℤ) + 3)) 5
    push_cast at this
    exact this
  rw [e1, e2]
  rfl

end A008676

#print axioms A008676.conjecture
