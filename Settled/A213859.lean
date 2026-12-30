/-
OEIS A213859: a(n) = 2^n mod (n+2).
Conjecture 1 (Alex Ratushnyak, the author of the entry, Jun 22 2012), verbatim from the entry:
  "Conjectures: 1. Indices of zeros: 2^(x+2)-2, x >= 0."
Result: PROVED (this is number 1 of the four separate conjectures listed in the entry; the others
are not treated here)
Idea of the proof: a(n) = 0 means that n+2 divides the power 2^n, so n+2 must itself be a power of
two, n+2 = 2^j with j <= n. The case j = 0 is impossible, j = 1 means n = 0 and 2 does not divide
2^0 = 1, so j = x+2 with x >= 0. Conversely, if n+2 = 2^(x+2) then the exponent x+2 is at most
n = 2^(x+2)-2, and therefore 2^(x+2) divides 2^n.
-/
import Mathlib

namespace A213859

/-- a(n) = 2^n mod (n+2) -/
def a (n : ℕ) : ℕ := 2 ^ n % (n + 2)

-- agreement with the OEIS data
#guard (List.range 74).map a =
  [1,2,0,3,4,4,0,2,6,6,4,7,8,2,0,9,16,10,4,2,12,12,16,8,14,20,4,15,16,
   16,0,2,18,22,16,19,20,2,24,21,16,22,4,38,24,24,16,32,6,2,4,27,34,52,
   8,2,30,30,4,31,32,2,0,8,16,34,4,2,46,36,16,37,38,17]

lemma le_aux (x : ℕ) : x + 4 ≤ 2 ^ (x + 2) := by
  induction x with
  | zero => norm_num
  | succ x ih =>
    have : 2 ^ (x + 1 + 2) = 2 * 2 ^ (x + 2) := by ring
    omega

/-- the conjecture (number 1): a(n) = 0 exactly for the numbers n = 2^(x+2) - 2 with x >= 0 -/
theorem conjecture (n : ℕ) : a n = 0 ↔ ∃ x : ℕ, n = 2 ^ (x + 2) - 2 := by
  unfold a
  rw [← Nat.dvd_iff_mod_eq_zero]
  constructor
  · intro h
    obtain ⟨j, hj, he⟩ := (Nat.dvd_prime_pow Nat.prime_two).1 h
    match j, hj, he with
    | 0, _, he => simp at he
    | 1, hj, he => simp at he; omega
    | x + 2, _, he => exact ⟨x, by omega⟩
  · rintro ⟨x, rfl⟩
    have h := le_aux x
    have e : 2 ^ (x + 2) - 2 + 2 = 2 ^ (x + 2) := by omega
    rw [e]
    exact pow_dvd_pow 2 (by omega)

end A213859

#print axioms A213859.conjecture
