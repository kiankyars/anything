/-
OEIS A009003: Hypotenuse numbers (squares are sums of 2 nonzero squares).
Conjecture (Mats Granvik, Jul 06 2024), verbatim from the entry:
  "Conjecture: Numbers m such that the limit: Limit_{s->1} zeta(s)*Sum_{k=1..m} [k|m]*A008683(k)*(i^k)/(k^(s - 1)) exists,
  which is equivalent to numbers m such that abs(Sum_{k=1..m} [k|m]*A008683(k)*(i^k)) = 0."
Result: PROVED (for all m >= 1)
Idea of the proof: m is a hypotenuse number exactly if some prime p = 4j+1 divides m (descent in one direction, Fermat's
two-square theorem in the other). If such a p divides m, pair every squarefree divisor k not divisible by p with p*k:
since i^(p*k) = i^k and mu(p*k) = -mu(k), the sum over the divisors is 0. If there is no such p, the imaginary part of the
sum is the product of 1 - chi(p) over the primes p dividing m, where chi(p) is 0 or -1, so the sum is not 0.
Finally zeta(s) has a simple pole at s = 1, so zeta(s)*D(s) has a limit at 1 exactly if D(1) = 0, and D(1) is the sum above.
-/
import Mathlib

open Complex Filter Topology ArithmeticFunction
open scoped ArithmeticFunction.Moebius

namespace A009003

/-- Hypotenuse numbers: the square of `m` is the sum of two nonzero squares. -/
def Hyp (m : ℕ) : Prop := ∃ a b : ℕ, 0 < a ∧ 0 < b ∧ m ^ 2 = a ^ 2 + b ^ 2

/-- `Sum_{k=1..m} [k|m] * mu(k) * i^k`. -/
noncomputable def S (m : ℕ) : ℂ :=
  ∑ k ∈ Finset.Icc 1 m, if k ∣ m then (μ k : ℂ) * I ^ k else 0

/-- `Sum_{k=1..m} [k|m] * mu(k) * i^k / k^(s-1)`. -/
noncomputable def D (m : ℕ) (s : ℂ) : ℂ :=
  ∑ k ∈ Finset.Icc 1 m, if k ∣ m then (μ k : ℂ) * I ^ k / (k : ℂ) ^ (s - 1) else 0

