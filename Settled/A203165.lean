/-
OEIS A203165: (n-1)-st elementary symmetric function of the first n terms of the periodic sequence
(3,4,1,2,3,4,1,2,...).
Conjecture (R. J. Mathar, Jul 02 2013), verbatim from the entry:
  "G.f. x*(1+7*x+19*x^2+50*x^3+126*x^4+432*x^5+144*x^6) / (-1+24*x^4)^2 with
   a(n) = 48*a(n-4)-576*a(n-8)."
Result: PROVED
Idea of the proof: Splitting off the last of the n+1 numbers shows a(n+1) = c*a(n) + P, where c is
the new number and P is the product of the first n numbers. Running through one full period
3,4,1,2 multiplies P by 24 and gives a(n+4) = 24*a(n) + 50*P. Applying this twice eliminates P and
gives a(n+8) = 48*a(n+4) - 576*a(n). Since (-1+24x^4)^2 = 1 - 48x^4 + 576x^8, multiplying the
generating function by this polynomial kills every coefficient from x^9 on, and the first ones
are computed directly.
-/
import Mathlib

namespace A203165

/-- the periodic sequence 3,4,1,2,3,4,1,2,... (its first term has index 0) -/
def c (k : ℕ) : ℤ := if k % 4 = 0 then 3 else if k % 4 = 1 then 4 else if k % 4 = 2 then 1 else 2

/-- the (n-1)-st elementary symmetric function of the first n terms of 3,4,1,2,3,4,1,2,...
(for n ≥ 1) -/
def a (n : ℕ) : ℤ := ((Multiset.range n).map c).esymm (n - 1)

-- agreement with the OEIS data (offset 1)
#guard (List.range 12).map (fun n => a (n + 1)) =
  [1, 7, 19, 50, 174, 768, 1056, 2400, 7776, 32832, 39744, 86400]

/-- product of the first n terms -/
def P (n : ℕ) : ℤ := ((Multiset.range n).map c).prod

lemma P_succ (n : ℕ) : P (n + 1) = c n * P n := by
  simp [P, Multiset.range_succ]

lemma a_succ (n : ℕ) : a (n + 2) = c (n + 1) * a (n + 1) + P (n + 1) := by
  have hcard : ((Multiset.range (n + 1)).map c).card = n + 1 := by simp
  have hself : Multiset.powersetCard (n + 1) ((Multiset.range (n + 1)).map c)
      = {(Multiset.range (n + 1)).map c} := by
    have h := Multiset.powersetCard_self ((Multiset.range (n + 1)).map c)
    rwa [hcard] at h
  unfold a P
  rw [Multiset.range_succ (n + 1), Multiset.map_cons]
  simp only [Multiset.esymm, Nat.add_sub_cancel, show n + 2 - 1 = n + 1 by omega]
  rw [Multiset.powersetCard_cons, Multiset.map_add, Multiset.sum_add, hself, Multiset.map_map]
  simp only [Multiset.map_singleton, Multiset.sum_singleton, Function.comp_def,
    Multiset.prod_cons]
  rw [Multiset.sum_map_mul_left]
  ring

lemma four_step (n : ℕ) :
    a (n + 5) = 24 * a (n + 1) + 50 * P (n + 1) ∧ P (n + 5) = 24 * P (n + 1) := by
  have h1 := a_succ n
  have h2 := a_succ (n + 1)
  have h3 := a_succ (n + 2)
  have h4 := a_succ (n + 3)
  have p1 := P_succ (n + 1)
  have p2 := P_succ (n + 2)
  have p3 := P_succ (n + 3)
  have p4 := P_succ (n + 4)
  simp only [Nat.add_assoc] at *
  norm_num at *
  have hr : n % 4 = 0 ∨ n % 4 = 1 ∨ n % 4 = 2 ∨ n % 4 = 3 := by omega
  rcases hr with h | h | h | h
  · have c1 : c (n + 1) = 4 := by
                                    simp [c, Nat.add_mod, h]
    have c2 : c (n + 2) = 1 := by
                                    simp [c, Nat.add_mod, h]
    have c3 : c (n + 3) = 2 := by
                                    simp [c, Nat.add_mod, h]
    have c4 : c (n + 4) = 3 := by
                                    simp [c, Nat.add_mod, h]
    rw [c1] at h1 p1; rw [c2] at h2 p2; rw [c3] at h3 p3; rw [c4] at h4 p4
    constructor <;> linarith
  · have c1 : c (n + 1) = 1 := by
                                    simp [c, Nat.add_mod, h]
    have c2 : c (n + 2) = 2 := by
                                    simp [c, Nat.add_mod, h]
    have c3 : c (n + 3) = 3 := by
                                    simp [c, Nat.add_mod, h]
    have c4 : c (n + 4) = 4 := by
                                    simp [c, Nat.add_mod, h]
    rw [c1] at h1 p1; rw [c2] at h2 p2; rw [c3] at h3 p3; rw [c4] at h4 p4
    constructor <;> linarith
  · have c1 : c (n + 1) = 2 := by
                                    simp [c, Nat.add_mod, h]
    have c2 : c (n + 2) = 3 := by
                                    simp [c, Nat.add_mod, h]
    have c3 : c (n + 3) = 4 := by
                                    simp [c, Nat.add_mod, h]
    have c4 : c (n + 4) = 1 := by
                                    simp [c, Nat.add_mod, h]
    rw [c1] at h1 p1; rw [c2] at h2 p2; rw [c3] at h3 p3; rw [c4] at h4 p4
    constructor <;> linarith
  · have c1 : c (n + 1) = 3 := by
                                    simp [c, Nat.add_mod, h]
    have c2 : c (n + 2) = 4 := by
                                    simp [c, Nat.add_mod, h]
    have c3 : c (n + 3) = 1 := by
                                    simp [c, Nat.add_mod, h]
    have c4 : c (n + 4) = 2 := by
                                    simp [c, Nat.add_mod, h]
    rw [c1] at h1 p1; rw [c2] at h2 p2; rw [c3] at h3 p3; rw [c4] at h4 p4
    constructor <;> linarith

