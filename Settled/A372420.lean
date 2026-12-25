/-
OEIS A372420: Expansion of (1 + x) / ((1 - 2*x)*sqrt(1 - 4*x)).
Conjecture (Mélika Tebni, Apr 30 2024), verbatim from the entry:
  "Conjecture: For p Pythagorean prime (A002144), a(p) - 5 == 0 (mod p)."
  "Conjecture: For p prime of the form 4*k + 3 (A002145), a(p) + 1 == 0 (mod p)."
Result: PROVED
Idea of the proof: 1/sqrt(1-4x) is the generating function of the central binomial coefficients
B(k) = binomial(2k,k), so a(p) = Sum_{k<=p} 2^(p-k)*B(k) + Sum_{k<p} 2^(p-1-k)*B(k). Write p = 2h+1.
Modulo p one has B(k) = (-4)^k*binomial(h,k) for k < p, because both sides satisfy the same recursion.
Hence Sum_{k<p} 2^(p-1-k)*B(k) = Sum_k (-2)^k*binomial(h,k) = (1-2)^h = (-1)^h by the binomial theorem
and Fermat's little theorem, while B(p) = 2 by Lucas' theorem. Altogether a(p) = 3*(-1)^h + 2 (mod p),
which is 5 when p = 1 (mod 4) and -1 when p = 3 (mod 4).
-/
import Mathlib

namespace A372420

open Finset PowerSeries

/-- the power series `1/sqrt(1-4x)`: see `invSqrt_spec`, its square times `1-4x` is `1`
(and its constant term is `1`) -/
noncomputable def invSqrt : ℤ⟦X⟧ := PowerSeries.mk fun n => (n.centralBinom : ℤ)

/-- the power series `1/(1-2x)`: see `geom_spec` -/
noncomputable def geom : ℤ⟦X⟧ := PowerSeries.mk fun n => (2 : ℤ) ^ n

/-- the expansion of `(1 + x) / ((1 - 2x) * sqrt(1 - 4x))` -/
noncomputable def gf : ℤ⟦X⟧ := (1 + X) * (geom * invSqrt)

/-- the sequence: the coefficients of the generating function -/
noncomputable def a (n : ℕ) : ℤ := coeff n gf

lemma geom_spec : (1 - C 2 * X) * geom = 1 := by
  ext n
  rcases n with _ | n
  · simp [geom, sub_mul, mul_assoc]
  · simp only [geom, sub_mul, one_mul, mul_assoc, map_sub, coeff_C_mul, coeff_succ_X_mul, coeff_mk,
      coeff_one]
    simp [pow_succ]
    ring

lemma deriv_invSqrt : (1 - C 4 * X) * d⁄dX invSqrt = C 2 * invSqrt := by
  ext n
  rcases n with _ | n
  · simp only [invSqrt, sub_mul, one_mul, mul_assoc, map_sub, coeff_C_mul, coeff_zero_X_mul,
      coeff_derivative, coeff_mk]
    norm_num [Nat.centralBinom, Nat.choose]
  · simp only [invSqrt, sub_mul, one_mul, mul_assoc, map_sub, coeff_C_mul, coeff_succ_X_mul, coeff_mk,
      coeff_derivative]
    have h := Nat.succ_mul_centralBinom_succ (n + 1)
    have h' : ((n + 1 + 1 : ℕ) : ℤ) * ((n + 1 + 1).centralBinom : ℤ) =
      2 * (2 * ((n + 1 : ℕ) : ℤ) + 1) * ((n + 1).centralBinom : ℤ) := by exact_mod_cast h
    push_cast at h' ⊢
    linarith

/-- `invSqrt` really is `1/sqrt(1-4x)` -/
lemma invSqrt_spec : invSqrt ^ 2 * (1 - C 4 * X) = 1 ∧ constantCoeff invSqrt = 1 := by
  constructor
  · apply derivative.ext
    · have h := deriv_invSqrt
      have e : d⁄dX (invSqrt ^ 2 * (1 - C 4 * X)) =
          2 * invSqrt * ((1 - C 4 * X) * d⁄dX invSqrt) - C 4 * invSqrt ^ 2 := by
        rw [Derivation.leibniz, Derivation.leibniz_pow]
        simp only [map_sub, Derivation.map_one_eq_zero, Derivation.leibniz, derivative_X, derivative_C,
          smul_eq_mul]
        ring
      rw [e, h]
      have h4 : (C 4 : ℤ⟦X⟧) = 2 * C 2 := by
        rw [show (4 : ℤ) = 2 + 2 by norm_num, map_add]; ring
      rw [h4]
      simp
      ring
    · simp [invSqrt]
  · simp [invSqrt]

