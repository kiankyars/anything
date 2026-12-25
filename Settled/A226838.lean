/-
OEIS A226838: E.g.f.: exp( Sum_{n>=1} x^(n^2) / n^n ).
Conjecture (Paul D. Hanna, Jun 19 2013), verbatim from the entry:
  "a(n) == 1 (mod 6) (conjecture - valid up to n=1024; if true for n>=0, why?)."
Result: PROVED (for every n >= 0, including that every a(n) is an integer)
Idea of the proof: Differentiating the generating function gives the recurrence
a(n+1) = Sum_{m>=1, m^2<=n+1} n(n-1)...(n-m^2+2) * m^2/m^m * a(n+1-m^2).
The term m = 1 is just a(n). For m >= 2 the factor in front of a(n+1-m^2) contains a product of
m^2-1 consecutive integers, which is divisible by (m^2-1)!, and (m^2-1)! is divisible by
6*m^(m-2). So every other term is a multiple of 6, hence a(n+1) == a(n) (mod 6), and a(0) = 1.
-/
import Mathlib

namespace A226838

open PowerSeries Finset

/-- the inner series `Sum_{m>=1} x^(m^2) / m^m` -/
noncomputable def S : ℚ⟦X⟧ :=
  PowerSeries.mk fun N => ∑ m ∈ (range (N + 1)).filter (fun m => 1 ≤ m ∧ m ^ 2 = N), (1 : ℚ) / (m : ℚ) ^ m

/-- the e.g.f. `exp( Sum_{m>=1} x^(m^2) / m^m )` -/
noncomputable def A : ℚ⟦X⟧ := (PowerSeries.exp ℚ).subst S

/-- a(n) = n! * [x^n] exp( Sum_{m>=1} x^(m^2) / m^m ) -/
noncomputable def a (n : ℕ) : ℚ := (n.factorial : ℚ) * coeff n A

lemma coeff_S_sq (m : ℕ) (hm : 1 ≤ m) : coeff (m ^ 2) S = 1 / (m : ℚ) ^ m := by
  unfold S
  rw [coeff_mk]
  have : (range (m ^ 2 + 1)).filter (fun k => 1 ≤ k ∧ k ^ 2 = m ^ 2) = {m} := by
    ext k
    simp only [mem_filter, mem_range, mem_singleton]
    constructor
    · rintro ⟨_, _, h⟩; exact Nat.pow_left_injective (by norm_num : (2:ℕ) ≠ 0) h
    · rintro rfl; exact ⟨by nlinarith, hm, rfl⟩
  rw [this, sum_singleton]

lemma coeff_S_not (N : ℕ) (h : ¬ ∃ m, 1 ≤ m ∧ m ^ 2 = N) : coeff N S = 0 := by
  unfold S
  rw [coeff_mk]
  apply sum_eq_zero
  intro k hk
  simp only [mem_filter, mem_range] at hk
  exact absurd ⟨k, hk.2⟩ h

lemma S0 : constantCoeff S = 0 := by
  rw [← coeff_zero_eq_constantCoeff_apply]
  apply coeff_S_not
  rintro ⟨m, h1, h2⟩
  have : m = 0 := by simpa using h2
  omega

lemma hasSubst_S : PowerSeries.HasSubst S := PowerSeries.HasSubst.of_constantCoeff_zero' S0

lemma dA : d⁄dX A = A * d⁄dX S := by
  unfold A
  rw [PowerSeries.derivative_subst hasSubst_S, PowerSeries.derivative_exp]

lemma A0 : coeff 0 A = 1 := by
  unfold A
  rw [coeff_zero_eq_constantCoeff_apply]
  have h := PowerSeries.constantCoeff_subst_of_constantCoeff_zero (a := S) S0 (PowerSeries.exp ℚ)
  rw [PowerSeries.constantCoeff_exp, map_one] at h
  exact h

