/-
OEIS A354062: a(n) = Li(-2^n, 1/3), where Li(n, z) is the polylogarithm function.
Conjecture (Jianing Song, May 17 2022), verbatim from the entry:
  "Conjecture: for k >= 0, a(n) is divisible by 2^2^k+1 = A000215(k) for all n >= 2^max{k,1}."
Result: DISPROVED (it fails for k = 5, n = 32: a(32) is not divisible by 641, a prime factor of 2^32+1)
Idea of the proof: a(n) is the sum of j^M/3^j over j >= 1 with M = 2^n. Splitting off the first
641 terms and expanding (j+641)^M by the binomial theorem gives
(3^641 - 1)*a(n) = (sum of 3^(641-r)*r^M over r < 641) + 641*(a number whose denominator is a power of 2).
So if 641 divided a(32), it would also divide the finite sum. By Fermat's little theorem the exponent
M = 2^32 can be replaced by 256 modulo 641, and then a direct computation shows that the finite sum is
not divisible by 641. The conjecture is natural because it looks at Fermat numbers, and the first five
of them are prime; it breaks at the first composite one, 2^32+1 = 641*6700417.
-/
import Mathlib

namespace A354062

open Finset

/-- The polylogarithm `Li(s, z) = Sum_{k >= 1} z^k / k^s` (for integer order `s` and real `z`). -/
noncomputable def Li (s : ℤ) (z : ℝ) : ℝ := ∑' k : ℕ, z ^ (k + 1) / (((k + 1 : ℕ) : ℝ)) ^ s

/-- a(n) = Li(-2^n, 1/3) -/
noncomputable def a (n : ℕ) : ℝ := Li (-((2 ^ n : ℕ) : ℤ)) (1 / 3)

/-- the power moments `Sum_{j >= 0} j^m / 3^j` -/
noncomputable def s (m : ℕ) : ℝ := ∑' j : ℕ, (j : ℝ) ^ m * (1 / 3 : ℝ) ^ j

lemma summable_s (m : ℕ) : Summable (fun j : ℕ => (j : ℝ) ^ m * (1 / 3 : ℝ) ^ j) :=
  summable_pow_mul_geometric_of_norm_lt_one m (by norm_num)

lemma a_eq (n : ℕ) : a n = s (2 ^ n) := by
  unfold a Li s
  rw [(summable_s (2 ^ n)).tsum_eq_zero_add]
  have h : ((0 : ℕ) : ℝ) ^ (2 ^ n) * (1 / 3 : ℝ) ^ 0 = 0 := by simp
  rw [h, zero_add]
  refine tsum_congr fun k => ?_
  rw [zpow_neg, zpow_natCast, div_inv_eq_mul, mul_comm]

/-- splitting off the first `p` terms and expanding with the binomial theorem -/
lemma shift (p M : ℕ) : s M = ∑ r ∈ range p, (r : ℝ) ^ M * (1 / 3 : ℝ) ^ r
    + (1 / 3 : ℝ) ^ p * ∑ i ∈ range (M + 1), (M.choose i : ℝ) * (p : ℝ) ^ (M - i) * s i := by
  have h0 : s M = ∑ r ∈ range p, (r : ℝ) ^ M * (1 / 3 : ℝ) ^ r
      + ∑' j : ℕ, ((j + p : ℕ) : ℝ) ^ M * (1 / 3 : ℝ) ^ (j + p) :=
    ((summable_s M).sum_add_tsum_nat_add p).symm
  rw [h0]
  congr 1
  have hterm : ∀ j : ℕ, ((j + p : ℕ) : ℝ) ^ M * (1 / 3 : ℝ) ^ (j + p)
      = ∑ i ∈ range (M + 1), (1 / 3 : ℝ) ^ p * ((M.choose i : ℝ) * (p : ℝ) ^ (M - i)) *
          ((j : ℝ) ^ i * (1 / 3 : ℝ) ^ j) := by
    intro j
    rw [Nat.cast_add, add_pow, sum_mul]
    refine sum_congr rfl fun i _ => ?_
    rw [pow_add (1 / 3 : ℝ) j p]; ring
  simp_rw [hterm]
  rw [Summable.tsum_finsetSum (fun i _ => (summable_s i).mul_left _), mul_sum]
  refine sum_congr rfl fun i _ => ?_
  rw [tsum_mul_left]
  unfold s
  ring

lemma recur (m : ℕ) : 2 * s m = 3 * (0 : ℝ) ^ m + ∑ i ∈ range m, (m.choose i : ℝ) * s i := by
  have h := shift 1 m
  rw [sum_range_succ (n := m)] at h
  simp only [sum_range_one, Nat.cast_zero, pow_zero, mul_one, Nat.cast_one, one_pow, pow_one,
    Nat.choose_self, one_mul] at h
  linarith

