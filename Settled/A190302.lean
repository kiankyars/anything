/-
OEIS A190302: Smallest number h such that the decimal expansion of n*h starts with 1.
Conjecture (Felix Fröhlich, Jul 28 2018), verbatim from the entry:
  "Conjecture: a(n) < 6 for all n (verified to n = 10022141)."
Result: PROVED
Idea of the proof: let 10^k be the largest power of 10 that is at most n. If n < 2*10^k then n itself starts
  with 1. If 2*10^k <= n < 4*10^k then 5n lies between 10^(k+1) and 2*10^(k+1), so it starts with 1.
  If 4*10^k <= n < 5*10^k then 4n lies in this range, and if 5*10^k <= n < 10^(k+1) then 2n does.
  So one of the multipliers 1, 2, 4, 5 always works and the smallest one is at most 5.
-/
import Mathlib

namespace A190302

/-- The decimal expansion of `m` starts with the digit 1.
(`Nat.digits` lists the digits beginning with the last one, so the leading digit is the last entry.) -/
def StartsWithOne (m : ℕ) : Prop := (Nat.digits 10 m).getLast? = some 1

instance : DecidablePred StartsWithOne := fun m => by unfold StartsWithOne; infer_instance

lemma startsWithOne_of_bounds (k : ℕ) : ∀ m : ℕ, 10 ^ k ≤ m → m < 2 * 10 ^ k → StartsWithOne m := by
  induction k with
  | zero =>
    intro m h1 h2
    have : m = 1 := by simp at h1 h2; omega
    subst this; decide
  | succ k ih =>
    intro m h1 h2
    have hpos : 0 < 10 ^ k := by positivity
    rw [pow_succ] at h1 h2
    have h3 := ih (m / 10) (by omega) (by omega)
    unfold StartsWithOne at *
    rw [Nat.digits_def' (by norm_num) (by omega)]
    rw [List.getLast?_cons, h3]
    rfl

/-- One of the multipliers 1, 2, 4, 5 always works. -/
lemma exists_small (n : ℕ) (hn : 1 ≤ n) : ∃ h, 1 ≤ h ∧ h < 6 ∧ StartsWithOne (n * h) := by
  have h1 : 10 ^ Nat.log 10 n ≤ n := Nat.pow_log_le_self 10 (by omega)
  have h2 : n < 10 ^ (Nat.log 10 n + 1) := Nat.lt_pow_succ_log_self (by norm_num) n
  rw [pow_succ] at h2
  generalize Nat.log 10 n = k at *
  by_cases c1 : n < 2 * 10 ^ k
  · exact ⟨1, by norm_num, by norm_num, startsWithOne_of_bounds k _ (by omega) (by omega)⟩
  by_cases c2 : n < 4 * 10 ^ k
  · exact ⟨5, by norm_num, by norm_num, startsWithOne_of_bounds (k + 1) _ (by rw [pow_succ]; omega) (by rw [pow_succ]; omega)⟩
  by_cases c3 : n < 5 * 10 ^ k
  · exact ⟨4, by norm_num, by norm_num, startsWithOne_of_bounds (k + 1) _ (by rw [pow_succ]; omega) (by rw [pow_succ]; omega)⟩
  · exact ⟨2, by norm_num, by norm_num, startsWithOne_of_bounds (k + 1) _ (by rw [pow_succ]; omega) (by rw [pow_succ]; omega)⟩

lemma exists_h (n : ℕ) (hn : 1 ≤ n) : ∃ h, 1 ≤ h ∧ StartsWithOne (n * h) := by
  obtain ⟨h, h1, _, h3⟩ := exists_small n hn
  exact ⟨h, h1, h3⟩

/-- `a n` (for `n ≥ 1`) is the smallest positive `h` such that the decimal expansion of `n*h` starts with 1. -/
def a (n : ℕ) (hn : 1 ≤ n) : ℕ := Nat.find (exists_h n hn)

-- agreement with the OEIS data
#guard (List.range 105).map (fun i => a (i + 1) (by omega)) =
  [1,5,4,3,2,2,2,2,2,1,1,1,1,1,1,1,1,1,1,5,5,5,5,5,4,4,4,4,4,4,4,4,4,3,
   3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
   2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,1,1,1,1,1]

/-- the conjecture -/
theorem conjecture (n : ℕ) (hn : 1 ≤ n) : a n hn < 6 := by
  obtain ⟨h, h1, h2, h3⟩ := exists_small n hn
  exact lt_of_le_of_lt (Nat.find_min' (exists_h n hn) ⟨h1, h3⟩) h2

end A190302

#print axioms A190302.conjecture
