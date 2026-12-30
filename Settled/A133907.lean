/-
OEIS A133907: Least prime number p such that binomial(n+p, p) mod p = 1.
Conjecture (Thomas Ordowski, Jul 29 2018), verbatim from the entry:
  "Conjecture: a(n) is the smallest prime p such that Sum_{k=1..n} k^(p-1) == n (mod p). Thus a(n) >= A317358(n)."
Result: PROVED
Idea of the proof: Fix a prime p and let t = floor(n/p) be the number of multiples of p among 1, ..., n. By the theorem of
Lucas, binomial(n+p, p) is congruent to floor((n+p)/p) = t + 1 modulo p. By Fermat, k^(p-1) is 1 modulo p when p does
not divide k and 0 when it does, so the power sum is congruent to n - t. Both conditions therefore say the same thing,
namely that p divides t. The two sets of primes coincide, and so do their least elements (they exist, since every prime
p > n has t = 0).
-/
import Mathlib

namespace A133907

/-- The primes `p` with `binomial(n+p, p) mod p = 1`. -/
def S (n : ℕ) : Set ℕ := {p | p.Prime ∧ (n + p).choose p % p = 1}

/-- `a n` is the least prime `p` such that `binomial(n+p, p) mod p = 1`. -/
noncomputable def a (n : ℕ) : ℕ := sInf (S n)

/-- The primes `p` with `Sum_{k=1..n} k^(p-1) == n (mod p)`. -/
def T (n : ℕ) : Set ℕ := {p | p.Prime ∧ (∑ k ∈ Finset.Icc 1 n, k ^ (p - 1)) ≡ n [MOD p]}

-- agreement with the OEIS data: direct search with the definition, n = 1, 2, ..., 94
#guard (List.range 94).map (fun i => ((List.range 120).find? (fun p => decide p.Prime && (i + 1 + p).choose p % p == 1)).getD 0) =
  [2,3,5,2,2,7,11,2,2,3,3,2,2,17,17,2,2,3,3,2,2,23,29,2,2,5,3,2,2,31,37,
   2,2,37,37,2,2,3,41,2,2,43,47,2,2,3,3,2,2,5,5,2,2,3,3,2,2,59,61,2,2,
   67,3,2,2,67,71,2,2,71,73,2,2,3,5,2,2,5,5,2,2,3,3,2,2,89,89,2,2,3,3,2,2,97]

/-- Lucas: the binomial coefficient condition says that `p` divides `floor(n/p)`. -/
lemma mem_S_iff {n p : ℕ} (hp : p.Prime) : (n + p).choose p % p = 1 ↔ p ∣ n / p := by
  have : Fact p.Prime := ⟨hp⟩
  have h := @Choose.choose_modEq_choose_mod_mul_choose_div_nat (n + p) p p _
  have h1 : p / p = 1 := Nat.div_self hp.pos
  have h2 : (n + p) / p = n / p + 1 := Nat.add_div_right n hp.pos
  rw [Nat.mod_self, h1, h2, Nat.choose_zero_right, Nat.choose_one_right, one_mul] at h
  unfold Nat.ModEq at h
  rw [h]
  have h3 : 1 % p = 1 := Nat.mod_eq_of_lt hp.one_lt
  constructor
  · intro h4
    have h5 : 0 + 1 ≡ n / p + 1 [MOD p] := by unfold Nat.ModEq; rw [h4]; simpa using h3
    have h6 := Nat.ModEq.add_right_cancel' 1 h5
    exact (Nat.modEq_zero_iff_dvd).1 h6.symm
  · rintro ⟨c, hc⟩
    rw [hc, Nat.mul_add_mod, h3]

/-- Fermat: the power sum is `n - floor(n/p)` modulo `p`. -/
lemma power_sum {p : ℕ} (hp : p.Prime) (n : ℕ) :
    ((∑ k ∈ Finset.Icc 1 n, k ^ (p - 1) : ℕ) : ZMod p) = (n : ZMod p) - ((n / p : ℕ) : ZMod p) := by
  have : Fact p.Prime := ⟨hp⟩
  induction n with
  | zero => simp
  | succ n ih =>
    rw [Finset.sum_Icc_succ_top (by omega), Nat.cast_add, ih, Nat.succ_div]
    by_cases h : p ∣ n + 1
    · have h0 : ((n + 1 : ℕ) : ZMod p) = 0 := (ZMod.natCast_eq_zero_iff _ _).2 h
      have hz : p - 1 ≠ 0 := by have := hp.two_le; omega
      rw [if_pos h, Nat.cast_pow, h0, zero_pow hz]
      push_cast at h0 ⊢
      linear_combination h0
    · have h0 : ((n + 1 : ℕ) : ZMod p) ≠ 0 := fun h0 => h ((ZMod.natCast_eq_zero_iff _ _).1 h0)
      rw [if_neg h, Nat.cast_pow, ZMod.pow_card_sub_one_eq_one h0]
      push_cast
      ring

lemma mem_T_iff {n p : ℕ} (hp : p.Prime) :
    (∑ k ∈ Finset.Icc 1 n, k ^ (p - 1)) ≡ n [MOD p] ↔ p ∣ n / p := by
  rw [← ZMod.natCast_eq_natCast_iff, power_sum hp, ← ZMod.natCast_eq_zero_iff (n / p) p]
  constructor
  · intro h
    linear_combination -h
  · intro h
    rw [h, sub_zero]

/-- The two conditions single out the same primes. -/
theorem sets_equal (n : ℕ) : S n = T n := by
  ext p
  constructor
  · rintro ⟨hp, h⟩
    exact ⟨hp, (mem_T_iff hp).2 ((mem_S_iff hp).1 h)⟩
  · rintro ⟨hp, h⟩
    exact ⟨hp, (mem_S_iff hp).2 ((mem_T_iff hp).1 h)⟩

/-- There is such a prime for every `n`, so that "least" makes sense. -/
theorem nonempty (n : ℕ) : (S n).Nonempty := by
  obtain ⟨p, hpn, hp⟩ := Nat.exists_infinite_primes (n + 1)
  refine ⟨p, hp, (mem_S_iff hp).2 ?_⟩
  rw [Nat.div_eq_of_lt (by omega)]
  exact dvd_zero p

/-- The conjecture: `a n` is the smallest prime `p` with `Sum_{k=1..n} k^(p-1) == n (mod p)`. -/
theorem conjecture : ∀ n : ℕ, IsLeast {p | p.Prime ∧ (∑ k ∈ Finset.Icc 1 n, k ^ (p - 1)) ≡ n [MOD p]} (a n) := by
  intro n
  change IsLeast (T n) (a n)
  rw [← sets_equal n]
  exact ⟨Nat.sInf_mem (nonempty n), fun p hp => Nat.sInf_le hp⟩

end A133907

#print axioms A133907.conjecture
