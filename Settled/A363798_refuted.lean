/-
A363798: Numbers k such that there is no prime p for which p^k + 2*k is prime.
  Data: 12, 16, 22, 24, 28, 32, 40, 46, 52, 58, 60, 64, 66, 70, 72, 76, 82, 84, 88, ...

Conjecture (verbatim, comment by the author Robert Israel, Jun 23 2023):
  "Includes k = (q^2-1)/2 + j*(q^2-q) for odd primes q and nonnegative integers j such that
   q^k + 2*k is not prime, since for primes p <> q we have q | p^k + 2*k.
   Conjecture: all terms are of this form."

Result: DISPROVED.
Counterexample: k = 320000 is a term, but it is not of the form (q^2-1)/2 + j*(q^2-q).
  * It is a term because 2*k = 640000 = 4*20^4 and 4 | k, so with x = p^80000 the identity of
    Sophie Germain gives p^k + 2*k = x^4 + 4*20^4 = ((x+20)^2 + 400) * ((x-20)^2 + 400),
    a product of two factors > 1 for every p (prime or not).
  * It is not of the form: the form implies q | 2*k+1 and (q-1) | k. But 2*k+1 = 640001 = 29^2 * 761,
    and neither 28 nor 760 divides 320000.
-/
import Mathlib

namespace A363798

/-- `k` is a term of A363798: there is no prime `p` for which `p^k + 2*k` is prime. -/
def IsTerm (k : ℕ) : Prop := ∀ p : ℕ, p.Prime → ¬ (p ^ k + 2 * k).Prime

/-- `k = (q^2-1)/2 + j*(q^2-q)` for an odd prime `q` and a nonnegative integer `j`. -/
def IsForm (k : ℕ) : Prop :=
  ∃ q j : ℕ, q.Prime ∧ Odd q ∧ k = (q ^ 2 - 1) / 2 + j * (q ^ 2 - q)

/-- Executable version of `IsForm`, used only for the comparison with the published data. -/
def isFormB (k : ℕ) : Bool :=
  (List.range (2 * k + 2)).any fun q =>
    decide (3 ≤ q) && q % 2 == 1 && (2 * k + 1) % q == 0 && k % (q - 1) == 0 &&
      ((List.range q).all fun d => decide (d < 2) || q % d != 0) &&
      decide ((q ^ 2 - 1) / 2 ≤ k) && (k - (q ^ 2 - 1) / 2) % (q ^ 2 - q) == 0

/-- The published terms up to 172. -/
def data : List ℕ := [12, 16, 22, 24, 28, 32, 40, 46, 52, 58, 60, 64, 66, 70, 72, 76, 82, 84, 88, 92, 94,
  100, 106, 108, 112, 118, 124, 130, 132, 136, 142, 144, 148, 150, 152, 154, 166, 170, 172]

-- Up to 172 the form gives exactly the published terms and k = 4, 10, 34, 160. These four are not terms:
-- there 3^k + 2*k is itself a prime, which is the exception made in the comment.
#guard (List.range 173).filter isFormB = (data ++ [4, 10, 34, 160]).mergeSort
#guard Nat.minFac (3 ^ 4 + 2 * 4) = 3 ^ 4 + 2 * 4
#guard Nat.minFac (3 ^ 10 + 2 * 10) = 3 ^ 10 + 2 * 10
#guard isFormB 320000 = false

/-- Sophie Germain: `x^4 + 4*20^4` is never prime. -/
theorem not_prime_quartic (x : ℕ) : ¬ Nat.Prime (x ^ 4 + 640000) := by
  intro h
  have hle : 40 * x ≤ x ^ 2 + 800 := by
    zify
    nlinarith [sq_nonneg ((x : ℤ) - 20)]
  obtain ⟨b, hb⟩ := Nat.exists_eq_add_of_le hle
  have hbz : (b : ℤ) = (x : ℤ) ^ 2 + 800 - 40 * x := by
    have : ((x ^ 2 + 800 : ℕ) : ℤ) = ((40 * x + b : ℕ) : ℤ) := by exact_mod_cast hb
    push_cast at this
    linarith
  have e : x ^ 4 + 640000 = (x ^ 2 + 40 * x + 800) * b := by
    zify
    rw [hbz]
    ring
  have hb1 : b ≠ 1 := by
    intro h1
    rw [h1] at hbz
    push_cast at hbz
    nlinarith [sq_nonneg ((x : ℤ) - 20)]
  have ha1 : x ^ 2 + 40 * x + 800 ≠ 1 := by
    have : 0 ≤ x ^ 2 + 40 * x := Nat.zero_le _
    omega
  rw [e] at h
  exact Nat.not_prime_mul ha1 hb1 h

theorem not_prime_of_exponent (p m k : ℕ) (hk : k = m * 4) (h2 : 2 * k = 640000) :
    ¬ Nat.Prime (p ^ k + 2 * k) := by
  rw [h2, hk, pow_mul]
  exact not_prime_quartic _

/-- `320000` is a term of the sequence. -/
theorem isTerm_320000 : IsTerm 320000 := fun p _ =>
  not_prime_of_exponent p 80000 320000 (by norm_num) (by norm_num)

/-- `320000` is not of the conjectured form. -/
theorem not_isForm_320000 : ¬ IsForm 320000 := by
  rintro ⟨q, j, hq, ⟨m, rfl⟩, H⟩
  have h1 : ((2 * m + 1) ^ 2 - 1) / 2 = 2 * (m * (m + 1)) := by
    have : (2 * m + 1) ^ 2 = 2 * (2 * (m * (m + 1))) + 1 := by ring
    rw [this, Nat.add_sub_cancel, Nat.mul_div_cancel_left _ (by norm_num)]
  have h2 : (2 * m + 1) ^ 2 - (2 * m + 1) = (2 * m + 1) * (2 * m) := by
    have : (2 * m + 1) ^ 2 = (2 * m + 1) * (2 * m) + (2 * m + 1) := by ring
    rw [this, Nat.add_sub_cancel]
  rw [h1, h2] at H
  have hd : (2 * m + 1) ∣ 640001 := by
    refine ⟨2 * m + 1 + 4 * j * m, ?_⟩
    have : 640001 = 2 * (2 * (m * (m + 1)) + j * ((2 * m + 1) * (2 * m))) + 1 := by
      rw [← H]
    rw [this]
    ring
  have hm : (2 * m) ∣ 320000 := by
    refine ⟨(m + 1) + j * (2 * m + 1), ?_⟩
    rw [H]
    ring
  have hf : (640001 : ℕ) = 29 ^ 2 * 761 := by norm_num
  rw [hf] at hd
  rcases (Nat.Prime.dvd_mul hq).1 hd with h | h
  · have := (Nat.prime_dvd_prime_iff_eq hq (by norm_num)).1 (hq.dvd_of_dvd_pow h)
    have hm14 : m = 14 := by omega
    subst hm14
    norm_num at hm
  · have := (Nat.prime_dvd_prime_iff_eq hq (by norm_num)).1 h
    have hm380 : m = 380 := by omega
    subst hm380
    norm_num at hm

/-- The conjecture "all terms are of this form" is false. -/
theorem conjecture_false : ¬ ∀ k : ℕ, IsTerm k → IsForm k := fun h =>
  not_isForm_320000 (h 320000 isTerm_320000)

end A363798

#print axioms A363798.conjecture_false