lemma pow_mul_fact_dvd (m k : ℕ) (hm : 0 < m) : m ^ k * k.factorial ∣ (m * k).factorial := by
  induction k with
  | zero => simp
  | succ k ih =>
    obtain ⟨m', rfl⟩ : ∃ m', m = m' + 1 := ⟨m - 1, by omega⟩
    have e : (m' + 1) * (k + 1) = ((m' + 1) * k + m') + 1 := by ring
    rw [e, Nat.factorial_succ, Nat.factorial_succ, pow_succ]
    have h1 : ((m' + 1) * k).factorial ∣ ((m' + 1) * k + m').factorial :=
      Nat.factorial_dvd_factorial (by omega)
    have h2 := mul_dvd_mul (dvd_refl ((m' + 1) * k + m' + 1)) (ih.trans h1)
    refine dvd_trans (dvd_of_eq ?_) h2
    ring

/-- divisibility: `6 * m^(m-2)` divides `(m^2-1)!` for `m >= 2` -/
lemma six_dvd (m : ℕ) (hm : 2 ≤ m) : 6 * m ^ (m - 2) ∣ (m ^ 2 - 1).factorial := by
  rcases Nat.lt_or_ge m 3 with h | h
  · interval_cases m
    decide
  · obtain ⟨t, rfl⟩ : ∃ t, m = t + 3 := ⟨m - 3, by omega⟩
    have h1 := pow_mul_fact_dvd (t + 3) (t + 2) (by omega)
    have h2 : ((t + 3) * (t + 2)).factorial ∣ ((t + 3) ^ 2 - 1).factorial := by
      apply Nat.factorial_dvd_factorial
      have : (t + 3) ^ 2 = (t + 3) * (t + 2) + (t + 3) := by ring
      omega
    refine dvd_trans ?_ (h1.trans h2)
    have h3 : (3).factorial ∣ (t + 3).factorial := Nat.factorial_dvd_factorial (by omega)
    have h4 := mul_dvd_mul h3 (dvd_refl ((t + 3) ^ (t + 1)))
    have e1 : t + 3 - 2 = t + 1 := by omega
    rw [e1]
    refine dvd_trans (dvd_of_eq (by norm_num [Nat.factorial])) (dvd_trans h4 (dvd_of_eq ?_))
    rw [Nat.factorial_succ (t + 2)]
    ring

/-- the recurrence coming from A' = A * S' -/
lemma recur (n : ℕ) : a (n + 1) = a n +
    ∑ m ∈ (range (n + 2)).filter (fun m => 2 ≤ m ∧ m ^ 2 ≤ n + 1),
      ((n.descFactorial (m ^ 2 - 1) : ℚ) * ((m : ℚ) ^ 2 / (m : ℚ) ^ m)) * a (n + 1 - m ^ 2) := by
  have h1 : coeff (n + 1) A * ((n : ℚ) + 1)
      = ∑ p ∈ antidiagonal n, coeff p.1 A * (coeff (p.2 + 1) S * ((p.2 : ℚ) + 1)) := by
    have := congrArg (coeff n) dA
    rw [coeff_derivative, coeff_mul] at this
    rw [this]
    refine sum_congr rfl fun p _ => ?_
    rw [coeff_derivative]
  -- only the indices p.2 + 1 = m^2 contribute
  have h2 : ∑ p ∈ antidiagonal n, coeff p.1 A * (coeff (p.2 + 1) S * ((p.2 : ℚ) + 1))
      = ∑ m ∈ (range (n + 2)).filter (fun m => 1 ≤ m ∧ m ^ 2 ≤ n + 1),
          coeff (n + 1 - m ^ 2) A * (1 / (m : ℚ) ^ m * (m : ℚ) ^ 2) := by
    symm
    apply sum_of_injOn (fun m => (n + 1 - m ^ 2, m ^ 2 - 1))
    · intro x hx y hy hxy
      simp only [coe_filter, mem_range, Set.mem_ofPred_eq] at hx hy
      simp only [Prod.mk.injEq] at hxy
      have hx1 : 1 ≤ x ^ 2 := Nat.one_le_pow _ _ hx.2.1
      have hy1 : 1 ≤ y ^ 2 := Nat.one_le_pow _ _ hy.2.1
      exact Nat.pow_left_injective (by norm_num : (2:ℕ) ≠ 0) (by simp only; omega)
    · intro x hx
      simp only [coe_filter, mem_range, Set.mem_ofPred_eq] at hx
      have hx1 : 1 ≤ x ^ 2 := Nat.one_le_pow _ _ hx.2.1
      rw [Finset.mem_coe, Finset.HasAntidiagonal.mem_antidiagonal]
      simp only
      omega
    · intro p hp hnot
      rw [Finset.HasAntidiagonal.mem_antidiagonal] at hp
      rw [coeff_S_not (p.2 + 1), zero_mul, mul_zero]
      rintro ⟨m, hm1, hm2⟩
      apply hnot
      simp only [coe_filter, mem_range, Set.mem_image, Set.mem_ofPred_eq]
      have hle : m ≤ m ^ 2 := by nlinarith
      exact ⟨m, ⟨by omega, hm1, by omega⟩, by ext <;> simp only <;> omega⟩
    · intro m hm
      simp only [mem_filter, mem_range] at hm
      have hm1 : 1 ≤ m ^ 2 := Nat.one_le_pow _ _ hm.2.1
      have e : m ^ 2 - 1 + 1 = m ^ 2 := by omega
      simp only
      rw [e, coeff_S_sq m hm.2.1]
      have : (((m ^ 2 - 1 : ℕ) : ℚ) + 1) = (m : ℚ) ^ 2 := by
        have : ((m ^ 2 - 1 + 1 : ℕ) : ℚ) = ((m ^ 2 : ℕ) : ℚ) := by rw [e]
        push_cast at this
        exact_mod_cast this
      rw [this]
  -- multiply by n!
  have h3 : a (n + 1) = ∑ m ∈ (range (n + 2)).filter (fun m => 1 ≤ m ∧ m ^ 2 ≤ n + 1),
      ((n.descFactorial (m ^ 2 - 1) : ℚ) * ((m : ℚ) ^ 2 / (m : ℚ) ^ m)) * a (n + 1 - m ^ 2) := by
    have : a (n + 1) = (n.factorial : ℚ) * (coeff (n + 1) A * ((n : ℚ) + 1)) := by
      unfold a; rw [Nat.factorial_succ]; push_cast; ring
    rw [this, h1, h2, mul_sum]
    refine sum_congr rfl fun m hm => ?_
    simp only [mem_filter, mem_range] at hm
    have hm1 : 1 ≤ m ^ 2 := Nat.one_le_pow _ _ hm.2.1
    have hf : (n + 1 - m ^ 2).factorial * n.descFactorial (m ^ 2 - 1) = n.factorial := by
      have := Nat.factorial_mul_descFactorial (n := n) (k := m ^ 2 - 1) (by omega)
      have e : n - (m ^ 2 - 1) = n + 1 - m ^ 2 := by omega
      rwa [e] at this
    unfold a
    rw [← hf]
    push_cast
    ring
  rw [h3]
  have hsplit : (range (n + 2)).filter (fun m => 1 ≤ m ∧ m ^ 2 ≤ n + 1)
      = insert 1 ((range (n + 2)).filter (fun m => 2 ≤ m ∧ m ^ 2 ≤ n + 1)) := by
    ext m
    simp only [mem_filter, mem_range, mem_insert]
    constructor
    · rintro ⟨h1, h2, h3⟩
      rcases Nat.lt_or_ge m 2 with h | h
      · left; omega
      · right; exact ⟨h1, h, h3⟩
    · rintro (rfl | ⟨h1, h2, h3⟩)
      · exact ⟨by omega, le_refl _, by omega⟩
      · exact ⟨h1, by omega, h3⟩
  rw [hsplit, sum_insert (by simp)]
  simp

-- agreement with the OEIS data: 1, 1, 1, 1, 7, 31, 91, ... (proved from the definition, since `a` is not computable)
lemma a0 : a 0 = 1 := by unfold a; rw [A0]; simp

lemma a1 : a 1 = 1 := by
  have h : (range (0 + 2)).filter (fun m => 2 ≤ m ∧ m ^ 2 ≤ 0 + 1) = ∅ := by decide
  have := recur 0; rw [h, sum_empty, a0] at this; simpa using this

lemma a2 : a 2 = 1 := by
  have h : (range (1 + 2)).filter (fun m => 2 ≤ m ∧ m ^ 2 ≤ 1 + 1) = ∅ := by decide
  have := recur 1; rw [h, sum_empty, a1] at this; simpa using this

lemma a3 : a 3 = 1 := by
  have h : (range (2 + 2)).filter (fun m => 2 ≤ m ∧ m ^ 2 ≤ 2 + 1) = ∅ := by decide
  have := recur 2; rw [h, sum_empty, a2] at this; simpa using this

lemma a4 : a 4 = 7 := by
  have h : (range (3 + 2)).filter (fun m => 2 ≤ m ∧ m ^ 2 ≤ 3 + 1) = {2} := by decide
  have := recur 3
  rw [h, sum_singleton, a3] at this
  norm_num [a0, Nat.descFactorial] at this
  exact this

lemma a5 : a 5 = 31 := by
  have h : (range (4 + 2)).filter (fun m => 2 ≤ m ∧ m ^ 2 ≤ 4 + 1) = {2} := by decide
  have := recur 4
  rw [h, sum_singleton, a4] at this
  norm_num [a1, Nat.descFactorial] at this
  exact this

lemma a6 : a 6 = 91 := by
  have h : (range (5 + 2)).filter (fun m => 2 ≤ m ∧ m ^ 2 ≤ 5 + 1) = {2} := by decide
  have := recur 5
  rw [h, sum_singleton, a5] at this
  norm_num [a2, Nat.descFactorial] at this
  exact this

/-- the conjecture: every a(n), n >= 0, is an integer that is congruent to 1 modulo 6 -/
theorem conjecture : ∀ n : ℕ, ∃ z : ℤ, a n = z ∧ z ≡ 1 [ZMOD 6] := by
  intro n
  induction n using Nat.strong_induction_on with
  | _ n ih =>
    rcases n with _ | n
    · refine ⟨1, ?_, rfl⟩
      unfold a; rw [A0]; simp
    · choose! z hz hz1 using ih
      have hc : ∀ m : ℕ, ∃ c : ℕ, 2 ≤ m → m ^ 2 ≤ n + 1 →
          (n.descFactorial (m ^ 2 - 1) : ℚ) * ((m : ℚ) ^ 2 / (m : ℚ) ^ m) = 6 * c := by
        intro m
        by_cases h : 2 ≤ m ∧ m ^ 2 ≤ n + 1
        · obtain ⟨c, hc⟩ := (six_dvd m h.1).trans (Nat.factorial_dvd_descFactorial n (m ^ 2 - 1))
          refine ⟨c, fun _ _ => ?_⟩
          rw [hc]
          have hm0 : (m : ℚ) ≠ 0 := by have := h.1; positivity
          have e : (m : ℚ) ^ m = m ^ (m - 2) * m ^ 2 := by
            rw [← pow_add]; congr 1; omega
          rw [e]
          push_cast
          field_simp
        · exact ⟨0, fun h1 h2 => absurd ⟨h1, h2⟩ h⟩
      choose c hc using hc
      refine ⟨z n + 6 * ∑ m ∈ (range (n + 2)).filter (fun m => 2 ≤ m ∧ m ^ 2 ≤ n + 1),
        (c m : ℤ) * z (n + 1 - m ^ 2), ?_, ?_⟩
      · rw [recur, hz n (by omega)]
        push_cast
        rw [mul_sum]
        congr 1
        refine sum_congr rfl fun m hm => ?_
        simp only [mem_filter, mem_range] at hm
        have hm1 : 1 ≤ m ^ 2 := Nat.one_le_pow _ _ (by omega)
        rw [hc m hm.2.1 hm.2.2, hz (n + 1 - m ^ 2) (by omega)]
        ring
      · have h1 := hz1 n (by omega)
        unfold Int.ModEq at *
        omega

end A226838

#print axioms A226838.conjecture
