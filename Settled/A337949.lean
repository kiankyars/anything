/-
OEIS A337949: a(n) = 2^(n*(n-1)/2) + 2^(n*(n+1)/2) for n > 0, with a(0) = 1.
Conjecture (Paul D. Hanna, entry of Oct 03 2020), verbatim from the entry:
  "a(2*n+1) = 0 (mod 3), a(4*n+2) = 1 (mod 3), a(4*n+4) = 2 (mod 3), for n >= 0 (conjecture)."
Result: PROVED
Idea of the proof: Powers of 2 alternate 1, 2, 1, 2, ... modulo 3, so only the parity of the
two exponents matters. For odd n the two exponents differ by the odd number n, so one power is 1
and the other is 2 modulo 3 and the sum is divisible by 3. For n = 4k+2 both exponents
(2k+1)(4k+1) and (2k+1)(4k+3) are odd, so the sum is 2+2 = 1 modulo 3. For n = 4k+4 both
exponents are even, so the sum is 1+1 = 2 modulo 3.
-/
import Mathlib

namespace A337949

/-- a(n) = 2^(n*(n-1)/2) + 2^(n*(n+1)/2) for n > 0, with a(0) = 1. -/
def a (n : ℕ) : ℕ :=
  if n = 0 then 1 else 2 ^ (n * (n - 1) / 2) + 2 ^ (n * (n + 1) / 2)

-- agreement with the OEIS data
#guard (List.range 16).map a = [1, 3, 10, 72, 1088, 33792, 2129920, 270532608, 68987912192,
  35253091565568, 36063981391052800, 73823005091857170432, 302305241879952131883008,
  2476182310025664207091924992, 40567295087381911608444300820480,
  1329268560604123176244654954782916608]

lemma pow_even (k : ℕ) : 2 ^ (2 * k) % 3 = 1 := by
  rw [pow_mul]; norm_num [Nat.pow_mod]

lemma pow_odd (k : ℕ) : 2 ^ (2 * k + 1) % 3 = 2 := by
  rw [pow_succ, Nat.mul_mod, pow_even]

/-- the conjecture -/
theorem conjecture (n : ℕ) :
    a (2 * n + 1) ≡ 0 [MOD 3] ∧ a (4 * n + 2) ≡ 1 [MOD 3] ∧ a (4 * n + 4) ≡ 2 [MOD 3] := by
  refine ⟨?_, ?_, ?_⟩
  · have e1 : (2 * n + 1) * (2 * n + 1 - 1) / 2 = (2 * n + 1) * n := by
      rw [show (2 * n + 1) * (2 * n + 1 - 1) = 2 * ((2 * n + 1) * n) by
        rw [Nat.add_sub_cancel]; ring]
      exact Nat.mul_div_cancel_left _ (by norm_num)
    have e2 : (2 * n + 1) * (2 * n + 1 + 1) / 2 = (2 * n + 1) * n + (2 * n + 1) := by
      rw [show (2 * n + 1) * (2 * n + 1 + 1) = 2 * ((2 * n + 1) * n + (2 * n + 1)) by ring]
      exact Nat.mul_div_cancel_left _ (by norm_num)
    have h := pow_odd n
    unfold a
    rw [ite_eq_right (by omega), e1, e2, pow_add,
      show 2 ^ ((2 * n + 1) * n) + 2 ^ ((2 * n + 1) * n) * 2 ^ (2 * n + 1)
        = 2 ^ ((2 * n + 1) * n) * (1 + 2 ^ (2 * n + 1)) by ring]
    have h3 : (1 + 2 ^ (2 * n + 1)) % 3 = 0 := by omega
    show _ % 3 = 0 % 3
    rw [Nat.mul_mod, h3, Nat.mul_zero]
  · have e1 : (4 * n + 2) * (4 * n + 2 - 1) / 2 = 2 * (4 * n * n + 3 * n) + 1 := by
      rw [show 4 * n + 2 - 1 = 4 * n + 1 by omega,
        show (4 * n + 2) * (4 * n + 1) = 2 * (2 * (4 * n * n + 3 * n) + 1) by ring]
      exact Nat.mul_div_cancel_left _ (by norm_num)
    have e2 : (4 * n + 2) * (4 * n + 2 + 1) / 2 = 2 * (4 * n * n + 5 * n + 1) + 1 := by
      rw [show (4 * n + 2) * (4 * n + 2 + 1) = 2 * (2 * (4 * n * n + 5 * n + 1) + 1) by ring]
      exact Nat.mul_div_cancel_left _ (by norm_num)
    have h1 := pow_odd (4 * n * n + 3 * n)
    have h2 := pow_odd (4 * n * n + 5 * n + 1)
    unfold a
    rw [ite_eq_right (by omega), e1, e2]
    show _ % 3 = 1 % 3
    omega
  · have e1 : (4 * n + 4) * (4 * n + 4 - 1) / 2 = 2 * ((n + 1) * (4 * n + 3)) := by
      rw [show 4 * n + 4 - 1 = 4 * n + 3 by omega,
        show (4 * n + 4) * (4 * n + 3) = 2 * (2 * ((n + 1) * (4 * n + 3))) by ring]
      exact Nat.mul_div_cancel_left _ (by norm_num)
    have e2 : (4 * n + 4) * (4 * n + 4 + 1) / 2 = 2 * ((n + 1) * (4 * n + 5)) := by
      rw [show (4 * n + 4) * (4 * n + 4 + 1) = 2 * (2 * ((n + 1) * (4 * n + 5))) by ring]
      exact Nat.mul_div_cancel_left _ (by norm_num)
    have h1 := pow_even ((n + 1) * (4 * n + 3))
    have h2 := pow_even ((n + 1) * (4 * n + 5))
    unfold a
    rw [ite_eq_right (by omega), e1, e2]
    show _ % 3 = 2 % 3
    omega

end A337949

#print axioms A337949.conjecture
