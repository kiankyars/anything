/-
OEIS A182614: Least k such that floor(k/r^n)=n, where r = golden ratio = (1+sqrt(5))/2.
Conjecture (Chai Wah Wu, Jan 12 2023), verbatim from the entry:
  "a(n) = 2*a(n-1) + 2*a(n-2) - 4*a(n-3) - 2*a(n-4) + 2*a(n-5) + a(n-6) for n > 6.
   G.f.: x*(-2*x^4 + 2*x^3 + 3*x^2 - 2*x - 2)/((x - 1)*(x + 1)*(x^2 + x - 1)^2)."
Result: PROVED
Idea of the proof: floor(k/r^n) = n means n*r^n <= k < (n+1)*r^n, so a(n) is n*r^n rounded up.
With s = (1-sqrt(5))/2 = -1/r the number L(n) = r^n + s^n is the n-th Lucas number, and
n*r^n = n*L(n) - n*s^n where |n*s^n| = n/r^n < 1. Hence a(n) = n*L(n) for even n and
a(n) = n*L(n) + 1 for odd n. The recurrence and the generating function follow from
L(n+2) = L(n+1) + L(n).
-/
import Mathlib

namespace A182614

open Real goldenRatio

/-- the least k such that floor(k/r^n) = n, where r is the golden ratio -/
noncomputable def a (n : ℕ) : ℕ := sInf {k : ℕ | ⌊(k : ℝ) / φ ^ n⌋ = (n : ℤ)}

/-- Lucas numbers 2, 1, 3, 4, 7, 11, ... -/
def L : ℕ → ℕ
  | 0 => 2
  | 1 => 1
  | n + 2 => L (n + 1) + L n

lemma L_eq (n : ℕ) : (L n : ℝ) = φ ^ n + ψ ^ n := by
  induction n using Nat.twoStepInduction with
  | zero => norm_num [L]
  | one => simp [L]
  | more n h1 h2 =>
    have e1 : φ ^ (n + 2) = φ ^ (n + 1) + φ ^ n := by
      rw [pow_add φ n 2, goldenRatio_sq]; ring
    have e2 : ψ ^ (n + 2) = ψ ^ (n + 1) + ψ ^ n := by
      rw [pow_add ψ n 2, goldenConj_sq]; ring
    rw [L, Nat.cast_add, h1, h2, e1, e2]; ring

lemma lt_pow (n : ℕ) (hn : 1 ≤ n) : (n : ℝ) < φ ^ n := by
  induction n, hn using Nat.le_induction with
  | base => simpa using one_lt_goldenRatio
  | succ n hn ih =>
    have h1 : φ ^ (n + 1) = φ ^ n + φ ^ (n - 1) := by
      obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 := ⟨n - 1, by omega⟩
      rw [Nat.add_sub_cancel, show m + 1 + 1 = m + 2 by ring, pow_add φ m 2, goldenRatio_sq]; ring
    have h2 : (1 : ℝ) ≤ φ ^ (n - 1) := one_le_pow₀ one_lt_goldenRatio.le
    rw [h1]; push_cast; linarith

/-- the closed form of a(n) -/
def b (n : ℕ) : ℕ := n * L n + n % 2

lemma psi_pow (n : ℕ) : ψ ^ n = (-1) ^ n * (φ ^ n)⁻¹ := by
  have : ψ = (-1) * φ⁻¹ := by rw [inv_goldenRatio]; ring
  rw [this, mul_pow, inv_pow]

lemma b_bounds (n : ℕ) (hn : 1 ≤ n) :
    (n : ℝ) * φ ^ n ≤ b n ∧ (b n : ℝ) < n * φ ^ n + 1 := by
  have hpos : 0 < φ ^ n := pow_pos goldenRatio_pos n
  have hlt := lt_pow n hn
  have hn0 : (0 : ℝ) < n := by exact_mod_cast hn
  have h1 : 0 < (n : ℝ) * (φ ^ n)⁻¹ := by positivity
  have h2 : (n : ℝ) * (φ ^ n)⁻¹ < 1 := by
    rw [← div_eq_mul_inv, div_lt_one hpos]; exact hlt
  have hb : (b n : ℝ) = n * φ ^ n + (-1) ^ n * (n * (φ ^ n)⁻¹) + (n % 2 : ℕ) := by
    unfold b
    push_cast
    rw [L_eq, psi_pow]; ring
  rcases Nat.even_or_odd n with he | ho
  · rw [hb, he.neg_one_pow, Nat.even_iff.mp he]
    constructor
    · push_cast; linarith
    · push_cast; linarith
  · rw [hb, ho.neg_one_pow, Nat.odd_iff.mp ho]
    constructor
    · push_cast; linarith
    · push_cast; linarith

