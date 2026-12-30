/-
OEIS A182336: a(n) is the least m>=n, such that the Hamming distance D(n,m)=4.
Conjecture (Charles R Greathouse IV, Apr 25 2012), verbatim from the entry:
  "Conjecture: for n > 96, n + 1 <= a(n) <= 9n/8 + 1."
Result: PROVED
Idea of the proof: The lower bound is clear, since D(n,n) = 0. For the upper bound look at the
binary digits of n. If the digits in places 3, 4 and 5 are all 1, take the block of 1s starting at
place 3 and the first 0 above it, in place p >= 6. Changing that 0 to 1 and the three highest 1s of
the block to 0 changes four digits and adds only 2^p - 2^(p-1) - 2^(p-2) - 2^(p-3) = 2^(p-3) to n,
which is at most n/8 + 1. Otherwise one of the places 3, 4, 5 holds a 0, and a finite check of the
last six digits shows that some m with n < m <= n + 15 is at distance 4 from n; this is small enough
as soon as n >= 112. The numbers 97, ..., 111 are checked one by one.
-/
import Mathlib

namespace A182336

/-- the Hamming distance of n and m: the number of binary digits in which they differ, that is,
the number of ones in the binary expansion of n XOR m -/
def D (n m : ℕ) : ℕ := (Nat.digits 2 (n ^^^ m)).sum

lemma digits_sum_step (x : ℕ) : (Nat.digits 2 x).sum = x % 2 + (Nat.digits 2 (x / 2)).sum := by
  rcases Nat.eq_zero_or_pos x with h | h
  · subst h; simp
  · rw [Nat.digits_def' (by norm_num) h, List.sum_cons]

/-- removing the last binary digit -/
lemma D_step (n m : ℕ) : D n m = (n + m) % 2 + D (n / 2) (m / 2) := by
  unfold D
  rw [digits_sum_step, Nat.xor_div_two, Nat.xor_mod_two_eq]

lemma D_self (n : ℕ) : D n n = 0 := by simp [D]

/-- the upper part of the digits, when it ends in at least three 1s -/
lemma upper (n : ℕ) (h : n % 8 = 7) : ∃ m, n < m ∧ D n m = 4 ∧ 8 * m ≤ 9 * n + 1 := by
  induction n using Nat.strong_induction_on with
  | _ n ih =>
    by_cases h2 : n % 16 = 7
    · refine ⟨n + 1, by omega, ?_, by omega⟩
      obtain ⟨q, rfl⟩ : ∃ q, n = 16 * q + 7 := ⟨n / 16, by omega⟩
      rw [D_step, D_step, D_step, D_step]
      have e1 : (16 * q + 7) / 2 / 2 / 2 / 2 = q := by omega
      have e2 : (16 * q + 7 + 1) / 2 / 2 / 2 / 2 = q := by omega
      rw [e1, e2, D_self]
      omega
    · obtain ⟨k, rfl⟩ : ∃ k, n = 2 * k + 1 := ⟨n / 2, by omega⟩
      obtain ⟨m, hm1, hm2, hm3⟩ := ih k (by omega) (by omega)
      refine ⟨2 * m + 1, by omega, ?_, by omega⟩
      rw [D_step]
      have e1 : (2 * k + 1) / 2 = k := by omega
      have e2 : (2 * m + 1) / 2 = m := by omega
      rw [e1, e2, hm2]
      omega

lemma small (r : ℕ) (h : r < 56) : ∃ s ≤ r + 15, r < s ∧ s < 64 ∧ D r s = 4 := by
  revert r
  have : ∀ r ∈ Finset.range 56, ∃ s ∈ Finset.range 64, r < s ∧ s ≤ r + 15 ∧ D r s = 4 := by
    decide +kernel
  intro r hr
  obtain ⟨s, h1, h2, h3, h4⟩ := this r (Finset.mem_range.mpr hr)
  exact ⟨s, h3, h2, Finset.mem_range.mp h1, h4⟩

lemma D_append (k q r s : ℕ) (hr : r < 2 ^ k) (hs : s < 2 ^ k) :
    D (2 ^ k * q + r) (2 ^ k * q + s) = D r s := by
  induction k generalizing r s with
  | zero =>
    obtain rfl : r = 0 := by simpa using hr
    obtain rfl : s = 0 := by simpa using hs
    simp [D_self]
  | succ k ih =>
    have e0 : 2 ^ (k + 1) * q = 2 * (2 ^ k * q) := by ring
    have e1 : (2 ^ (k + 1) * q + r) / 2 = 2 ^ k * q + r / 2 := by rw [e0]; omega
    have e2 : (2 ^ (k + 1) * q + s) / 2 = 2 ^ k * q + s / 2 := by rw [e0]; omega
    rw [D_step, D_step r s, e1, e2,
      ih _ _ (by rw [pow_succ] at hr; omega) (by rw [pow_succ] at hs; omega), e0]
    omega

/-- a good m for every n; the bound `8 * m ≤ 9 * n + 8` says m ≤ 9n/8 + 1 -/
lemma good (n : ℕ) : ∃ m, n < m ∧ D n m = 4 ∧ (112 ≤ n → 8 * m ≤ 9 * n + 8) := by
  by_cases h : n % 64 < 56
  · obtain ⟨s, h1, h2, h3, h4⟩ := small (n % 64) h
    refine ⟨64 * (n / 64) + s, by omega, ?_, by omega⟩
    have := D_append 6 (n / 64) (n % 64) s (by omega) h3
    norm_num at this
    rwa [Nat.div_add_mod, h4] at this
  · obtain ⟨m, h1, h2, h3⟩ := upper (n / 8) (by omega)
    refine ⟨8 * m + n % 8, by omega, ?_, by omega⟩
    rw [D_step, D_step, D_step]
    have e1 : n / 2 / 2 / 2 = n / 8 := by omega
    have e2 : (8 * m + n % 8) / 2 / 2 / 2 = m := by omega
    rw [e1, e2, h2]
    omega

lemma exists_D (n : ℕ) : ∃ m, n ≤ m ∧ D n m = 4 := by
  obtain ⟨m, h1, h2, -⟩ := good n
  exact ⟨m, h1.le, h2⟩

/-- a(n) is the least m ≥ n such that D(n,m) = 4 -/
def a (n : ℕ) : ℕ := Nat.find (exists_D n)

-- agreement with the OEIS data (offset 0)
#guard (List.range 72).map a = [15, 14, 13, 12, 11, 10, 9, 8, 19, 18, 17, 16, 17, 16, 16, 17, 31,
  30, 29, 28, 27, 26, 25, 24, 33, 32, 32, 33, 32, 33, 34, 35, 47, 46, 45, 44, 43, 42, 41, 40, 51,
  50, 49, 48, 49, 48, 48, 49, 63, 62, 61, 60, 59, 58, 57, 56, 64, 65, 66, 67, 68, 69, 70, 71, 79,
  78, 77, 76, 75, 74, 73, 72]

