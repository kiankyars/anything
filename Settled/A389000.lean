/-
OEIS A389000: Smallest k such that the sums of digits of k and k^2 in base 10 are both divisible by n or a(n) = -1 if no such k exists.
Conjecture (Chai Wah Wu, Oct 01 2025), verbatim from the entry:
  "Conjecture: a(9*m+5) = 2*10^(2*m+1)-1 for m >= 0."
Result: PROVED   (k ranges over the positive integers, as in the entry; k = 0 would be a trivial solution)
Idea of the proof: Write n = 9m+5, d = 2m+1 and K = 2*10^d - 1 = 199...9. The digit sum of K is 9d+1 = 2n, and
K^2 = 4*10^(2d) - 4*10^d + 1 = 399...9600...01 also has digit sum 9d+1 = 2n, so K works. Now let 0 < k < K. Every number
below K has digit sum at most 9d < 2n, so the digit sum of k can only be n itself. A number is congruent to its digit sum
modulo 9, hence k = 5 and k^2 = 25 = 7 modulo 9. The digit sum of k^2 is a multiple j*n of n, and j*n = 5j = 7 modulo 9
forces j = 5 modulo 9, so the digit sum of k^2 is at least 5n = 45m+25. But k^2 < 4*10^(4m+2) has digit sum at most
3 + 9(4m+2) = 36m+21, which is smaller. So no k below K works.
-/
import Mathlib

namespace A389000

/-- Sum of the decimal digits. -/
def ds (k : ℕ) : ℕ := (Nat.digits 10 k).sum

/-- `k` is positive and the digit sums of `k` and `k^2` are both divisible by `n`. -/
def Good (n k : ℕ) : Prop := 0 < k ∧ n ∣ ds k ∧ n ∣ ds (k ^ 2)

instance (n k : ℕ) : Decidable (Good n k) := by unfold Good; infer_instance

open Classical in
/-- `a n` is the smallest positive `k` such that the digit sums of `k` and `k^2` are both divisible by `n`,
or `-1` if there is no such `k`. -/
noncomputable def a (n : ℕ) : ℤ := if ∃ k, Good n k then ((sInf {k | Good n k} : ℕ) : ℤ) else -1

-- agreement with the OEIS data: direct search with the definition, n = 1, ..., 16
#guard (List.range 16).map (fun i => ((List.range 20000).find? (fun k => decide (Good (i + 1) k))).getD 0) =
  [1,2,3,13,19,24,149,583,9,19,74,264,2236,1999,1374,19499]

lemma ds_zero : ds 0 = 0 := by simp [ds]

