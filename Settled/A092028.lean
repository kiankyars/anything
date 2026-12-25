/-
OEIS A092028: a(n) is the smallest m > 1 such that m divides n^m-1.
Conjecture (Farideh Firoozbakht, Mar 26 2004), verbatim from the entry:
  "Each prime factor of n-1 is a solution of the equation n^x-1 == 0 (mod x), so a(n) is not greater than the smallest prime factor of n-1. Conjecture 1: All terms of this sequence are primes. Conjecture 2: a(n) is the smallest prime factor of n-1 or for n>2, A092028(n) = A020639(n-1)."
Result: PROVED   (both conjectures; the sequence starts at n = 3)
Idea of the proof: Let m > 1 divide n^m - 1 and let p be the smallest prime factor of m. Modulo p the number n has
some multiplicative order d. This d divides m (because n^m = 1) and divides p - 1 (Fermat). Every prime factor of m is at
least p, so m and p - 1 have no common factor and d = 1. That means p divides n - 1. So every admissible m is at least as
large as some prime factor of n - 1, and the smallest prime factor of n - 1 is itself admissible.
-/
import Mathlib

namespace A092028

/-- `a n` is the smallest `m > 1` such that `m` divides `n^m - 1`. -/
noncomputable def a (n : ℕ) : ℕ := sInf {m | 1 < m ∧ m ∣ n ^ m - 1}

-- agreement with the OEIS data: direct search with the definition, n = 3, 4, ..., 84
#guard (List.range 82).map (fun i => ((List.range 100).find? (fun m => 1 < m && ((i + 3) ^ m - 1) % m == 0)).getD 0) =
  [2,3,2,5,2,7,2,3,2,11,2,13,2,3,2,17,2,19,2,3,2,23,2,5,2,3,2,29,2,31,2,
   3,2,5,2,37,2,3,2,41,2,43,2,3,2,47,2,7,2,3,2,53,2,5,2,3,2,59,2,61,2,3,
   2,5,2,67,2,3,2,71,2,73,2,3,2,7,2,79,2,3,2,83]

/-- The smallest prime factor of an admissible `m` divides `n - 1`. -/
lemma minFac_dvd {n m : ℕ} (hn : 1 ≤ n) (hm : 1 < m) (h : m ∣ n ^ m - 1) : m.minFac ∣ n - 1 := by
  have hp : m.minFac.Prime := Nat.minFac_prime (by omega)
  have : Fact m.minFac.Prime := ⟨hp⟩
  have h1 : m.minFac ∣ n ^ m - 1 := (Nat.minFac_dvd m).trans h
  have h2 : ((n : ZMod m.minFac)) ^ m = 1 := by
    have h3 : ((n ^ m - 1 : ℕ) : ZMod m.minFac) = 0 := (ZMod.natCast_eq_zero_iff _ _).2 h1
    rw [Nat.cast_sub (Nat.one_le_pow _ _ hn)] at h3
    push_cast at h3
    exact sub_eq_zero.1 h3
  have h0 : (n : ZMod m.minFac) ≠ 0 := by
    intro h0
    rw [h0, zero_pow (by omega)] at h2
    exact zero_ne_one h2
  have h4 : (n : ZMod m.minFac) ^ (m.minFac - 1) = 1 := ZMod.pow_card_sub_one_eq_one h0
  have hcop : Nat.Coprime m (m.minFac - 1) := by
    rw [Nat.coprime_iff_gcd_eq_one]
    by_contra hne
    obtain ⟨r, hr, hrd⟩ := Nat.exists_prime_and_dvd hne
    have r1 : r ∣ m := hrd.trans (Nat.gcd_dvd_left _ _)
    have r2 : r ∣ m.minFac - 1 := hrd.trans (Nat.gcd_dvd_right _ _)
    have r3 : m.minFac ≤ r := Nat.minFac_le_of_dvd hr.two_le r1
    have r4 : r ≤ m.minFac - 1 := Nat.le_of_dvd (by have := hp.two_le; omega) r2
    have := hp.two_le
    omega
  have h5 : orderOf (n : ZMod m.minFac) ∣ Nat.gcd m (m.minFac - 1) :=
    Nat.dvd_gcd (orderOf_dvd_of_pow_eq_one h2) (orderOf_dvd_of_pow_eq_one h4)
  rw [Nat.Coprime.gcd_eq_one hcop, Nat.dvd_one, orderOf_eq_one_iff] at h5
  rw [← ZMod.natCast_eq_zero_iff, Nat.cast_sub hn, h5]
  simp

/-- The smallest prime factor of `n - 1` is the least admissible number. -/
theorem isLeast {n : ℕ} (hn : 3 ≤ n) : IsLeast {m | 1 < m ∧ m ∣ n ^ m - 1} (n - 1).minFac := by
  constructor
  · have hp : (n - 1).minFac.Prime := Nat.minFac_prime (by omega)
    refine ⟨hp.one_lt, (Nat.minFac_dvd _).trans ?_⟩
    simpa using Nat.sub_dvd_pow_sub_pow n 1 (n - 1).minFac
  · rintro m ⟨hm, hd⟩
    have h1 := minFac_dvd (by omega) hm hd
    have h2 : m.minFac.Prime := Nat.minFac_prime (by omega)
    exact (Nat.minFac_le_of_dvd h2.two_le h1).trans (Nat.minFac_le (by omega))

/-- Conjectures 1 and 2 of the entry, for every index `n ≥ 3` of the sequence: `a n` is a prime, and it is the smallest
prime factor of `n - 1`. -/
theorem conjecture : ∀ n : ℕ, 3 ≤ n → (a n).Prime ∧ a n = (n - 1).minFac := by
  intro n hn
  have h : a n = (n - 1).minFac := (isLeast hn).csInf_eq
  exact ⟨h ▸ Nat.minFac_prime (by omega), h⟩

/-- Small values of `a` itself (not only of the search above). -/
example : a 3 = 2 ∧ a 4 = 3 ∧ a 6 = 5 ∧ a 8 = 7 ∧ a 26 = 5 := by
  refine ⟨?_, ?_, ?_, ?_, ?_⟩ <;> rw [(conjecture _ (by norm_num)).2] <;> norm_num

end A092028

#print axioms A092028.conjecture
