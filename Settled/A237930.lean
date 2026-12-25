/-
OEIS A237930: a(n) = 3^(n+1) + (3^n-1)/2.
Conjecture (Klaus Purath, Apr 13 2020), verbatim from the entry:
  "Conjecture: This sequence contains no prime factors p == {11, 13, 23, 61 71, 73} (mod 84)."
Result: PROVED
Idea of the proof: Twice a term plus one is 7*3^n. So if a prime p divides a(n), then
7*3^n leaves remainder 1 modulo p; in particular 7*3^n is a square modulo p.
By quadratic reciprocity, whether 3 and 7 are squares modulo p depends only on p modulo 84.
For p in the six listed classes 3 is a square and 7 is not, so 7*3^n is never a square
modulo p, which is a contradiction.
-/
import Mathlib

namespace A237930

/-- The sequence exactly as in the name of the entry. -/
def a (n : ℕ) : ℕ := 3 ^ (n + 1) + (3 ^ n - 1) / 2

-- agreement with the OEIS data (offset 0)
#guard (List.range 27).map a = [3,10,31,94,283,850,2551,7654,22963,68890,206671,620014,1860043,
  5580130,16740391,50221174,150663523,451990570,1355971711,4067915134,
  12203745403,36611236210,109833708631,329501125894,988503377683,2965510133050,8896530399151]

/-- Twice a term plus one is `7 * 3 ^ n`. -/
theorem two_mul_a (n : ℕ) : 2 * a n + 1 = 7 * 3 ^ n := by
  have hodd : Odd (3 ^ n) := Odd.pow (by decide)
  obtain ⟨k, hk⟩ := hodd
  unfold a
  rw [pow_succ]
  omega

/-- Slightly stronger: no divisor at all (prime or not) of any term lies in these classes mod 84. -/
theorem no_divisor (n p : ℕ) (hd : p ∣ a n) :
    p % 84 ≠ 11 ∧ p % 84 ≠ 13 ∧ p % 84 ≠ 23 ∧ p % 84 ≠ 61 ∧ p % 84 ≠ 71 ∧ p % 84 ≠ 73 := by
  by_contra hcon
  have hmem : p % 84 = 11 ∨ p % 84 = 13 ∨ p % 84 = 23 ∨ p % 84 = 61 ∨ p % 84 = 71 ∨ p % 84 = 73 := by
    by_contra h
    apply hcon
    push Not at h
    exact h
  have hodd : Odd p := by
    rw [Nat.odd_iff]; omega
  have h1 : jacobiSym ((7 * 3 ^ n : ℕ) : ℤ) p = 1 := by
    rw [← two_mul_a, jacobiSym.mod_left]
    have hz : (p : ℤ) ∣ (a n : ℤ) := by exact_mod_cast hd
    have : ((2 * a n + 1 : ℕ) : ℤ) % p = 1 % p := by
      push_cast
      rw [Int.add_emod, Int.emod_eq_zero_of_dvd (Dvd.dvd.mul_left hz 2)]
      simp
    rw [this, ← jacobiSym.mod_left, jacobiSym.one_left]
  have h7 : jacobiSym 7 p = -1 := by
    rw [jacobiSym.mod_right _ hodd]
    have h28 : p % (4 * (7 : ℤ).natAbs) = p % 28 := by norm_num
    rw [h28]
    have : p % 28 = 11 ∨ p % 28 = 13 ∨ p % 28 = 23 ∨ p % 28 = 5 ∨ p % 28 = 15 ∨ p % 28 = 17 := by
      omega
    rcases this with h | h | h | h | h | h <;> rw [h] <;> norm_num
  have h3 : jacobiSym 3 p = 1 := by
    rw [jacobiSym.mod_right _ hodd]
    have h12 : p % (4 * (3 : ℤ).natAbs) = p % 12 := by norm_num
    rw [h12]
    have : p % 12 = 11 ∨ p % 12 = 1 := by omega
    rcases this with h | h <;> rw [h] <;> norm_num
  push_cast at h1
  rw [jacobiSym.mul_left, jacobiSym.pow_left, h7, h3] at h1
  norm_num at h1

/-- The conjecture: no prime factor of any term lies in one of the six residue classes mod 84. -/
theorem conjecture (n p : ℕ) (_hp : p.Prime) (hd : p ∣ a n) :
    p % 84 ≠ 11 ∧ p % 84 ≠ 13 ∧ p % 84 ≠ 23 ∧ p % 84 ≠ 61 ∧ p % 84 ≠ 71 ∧ p % 84 ≠ 73 :=
  no_divisor n p hd

end A237930

#print axioms A237930.conjecture