/-- the conjecture -/
theorem conjecture (n : ℕ) (hn : 96 < n) :
    n + 1 ≤ a n ∧ (a n : ℚ) ≤ 9 * n / 8 + 1 := by
  have hs : n ≤ a n ∧ D n (a n) = 4 := Nat.find_spec (exists_D n)
  constructor
  · rcases Nat.lt_or_ge n (a n) with h | h
    · exact h
    · have e : a n = n := le_antisymm h hs.1
      have := hs.2
      rw [e, D_self] at this
      omega
  · have key : 8 * a n ≤ 9 * n + 8 := by
      by_cases h : 112 ≤ n
      · obtain ⟨m, h1, h2, h3⟩ := good n
        have : a n ≤ m := Nat.find_min' (exists_D n) ⟨h1.le, h2⟩
        have := h3 h
        omega
      · have fin : ∀ k ∈ Finset.Icc 97 111, ∃ m ∈ Finset.Icc k 126, D k m = 4 ∧ 8 * m ≤ 9 * k + 8 := by
          decide +kernel
        obtain ⟨m, h1, h2, h3⟩ := fin n (Finset.mem_Icc.mpr ⟨by omega, by omega⟩)
        have : a n ≤ m := Nat.find_min' (exists_D n) ⟨(Finset.mem_Icc.mp h1).1, h2⟩
        omega
    have : (8 : ℚ) * a n ≤ 9 * n + 8 := by exact_mod_cast key
    linarith

end A182336

#print axioms A182336.conjecture
