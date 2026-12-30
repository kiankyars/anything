/-
OEIS A305550: Expansion of e.g.f. Product_{k>=1} (1 + (exp(x) - 1)^k).
Conjecture (Peter Bala, Jul 08 2022), verbatim from the entry:
  "Conjecture: Let k be a positive integer. The sequence obtained by reducing a(n) modulo k is
   eventually periodic with the period dividing phi(k) = A000010(k). For example, modulo 16 we
   obtain the sequence [1, 1, 3, 3, 7, 3, 15, 11, 7, 3, 15, 11, 7, 3, 15, 11, ...], with an apparent
   period of 4 beginning at a(4). Cf. A167137.
   More generally, we conjecture that the same property holds for integer sequences having an
   e.g.f. of the form G(exp(x) - 1), where G(x) is an integral power series."
Result: PROVED (both the statement for A305550 and the general statement)
Idea of the proof: If the e.g.f. is Sum_j g_j (exp(x)-1)^j with integers g_j, then
a(n) = Sum_{j<=n} g_j E(n,j), where E(n,j) = n! [x^n] (exp(x)-1)^j is the number of surjections from
an n-set onto a j-set.  E(n,j) is divisible by j!, hence by k as soon as j >= k; so modulo k only
the terms j < k survive.  On the other hand E(n,j) = Sum_m (-1)^(j-m) binomial(j,m) m^n, and
m^(n+phi(k)) == m^n (mod k) for every m as soon as n >= k (check each prime power dividing k).
Therefore a(n+phi(k)) == a(n) (mod k) for all n >= k.
-/
import Mathlib

open PowerSeries Finset

namespace A305550

/-- the power series `exp(x) - 1` -/
noncomputable def u : ℚ⟦X⟧ := exp ℚ - 1

/-- `a n = n! [x^n] ∏_{k ≥ 1} (1 + (exp(x)-1)^k)`.  Factors with `k > n` do not influence the
coefficient of `x^n` (see `coeff_prod_stable`), so the product may be cut at `k = n`. -/
noncomputable def a (n : ℕ) : ℚ :=
  (n.factorial : ℚ) * coeff n (∏ k ∈ range n, (1 + u ^ (k + 1)))

/-- "The sequence reduced modulo `k` is eventually periodic with period dividing `φ(k)`,
for every positive integer `k`." -/
def EventuallyPeriodicMod (b : ℕ → ℤ) : Prop :=
  ∀ k : ℕ, 1 ≤ k → ∃ p N : ℕ, 0 < p ∧ p ∣ Nat.totient k ∧
    ∀ n, N ≤ n → b (n + p) ≡ b n [ZMOD k]

/-- `E n j = n! [x^n] (exp(x)-1)^j`, given by its recurrence (see `E_eq`) -/
def E : ℕ → ℕ → ℤ
  | 0, 0 => 1
  | 0, _ + 1 => 0
  | _ + 1, 0 => 0
  | n + 1, j + 1 => (j + 1) * (E n (j + 1) + E n j)

lemma dX_u : d⁄dX u = u + 1 := by
  unfold u
  rw [map_sub, derivative_exp, derivative_one]
  ring

lemma E_eq (n : ℕ) : ∀ j, (n.factorial : ℚ) * coeff n (u ^ j) = E n j := by
  induction n with
  | zero =>
    intro j
    cases j with
    | zero => simp [E]
    | succ j => simp [E, u]
  | succ n ih =>
    intro j
    cases j with
    | zero => simp [E, coeff_one]
    | succ j =>
      have h1 : d⁄dX (u ^ (j + 1)) = C ((j : ℚ) + 1) * (u ^ (j + 1) + u ^ j) := by
        rw [Derivation.leibniz_pow, dX_u, Nat.add_sub_cancel, smul_eq_mul, nsmul_eq_mul]
        simp only [map_add, map_natCast, map_one]
        push_cast
        ring
      have h2 := congrArg (coeff n) h1
      rw [coeff_derivative, coeff_C_mul, map_add] at h2
      have h3 := ih (j + 1)
      have h4 := ih j
      simp only [E]
      push_cast
      rw [Nat.factorial_succ, ← h3, ← h4]
      push_cast
      linear_combination (n.factorial : ℚ) * h2