lemma ds_step (q r : ℕ) (hr : r < 10) : ds (10 * q + r) = ds q + r := by
  unfold ds
  rcases Nat.eq_zero_or_pos (10 * q + r) with h | h
  · have h1 : q = 0 := by omega
    have h2 : r = 0 := by omega
    subst h1; subst h2; simp
  · rw [Nat.digits_def' (by norm_num) h]
    have e1 : (10 * q + r) % 10 = r := by omega
    have e2 : (10 * q + r) / 10 = q := by omega
    rw [e1, e2, List.sum_cons]
    ring

lemma ds_split (k : ℕ) : ds k = ds (k / 10) + k % 10 := by
  conv_lhs => rw [← Nat.div_add_mod k 10]
  exact ds_step _ _ (Nat.mod_lt _ (by norm_num))

/-- A number below `(c+1) * 10^d` with `c ≤ 9` has digit sum at most `c + 9d`. -/
lemma ds_le (c : ℕ) (hc : c ≤ 9) : ∀ d k : ℕ, k < (c + 1) * 10 ^ d → ds k ≤ c + 9 * d := by
  intro d
  induction d with
  | zero =>
    intro k hk
    have hk' : k < 10 := by simp at hk; omega
    have := ds_step 0 k hk'
    rw [ds_zero] at this
    simp at this hk
    omega
  | succ d ih =>
    intro k hk
    rw [ds_split]
    have h1 : k / 10 < (c + 1) * 10 ^ d := by
      rw [pow_succ] at hk
      apply Nat.div_lt_of_lt_mul
      linarith
    have := ih _ h1
    omega

/-- A number below `2 * 10^d - 1` has digit sum at most `9d`. -/
lemma ds_lt : ∀ d k : ℕ, k + 1 < 2 * 10 ^ d → ds k ≤ 9 * d := by
  intro d
  induction d with
  | zero =>
    intro k hk
    have : k = 0 := by simp at hk; omega
    subst this
    simp [ds_zero]
  | succ d ih =>
    intro k hk
    rw [ds_split]
    rw [pow_succ] at hk
    by_cases h : k / 10 + 1 < 2 * 10 ^ d
    · have := ih _ h
      omega
    · have h1 : k / 10 < (1 + 1) * 10 ^ d := by omega
      have h2 := ds_le 1 (by norm_num) d _ h1
      omega

/-- `c 99...9` has digit sum `c + 9d`. -/
lemma ds_nines (c : ℕ) (hc : c < 9) : ∀ d : ℕ, ds ((c + 1) * 10 ^ d - 1) = c + 9 * d := by
  intro d
  induction d with
  | zero =>
    have := ds_step 0 c (by omega)
    rw [ds_zero] at this
    simpa using this
  | succ d ih =>
    have hpos : 0 < (c + 1) * 10 ^ d := by positivity
    have : (c + 1) * 10 ^ (d + 1) - 1 = 10 * ((c + 1) * 10 ^ d - 1) + 9 := by
      rw [pow_succ]
      have : (c + 1) * (10 ^ d * 10) = 10 * ((c + 1) * 10 ^ d) := by ring
      omega
    rw [this, ds_step _ _ (by norm_num), ih]
    ring

lemma ds_shift (A : ℕ) : ∀ d : ℕ, ds (10 ^ d * A) = ds A := by
  intro d
  induction d with
  | zero => simp
  | succ d ih =>
    have : 10 ^ (d + 1) * A = 10 * (10 ^ d * A) + 0 := by rw [pow_succ]; ring
    rw [this, ds_step _ _ (by norm_num), ih, add_zero]

/-- The digit sum of `(2 * 10^(e+1) - 1)^2 = 3 9..9 6 0..0 1`. -/
lemma ds_square (e : ℕ) : ds ((2 * 10 ^ (e + 1) - 1) ^ 2) = 9 * (e + 1) + 1 := by
  have hpos : 0 < 10 ^ e := by positivity
  have h1 : (2 * 10 ^ (e + 1) - 1) ^ 2 = 10 * (10 ^ e * (10 * ((3 + 1) * 10 ^ e - 1) + 6)) + 1 := by
    obtain ⟨t, ht⟩ : ∃ t, 10 ^ e = t + 1 := ⟨10 ^ e - 1, by omega⟩
    rw [pow_succ 10 e, ht]
    have h2 : 2 * ((t + 1) * 10) - 1 = 20 * t + 19 := by omega
    have h3 : (3 + 1) * (t + 1) - 1 = 4 * t + 3 := by omega
    rw [h2, h3]
    ring
  rw [h1, ds_step _ _ (by norm_num), ds_shift, ds_step _ _ (by norm_num), ds_nines 3 (by norm_num)]
  ring

lemma ds_mod (k : ℕ) : ds k % 9 = k % 9 := (Nat.modEq_nine_digits_sum k).symm

/-- `2 * 10^(2m+1) - 1` is the least good number for `n = 9m+5`. -/
theorem isLeast (m : ℕ) : IsLeast {k | Good (9 * m + 5) k} (2 * 10 ^ (2 * m + 1) - 1) := by
  constructor
  · have hpos : 0 < 10 ^ (2 * m + 1) := by positivity
    refine ⟨by omega, ⟨2, ?_⟩, ⟨2, ?_⟩⟩
    · have := ds_nines 1 (by norm_num) (2 * m + 1)
      rw [show (1 + 1) * 10 ^ (2 * m + 1) - 1 = 2 * 10 ^ (2 * m + 1) - 1 by norm_num] at this
      rw [this]
      ring
    · rw [ds_square (2 * m)]
      ring
  · rintro k ⟨hk0, ⟨i, hi⟩, ⟨j, hj⟩⟩
    by_contra hlt
    have hlt' : k + 1 < 2 * 10 ^ (2 * m + 1) := by omega
    have h1 := ds_lt _ _ hlt'
    have hds : 0 < ds k := by
      have h9 := ds_mod k
      by_contra h0
      have h0' : ds k = 0 := by omega
      unfold ds at h0'
      have hd : Nat.digits 10 k ≠ [] := Nat.digits_ne_nil_iff_ne_zero.2 (by omega)
      have hl := Nat.getLast_digit_ne_zero 10 (show k ≠ 0 by omega)
      exact hl (List.sum_eq_zero_iff.1 h0' _ (List.getLast_mem hd))
    -- the digit sum of `k` is exactly `9m+5`
    have hi1 : i = 1 := by
      rcases i with _ | _ | i
      · omega
      · rfl
      · exfalso
        have : (9 * m + 5) * (i + 1 + 1) = 2 * (9 * m + 5) + (9 * m + 5) * i := by ring
        omega
    subst hi1
    have hk9 : k % 9 = 5 := by
      have := ds_mod k
      omega
    have hsq9 : k ^ 2 % 9 = 7 := by
      rw [Nat.pow_mod, hk9]
    have hj9 : ds (k ^ 2) % 9 = 7 := by rw [ds_mod, hsq9]
    have hj5 : 5 ≤ j := by
      have e : (9 * m + 5) * j = 9 * (m * j) + 5 * j := by ring
      rw [hj, e] at hj9
      omega
    have hbig : 5 * (9 * m + 5) ≤ ds (k ^ 2) := by
      rw [hj, mul_comm 5]
      exact Nat.mul_le_mul_left _ hj5
    have hsmall : k ^ 2 < (3 + 1) * 10 ^ (4 * m + 2) := by
      have h2 : k < 2 * 10 ^ (2 * m + 1) := by omega
      have h3 : (3 + 1) * 10 ^ (4 * m + 2) = (2 * 10 ^ (2 * m + 1)) ^ 2 := by
        have e : 4 * m + 2 = (2 * m + 1) * 2 := by ring
        rw [e, pow_mul, mul_pow]
        norm_num
      rw [h3]
      exact Nat.pow_lt_pow_left h2 (by norm_num)
    have := ds_le 3 (by norm_num) _ _ hsmall
    omega

/-- The conjecture. -/
theorem conjecture : ∀ m : ℕ, a (9 * m + 5) = 2 * 10 ^ (2 * m + 1) - 1 := by
  intro m
  have h := isLeast m
  unfold a
  rw [if_pos ⟨_, h.1⟩, h.csInf_eq]
  have hpos : 1 ≤ 2 * 10 ^ (2 * m + 1) := by
    have : 0 < 10 ^ (2 * m + 1) := by positivity
    omega
  rw [Nat.cast_sub hpos]
  push_cast
  ring

end A389000

#print axioms A389000.conjecture