/-- the partial convolution `Sum_{k ≤ n} 2^(n-k) * binomial(2k,k)` -/
def c (n : ℕ) : ℤ := ∑ k ∈ range (n + 1), 2 ^ (n - k) * (k.centralBinom : ℤ)

lemma coeff_geom_mul (n : ℕ) : coeff n (geom * invSqrt) = c n := by
  rw [mul_comm, coeff_mul, Finset.Nat.sum_antidiagonal_eq_sum_range_succ_mk]
  unfold c geom invSqrt
  refine sum_congr rfl fun k _ => ?_
  simp [mul_comm]

lemma a_zero : a 0 = 1 := by
  simp [a, gf, geom, invSqrt]

lemma a_succ (n : ℕ) : a (n + 1) = c (n + 1) + c n := by
  unfold a gf
  rw [add_mul, one_mul, map_add, coeff_succ_X_mul, coeff_geom_mul, coeff_geom_mul]

/-- executable version -/
def a' (n : ℕ) : ℤ := if n = 0 then 1 else c n + c (n - 1)

lemma a_eq (n : ℕ) : a n = a' n := by
  rcases n with _ | n
  · simp [a_zero, a']
  · simp [a_succ, a']

-- agreement with the OEIS data (via `a_eq`)
#guard (List.range 17).map a' = [1,5,18,62,214,750,2676,9708,35718,132926,499228,1888644,7186876,
 27478508,105474216,406182552,1568563014]

section modp
variable {p h : ℕ} [Fact p.Prime]

/-- `binomial(2k,k) = (-4)^k * binomial(h,k)` modulo `p = 2h+1`, for `k < p` -/
lemma key (hp : p = 2 * h + 1) (k : ℕ) (hk : k < p) :
    ((k.centralBinom : ℕ) : ZMod p) = (-4) ^ k * (h.choose k : ZMod p) := by
  have h0 : (2 : ZMod p) * h + 1 = 0 := by
    have : ((2 * h + 1 : ℕ) : ZMod p) = 0 := by rw [← hp]; exact ZMod.natCast_self p
    exact_mod_cast this
  induction k with
  | zero => simp
  | succ k ih =>
    have ih := ih (by omega)
    have hne : ((k + 1 : ℕ) : ZMod p) ≠ 0 := by
      rw [Ne, ZMod.natCast_eq_zero_iff]
      exact fun hd => absurd (Nat.le_of_dvd (by omega) hd) (by omega)
    apply mul_left_cancel₀ hne
    have h1 : ((k + 1 : ℕ) : ZMod p) * ((k + 1).centralBinom : ZMod p) =
        2 * (2 * (k : ZMod p) + 1) * (k.centralBinom : ZMod p) := by
      exact_mod_cast congrArg (Nat.cast : ℕ → ZMod p) (Nat.succ_mul_centralBinom_succ k)
    have h2 : (h.choose (k + 1) : ZMod p) * ((k + 1 : ℕ) : ZMod p) =
        (h.choose k : ZMod p) * ((h : ZMod p) - k) := by
      have := congrArg (Nat.cast : ℕ → ZMod p) (Nat.choose_succ_right_eq h k)
      rcases le_or_gt k h with hkh | hkh
      · rw [Nat.cast_mul, Nat.cast_mul, Nat.cast_sub hkh] at this
        exact this
      · rw [Nat.choose_eq_zero_of_lt hkh, Nat.choose_eq_zero_of_lt (by omega)]
        simp
    rw [h1, ih, pow_succ]
    calc 2 * (2 * (k : ZMod p) + 1) * ((-4) ^ k * (h.choose k : ZMod p))
        = (-4) ^ k * (-4) * ((h.choose k : ZMod p) * ((h : ZMod p) - k)) := by
          linear_combination (2 * (-4 : ZMod p) ^ k * (h.choose k : ZMod p)) * h0
      _ = (-4) ^ k * (-4) * ((h.choose (k + 1) : ZMod p) * ((k + 1 : ℕ) : ZMod p)) := by rw [h2]
      _ = _ := by ring

lemma sum_half (hp : p = 2 * h + 1) (h1 : 1 ≤ h) :
    ∑ k ∈ range p, (2 : ZMod p) ^ (p - 1 - k) * ((k.centralBinom : ℕ) : ZMod p) = (-1) ^ h := by
  have h2 : (2 : ZMod p) ≠ 0 := by
    have : ((2 : ℕ) : ZMod p) ≠ 0 := by
      rw [Ne, ZMod.natCast_eq_zero_iff]
      exact fun hd => absurd (Nat.le_of_dvd (by omega) hd) (by omega)
    exact_mod_cast this
  have e1 : ∀ k ∈ range p, (2 : ZMod p) ^ (p - 1 - k) * ((k.centralBinom : ℕ) : ZMod p) =
      (-2) ^ k * 1 ^ (h - k) * (h.choose k : ZMod p) := by
    intro k hk
    have hk' := mem_range.1 hk
    rw [key hp k hk', one_pow, mul_one, ← mul_assoc]
    congr 1
    have : ((-4 : ZMod p)) ^ k = 2 ^ k * (-2) ^ k := by rw [← mul_pow]; norm_num
    rw [this, ← mul_assoc, ← pow_add, show p - 1 - k + k = p - 1 by omega,
      ZMod.pow_card_sub_one_eq_one h2, one_mul]
  rw [sum_congr rfl e1]
  have e2 : ∑ k ∈ range (h + 1), (-2 : ZMod p) ^ k * 1 ^ (h - k) * (h.choose k : ZMod p) =
      ∑ k ∈ range p, (-2 : ZMod p) ^ k * 1 ^ (h - k) * (h.choose k : ZMod p) := by
    apply sum_subset
    · intro k hk; rw [mem_range] at *; omega
    · intro k _ hk
      rw [mem_range] at hk
      rw [Nat.choose_eq_zero_of_lt (by omega)]; simp
  rw [← e2, ← add_pow]
  norm_num

lemma a_mod (hp : p = 2 * h + 1) (h1 : 1 ≤ h) : ((a p : ℤ) : ZMod p) = 3 * (-1) ^ h + 2 := by
  obtain ⟨q, hq⟩ : ∃ q, p = q + 1 := ⟨2 * h, hp⟩
  have e0 : a p = c p + c (p - 1) := by
    conv_lhs => rw [hq]
    rw [a_succ, hq, Nat.add_sub_cancel]
  have e1 : ((c (p - 1) : ℤ) : ZMod p) = (-1) ^ h := by
    rw [← sum_half hp h1]
    unfold c
    rw [show p - 1 + 1 = p by omega]
    push_cast
    rfl
  have e2 : ((c p : ℤ) : ZMod p) = 2 * (-1) ^ h + 2 := by
    rw [← sum_half hp h1]
    unfold c
    rw [sum_range_succ, mul_sum]
    have hb : ((p.centralBinom : ℕ) : ZMod p) = 2 := by
      have := Choose.choose_modEq_choose_mod_mul_choose_div_nat (n := 2 * p) (k := p) (p := p)
      rw [Nat.centralBinom]
      have h3 := (ZMod.natCast_eq_natCast_iff _ _ _).2 this
      rw [h3]
      have hp0 : 0 < p := by omega
      simp [Nat.mul_div_cancel _ hp0, Nat.div_self hp0]
    push_cast
    rw [hb, Nat.sub_self, pow_zero, one_mul]
    congr 1
    refine sum_congr rfl fun k hk => ?_
    have hk' := mem_range.1 hk
    rw [show p - k = p - 1 - k + 1 by omega, pow_succ]
    ring
  rw [e0]
  push_cast
  rw [e1, e2]
  ring

end modp

/-- both conjectures of the entry -/
theorem conjecture (p : ℕ) (hp : p.Prime) :
    (p % 4 = 1 → (p : ℤ) ∣ a p - 5) ∧ (p % 4 = 3 → (p : ℤ) ∣ a p + 1) := by
  have := Fact.mk hp
  have h2p := hp.two_le
  constructor
  · intro h4
    have h := a_mod (p := p) (h := p / 2) (by omega) (by omega)
    have hev : Even (p / 2) := by rw [Nat.even_iff]; omega
    rw [hev.neg_one_pow] at h
    rw [← ZMod.intCast_zmod_eq_zero_iff_dvd]
    push_cast
    rw [h]; norm_num
  · intro h4
    have h := a_mod (p := p) (h := p / 2) (by omega) (by omega)
    have hev : Odd (p / 2) := by rw [Nat.odd_iff]; omega
    rw [hev.neg_one_pow] at h
    rw [← ZMod.intCast_zmod_eq_zero_iff_dvd]
    push_cast
    rw [h]; norm_num

end A372420

#print axioms A372420.conjecture