lemma E_zero_of_lt : ∀ n j, n < j → E n j = 0 := by
  intro n
  induction n with
  | zero => intro j hj; cases j with
    | zero => omega
    | succ j => rfl
  | succ n ih => intro j hj; cases j with
    | zero => omega
    | succ j => simp only [E]; rw [ih _ (by omega), ih _ (by omega)]; ring

lemma coeff_u_pow (n j : ℕ) : coeff n (u ^ j) = (E n j : ℚ) / n.factorial := by
  rw [← E_eq, mul_div_cancel_left₀]
  exact_mod_cast n.factorial_ne_zero

lemma fact_dvd_E (n : ℕ) : ∀ j, (j.factorial : ℤ) ∣ E n j := by
  induction n with
  | zero => intro j; cases j <;> simp [E]
  | succ n ih =>
    intro j
    cases j with
    | zero => simp [E]
    | succ j =>
      simp only [E]
      rw [Nat.factorial_succ]
      push_cast
      apply mul_dvd_mul_left
      refine dvd_add ?_ (ih j)
      refine dvd_trans ?_ (ih (j + 1))
      rw [Nat.factorial_succ]
      push_cast
      exact dvd_mul_left _ _

lemma E_formula (n j : ℕ) :
    E n j = ∑ m ∈ range (j + 1), (-1 : ℤ) ^ (j - m) * (j.choose m : ℤ) * (m : ℤ) ^ n := by
  have h : ((E n j : ℤ) : ℚ) =
      ∑ m ∈ range (j + 1), (-1 : ℚ) ^ (j - m) * (j.choose m : ℚ) * (m : ℚ) ^ n := by
    rw [← E_eq, u, sub_eq_add_neg, add_pow, map_sum, mul_sum]
    refine sum_congr rfl fun m _ => ?_
    have : exp ℚ ^ m * (-1) ^ (j - m) * (j.choose m : ℚ⟦X⟧)
        = C ((-1 : ℚ) ^ (j - m) * (j.choose m : ℚ)) * exp ℚ ^ m := by
      simp only [map_mul, map_pow, map_neg, map_one, map_natCast]
      ring
    rw [this, coeff_C_mul, exp_pow_eq_rescale_exp, coeff_rescale, coeff_exp]
    have hf : (n.factorial : ℚ) ≠ 0 := by exact_mod_cast n.factorial_ne_zero
    simp only [Algebra.algebraMap_self, RingHom.id_apply]
    field_simp
  exact_mod_cast h

