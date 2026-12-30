/-
OEIS A049473: Nearest integer to n/sqrt(2).
Conjecture (Clark Kimberling, Oct 05 2014), verbatim from the entry:
  "Let s(n) = zeta(3) - Sum_{k=1..n} 1/k^3.  Conjecture:  for n >=1, s(a(n)) < 1/n^2 < s(a(n)-1),
   and the difference sequence of A049473 consists solely of 0's and 1, in positions given by the
   nonhomogeneous Beatty sequences A001954 and A001953, respectively."
  (A001953: a(n) = floor((n + 1/2)*sqrt(2)); A001954: a(n) = floor((n + 1/2)*(2 + sqrt(2))); both have offset 0.)
Result: PROVED
Idea of the proof: The tail s(m) = 1/(m+1)^3 + 1/(m+2)^3 + ... is squeezed between two telescoping
  sums: 1/(2m^2+2m+1) < s(m) < 2/(2m+1)^2, because 4x/(4x^4+1) < 1/x^3 < 16x/(4x^2-1)^2.
  If m is the integer nearest to n/sqrt(2), then (2m-1)^2 < 2n^2 < (2m+1)^2, and since an odd square is
  never equal to 2n^2 the left inequality even gives (2m-1)^2 + 1 <= 2n^2.  These two facts are exactly
  what is needed to put 1/n^2 between s(m) and s(m-1) (the lower estimate is sharp enough for the
  infinitely many Pell solutions of 2n^2 = (2m-1)^2 + 1).  For the second part, a step of the
  rounding function happens between n and n+1 exactly if some half-integer multiple (j+1/2)*sqrt(2) lies
  between n and n+1, and no step happens exactly if (j+1/2)*(2+sqrt(2)) does, with j = n - a(n).
-/
import Mathlib

namespace A049473

open Finset Filter Topology

/-- `a n` is the integer nearest to `n / √2`. -/
noncomputable def a (n : ℕ) : ℕ := (round ((n : ℝ) / √2)).toNat

/-- `s n = ζ(3) - ∑_{k=1}^{n} 1/k^3`. -/
noncomputable def s (n : ℕ) : ℝ := (riemannZeta 3).re - ∑ k ∈ Icc 1 n, 1 / (k : ℝ) ^ 3

lemma sqrt2_sq : √2 * √2 = (2 : ℝ) := Real.mul_self_sqrt (by norm_num)
lemma sqrt2_pos : (0 : ℝ) < √2 := by positivity
lemma sqrt2_gt : (1.4 : ℝ) < √2 := by
  rw [Real.lt_sqrt (by norm_num)]; norm_num