lemma rec8 (n : ℕ) : a (n + 9) = 48 * a (n + 5) - 576 * a (n + 1) := by
  obtain ⟨h1, h2⟩ := four_step n
  obtain ⟨h3, -⟩ := four_step (n + 4)
  simp only [Nat.add_assoc] at h3
  norm_num at h3
  linarith

/-- the ordinary generating function: the sum of a(n)*x^n over n ≥ 1 (the entry has offset 1) -/
noncomputable def gf : PowerSeries ℤ := PowerSeries.mk (fun n => if n = 0 then 0 else a n)

open PowerSeries in
/-- the conjecture: the recurrence (for all n where it makes sense), and the generating function
(the polynomial (-1+24x^4)^2 has constant term 1, so it is invertible as a power series and the
product form below is the same as the quotient in the entry) -/
theorem conjecture :
    (∀ n ≥ 9, a n = 48 * a (n - 4) - 576 * a (n - 8)) ∧
    gf * (-1 + 24 * X ^ 4) ^ 2 =
      X * (1 + 7 * X + 19 * X ^ 2 + 50 * X ^ 3 + 126 * X ^ 4 + 432 * X ^ 5 + 144 * X ^ 6) := by
  have hrec : ∀ n ≥ 9, a n = 48 * a (n - 4) - 576 * a (n - 8) := by
    intro n hn
    obtain ⟨m, rfl⟩ : ∃ m, n = m + 9 := ⟨n - 9, by omega⟩
    have := rec8 m
    rw [show m + 9 - 4 = m + 5 by omega, show m + 9 - 8 = m + 1 by omega]
    exact this
  refine ⟨hrec, ?_⟩
  have e : gf * (-1 + 24 * X ^ 4) ^ 2 =
      gf - C (48 : ℤ) * (gf * X ^ 4) + C (576 : ℤ) * (gf * X ^ 8) := by
    have h48 : (C (48 : ℤ) : PowerSeries ℤ) = 48 := by simp
    have h576 : (C (576 : ℤ) : PowerSeries ℤ) = 576 := by simp
    rw [h48, h576]; ring
  have e2 : (X * (1 + 7 * X + 19 * X ^ 2 + 50 * X ^ 3 + 126 * X ^ 4 + 432 * X ^ 5 + 144 * X ^ 6)
      : PowerSeries ℤ) = X ^ 1 + C (7 : ℤ) * X ^ 2 + C (19 : ℤ) * X ^ 3 + C (50 : ℤ) * X ^ 4 +
        C (126 : ℤ) * X ^ 5 + C (432 : ℤ) * X ^ 6 + C (144 : ℤ) * X ^ 7 := by
    have h1 : (C (7 : ℤ) : PowerSeries ℤ) = 7 := by simp
    have h2 : (C (19 : ℤ) : PowerSeries ℤ) = 19 := by simp
    have h3 : (C (50 : ℤ) : PowerSeries ℤ) = 50 := by simp
    have h4 : (C (126 : ℤ) : PowerSeries ℤ) = 126 := by simp
    have h5 : (C (432 : ℤ) : PowerSeries ℤ) = 432 := by simp
    have h6 : (C (144 : ℤ) : PowerSeries ℤ) = 144 := by simp
    rw [h1, h2, h3, h4, h5, h6]; ring
  rw [e, e2]
  ext n
  simp only [map_add, map_sub, coeff_C_mul, coeff_X_pow]
  simp only [coeff_mul_X_pow', gf, coeff_mk]
  by_cases hn : n < 9
  · have a1 : a 1 = 1 := by decide
    have a2 : a 2 = 7 := by decide
    have a3 : a 3 = 19 := by decide
    have a4 : a 4 = 50 := by decide
    have a5 : a 5 = 174 := by decide
    have a6 : a 6 = 768 := by decide
    have a7 : a 7 = 1056 := by decide
    have a8 : a 8 = 2400 := by decide
    interval_cases n <;> simp [a1, a2, a3, a4, a5, a6, a7, a8]
  · have h := hrec n (by omega)
    rw [ite_eq_right (by omega), ite_eq_left (by omega), ite_eq_right (by omega), ite_eq_left (by omega),
      ite_eq_right (by omega), ite_eq_right (by omega), ite_eq_right (by omega), ite_eq_right (by omega),
      ite_eq_right (by omega), ite_eq_right (by omega), ite_eq_right (by omega), ite_eq_right (by omega), h]
    ring

end A203165

#print axioms A203165.conjecture