theorem descent (m : ℕ) (hm : 0 < m) (h : ∀ p : ℕ, p.Prime → p ∣ m → p % 4 ≠ 1) :
    ∀ a b : ℕ, m ^ 2 = a ^ 2 + b ^ 2 → a = 0 ∨ b = 0 := by
  induction m using Nat.strong_induction_on with
  | _ m ih =>
    intro a b hab
    by_cases h1 : m = 1
    · subst h1
      by_contra hcon
      push Not at hcon
      have ha : 1 ≤ a := by omega
      have hb : 1 ≤ b := by omega
      nlinarith
    · obtain ⟨p, hp, hpm⟩ := Nat.exists_prime_and_dvd h1
      have : Fact p.Prime := ⟨hp⟩
      have hboth : p ∣ a ∧ p ∣ b := by
        rcases hp.eq_two_or_odd with h2 | h2
        · subst h2
          obtain ⟨c, rfl⟩ := hpm
          have h4 : (a ^ 2 + b ^ 2) % 4 = 0 := by rw [← hab]; ring_nf; omega
          have ha : a % 4 = 0 ∨ a % 4 = 1 ∨ a % 4 = 2 ∨ a % 4 = 3 := by omega
          have hb : b % 4 = 0 ∨ b % 4 = 1 ∨ b % 4 = 2 ∨ b % 4 = 3 := by omega
          rcases ha with ha | ha | ha | ha <;> rcases hb with hb | hb | hb | hb <;>
            simp [Nat.add_mod, Nat.pow_mod, ha, hb] at h4 <;> constructor <;> omega
        · have h3 : p % 4 = 3 := by
            have := h p hp hpm
            omega
          have hz : ((a : ZMod p)) ^ 2 + (b : ZMod p) ^ 2 = 0 := by
            have h5 : ((m : ZMod p)) = 0 := (ZMod.natCast_eq_zero_iff _ _).2 hpm
            have h6 := congrArg (fun x : ℕ => (x : ZMod p)) hab
            simp only [Nat.cast_pow, Nat.cast_add, h5] at h6
            rw [← h6]; ring
          have hb0 : (b : ZMod p) = 0 := by
            by_contra hb
            exact ZMod.mod_four_ne_three_of_sq_eq_neg_sq' hb (eq_neg_of_add_eq_zero_left hz) h3
          have ha0 : (a : ZMod p) = 0 := by
            rw [hb0] at hz
            simpa using hz
          exact ⟨(ZMod.natCast_eq_zero_iff _ _).1 ha0, (ZMod.natCast_eq_zero_iff _ _).1 hb0⟩
      obtain ⟨⟨a', rfl⟩, ⟨b', rfl⟩⟩ := hboth
      obtain ⟨m', rfl⟩ := hpm
      have hm' : 0 < m' := Nat.pos_of_mul_pos_left hm
      have hlt : m' < p * m' := by nlinarith [hp.two_le]
      have hab' : m' ^ 2 = a' ^ 2 + b' ^ 2 := by
        have hp2 : 0 < p ^ 2 := pow_pos hp.pos 2
        apply Nat.eq_of_mul_eq_mul_left hp2
        nlinarith
      rcases ih m' hlt hm' (fun q hq hqm => h q hq (hqm.mul_left p)) a' b' hab' with h7 | h7
      · left; rw [h7, mul_zero]
      · right; rw [h7, mul_zero]

/-- Hypotenuse numbers are the multiples of primes of the form `4j+1`. -/
theorem hyp_iff (m : ℕ) (hm : 0 < m) : Hyp m ↔ ∃ p : ℕ, p.Prime ∧ p ∣ m ∧ p % 4 = 1 := by
  constructor
  · rintro ⟨a, b, ha, hb, hab⟩
    by_contra hcon
    push Not at hcon
    rcases descent m hm hcon a b hab with h | h <;> omega
  · rintro ⟨p, hp, ⟨c, rfl⟩, h4⟩
    have : Fact p.Prime := ⟨hp⟩
    obtain ⟨u, v, huv⟩ := Nat.Prime.sq_add_sq (p := p) (by omega)
    have hc : 0 < c := Nat.pos_of_mul_pos_left hm
    have hsq : ∀ x : ℕ, x ^ 2 ≠ p := by
      intro x hx
      exact hp.prime.irreducible.not_isSquare ⟨x, by rw [← hx, sq]⟩
    have hu : 0 < u := by
      rcases Nat.eq_zero_or_pos u with h | h
      · subst h; exact absurd (by simpa using huv) (hsq v)
      · exact h
    have hv : 0 < v := by
      rcases Nat.eq_zero_or_pos v with h | h
      · subst h; exact absurd (by simpa using huv) (hsq u)
      · exact h
    have hne : u ≠ v := by
      rintro rfl
      have : p = 2 * u ^ 2 := by omega
      omega
    wlog hlt : v < u generalizing u v
    · exact this v u (by rw [add_comm]; exact huv) hv hu hne.symm (by omega)
    obtain ⟨d, rfl⟩ : ∃ d, u = v + d := ⟨u - v, by omega⟩
    have hd : 0 < d := by omega
    refine ⟨c * (d * (2 * v + d)), c * (2 * (v + d) * v), by positivity, by positivity, ?_⟩
    rw [← huv]
    ring

