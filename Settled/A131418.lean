/-
OEIS A131418: Numbers n such that Sum_digits(n)=Sum_digits[n+Sum_digits(n)], with n>=0.
Conjecture (Harvey P. Dale, Mar 28 2019), verbatim from the entry:
  "Conjecture: all terms are divisible by 9."
Result: PROVED
Idea of the proof: A number and its digit sum s(n) leave the same remainder modulo 9
("casting out nines").  So s(n + s(n)) leaves the same remainder as n + s(n), that is, as 2n.
If n is a term, then s(n) = s(n + s(n)), hence n and 2n leave the same remainder modulo 9,
and therefore n is divisible by 9.
-/
import Mathlib

namespace A131418

/-- the sum of the decimal digits of `n` -/
def sumDigits (n : ℕ) : ℕ := (Nat.digits 10 n).sum

/-- `n` is a term of A131418: `Sum_digits(n) = Sum_digits(n + Sum_digits(n))` -/
def IsTerm (n : ℕ) : Prop := sumDigits n = sumDigits (n + sumDigits n)

instance : DecidablePred IsTerm := fun n => by unfold IsTerm; infer_instance

-- agreement with the OEIS data (all listed terms, up to 639)
#guard (List.range 640).filter (fun n => decide (IsTerm n)) =
  [0,9,18,27,36,45,54,63,72,81,108,117,126,135,144,153,162,171,207,216,
   225,234,243,252,261,279,306,315,324,333,342,351,369,378,405,414,423,
   432,441,459,468,477,504,513,522,531,549,558,567,576,603,612,621,639]

/-- the conjecture: every term is divisible by 9 -/
theorem conjecture : ∀ n : ℕ, IsTerm n → 9 ∣ n := by
  intro n h
  have h1 : n ≡ sumDigits n [MOD 9] := Nat.modEq_nine_digits_sum n
  have h2 : n + sumDigits n ≡ sumDigits (n + sumDigits n) [MOD 9] :=
    Nat.modEq_nine_digits_sum (n + sumDigits n)
  unfold IsTerm at h
  rw [← h] at h2
  unfold Nat.ModEq at h1 h2
  omega

end A131418

#print axioms A131418.conjecture