lemma sqrt2_lt : √2 < (1.5 : ℝ) := by
  rw [Real.sqrt_lt' (by norm_num)]; norm_num

lemma div_eq (n : ℕ) : (n : ℝ) / √2 = n * √2 / 2 := by
  have := sqrt2_pos
  rw [div_eq_div_iff (by positivity) (by norm_num)]
  rw [mul_assoc, sqrt2_sq]

/-- the integer in the definition is really nonnegative, so `toNat` loses nothing -/
lemma a_cast (n : ℕ) : ((a n : ℕ) : ℤ) = round ((n : ℝ) / √2) := by
  unfold a
  apply Int.toNat_of_nonneg
  rw [round_eq]
  apply Int.floor_nonneg.mpr
  positivity

lemma a_iff (n m : ℕ) : a n = m ↔ (2 * (m : ℝ) - 1 ≤ n * √2 ∧ n * √2 < 2 * m + 1) := by
  rw [← Int.natCast_inj, a_cast, round_eq, Int.floor_eq_iff, div_eq]
  push_cast
  constructor
  · rintro ⟨h1, h2⟩; constructor <;> linarith
  · rintro ⟨h1, h2⟩; constructor <;> linarith

lemma a_spec (n : ℕ) : 2 * (a n : ℝ) - 1 ≤ n * √2 ∧ n * √2 < 2 * a n + 1 := (a_iff n _).1 rfl

/-- an odd integer is never `N √2` -/
lemma ne_odd (N j : ℕ) : (N : ℝ) * √2 ≠ 2 * j + 1 := by
  intro h
  have h2 : ((N : ℝ) * √2) * (N * √2) = (2 * j + 1) * (2 * j + 1) := by rw [h]
  have h3 : (2 : ℝ) * (N * N) = (2 * j + 1) * (2 * j + 1) := by
    rw [← h2]; linear_combination (-(N : ℝ) * N) * sqrt2_sq
  have h4 : 2 * (N * N) = (2 * j + 1) * (2 * j + 1) := by exact_mod_cast h3
  have h5 : (2 * j + 1) * (2 * j + 1) = 2 * (2 * j * j + 2 * j) + 1 := by ring
  omega

/-- a computable formula, only used to compare with the data -/
lemma a_eq_sqrt (n : ℕ) : a n = (Nat.sqrt (2 * n ^ 2) + 1) / 2 := by
  rw [a_iff]
  set r := Nat.sqrt (2 * n ^ 2) with hr
  have h1 : r * r ≤ 2 * n ^ 2 := Nat.sqrt_le _
  have h2 : 2 * n ^ 2 < (r + 1) * (r + 1) := Nat.lt_succ_sqrt _
  have h1' : (r : ℝ) * r ≤ 2 * n ^ 2 := by exact_mod_cast h1
  have h2' : (2 : ℝ) * n ^ 2 < (r + 1) * (r + 1) := by exact_mod_cast h2
  have hsq : ((n : ℝ) * √2) * (n * √2) = 2 * n ^ 2 := by
    linear_combination ((n : ℝ) * n) * sqrt2_sq
  have h0 : (0 : ℝ) ≤ n * √2 := by positivity
  have hr0 : (0 : ℝ) ≤ r := by positivity
  have h3 : (r : ℝ) ≤ n * √2 := by nlinarith
  have h4 : (n : ℝ) * √2 < r + 1 := by nlinarith
  have h5 : 2 * ((r + 1) / 2) ≤ r + 1 := by omega
  have h6 : r + 1 ≤ 2 * ((r + 1) / 2) + 1 := by omega
  have h5' : 2 * (((r + 1) / 2 : ℕ) : ℝ) ≤ r + 1 := by exact_mod_cast h5
  have h6' : (r : ℝ) + 1 ≤ 2 * (((r + 1) / 2 : ℕ) : ℝ) + 1 := by exact_mod_cast h6
  constructor <;> linarith

-- comparison with the data of the entry (via the lemma `a_eq_sqrt`)
#guard (List.range 60).map (fun n => (Nat.sqrt (2 * n ^ 2) + 1) / 2) =
  [0,1,1,2,3,4,4,5,6,6,7,8,8,9,10,11,11,12,13,13,14,15,16,16,17,18,18,
    19,20,21,21,22,23,23,24,25,25,26,27,28,28,29,30,30,31,32,33,33,34,35,
    35,36,37,37,38,39,40,40,41,42]

/-! ### The tail of the zeta series -/

lemma s_tendsto : Tendsto s atTop (𝓝 0) := by
  have hsum : Summable (fun n : ℕ => 1 / (n : ℝ) ^ 3) :=
    Real.summable_one_div_nat_pow.2 (by norm_num)
  have hz : (riemannZeta 3).re = ∑' n : ℕ, 1 / (n : ℝ) ^ 3 := by
    have h := zeta_nat_eq_tsum_of_gt_one (k := 3) (by norm_num)
    have h' : riemannZeta 3 = ((∑' n : ℕ, 1 / (n : ℝ) ^ 3 : ℝ) : ℂ) := by
      rw [Complex.ofReal_tsum]
      push_cast at h ⊢
      exact h
    rw [h', Complex.ofReal_re]
  have h1 := (hsum.hasSum.tendsto_sum_nat).comp (tendsto_add_atTop_nat 1)
  have h2 : ∀ n : ℕ, ∑ k ∈ range (n + 1), 1 / (k : ℝ) ^ 3 = ∑ k ∈ Icc 1 n, 1 / (k : ℝ) ^ 3 := by
    intro n
    induction n with
    | zero => simp
    | succ n ih => rw [sum_range_succ, ih, sum_Icc_succ_top (by omega)]
  have h3 : Tendsto (fun n : ℕ => (riemannZeta 3).re - ∑ k ∈ range (n + 1), 1 / (k : ℝ) ^ 3)
      atTop (𝓝 ((riemannZeta 3).re - ∑' n : ℕ, 1 / (n : ℝ) ^ 3)) := h1.const_sub _
  rw [hz, sub_self] at h3
  refine h3.congr fun n => ?_
  change (∑' n : ℕ, 1 / (n : ℝ) ^ 3) - ∑ k ∈ range (n + 1), 1 / (k : ℝ) ^ 3 = s n
  unfold s
  rw [h2, hz]

lemma s_succ (n : ℕ) : s (n + 1) = s n - 1 / ((n : ℝ) + 1) ^ 3 := by
  unfold s
  rw [sum_Icc_succ_top (by omega)]
  push_cast
  ring

lemma nat_tendsto (g : ℕ → ℝ) (hg : ∀ n : ℕ, 0 ≤ g n ∧ g n ≤ 2 / ((n : ℝ) + 1)) :
    Tendsto g atTop (𝓝 0) := by
  have h : Tendsto (fun n : ℕ => 2 * (1 / ((n : ℝ) + 1))) atTop (𝓝 (2 * 0)) :=
    tendsto_one_div_add_atTop_nhds_zero_nat.const_mul 2
  rw [mul_zero] at h
  refine squeeze_zero (fun n => (hg n).1) (fun n => ?_) h
  have h1 := (hg n).2
  have h2 : 2 * (1 / ((n : ℝ) + 1)) = 2 / ((n : ℝ) + 1) := mul_one_div _ _
  exact h1.trans h2.ge

/-- a strictly decreasing sequence with limit `0` is positive -/
lemma pos_of_dec (D : ℕ → ℝ) (h : ∀ n, D (n + 1) < D n) (ht : Tendsto D atTop (𝓝 0)) (n : ℕ) :
    0 < D n := by
  have hanti : StrictAnti D := strictAnti_nat_of_succ_lt h
  exact lt_of_le_of_lt (hanti.antitone.le_of_tendsto ht (n + 1)) (h n)

lemma s_lower (m : ℕ) : 1 / (2 * (m : ℝ) ^ 2 + 2 * m + 1) < s m := by
  have hdec : ∀ n : ℕ, s (n + 1) - 1 / (2 * ((n + 1 : ℕ) : ℝ) ^ 2 + 2 * ((n + 1 : ℕ) : ℝ) + 1)
      < s n - 1 / (2 * (n : ℝ) ^ 2 + 2 * n + 1) := by
    intro n
    rw [s_succ]
    push_cast
    have hn : (0 : ℝ) ≤ n := by positivity
    have e : 1 / (2 * (n : ℝ) ^ 2 + 2 * n + 1) - 1 / (2 * ((n : ℝ) + 1) ^ 2 + 2 * (n + 1) + 1)
        = 4 * ((n : ℝ) + 1) / (4 * (n + 1) ^ 4 + 1) := by
      rw [div_sub_div _ _ (by positivity) (by positivity), div_eq_div_iff (by positivity) (by positivity)]
      ring
    have e2 : 4 * ((n : ℝ) + 1) / (4 * (n + 1) ^ 4 + 1) < 1 / ((n : ℝ) + 1) ^ 3 := by
      rw [div_lt_div_iff₀ (by positivity) (by positivity)]
      nlinarith
    linarith
  have h2 : Tendsto (fun m : ℕ => 1 / (2 * (m : ℝ) ^ 2 + 2 * m + 1)) atTop (𝓝 0) := by
    refine nat_tendsto _ (fun n => ⟨by positivity, ?_⟩)
    have hn : (0 : ℝ) ≤ n := by positivity
    rw [div_le_div_iff₀ (by positivity) (by positivity)]
    nlinarith
  have h3 := s_tendsto.sub h2
  rw [sub_zero] at h3
  have key := pos_of_dec (fun m : ℕ => s m - 1 / (2 * (m : ℝ) ^ 2 + 2 * m + 1)) hdec h3 m
  exact sub_pos.1 key

lemma s_upper (m : ℕ) : s m < 2 / (2 * (m : ℝ) + 1) ^ 2 := by
  have hdec : ∀ n : ℕ, 2 / (2 * ((n + 1 : ℕ) : ℝ) + 1) ^ 2 - s (n + 1)
      < 2 / (2 * (n : ℝ) + 1) ^ 2 - s n := by
    intro n
    rw [s_succ]
    push_cast
    have hn : (0 : ℝ) ≤ n := by positivity
    have e : 2 / (2 * (n : ℝ) + 1) ^ 2 - 2 / (2 * ((n : ℝ) + 1) + 1) ^ 2
        = 16 * ((n : ℝ) + 1) / ((2 * n + 1) ^ 2 * (2 * n + 3) ^ 2) := by
      rw [div_sub_div _ _ (by positivity) (by positivity), div_eq_div_iff (by positivity) (by positivity)]
      ring
    have e2 : 1 / ((n : ℝ) + 1) ^ 3 < 16 * ((n : ℝ) + 1) / ((2 * n + 1) ^ 2 * (2 * n + 3) ^ 2) := by
      rw [div_lt_div_iff₀ (by positivity) (by positivity)]
      nlinarith [mul_nonneg hn hn]
    linarith
  have h2 : Tendsto (fun m : ℕ => 2 / (2 * (m : ℝ) + 1) ^ 2) atTop (𝓝 0) := by
    refine nat_tendsto _ (fun n => ⟨by positivity, ?_⟩)
    have hn : (0 : ℝ) ≤ n := by positivity
    rw [div_le_div_iff₀ (by positivity) (by positivity)]
    nlinarith
  have h3 := h2.sub s_tendsto
  rw [sub_zero] at h3
  have key := pos_of_dec (fun m : ℕ => 2 / (2 * (m : ℝ) + 1) ^ 2 - s m) hdec h3 m
  exact sub_pos.1 key

lemma le_mul_sqrt (x y : ℝ) : x ≤ y * √2 ↔ x * √2 ≤ 2 * y := by
  have p := sqrt2_pos
  have e1 : y * √2 * √2 = 2 * y := by rw [mul_assoc, sqrt2_sq]; ring
  have e2 : x * √2 * √2 = 2 * x := by rw [mul_assoc, sqrt2_sq]; ring
  constructor
  · intro h
    have := mul_le_mul_of_nonneg_right h p.le
    linarith
  · intro h
    have := mul_le_mul_of_nonneg_right h p.le
    linarith

lemma mul_sqrt_lt (x y : ℝ) : y * √2 < x ↔ 2 * y < x * √2 := by
  rw [← not_le, ← not_le, le_mul_sqrt]

lemma le_mul_c (x y : ℝ) : x ≤ y * (2 + √2) ↔ x * (2 - √2) ≤ 2 * y := by
  have p := sqrt2_pos
  have p1 : (0 : ℝ) ≤ 2 + √2 := by linarith
  have p2 : (0 : ℝ) ≤ 2 - √2 := by linarith [sqrt2_lt]
  have e1 : y * (2 + √2) * (2 - √2) = 2 * y := by linear_combination (-y) * sqrt2_sq
  have e2 : x * (2 - √2) * (2 + √2) = 2 * x := by linear_combination (-x) * sqrt2_sq
  constructor
  · intro h
    have := mul_le_mul_of_nonneg_right h p2
    linarith
  · intro h
    have := mul_le_mul_of_nonneg_right h p1
    linarith

lemma mul_c_lt (x y : ℝ) : y * (2 + √2) < x ↔ 2 * y < x * (2 - √2) := by
  rw [← not_le, ← not_le, le_mul_c]

/-- the nonhomogeneous Beatty sequence A001953 -/
noncomputable def A001953 (n : ℕ) : ℤ := ⌊((n : ℝ) + 1 / 2) * √2⌋

/-- the nonhomogeneous Beatty sequence A001954 -/
noncomputable def A001954 (n : ℕ) : ℤ := ⌊((n : ℝ) + 1 / 2) * (2 + √2)⌋

/-- first half of the conjecture: `1/n^2` lies strictly between `s (a n)` and `s (a n - 1)` -/
theorem first_part (n : ℕ) (hn : 1 ≤ n) :
    1 ≤ a n ∧ s (a n) < 1 / (n : ℝ) ^ 2 ∧ 1 / (n : ℝ) ^ 2 < s (a n - 1) := by
  obtain ⟨h1, h2⟩ := a_spec n
  have hn' : (1 : ℝ) ≤ n := by exact_mod_cast hn
  have hnpos : (0 : ℝ) < n := by linarith
  have hn2 : (0 : ℝ) < (n : ℝ) ^ 2 := pow_pos hnpos 2
  have hsq : ((n : ℝ) * √2) * (n * √2) = 2 * n ^ 2 := by
    linear_combination ((n : ℝ) * n) * sqrt2_sq
  have h0 : (0 : ℝ) ≤ n * √2 := by positivity
  have hx : (1.4 : ℝ) < n * √2 := by nlinarith [sqrt2_gt]
  have hm : 1 ≤ a n := by
    by_contra h
    have h0 : a n = 0 := by omega
    rw [h0] at h2
    norm_num at h2
    linarith
  have hu : (2 : ℝ) * n ^ 2 < (2 * a n + 1) ^ 2 := by
    have := mul_self_lt_mul_self h0 h2
    nlinarith
  obtain ⟨j, hj⟩ : ∃ j, a n = j + 1 := ⟨a n - 1, by omega⟩
  have hl : 2 * (j : ℝ) ^ 2 + 2 * j + 1 ≤ n ^ 2 := by
    rw [hj] at h1
    push_cast at h1
    have hj0 : (0 : ℝ) ≤ 2 * (j : ℝ) + 1 := by positivity
    have h1' : 2 * (j : ℝ) + 1 ≤ n * √2 := by linarith
    have h3 : (2 * (j : ℝ) + 1) ^ 2 ≤ 2 * n ^ 2 := by
      have := mul_self_le_mul_self hj0 h1'
      nlinarith
    have h4 : (2 * j + 1) ^ 2 ≤ 2 * n ^ 2 := by exact_mod_cast h3
    have h5 : (2 * j + 1) ^ 2 = 2 * (2 * j ^ 2 + 2 * j) + 1 := by ring
    have h6 : 2 * j ^ 2 + 2 * j + 1 ≤ n ^ 2 := by omega
    exact_mod_cast h6
  refine ⟨hm, ?_, ?_⟩
  · refine (s_upper (a n)).trans ?_
    rw [div_lt_div_iff₀ (by positivity) hn2]
    linarith
  · have hj1 : a n - 1 = j := by omega
    rw [hj1]
    refine lt_of_le_of_lt ?_ (s_lower j)
    rw [div_le_div_iff₀ hn2 (by positivity)]
    linarith

lemma a_mono_step (n : ℕ) : a (n + 1) = a n ∨ a (n + 1) = a n + 1 := by
  obtain ⟨h1, h2⟩ := a_spec n
  obtain ⟨h3, h4⟩ := a_spec (n + 1)
  push_cast at h3 h4
  have g1 := sqrt2_gt
  have g2 := sqrt2_lt
  have e : ((n : ℝ) + 1) * √2 = n * √2 + √2 := by ring
  rw [e] at h3 h4
  have h5 : (a n : ℝ) < a (n + 1) + 1 := by linarith
  have h6 : (a (n + 1) : ℝ) < a n + 2 := by linarith
  have h5' : a n < a (n + 1) + 1 := by exact_mod_cast h5
  have h6' : a (n + 1) < a n + 2 := by exact_mod_cast h6
  omega

lemma step_one (n : ℕ) : a (n + 1) = a n + 1 ↔ ∃ j, A001953 j = n := by
  obtain ⟨h1, h2⟩ := a_spec n
  obtain ⟨h3, h4⟩ := a_spec (n + 1)
  push_cast at h3 h4
  constructor
  · intro h
    refine ⟨a n, ?_⟩
    unfold A001953
    rw [Int.floor_eq_iff, le_mul_sqrt, mul_sqrt_lt]
    rw [h] at h3
    push_cast at h3 ⊢
    have hne := ne_odd (n + 1) (a n)
    push_cast at hne
    have h3' : 2 * (a n : ℝ) + 1 < (n + 1) * √2 := lt_of_le_of_ne (by linarith) (Ne.symm hne)
    constructor <;> linarith
  · rintro ⟨j, hj⟩
    unfold A001953 at hj
    rw [Int.floor_eq_iff, le_mul_sqrt, mul_sqrt_lt] at hj
    obtain ⟨h5, h6⟩ := hj
    push_cast at h5 h6
    have h7 : (n : ℝ) * √2 ≤ 2 * j + 1 := by linarith
    have h7' : (n : ℝ) * √2 < 2 * j + 1 := lt_of_le_of_ne h7 (ne_odd n j)
    have h9 : (a n : ℝ) < j + 1 := by linarith
    have h10 : (j : ℝ) < a (n + 1) := by linarith
    have h9' : a n < j + 1 := by exact_mod_cast h9
    have h10' : j < a (n + 1) := by exact_mod_cast h10
    have := a_mono_step n
    omega

lemma step_zero (n : ℕ) : a (n + 1) = a n ↔ ∃ j, A001954 j = n := by
  obtain ⟨h1, h2⟩ := a_spec n
  obtain ⟨h3, h4⟩ := a_spec (n + 1)
  push_cast at h3 h4
  have g1 := sqrt2_gt
  have g2 := sqrt2_lt
  have hn : (0 : ℝ) ≤ n := by positivity
  have e : ((n : ℝ) + 1) * √2 = n * √2 + √2 := by ring
  rw [e] at h3 h4
  have hle : a n ≤ n := by
    have h : (a n : ℝ) < n + 1 := by nlinarith
    have h' : a n < n + 1 := by exact_mod_cast h
    omega
  constructor
  · intro h
    obtain ⟨j, hj⟩ : ∃ j, n = a n + j := ⟨n - a n, by omega⟩
    have hj' : (n : ℝ) = a n + j := by exact_mod_cast hj
    refine ⟨j, ?_⟩
    unfold A001954
    rw [Int.floor_eq_iff, le_mul_c, mul_c_lt]
    rw [h] at h4
    push_cast
    constructor <;> nlinarith
  · rintro ⟨j, hj⟩
    unfold A001954 at hj
    rw [Int.floor_eq_iff, le_mul_c, mul_c_lt] at hj
    obtain ⟨h5, h6⟩ := hj
    push_cast at h5 h6
    have h7 : 2 * (n : ℝ) - n * √2 ≤ 2 * j + 1 := by linarith
    have h8 : 2 * (j : ℝ) + 1 < 2 * n + 2 - n * √2 - √2 := by linarith
    have hjn : j ≤ n := by
      have h : (j : ℝ) < n + 1 := by nlinarith
      have h' : j < n + 1 := by exact_mod_cast h
      omega
    obtain ⟨m, hm⟩ : ∃ m, n = m + j := ⟨n - j, by omega⟩
    have hm' : (n : ℝ) = m + j := by exact_mod_cast hm
    have e1 : a n = m := (a_iff n m).2 ⟨by linarith, by linarith⟩
    have e2 : a (n + 1) = m := (a_iff (n + 1) m).2
      ⟨by push_cast; rw [e]; linarith, by push_cast; rw [e]; linarith⟩
    rw [e1, e2]

/-- **Kimberling's conjecture.**  For `n ≥ 1` we have `s (a n) < 1/n^2 < s (a n - 1)` (and `a n ≥ 1`, so that
`a n - 1` is a genuine subtraction); the difference sequence `a (n+1) - a n`, `n ≥ 0`, has only the values `0`
and `1`; it is `0` exactly at the positions `n` that are terms of A001954 and `1` exactly at the positions `n`
that are terms of A001953. -/
theorem conjecture :
    (∀ n : ℕ, 1 ≤ n → 1 ≤ a n ∧ s (a n) < 1 / (n : ℝ) ^ 2 ∧ 1 / (n : ℝ) ^ 2 < s (a n - 1)) ∧
    (∀ n : ℕ, (a (n + 1) : ℤ) - a n = 0 ∨ (a (n + 1) : ℤ) - a n = 1) ∧
    (∀ n : ℕ, (a (n + 1) : ℤ) - a n = 0 ↔ ∃ j, A001954 j = n) ∧
    (∀ n : ℕ, (a (n + 1) : ℤ) - a n = 1 ↔ ∃ j, A001953 j = n) := by
  refine ⟨first_part, fun n => ?_, fun n => ?_, fun n => ?_⟩
  · have := a_mono_step n; omega
  · rw [← step_zero]; omega
  · rw [← step_one]; omega

end A049473

#print axioms A049473.conjecture