theorem S_eq (m : ℕ) (hm : 0 < m) : S m = ∑ k ∈ m.divisors, (μ k : ℂ) * I ^ k := by
  unfold S
  rw [← Finset.sum_filter]
  apply Finset.sum_congr _ (fun _ _ => rfl)
  ext k
  simp only [Finset.mem_filter, Finset.mem_Icc, Nat.mem_divisors]
  constructor
  · rintro ⟨_, h⟩; exact ⟨h, by omega⟩
  · rintro ⟨h, _⟩; exact ⟨⟨Nat.pos_of_dvd_of_pos h hm, Nat.le_of_dvd hm h⟩, h⟩

theorem S_zero (m p : ℕ) (hm : 0 < m) (hp : p.Prime) (hpm : p ∣ m) (h4 : p % 4 = 1) : S m = 0 := by
  rw [S_eq m hm]
  have hIp : (I : ℂ) ^ p = I := by
    rw [← Nat.div_add_mod p 4, h4, pow_add, pow_mul, I_pow_four, one_pow, one_mul, pow_one]
  have hIpk : ∀ k : ℕ, (I : ℂ) ^ (p * k) = I ^ k := by intro k; rw [pow_mul, hIp]
  have hmu : ∀ k : ℕ, ¬ p ∣ k → (μ (p * k) : ℂ) = - (μ k : ℂ) := by
    intro k hk
    rw [isMultiplicative_moebius.map_mul_of_coprime ((Nat.Prime.coprime_iff_not_dvd hp).2 hk),
      moebius_apply_prime hp]
    push_cast; ring
  have hsplit : ∑ k ∈ m.divisors, (μ k : ℂ) * I ^ k =
      ∑ k ∈ m.divisors.filter Squarefree, (μ k : ℂ) * I ^ k := by
    rw [Finset.sum_filter]
    apply Finset.sum_congr rfl
    intro k _
    split_ifs with h
    · rfl
    · rw [moebius_eq_zero_of_not_squarefree h]; simp
  rw [hsplit]
  refine Finset.sum_involution (fun k _ => if p ∣ k then k / p else p * k) ?_ ?_ ?_ ?_
  · intro k hk
    simp only [Finset.mem_filter] at hk
    try dsimp only
    split_ifs with h
    · obtain ⟨j, rfl⟩ := h
      have hj : ¬ p ∣ j := by
        rintro ⟨i, rfl⟩
        exact hp.prime.not_unit (hk.2 p ⟨i, by ring⟩)
      rw [Nat.mul_div_cancel_left _ hp.pos, hIpk, hmu j hj]; ring
    · rw [hIpk, hmu k h]; ring
  · intro k hk _
    simp only [Finset.mem_filter, Nat.mem_divisors] at hk
    have hk0 : 0 < k := Nat.pos_of_dvd_of_pos hk.1.1 hm
    try dsimp only
    split_ifs with h
    · exact (Nat.div_lt_self hk0 hp.one_lt).ne
    · nlinarith [hp.two_le]
  · intro k hk
    simp only [Finset.mem_filter, Nat.mem_divisors] at hk ⊢
    split_ifs with h
    · exact ⟨⟨(Nat.div_dvd_of_dvd h).trans hk.1.1, hk.1.2⟩, hk.2.squarefree_of_dvd (Nat.div_dvd_of_dvd h)⟩
    · have hc := (Nat.Prime.coprime_iff_not_dvd hp).2 h
      exact ⟨⟨hc.mul_dvd_of_dvd_of_dvd hpm hk.1.1, hk.1.2⟩, (Nat.squarefree_mul hc).2 ⟨hp.prime.squarefree, hk.2⟩⟩
  · intro k hk
    simp only [Finset.mem_filter, Nat.mem_divisors] at hk
    try dsimp only
    split_ifs with h h2 h2
    · exfalso
      obtain ⟨j, rfl⟩ := h
      rw [Nat.mul_div_cancel_left _ hp.pos] at h2
      obtain ⟨i, rfl⟩ := h2
      exact hp.prime.not_unit (hk.2 p ⟨i, by ring⟩)
    · exact Nat.mul_div_cancel' h
    · exact Nat.mul_div_cancel_left _ hp.pos
    · exact absurd (dvd_mul_right p k) h2

