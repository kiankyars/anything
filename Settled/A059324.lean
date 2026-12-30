/-
OEIS A059324: Numbers n such that 6n + 5 is composite.
Conjecture (Philippe Lallouet, Mar 20 2008), verbatim from the entry:
  "Conjecture: There exists no pair of primes (p, q > p^2) such that q - p^2 = 6*n - 4 (see A138479)."
Result: PROVED
Idea of the proof: Let n be a term, so 6n+5 is composite, and suppose q = p^2 + 6n - 4 with p, q prime
  and q > p^2. If p = 2 then q = 6n, which is not prime. If p = 3 then q = 6n + 5, which is composite by
  assumption. If p > 3 then p^2 leaves remainder 1 modulo 3, hence q = p^2 + 6n - 4 is divisible by 3, and
  q > p^2 > 3 shows that q is not prime. So no such pair exists.
-/
import Mathlib

namespace A059324

/-- Membership in the sequence: `6n + 5` is composite (greater than 1 and not prime). -/
def InSeq (n : ℕ) : Prop := 1 < 6 * n + 5 ∧ ¬ (6 * n + 5).Prime

instance : DecidablePred InSeq := fun n => by unfold InSeq; infer_instance

-- agreement with the OEIS data
#guard (List.range 131).filter (fun n => InSeq n) =
  [5,10,12,15,19,20,23,25,26,30,33,34,35,36,40,45,47,49,50,53,54,55,56,
   60,61,62,65,67,68,70,72,75,78,80,82,85,87,88,89,90,91,95,96,100,101,
   103,104,105,110,111,114,115,117,118,120,121,122,124,125,127,129,130]

/-- The conjecture: for every term `n` there are no primes `p`, `q > p^2` with `q - p^2 = 6n - 4`. -/
theorem conjecture (n : ℕ) (hn : InSeq n) :
    ¬ ∃ p q : ℕ, p.Prime ∧ q.Prime ∧ p ^ 2 < q ∧ (q : ℤ) - (p : ℤ) ^ 2 = 6 * (n : ℤ) - 4 := by
  rintro ⟨p, q, hp, hq, hlt, h⟩
  have h' : q + 4 = p ^ 2 + 6 * n := by
    have : ((q + 4 : ℕ) : ℤ) = ((p ^ 2 + 6 * n : ℕ) : ℤ) := by push_cast; linarith
    exact_mod_cast this
  have hp2 := hp.two_le
  rcases Nat.lt_or_ge p 4 with h4 | h4
  · interval_cases p
    · have hq2 : 2 ∣ q := by omega
      have := (Nat.prime_dvd_prime_iff_eq Nat.prime_two hq).mp hq2
      omega
    · have : q = 6 * n + 5 := by omega
      exact hn.2 (this ▸ hq)
  · have h3 : p % 3 ≠ 0 := by
      intro h0
      have := (Nat.prime_dvd_prime_iff_eq Nat.prime_three hp).mp (Nat.dvd_of_mod_eq_zero h0)
      omega
    have hsq : p ^ 2 % 3 = 1 := by
      have : p % 3 = 1 ∨ p % 3 = 2 := by omega
      rcases this with h | h <;> simp [Nat.pow_mod, h]
    have hq3 : 3 ∣ q := by omega
    have := (Nat.prime_dvd_prime_iff_eq Nat.prime_three hq).mp hq3
    nlinarith

end A059324

#print axioms A059324.conjecture