/-- `i^(n+φ(k)) ≡ i^n (mod k)` for all `i`, as soon as `n ≥ k` -/
lemma pow_per (k i n : ℕ) (hk : 1 ≤ k) (hn : k ≤ n) :
    i ^ (n + Nat.totient k) ≡ i ^ n [MOD k] := by
  rcases Nat.eq_zero_or_pos i with rfl | hi
  · rw [zero_pow (by omega), zero_pow (by omega)]
  · have hle : i ^ n ≤ i ^ (n + Nat.totient k) := Nat.pow_le_pow_right hi (by omega)
    apply Nat.ModEq.symm
    rw [Nat.modEq_iff_dvd' hle, Nat.dvd_iff_prime_pow_dvd_dvd]
    intro p e hp hpe
    rw [← Nat.modEq_iff_dvd' hle]
    by_cases hpi : p ∣ i
    · have he : e ≤ n := by
        have h1 : e < p ^ e := Nat.lt_pow_self hp.one_lt
        have h2 : p ^ e ≤ k := Nat.le_of_dvd (by omega) hpe
        omega
      have h1 : p ^ e ∣ i ^ n := (pow_dvd_pow p he).trans (pow_dvd_pow_of_dvd hpi n)
      have h2 : p ^ e ∣ i ^ (n + Nat.totient k) := h1.trans (pow_dvd_pow i (by omega))
      exact ((Nat.modEq_zero_iff_dvd).2 h1).trans ((Nat.modEq_zero_iff_dvd).2 h2).symm
    · have hc : Nat.Coprime i (p ^ e) :=
        Nat.Coprime.pow_right e ((hp.coprime_iff_not_dvd.2 hpi).symm)
      obtain ⟨c, hcφ⟩ := Nat.totient_dvd_of_dvd hpe
      rw [hcφ, pow_add, pow_mul]
      have h1 := ((Nat.ModEq.pow_totient hc).pow c).mul_left (i ^ n)
      rw [one_pow, mul_one] at h1
      exact h1.symm

lemma E_per (k n j : ℕ) (hk : 1 ≤ k) (hn : k ≤ n) :
    E (n + Nat.totient k) j ≡ E n j [ZMOD k] := by
  rw [E_formula, E_formula]
  apply Int.ModEq.symm
  rw [Int.modEq_iff_dvd, ← sum_sub_distrib]
  refine dvd_sum fun m _ => ?_
  rw [← mul_sub]
  apply Dvd.dvd.mul_left
  have h := (Nat.modEq_iff_dvd.1 (pow_per k m n hk hn).symm)
  push_cast at h
  exact h

/-- the integer sequence with e.g.f. `∑ g_j (exp(x)-1)^j` -/
def S (g : ℕ → ℤ) (n : ℕ) : ℤ := ∑ j ∈ range (n + 1), g j * E n j

lemma S_red (g : ℕ → ℤ) (k n : ℕ) (hk : 1 ≤ k) (hn : k ≤ n) :
    ∑ j ∈ range k, g j * E n j ≡ S g n [ZMOD k] := by
  rw [Int.modEq_iff_dvd]
  unfold S
  rw [← sum_range_add_sum_Ico (fun j => g j * E n j) (show k ≤ n + 1 by omega), add_sub_cancel_left]
  refine dvd_sum fun j hj => ?_
  rw [mem_Ico] at hj
  apply Dvd.dvd.mul_left
  refine dvd_trans ?_ (fact_dvd_E n j)
  exact_mod_cast Nat.dvd_factorial (by omega) hj.1

lemma S_per (g : ℕ → ℤ) : EventuallyPeriodicMod (S g) := by
  intro k hk
  refine ⟨Nat.totient k, k, Nat.totient_pos.2 (by omega), dvd_rfl, fun n hn => ?_⟩
  refine (S_red g k (n + Nat.totient k) hk (by omega)).symm.trans
    (Int.ModEq.trans ?_ (S_red g k n hk hn))
  apply Int.ModEq.symm
  rw [Int.modEq_iff_dvd, ← sum_sub_distrib]
  refine dvd_sum fun j _ => ?_
  rw [← mul_sub]
  exact Dvd.dvd.mul_left (Int.modEq_iff_dvd.1 (E_per k n j hk hn).symm) _

/-- the integral polynomials `∏_{k=1}^{N} (1 + x^k)` -/
noncomputable def P (N : ℕ) : Polynomial ℤ := ∏ k ∈ range N, (1 + Polynomial.X ^ (k + 1))

/-- `g j` is the coefficient of `x^j` in `∏_{k≥1} (1 + x^k)` -/
noncomputable def g (j : ℕ) : ℤ := (P j).coeff j

lemma P_stable (j N : ℕ) (h : j ≤ N) : (P N).coeff j = g j := by
  induction N, h using Nat.le_induction with
  | base => rfl
  | succ N hN ih =>
    unfold P at ih ⊢
    rw [prod_range_succ, mul_add, mul_one, Polynomial.coeff_add, ih,
      Polynomial.coeff_mul_X_pow', ite_eq_right (by omega), add_zero]

lemma coeff_prod (n N : ℕ) (h : n ≤ N) :
    (n.factorial : ℚ) * coeff n (∏ k ∈ range N, (1 + u ^ (k + 1))) = S g n := by
  have h1 : (∏ k ∈ range N, (1 + u ^ (k + 1))) = Polynomial.aeval u (P N) := by
    unfold P
    simp [map_prod]
  have h2 : (P N).natDegree < (P N).natDegree + (n + 1) := by omega
  rw [h1, Polynomial.aeval_eq_sum_range' h2, map_sum, mul_sum]
  unfold S
  push_cast
  have h3 : ∀ j ∈ range ((P N).natDegree + (n + 1)),
      (n.factorial : ℚ) * coeff n ((P N).coeff j • u ^ j) = ((P N).coeff j : ℚ) * (E n j : ℚ) := by
    intro j _
    rw [← E_eq, map_zsmul, zsmul_eq_mul]
    ring
  refine Eq.trans (sum_congr rfl fun j hj => (h3 j hj :)) ?_
  symm
  rw [← sum_subset (range_subset_range.2 (show n + 1 ≤ (P N).natDegree + (n + 1) by omega))]
  · refine sum_congr rfl fun j hj => ?_
    rw [mem_range] at hj
    rw [P_stable j N (by omega)]
  · intro j _ hj
    rw [mem_range] at hj
    rw [E_zero_of_lt n j (by omega)]
    simp

/-- cutting the infinite product anywhere beyond `n` gives the same coefficient of `x^n` -/
lemma coeff_prod_stable (n N : ℕ) (h : n ≤ N) :
    (n.factorial : ℚ) * coeff n (∏ k ∈ range N, (1 + u ^ (k + 1))) = a n := by
  rw [coeff_prod n N h, a, coeff_prod n n le_rfl]

/-- the conjecture: (1) A305550 is an integer sequence which modulo every `k ≥ 1` is eventually
periodic with period dividing `φ(k)`; (2) the same holds for every integer sequence `b` whose
e.g.f. `∑ b(n) x^n/n!` equals `G(exp(x)-1)` for a power series `G` with integer coefficients. -/
theorem conjecture :
    (∃ b : ℕ → ℤ, (∀ n, (b n : ℚ) = a n) ∧ EventuallyPeriodicMod b) ∧
    (∀ (G : ℤ⟦X⟧) (b : ℕ → ℤ),
      PowerSeries.mk (fun n => (b n : ℚ) / n.factorial)
        = (G.map (Int.castRingHom ℚ)).subst u →
      EventuallyPeriodicMod b) := by
  constructor
  · exact ⟨S g, fun n => (coeff_prod n n le_rfl).symm, S_per g⟩
  · intro G b h
    have hu : HasSubst u := HasSubst.of_constantCoeff_zero' (by simp [u])
    have hb : b = S (fun j => coeff j G) := by
      funext n
      have h1 := congrArg (coeff n) h
      rw [coeff_mk, coeff_subst' hu] at h1
      rw [finsum_eq_sum_of_support_subset (s := range (n + 1))] at h1
      · have hf : (n.factorial : ℚ) ≠ 0 := by exact_mod_cast n.factorial_ne_zero
        rw [div_eq_iff hf, sum_mul] at h1
        have h2 : (b n : ℚ) = ((S (fun j => coeff j G) n : ℤ) : ℚ) := by
          rw [h1]
          unfold S
          push_cast
          refine sum_congr rfl fun j _ => ?_
          rw [coeff_u_pow, coeff_map, smul_eq_mul]
          simp only [eq_intCast]
          field_simp
        exact_mod_cast h2
      · intro j hj
        rw [Function.mem_support] at hj
        rw [coe_range, Set.mem_Iio]
        by_contra hc
        apply hj
        rw [coeff_u_pow, E_zero_of_lt n j (by omega)]
        simp
    rw [hb]
    exact S_per _

-- agreement with the data of the entry
#guard (List.range 8).map (fun n => ∑ j ∈ range (n + 1), [1,1,1,2,2,3,4,5].getD j 0 * E n j) =
  [1,1,3,19,135,1171,12543,156619]

end A305550

#print axioms A305550.conjecture