/-- The character modulo 4 as an arithmetic function. -/
noncomputable def chi : ArithmeticFunction ℤ := ⟨fun n => ZMod.χ₄ (n : ZMod 4), by simp⟩

theorem chi_mult : chi.IsMultiplicative := by
  refine ⟨by simp [chi], fun {m n} _ => ?_⟩
  change ZMod.χ₄ ((m * n : ℕ) : ZMod 4) = ZMod.χ₄ (m : ZMod 4) * ZMod.χ₄ (n : ZMod 4)
  rw [Nat.cast_mul, map_mul]

theorem I_pow_im (k : ℕ) : ((I : ℂ) ^ k).im = (chi k : ℝ) := by
  have h : (I : ℂ) ^ k = I ^ (k % 4) := by
    conv_lhs => rw [← Nat.div_add_mod k 4, pow_add, pow_mul, I_pow_four, one_pow, one_mul]
  have h2 : chi k = if k % 2 = 0 then 0 else if k % 4 = 1 then 1 else -1 := ZMod.χ₄_nat_eq_if_mod_four k
  rw [h, h2]
  have : k % 4 = 0 ∨ k % 4 = 1 ∨ k % 4 = 2 ∨ k % 4 = 3 := by omega
  rcases this with h3 | h3 | h3 | h3
  · rw [h3, show k % 2 = 0 by omega]; simp
  · rw [h3, show k % 2 = 1 by omega]; simp
  · rw [h3, show k % 2 = 0 by omega]; simp
  · rw [h3, show k % 2 = 1 by omega]; simp [pow_succ]

theorem S_ne_zero (m : ℕ) (hm : 0 < m) (h : ∀ p : ℕ, p.Prime → p ∣ m → p % 4 ≠ 1) : S m ≠ 0 := by
  intro h0
  have h1 : (S m).im = ((∑ k ∈ m.divisors, μ k * chi k : ℤ) : ℝ) := by
    rw [S_eq m hm, Complex.im_sum]
    push_cast
    apply Finset.sum_congr rfl
    intro k _
    rw [Complex.mul_im, Complex.intCast_re, Complex.intCast_im, zero_mul, add_zero, I_pow_im]
  have h2 := chi_mult.prodPrimeFactors_one_sub chi hm.ne'
  have h3 : 0 < ∏ p ∈ m.primeFactors, (1 - chi p) := by
    apply Finset.prod_pos
    intro p hp
    have h5 := h p (Nat.prime_of_mem_primeFactors hp) (Nat.dvd_of_mem_primeFactors hp)
    have h6 : chi p = if p % 2 = 0 then 0 else if p % 4 = 1 then 1 else -1 := ZMod.χ₄_nat_eq_if_mod_four p
    rw [h6]
    split_ifs <;> simp_all
  simp only [Int.cast_id] at h2
  rw [h0, ← h2] at h1
  have h7 : ((∏ p ∈ m.primeFactors, (1 - chi p) : ℤ) : ℝ) = 0 := h1.symm
  have h8 : ∏ p ∈ m.primeFactors, (1 - chi p) = 0 := by exact_mod_cast h7
  omega

/-- The sum is zero exactly for the hypotenuse numbers. -/
theorem hyp_iff_S (m : ℕ) (hm : 0 < m) : Hyp m ↔ S m = 0 := by
  rw [hyp_iff m hm]
  constructor
  · rintro ⟨p, hp, hpm, h4⟩
    exact S_zero m p hm hp hpm h4
  · intro h
    by_contra hcon
    push Not at hcon
    exact S_ne_zero m hm hcon h

theorem D_one (m : ℕ) : D m 1 = S m := by
  unfold D S
  simp

