/-
OEIS A345993: Let m = A344005(n) = smallest m such that n divides m*(m+1); a(n) = gcd(n,m+1).

Conjecture (verbatim, comment in A345993, Robert Dougherty-Bliss and N. J. A. Sloane, Jul 15 2021):
  "Empirical: For n >= 3, a(n) >= 3, and a(n) = 3 iff n in 3*{2^odd, primes == -1 mod 6}."

Result: DISPROVED (the "iff" part).

Counterexample: n = 375 = 3 * 5^3.  The smallest m >= 1 with 375 | m*(m+1) is m = 125
(125*126 = 15750 = 42*375), so a(375) = gcd(375, 126) = 3.  But 375/3 = 125 is neither an odd
power of 2 nor a prime.  (n = 3 itself is a trivial exception, a(3) = 3; it is not used here:
the theorem below only speaks about n > 3.  A computer search shows that 375 is the smallest
counterexample n > 3; the next one is 3993 = 3 * 11^3.)
-/
import Mathlib

namespace A345993

/-- A344005(n): the smallest m >= 1 such that n divides m*(m+1) (for n >= 1). -/
def A344005 (n : ℕ) : ℕ :=
  Nat.find (p := fun m => n ∣ m * (m + 1) ∧ (1 ≤ m ∨ n = 0))
    ⟨n, Dvd.intro _ rfl, by omega⟩

/-- A345993(n) = gcd(n, A344005(n) + 1). -/
def a (n : ℕ) : ℕ := Nat.gcd n (A344005 n + 1)

-- comparison with the data of A345993 (offset 1)
#guard (List.range 79).map (fun i => a (i + 1)) =
  [1,2,3,4,5,3,7,8,9,5,11,4,13,7,3,16,17,9,19,5,7,11,23,3,25,13,27,4,29,
   6,31,32,3,17,5,9,37,19,13,8,41,7,43,4,5,23,47,16,49,25,3,13,53,27,11,
   8,19,29,59,4,61,31,7,64,13,6,67,17,3,5,71,9,73,37,25,4,11,13,79]
#guard a 375 = 3
#guard a 3993 = 3

/-- n is in 3*{2^odd, primes == -1 mod 6}. -/
def InSet (n : ℕ) : Prop :=
  ∃ t, n = 3 * t ∧ ((∃ k, Odd k ∧ t = 2 ^ k) ∨ (t.Prime ∧ t % 6 = 5))

set_option maxRecDepth 100000 in
theorem A344005_375 : A344005 375 = 125 := by
  unfold A344005
  rw [Nat.find_eq_iff]
  constructor
  · decide
  · decide

theorem a_375 : a 375 = 3 := by
  unfold a
  rw [A344005_375]
  norm_num

theorem not_inSet_375 : ¬ InSet 375 := by
  rintro ⟨t, ht, h⟩
  have ht' : t = 125 := by omega
  subst ht'
  rcases h with ⟨k, hk, h2⟩ | ⟨hp, -⟩
  · obtain ⟨j, rfl⟩ := hk
    rw [pow_succ] at h2
    omega
  · norm_num at hp

/-- The conjecture fails, even if the trivial exception n = 3 is left out. -/
theorem conjecture_false : ¬ ∀ n, 3 < n → (a n = 3 ↔ InSet n) := by
  intro h
  exact not_inSet_375 ((h 375 (by norm_num)).mp a_375)

/-- The conjecture exactly as stated in the entry is false. -/
theorem conjecture_false_verbatim :
    ¬ ∀ n, 3 ≤ n → (3 ≤ a n ∧ (a n = 3 ↔ InSet n)) := by
  intro h
  exact not_inSet_375 ((h 375 (by norm_num)).2.mp a_375)

end A345993

#print axioms A345993.conjecture_false
#print axioms A345993.conjecture_false_verbatim