lemma floor_iff (n k : ℕ) : ⌊(k : ℝ) / φ ^ n⌋ = (n : ℤ) ↔
    (n : ℝ) * φ ^ n ≤ k ∧ (k : ℝ) < (n + 1) * φ ^ n := by
  have hpos : 0 < φ ^ n := pow_pos goldenRatio_pos n
  rw [Int.floor_eq_iff, le_div_iff₀ hpos, div_lt_iff₀ hpos]
  push_cast; rfl

lemma a_isLeast (n : ℕ) (hn : 1 ≤ n) :
    IsLeast {k : ℕ | ⌊(k : ℝ) / φ ^ n⌋ = (n : ℤ)} (b n) := by
  obtain ⟨h1, h2⟩ := b_bounds n hn
  have hlt := lt_pow n hn
  have hn1 : (1 : ℝ) ≤ n := by exact_mod_cast hn
  constructor
  · show _ = _
    rw [floor_iff]
    exact ⟨h1, by linarith⟩
  · intro k hk
    have hk' : ⌊(k : ℝ) / φ ^ n⌋ = (n : ℤ) := hk
    rw [floor_iff] at hk'
    have : (b n : ℝ) < k + 1 := by linarith [hk'.1]
    have : b n < k + 1 := by exact_mod_cast this
    omega

/-- the closed form: a(n) = n*L(n) for even n and n*L(n)+1 for odd n -/
lemma a_eq (n : ℕ) (hn : 1 ≤ n) : a n = b n := (a_isLeast n hn).csInf_eq

-- agreement with the OEIS data (offset 1)
example : [a 1, a 2, a 3, a 4, a 5, a 6, a 7, a 8, a 9, a 10, a 11, a 12] =
    [2, 6, 13, 28, 56, 108, 204, 376, 685, 1230, 2190, 3864] := by
  repeat rw [a_eq _ (by norm_num)]
  decide

lemma b_rec (n : ℕ) : (b (n + 6) : ℤ) = 2 * b (n + 5) + 2 * b (n + 4) - 4 * b (n + 3)
    - 2 * b (n + 2) + 2 * b (n + 1) + b n := by
  have h2 : L (n + 2) = L (n + 1) + L n := rfl
  have h3 : L (n + 3) = L (n + 2) + L (n + 1) := rfl
  have h4 : L (n + 4) = L (n + 3) + L (n + 2) := rfl
  have h5 : L (n + 5) = L (n + 4) + L (n + 3) := rfl
  have h6 : L (n + 6) = L (n + 5) + L (n + 4) := rfl
  unfold b
  rw [h6, h5, h4, h3, h2]
  rcases Nat.mod_two_eq_zero_or_one n with h | h
  · rw [show (n + 6) % 2 = 0 by omega, show (n + 5) % 2 = 1 by omega,
      show (n + 4) % 2 = 0 by omega, show (n + 3) % 2 = 1 by omega,
      show (n + 2) % 2 = 0 by omega, show (n + 1) % 2 = 1 by omega, h]
    push_cast; ring
  · rw [show (n + 6) % 2 = 1 by omega, show (n + 5) % 2 = 0 by omega,
      show (n + 4) % 2 = 1 by omega, show (n + 3) % 2 = 0 by omega,
      show (n + 2) % 2 = 1 by omega, show (n + 1) % 2 = 0 by omega, h]
    push_cast; ring

/-- the ordinary generating function: the sum of a(n)*x^n over n ≥ 1 (the entry has offset 1) -/
noncomputable def gf : PowerSeries ℤ := PowerSeries.mk (fun n => if n = 0 then 0 else (a n : ℤ))

lemma gf_eq : gf = PowerSeries.mk (fun n => (b n : ℤ)) := by
  ext n
  simp only [gf, PowerSeries.coeff_mk]
  split_ifs with h
  · subst h; rfl
  · rw [a_eq n (by omega)]

open PowerSeries in
/-- the conjecture: the recurrence, and the generating function (the denominator has constant term
-1, so it is invertible as a power series and the product form below is the same as the quotient in
the entry) -/
theorem conjecture :
    (∀ n > 6, (a n : ℤ) = 2 * a (n - 1) + 2 * a (n - 2) - 4 * a (n - 3) - 2 * a (n - 4)
      + 2 * a (n - 5) + a (n - 6)) ∧
    gf * ((X - 1) * (X + 1) * (X ^ 2 + X - 1) ^ 2) =
      X * (-2 * X ^ 4 + 2 * X ^ 3 + 3 * X ^ 2 - 2 * X - 2) := by
  constructor
  · intro n hn
    obtain ⟨m, rfl⟩ : ∃ m, n = m + 6 := ⟨n - 6, by omega⟩
    have := b_rec m
    rw [show m + 6 - 1 = m + 5 by omega, show m + 6 - 2 = m + 4 by omega,
      show m + 6 - 3 = m + 3 by omega, show m + 6 - 4 = m + 2 by omega,
      show m + 6 - 5 = m + 1 by omega, show m + 6 - 6 = m by omega,
      a_eq _ (by omega), a_eq _ (by omega), a_eq _ (by omega), a_eq _ (by omega),
      a_eq _ (by omega), a_eq _ (by omega), a_eq _ (by omega)]
    exact this
  · have c2 : (C (2 : ℤ) : PowerSeries ℤ) = 2 := by simp
    have c3 : (C (3 : ℤ) : PowerSeries ℤ) = 3 := by simp
    have c4 : (C (4 : ℤ) : PowerSeries ℤ) = 4 := by simp
    have e : gf * ((X - 1) * (X + 1) * (X ^ 2 + X - 1) ^ 2) =
        gf * X ^ 6 + C (2 : ℤ) * (gf * X ^ 5) - C (2 : ℤ) * (gf * X ^ 4)
          - C (4 : ℤ) * (gf * X ^ 3) + C (2 : ℤ) * (gf * X ^ 2) + C (2 : ℤ) * (gf * X ^ 1) - gf := by
      rw [c2, c4]; ring
    have e2 : (X * (-2 * X ^ 4 + 2 * X ^ 3 + 3 * X ^ 2 - 2 * X - 2) : PowerSeries ℤ) =
        C (2 : ℤ) * X ^ 4 + C (3 : ℤ) * X ^ 3 - C (2 : ℤ) * X ^ 5 - C (2 : ℤ) * X ^ 2
          - C (2 : ℤ) * X ^ 1 := by
      rw [c2, c3]; ring
    rw [e, e2, gf_eq]
    ext n
    simp only [map_add, map_sub, coeff_C_mul, coeff_X_pow]
    simp only [coeff_mul_X_pow', coeff_mk]
    by_cases hn : n < 6
    · have b0 : b 0 = 0 := by decide
      have b1 : b 1 = 2 := by decide
      have b2 : b 2 = 6 := by decide
      have b3 : b 3 = 13 := by decide
      have b4 : b 4 = 28 := by decide
      have b5 : b 5 = 56 := by decide
      interval_cases n <;> simp [b0, b1, b2, b3, b4, b5]
    · obtain ⟨m, rfl⟩ : ∃ m, n = m + 6 := ⟨n - 6, by omega⟩
      have h := b_rec m
      rw [ite_eq_left (by omega), ite_eq_left (by omega), ite_eq_left (by omega),
        ite_eq_left (by omega), ite_eq_left (by omega), ite_eq_left (by omega),
        ite_eq_right (by omega), ite_eq_right (by omega), ite_eq_right (by omega),
        ite_eq_right (by omega), ite_eq_right (by omega),
        show m + 6 - 1 = m + 5 by omega, show m + 6 - 2 = m + 4 by omega,
        show m + 6 - 3 = m + 3 by omega, show m + 6 - 4 = m + 2 by omega,
        show m + 6 - 5 = m + 1 by omega, show m + 6 - 6 = m by omega, h]
      ring

end A182614

#print axioms A182614.conjecture
