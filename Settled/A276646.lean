/-
OEIS A276646: a(n) = floor(Sum_{k=1..n} 0.k), where 0.k is k written after the decimal point (0.12 for k = 12).
Conjecture (Jaroslav Krizek, Sep 09 2016), verbatim from the entry:
  "Conjecture: function ((Sum_{k=1..n} 0.k) / n) is bounded above by values 0.55."
Result: PROVED
Idea of the proof: Write S(n) for the sum. The numbers k with d+1 digits contribute k/10^(d+1), so on this block the
  sum is an explicit quadratic function of n. Adding the complete blocks gives the exact value
  S(10^d - 1) = 0.55*(10^d - 1) - 0.45*d. After m further terms (at most 9*10^d) the sum has grown by
  m/10 + m(m-1)/(2*10^(d+1)), which is less than 0.55*m because m - 1 < 9*10^d. So S(n) < 0.55*n for every n >= 1.
  The exact values at n = 10^d - 1 also show that 0.55 cannot be replaced by a smaller number.
-/
import Mathlib

namespace A276646

/-- `0.k`: the decimal fraction obtained by writing `k` after the decimal point. -/
def dec (k : ℕ) : ℚ := (k : ℚ) / 10 ^ (Nat.digits 10 k).length

/-- `S n = 0.1 + 0.2 + ... + 0.n`. -/
def S (n : ℕ) : ℚ := ∑ k ∈ Finset.Icc 1 n, dec k

/-- The sequence: `a n = floor (S n)`. -/
def a (n : ℕ) : ℤ := ⌊S n⌋

-- agreement with the OEIS data
#guard (List.range 72).map (fun i => a (i + 1)) =
  [0,0,0,1,1,2,2,3,4,4,4,4,4,5,5,5,5,5,5,6,6,6,6,7,7,7,7,8,8,8,9,9,9,10,
   10,10,11,11,11,12,12,13,13,13,14,14,15,15,16,16,17,17,18,18,19,20,20,
   21,21,22,22,23,24,24,25,26,26,27,28,28,29,30]

theorem S_succ (n : ℕ) : S (n + 1) = S n + dec (n + 1) := by
  unfold S; rw [Finset.sum_Icc_succ_top (by omega)]

theorem dec_eq (d k : ℕ) (h1 : 10 ^ d ≤ k) (h2 : k < 10 ^ (d + 1)) : dec k = (k : ℚ) / 10 ^ (d + 1) := by
  have hk : k ≠ 0 := by have : 0 < 10 ^ d := by positivity
                        omega
  have : (Nat.digits 10 k).length = d + 1 := by
    rw [Nat.length_digits 10 k (by norm_num) hk, Nat.log_eq_of_pow_le_of_lt_pow h1 h2]
  rw [dec, this]

theorem step (d : ℕ) : ∀ m : ℕ, m ≤ 9 * 10 ^ d →
    S (10 ^ d - 1 + m) = S (10 ^ d - 1) + (m : ℚ) / 10 + (m : ℚ) * (m - 1) / (2 * 10 ^ (d + 1)) := by
  intro m
  induction m with
  | zero => intro _; simp
  | succ m ih =>
    intro hm
    have hpos : 0 < 10 ^ d := by positivity
    have hpow : 10 ^ (d + 1) = 10 * 10 ^ d := by ring
    have e : 10 ^ d - 1 + (m + 1) = (10 ^ d - 1 + m) + 1 := by omega
    rw [e, S_succ, ih (by omega), dec_eq d _ (by omega) (by omega)]
    have e2 : 10 ^ d - 1 + m + 1 = 10 ^ d + m := by omega
    rw [e2]
    push_cast
    field_simp
    ring

/-- Exact value at `10^d - 1`. -/
theorem base (d : ℕ) : S (10 ^ d - 1) = 55 / 100 * ((10 : ℚ) ^ d - 1) - 45 / 100 * d := by
  induction d with
  | zero => simp [S]
  | succ d ih =>
    have hpos : 0 < 10 ^ d := by positivity
    have e : 10 ^ (d + 1) - 1 = 10 ^ d - 1 + 9 * 10 ^ d := by
      have : 10 ^ (d + 1) = 10 * 10 ^ d := by ring
      omega
    rw [e, step d _ le_rfl, ih]
    push_cast
    field_simp
    ring

/-- The conjecture: `S(n)/n` is bounded above by `0.55` (the inequality is even strict). -/
theorem conjecture (n : ℕ) (hn : 0 < n) : S n / n < 0.55 := by
  set d := Nat.log 10 n with hd
  have h1 : 10 ^ d ≤ n := Nat.pow_log_le_self 10 (by omega)
  have h2 : n < 10 ^ (d + 1) := Nat.lt_pow_succ_log_self (by norm_num) n
  have hpow : 10 ^ (d + 1) = 10 * 10 ^ d := by ring
  have hpos : 0 < 10 ^ d := by positivity
  obtain ⟨m, hm⟩ : ∃ m, n = 10 ^ d - 1 + m := ⟨n - (10 ^ d - 1), by omega⟩
  have hm1 : 1 ≤ m := by omega
  have hm2 : m ≤ 9 * 10 ^ d := by omega
  have hS := step d m hm2
  rw [← hm, base d] at hS
  have hnq : (n : ℚ) = 10 ^ d - 1 + m := by
    have : n + 1 = 10 ^ d + m := by omega
    have : ((n + 1 : ℕ) : ℚ) = ((10 ^ d + m : ℕ) : ℚ) := by rw [this]
    push_cast at this; linarith
  have hm1q : (1 : ℚ) ≤ m := by exact_mod_cast hm1
  have hm2q : (m : ℚ) ≤ 9 * 10 ^ d := by exact_mod_cast hm2
  have hP : (0 : ℚ) < 10 ^ d := by positivity
  have hnpos : (0 : ℚ) < n := by exact_mod_cast hn
  rw [div_lt_iff₀ hnpos, hS, hnq]
  have hkey : (m : ℚ) * (m - 1) / (2 * 10 ^ (d + 1)) < 45 / 100 * m := by
    rw [div_lt_iff₀ (by positivity), pow_succ]
    nlinarith
  have hd0 : (0 : ℚ) ≤ d := by positivity
  norm_num
  linarith

/-- The constant is best possible: `S(n)` comes within `0.45 * (number of digits)` of `0.55 * n`. -/
theorem sharp (d : ℕ) : S (10 ^ d - 1) = 0.55 * ((10 ^ d - 1 : ℕ) : ℚ) - 0.45 * d := by
  rw [base d, Nat.cast_sub (Nat.one_le_pow _ _ (by norm_num))]
  push_cast; norm_num

end A276646

#print axioms A276646.conjecture
