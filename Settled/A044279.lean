/-
OEIS A044279: Numbers k such that string 3,1 occurs in the base 9 representation of k but not of k-1.
Conjecture (Harvey P. Dale, May 25 2025), verbatim from the entry:
  "Conjecture: the sum of the digits of the terms of the sequence is always a multiple of 9 or 1 plus a
  multiple of 9."
Result: PROVED
Idea of the proof: let r be the last base 9 digit of a term k. If r were 2 or more, then k-1 would have the same
  base 9 digits as k except for the last one, and the last digit of k is not used by the string 3,1 (it is
  not 1); so the string would occur in k-1 as well. Hence r is 0 or 1, that is k = 0 or 1 modulo 9.
  The decimal digit sum of k is congruent to k modulo 9.
-/
import Mathlib

namespace A044279

/-- The string `3,1` occurs in the base 9 representation of `k`.
(`Nat.digits` lists the digits beginning with the last one, so the string appears reversed.) -/
def Has31 (k : ℕ) : Prop := [1, 3] <:+: Nat.digits 9 k

instance : DecidablePred Has31 := fun k => by unfold Has31; infer_instance

/-- `k` is a term: the string `3,1` occurs in the base 9 representation of `k` but not of `k-1`. -/
def IsTerm (k : ℕ) : Prop := 1 ≤ k ∧ Has31 k ∧ ¬ Has31 (k - 1)

instance : DecidablePred IsTerm := fun k => by unfold IsTerm; infer_instance

-- agreement with the OEIS data
#guard (List.range 2783).filter (fun k => IsTerm k) =
  [28,109,190,252,271,352,433,514,595,676,757,838,919,981,1000,1081,
   1162,1243,1324,1405,1486,1567,1648,1710,1729,1810,1891,1972,2053,
   2134,2215,2268,2377,2439,2458,2539,2620,2701,2782]

lemma last_digit (k : ℕ) (h : IsTerm k) : k % 9 = 0 ∨ k % 9 = 1 := by
  obtain ⟨hk, h1, h2⟩ := h
  by_contra hcon
  push Not at hcon
  apply h2
  unfold Has31 at *
  rw [Nat.digits_def' (by norm_num) (by omega)] at h1
  rw [Nat.digits_def' (by norm_num) (by omega)]
  have e : (k - 1) / 9 = k / 9 := by omega
  rw [e]
  rcases List.infix_cons_iff.1 h1 with h3 | h3
  · exact absurd (List.cons_prefix_cons.1 h3).1.symm hcon.2
  · exact List.infix_cons_iff.2 (Or.inr h3)

/-- the conjecture: the decimal digit sum of a term is `9 j` or `9 j + 1` -/
theorem conjecture (k : ℕ) (h : IsTerm k) :
    ∃ j : ℕ, (Nat.digits 10 k).sum = 9 * j ∨ (Nat.digits 10 k).sum = 9 * j + 1 := by
  have h1 := last_digit k h
  have h2 : k % 9 = (Nat.digits 10 k).sum % 9 := Nat.modEq_nine_digits_sum k
  refine ⟨(Nat.digits 10 k).sum / 9, ?_⟩
  omega

end A044279

#print axioms A044279.conjecture