/-- every moment is an integer divided by a power of 2 -/
lemma int_s (m : ℕ) : ∃ N : ℤ, (2 : ℝ) ^ (m + 1) * s m = N := by
  induction m using Nat.strong_induction_on with
  | _ m ih =>
    choose! N hN using ih
    refine ⟨3 * 2 ^ m * 0 ^ m + ∑ i ∈ range m, (m.choose i : ℤ) * 2 ^ (m - (i + 1)) * N i, ?_⟩
    have h := recur m
    have e : (2 : ℝ) ^ (m + 1) * s m = 2 ^ m * (2 * s m) := by ring
    rw [e, h, mul_add, mul_sum]
    push_cast
    congr 1
    · ring
    · refine sum_congr rfl fun i hi => ?_
      have hi' := mem_range.mp hi
      rw [← hN i hi']
      have : (2 : ℝ) ^ m = 2 ^ (m - (i + 1)) * 2 ^ (i + 1) := by
        rw [← pow_add]; congr 1; omega
      rw [this]; ring

lemma key (p M : ℕ) (m : ℤ) (h : s M = p * m) :
    (p : ℤ) ∣ 2 ^ (M + 1) * ∑ r ∈ range p, 3 ^ (p - r) * (r : ℤ) ^ M := by
  choose N hN using int_s
  have hs := shift p M
  rw [sum_range_succ (n := M)] at hs
  simp only [Nat.choose_self, Nat.cast_one, Nat.sub_self, pow_zero, one_mul] at hs
  refine ⟨2 ^ (M + 1) * (3 ^ p - 1) * m
    - ∑ i ∈ range M, (M.choose i : ℤ) * p ^ (M - i - 1) * 2 ^ (M - i) * N i, ?_⟩
  have hA : (3 : ℝ) ^ p * ∑ r ∈ range p, (r : ℝ) ^ M * (1 / 3 : ℝ) ^ r
      = ∑ r ∈ range p, (3 : ℝ) ^ (p - r) * (r : ℝ) ^ M := by
    rw [mul_sum]
    refine sum_congr rfl fun r hr => ?_
    have hr' := mem_range.mp hr
    have : (3 : ℝ) ^ p = 3 ^ (p - r) * 3 ^ r := by rw [← pow_add]; congr 1; omega
    rw [this]
    have h3 : (3 : ℝ) ^ r * (1 / 3) ^ r = 1 := by rw [← mul_pow]; norm_num
    calc (3 : ℝ) ^ (p - r) * 3 ^ r * ((r : ℝ) ^ M * (1 / 3) ^ r)
        = 3 ^ (p - r) * (r : ℝ) ^ M * (3 ^ r * (1 / 3) ^ r) := by ring
      _ = _ := by rw [h3, mul_one]
  have hB : (2 : ℝ) ^ (M + 1) * ∑ i ∈ range M, (M.choose i : ℝ) * (p : ℝ) ^ (M - i) * s i
      = p * ∑ i ∈ range M, (M.choose i : ℝ) * p ^ (M - i - 1) * 2 ^ (M - i) * N i := by
    rw [mul_sum, mul_sum]
    refine sum_congr rfl fun i hi => ?_
    have hi' := mem_range.mp hi
    rw [← hN i]
    have e1 : (2 : ℝ) ^ (M + 1) = 2 ^ (M - i) * 2 ^ (i + 1) := by
      rw [← pow_add]; congr 1; omega
    have e2 : (p : ℝ) ^ (M - i) = p * p ^ (M - i - 1) := by
      rw [← pow_succ']; congr 1; omega
    rw [e1, e2]; ring
  have h33 : (3 : ℝ) ^ p * (1 / 3) ^ p = 1 := by rw [← mul_pow]; norm_num
  have hmain : ∑ r ∈ range p, (3 : ℝ) ^ (p - r) * (r : ℝ) ^ M
      = (3 ^ p - 1) * s M - ∑ i ∈ range M, (M.choose i : ℝ) * (p : ℝ) ^ (M - i) * s i := by
    rw [← hA]
    set A := ∑ r ∈ range p, (r : ℝ) ^ M * (1 / 3 : ℝ) ^ r
    set B := ∑ i ∈ range M, (M.choose i : ℝ) * (p : ℝ) ^ (M - i) * s i
    have : (3 : ℝ) ^ p * s M = 3 ^ p * A + (3 ^ p * (1 / 3) ^ p) * (B + s M) := by
      conv_lhs => rw [hs]
      ring
    rw [h33] at this
    linarith
  have hreal : ((2 ^ (M + 1) * ∑ r ∈ range p, 3 ^ (p - r) * (r : ℤ) ^ M : ℤ) : ℝ)
      = ((p : ℤ) * (2 ^ (M + 1) * (3 ^ p - 1) * m
        - ∑ i ∈ range M, (M.choose i : ℤ) * p ^ (M - i - 1) * 2 ^ (M - i) * N i) : ℤ) := by
    push_cast
    rw [hmain, mul_sub, hB, h]
    ring
  exact_mod_cast hreal

lemma key' (M : ℕ) (m : ℤ) (h : s M = 641 * m) :
    (641 : ℤ) ∣ ∑ r ∈ range 641, 3 ^ (641 - r) * (r : ℤ) ^ M := by
  have h1 := key 641 M m (by exact_mod_cast h)
  have h2 : IsCoprime ((641 : ℕ) : ℤ) (2 ^ (M + 1)) := by
    apply IsCoprime.pow_right
    exact_mod_cast (by norm_num : Nat.Coprime 641 2)
  exact_mod_cast h2.dvd_of_dvd_mul_left h1

lemma finite_check : ¬ 641 ∣ ∑ r ∈ range 641, 3 ^ (641 - r) * r ^ 256 := by
  decide +kernel

lemma not_dvd (q : ℕ) :
    ¬ (641 : ℤ) ∣ ∑ r ∈ range 641, 3 ^ (641 - r) * (r : ℤ) ^ (640 * q + 256) := by
  intro h
  apply finite_check
  haveI : Fact (Nat.Prime 641) := ⟨by norm_num⟩
  have h' : ((∑ r ∈ range 641, 3 ^ (641 - r) * (r : ℤ) ^ (640 * q + 256) : ℤ) : ZMod 641) = 0 :=
    (ZMod.intCast_zmod_eq_zero_iff_dvd _ 641).mpr (by exact_mod_cast h)
  have h2 : ((∑ r ∈ range 641, 3 ^ (641 - r) * r ^ 256 : ℕ) : ZMod 641) = 0 := by
    refine Eq.trans ?_ h'
    push_cast
    refine sum_congr rfl fun r _ => ?_
    have e : (r : ZMod 641) ^ (640 * q + 256) = (r : ZMod 641) ^ 256 := by
      by_cases hr : (r : ZMod 641) = 0
      · rw [hr, zero_pow (by norm_num : (256 : ℕ) ≠ 0), zero_pow (by omega : 640 * q + 256 ≠ 0)]
      · have h1 : (r : ZMod 641) ^ 640 = 1 := ZMod.pow_card_sub_one_eq_one hr
        rw [pow_add, pow_mul, h1, one_pow, one_mul]
    rw [e]
  exact (ZMod.natCast_eq_zero_iff _ _).mp h2

-- agreement with the OEIS data (offset 2): a(2) = 15, a(3) = 17295
lemma s0 : s 0 = 3 / 2 := by have := recur 0; simp at this; linarith
lemma s1 : s 1 = 3 / 4 := by
  have := recur 1; simp [sum_range_succ, s0] at this; linarith
lemma s2 : s 2 = 3 / 2 := by
  have := recur 2; simp [sum_range_succ, s0, s1] at this; linarith
lemma s3 : s 3 = 33 / 8 := by
  have := recur 3; norm_num [sum_range_succ, s0, s1, s2, Nat.choose] at this; linarith
lemma s4 : s 4 = 15 := by
  have := recur 4; norm_num [sum_range_succ, s0, s1, s2, s3, Nat.choose] at this; linarith

theorem a_two : a 2 = 15 := by rw [a_eq]; exact s4

/-- the counterexample: a(32) is not an integer multiple of 2^2^5 + 1 -/
theorem counterexample : ¬ ∃ m : ℤ, a 32 = m * (2 ^ 2 ^ 5 + 1) := by
  rintro ⟨m, hm⟩
  rw [a_eq] at hm
  have e : (2 : ℕ) ^ 32 = 640 * 6710886 + 256 := by norm_num
  rw [e] at hm
  refine not_dvd 6710886 (key' _ (6700417 * m) ?_)
  have h5 : (2 : ℝ) ^ 2 ^ 5 + 1 = 641 * 6700417 := by norm_num
  rw [hm, h5]
  push_cast
  ring

/-- the conjecture is false: it is not true that for all k >= 0 and all n >= 2^max{k,1},
a(n) is an integer multiple of 2^2^k + 1 -/
theorem conjecture : ¬ ∀ k n : ℕ, 2 ^ (max k 1) ≤ n → ∃ m : ℤ, a n = m * (2 ^ 2 ^ k + 1) := by
  intro h
  exact counterexample (h 5 32 (by norm_num))

end A354062

#print axioms A354062.conjecture