theorem D_diff (m : ℕ) : DifferentiableAt ℂ (D m) 1 := by
  have h : D m = fun s => ∑ k ∈ Finset.Icc 1 m,
      if k ∣ m then (μ k : ℂ) * I ^ k * (k : ℂ) ^ (-(s - 1)) else 0 := by
    funext s
    unfold D
    apply Finset.sum_congr rfl
    intro k _
    rw [Complex.cpow_neg, div_eq_mul_inv]
  rw [h]
  apply DifferentiableAt.fun_sum
  intro k hk
  have hk0 : (k : ℂ) ≠ 0 := by
    have := (Finset.mem_Icc.1 hk).1
    exact_mod_cast (by omega : k ≠ 0)
  split_ifs
  · apply DifferentiableAt.const_mul
    apply DifferentiableAt.const_cpow
    · fun_prop
    · exact Or.inl hk0
  · exact differentiableAt_const _

/-- The limit exists exactly if the sum vanishes. -/
theorem limit_iff (m : ℕ) :
    (∃ l : ℂ, Tendsto (fun s : ℂ => riemannZeta s * D m s) (𝓝[≠] 1) (𝓝 l)) ↔ S m = 0 := by
  constructor
  · rintro ⟨l, hl⟩
    have h0 : Tendsto (fun s : ℂ => s - 1) (𝓝[≠] 1) (𝓝 0) := by
      have : Tendsto (fun s : ℂ => s - 1) (𝓝 1) (𝓝 (1 - 1)) := (continuous_id.sub continuous_const).tendsto 1
      rw [sub_self] at this
      exact this.mono_left nhdsWithin_le_nhds
    have h1 := h0.mul hl
    have h2 := riemannZeta_residue_one.mul ((D_diff m).continuousAt.tendsto.mono_left nhdsWithin_le_nhds)
    have h3 := tendsto_nhds_unique (h1.congr (fun s => by ring)) h2
    rw [zero_mul, one_mul, D_one] at h3
    exact h3.symm
  · intro h
    refine ⟨1 * deriv (D m) 1, ?_⟩
    have h1 := hasDerivAt_iff_tendsto_slope.1 (D_diff m).hasDerivAt
    have h2 := riemannZeta_residue_one.mul h1
    refine h2.congr' ?_
    filter_upwards [self_mem_nhdsWithin] with s hs
    have hs' : s - 1 ≠ 0 := sub_ne_zero.2 hs
    rw [slope_def_field, D_one, h, sub_zero]
    field_simp

/-- The conjecture: for `m ≥ 1` the following are equivalent: `m` is a hypotenuse number; the limit of
`zeta(s) * Sum_{k=1..m} [k|m] mu(k) i^k / k^(s-1)` for `s → 1` exists; `|Sum_{k=1..m} [k|m] mu(k) i^k| = 0`. -/
theorem conjecture (m : ℕ) (hm : 0 < m) :
    (Hyp m ↔ ∃ l : ℂ, Tendsto (fun s : ℂ => riemannZeta s * D m s) (𝓝[≠] 1) (𝓝 l)) ∧
    (Hyp m ↔ ‖S m‖ = 0) := by
  rw [limit_iff, norm_eq_zero]
  exact ⟨hyp_iff_S m hm, hyp_iff_S m hm⟩

/-- A finite search that decides `Hyp`. -/
theorem hyp_bounded (m : ℕ) : Hyp m ↔ ∃ a < m, ∃ b < m, 0 < a ∧ 0 < b ∧ m ^ 2 = a ^ 2 + b ^ 2 := by
  constructor
  · rintro ⟨a, b, ha, hb, h⟩
    exact ⟨a, by nlinarith, b, by nlinarith, ha, hb, h⟩
  · rintro ⟨a, _, b, _, h⟩
    exact ⟨a, b, h⟩

instance : DecidablePred Hyp := fun m => decidable_of_iff _ (hyp_bounded m).symm

-- agreement with the OEIS data
#guard (List.range 62).filter (fun m => decide (Hyp m)) =
  [5,10,13,15,17,20,25,26,29,30,34,35,37,39,40,41,45,50,51,52,53,55,58,60,61]

end A009003

#print axioms A009003.conjecture
