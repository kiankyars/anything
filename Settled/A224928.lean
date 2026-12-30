/-
OEIS A224928: Numbers of pairs {x, y} such that x <= y and triangular(x) + triangular(y) = 2^n.
Conjecture (Alex Ratushnyak, May 08 2013; author of the entry), verbatim from the entry:
  "Conjectures: 1. a(n) = 0 for odd n > 1."
Result: PROVED   (this is the first of the two conjectures listed in the entry; the second one, "a(n) is even for even
n > 14", is NOT treated here: it would imply that there is no Fermat prime above 65537)
Idea of the proof: If triangular(x) + triangular(y) = 2^n then (x+y+1)^2 + (y-x)^2 = 2^m + 1 with m = n + 2, an odd
number that is at least 5. A sum of two squares contains every prime p = 3 (mod 4) to an even power, so it is enough to
find such a prime with an odd exponent in 2^m + 1. Let q be the largest prime factor of m. If q >= 5, the number
N = (2^q+1)/3 is 3 modulo 4 and not divisible by 3, so some prime p = 3 (mod 4) has odd exponent in N. The order of 2
modulo p is 2q, hence p > 2q, so p does not divide m, and the "lifting the exponent" lemma says that p has the same exponent
in 2^m + 1 as in 2^q + 1. If q = 3, then 9 divides m, 2^9 + 1 = 27 * 19, and p = 19 does the job in the same way.
-/
import Mathlib

namespace A224928

/-- Triangular numbers. -/
def tri (x : ℕ) : ℕ := x * (x + 1) / 2

/-- `a n` is the number of pairs `x ≤ y` of nonnegative integers with `tri x + tri y = 2^n`. -/
noncomputable def a (n : ℕ) : ℕ := Set.ncard {p : ℕ × ℕ | p.1 ≤ p.2 ∧ tri p.1 + tri p.2 = 2 ^ n}

-- agreement with the OEIS data: direct count, n = 0, ..., 8 (a solution has x, y ≤ 2^n)
#guard (List.range 9).map (fun n => ((List.range (2 ^ n + 1)).map (fun y =>
    ((List.range (y + 1)).filter (fun x => tri x + tri y == 2 ^ n)).length)).sum) = [1,1,1,0,2,0,1,0,3]

lemma two_mul_tri (x : ℕ) : 2 * tri x = x * (x + 1) :=
  Nat.mul_div_cancel' (Nat.even_mul_succ_self x).two_dvd

/-- Two triangular numbers with sum `2^n` give two squares with sum `2^(n+2) + 1`. -/
lemma to_squares {x y n : ℕ} (h : tri x + tri y = 2 ^ n) : ∃ u v : ℕ, 2 ^ (n + 2) + 1 = u ^ 2 + v ^ 2 := by
  wlog hxy : x ≤ y generalizing x y
  · exact this (by rw [add_comm]; exact h) (by omega)
  obtain ⟨d, rfl⟩ := Nat.exists_eq_add_of_le hxy
  refine ⟨x + (x + d) + 1, d, ?_⟩
  have h1 := two_mul_tri x
  have h2 := two_mul_tri (x + d)
  rw [pow_add, ← h]
  nlinarith

/-- Lifting the exponent: if `2^q ≡ -1` modulo `p`, and `t` is odd and prime to `p`, then `p` occurs in `2^(q t) + 1`
exactly as often as in `2^q + 1`. -/
lemma lift {p q t : ℕ} (hp : p.Prime) (hodd : Odd p) (hd : p ∣ 2 ^ q + 1) (ht : Odd t) (hpt : ¬ p ∣ t) :
    multiplicity p (2 ^ (q * t) + 1) = multiplicity p (2 ^ q + 1) := by
  have h2 : ¬ p ∣ 2 ^ q := by
    intro h
    have := (Nat.dvd_add_right h).1 hd
    exact hp.one_lt.ne' (Nat.dvd_one.1 this)
  have h := Nat.emultiplicity_pow_add_pow hp hodd (x := 2 ^ q) (y := 1) hd h2 ht
  rw [one_pow, ← pow_mul, emultiplicity_eq_zero.2 hpt, add_zero] at h
  exact multiplicity_eq_of_emultiplicity_eq h

/-- A sum of two squares is not 3 modulo 4; so a number that is 3 modulo 4 has a prime factor `p ≡ 3 (mod 4)` with odd
exponent. -/
lemma exists_bad_prime {N : ℕ} (hN : N % 4 = 3) :
    ∃ p, p.Prime ∧ p % 4 = 3 ∧ p ∣ N ∧ ¬ Even (multiplicity p N) := by
  by_contra hcon
  push Not at hcon
  have h : ∃ x y : ℕ, N = x ^ 2 + y ^ 2 := by
    rw [Nat.eq_sq_add_sq_iff]
    intro q hq hq4
    rw [Nat.padicValNat_def]
    exact hcon q (Nat.prime_of_mem_primeFactors hq) hq4 (Nat.dvd_of_mem_primeFactors hq)
  obtain ⟨x, y, hxy⟩ := h
  have hx : x ^ 2 % 4 = 0 ∨ x ^ 2 % 4 = 1 := by
    have : x % 4 < 4 := Nat.mod_lt _ (by norm_num)
    rw [Nat.pow_mod]
    interval_cases x % 4 <;> simp
  have hy : y ^ 2 % 4 = 0 ∨ y ^ 2 % 4 = 1 := by
    have : y % 4 < 4 := Nat.mod_lt _ (by norm_num)
    rw [Nat.pow_mod]
    interval_cases y % 4 <;> simp
  omega

/-- For a prime `q ≥ 5`, `2^q + 1 = 3 N` with `N ≡ 3 (mod 4)` and `3 ∤ N`. -/
lemma quotient {q : ℕ} (hq : q.Prime) (h5 : 5 ≤ q) : ∃ N, 2 ^ q + 1 = 3 * N ∧ N % 4 = 3 ∧ N % 3 ≠ 0 := by
  have h2 : q % 2 = 1 := by
    rcases hq.eq_two_or_odd with h | h
    · omega
    · exact h
  have h3 : q % 3 ≠ 0 := by
    intro h
    have := (Nat.prime_dvd_prime_iff_eq Nat.prime_three hq).1 (Nat.dvd_of_mod_eq_zero h)
    omega
  have h6 : q % 6 = 1 ∨ q % 6 = 5 := by omega
  have hform : ∃ s, 2 ^ q + 1 = 72 * s + 33 ∨ 2 ^ q + 1 = 72 * s + 57 := by
    -- powers of two modulo 72 for exponents `6 j + 5` and `6 j + 7`
    have key : ∀ j : ℕ, 2 ^ (6 * j + 5) % 72 = 32 ∧ 2 ^ (6 * j + 7) % 72 = 56 := by
      intro j
      induction j with
      | zero => norm_num
      | succ j ih =>
        have e1 : 2 ^ (6 * (j + 1) + 5) = 64 * 2 ^ (6 * j + 5) := by
          rw [show 6 * (j + 1) + 5 = 6 + (6 * j + 5) by ring, pow_add]; norm_num
        have e2 : 2 ^ (6 * (j + 1) + 7) = 64 * 2 ^ (6 * j + 7) := by
          rw [show 6 * (j + 1) + 7 = 6 + (6 * j + 7) by ring, pow_add]; norm_num
        rw [e1, e2]
        omega
    rcases h6 with h | h
    · obtain ⟨j, hj⟩ : ∃ j, q = 6 * j + 7 := ⟨(q - 7) / 6, by omega⟩
      have := (key j).2
      rw [← hj] at this
      exact ⟨2 ^ q / 72, Or.inr (by omega)⟩
    · obtain ⟨j, hj⟩ : ∃ j, q = 6 * j + 5 := ⟨(q - 5) / 6, by omega⟩
      have := (key j).1
      rw [← hj] at this
      exact ⟨2 ^ q / 72, Or.inl (by omega)⟩
  obtain ⟨s, hs | hs⟩ := hform
  · exact ⟨24 * s + 11, by omega, by omega, by omega⟩
  · exact ⟨24 * s + 19, by omega, by omega, by omega⟩

/-- A prime `p ≠ 3` dividing `2^q + 1`, `q` prime, is larger than `q`. -/
lemma large {p q : ℕ} (hp : p.Prime) (hp3 : p ≠ 3) (hq : q.Prime) (hd : p ∣ 2 ^ q + 1) (hpo : Odd p) : q < p := by
  have : Fact p.Prime := ⟨hp⟩
  have h1 : (2 : ZMod p) ^ q = -1 := by
    have h := (ZMod.natCast_eq_zero_iff (2 ^ q + 1) p).2 hd
    push_cast at h
    exact eq_neg_of_add_eq_zero_left h
  have h20 : (2 : ZMod p) ≠ 0 := by
    intro h
    rw [h, zero_pow hq.ne_zero] at h1
    have : (1 : ZMod p) = 0 := by
      have := neg_eq_zero.1 h1.symm
      exact this
    exact one_ne_zero this
  have h4 : ((2 : ZMod p) ^ 2) ^ q = 1 := by rw [← pow_mul, mul_comm, pow_mul, h1]; ring
  have : Fact q.Prime := ⟨hq⟩
  have h5 : orderOf ((2 : ZMod p) ^ 2) = q := by
    refine orderOf_eq_prime h4 ?_
    intro h
    have h6 : ((3 : ℕ) : ZMod p) = 0 := by
      push_cast
      linear_combination h
    have h7 := (ZMod.natCast_eq_zero_iff 3 p).1 h6
    exact hp3 ((Nat.prime_dvd_prime_iff_eq hp Nat.prime_three).1 h7)
  have h8 : orderOf ((2 : ZMod p) ^ 2) ∣ p - 1 :=
    orderOf_dvd_of_pow_eq_one (ZMod.pow_card_sub_one_eq_one (pow_ne_zero _ h20))
  rw [h5] at h8
  have := Nat.le_of_dvd (by have := hp.two_le; omega) h8
  have := hp.two_le
  omega

/-- `2^m + 1` is not a sum of two squares when `m ≥ 5` is odd. -/
theorem not_sum_two_squares {m : ℕ} (hm : Odd m) (h5 : 5 ≤ m) : ¬ ∃ u v : ℕ, 2 ^ m + 1 = u ^ 2 + v ^ 2 := by
  intro hsq
  rw [Nat.eq_sq_add_sq_iff] at hsq
  simp only [Nat.padicValNat_def] at hsq
  -- it suffices to exhibit a bad prime
  have bad : ∀ p q t : ℕ, m = q * t → p.Prime → p % 4 = 3 → p ∣ 2 ^ q + 1 → ¬ p ∣ t →
      ¬ Even (multiplicity p (2 ^ q + 1)) → False := by
    intro p q t hmt hp hp4 hd hpt hodd
    have hto : Odd t := Odd.of_dvd_nat hm ⟨q, by rw [hmt]; ring⟩
    have hpo : Odd p := Nat.odd_iff.2 (by omega)
    have hl := lift hp hpo hd hto hpt
    have hdm : p ∣ 2 ^ m + 1 := by
      rw [hmt, pow_mul]
      exact hd.trans (by simpa using Odd.nat_add_dvd_pow_add_pow (2 ^ q) 1 hto)
    have := hsq p (Nat.mem_primeFactors.2 ⟨hp, hdm, by positivity⟩) hp4
    rw [hmt, hl] at this
    exact hodd this
  obtain ⟨q, hqm, hmax⟩ := Finset.exists_max_image m.primeFactors id
    (Nat.nonempty_primeFactors.2 (by omega))
  have hq : q.Prime := Nat.prime_of_mem_primeFactors hqm
  have hqd : q ∣ m := Nat.dvd_of_mem_primeFactors hqm
  have hle : ∀ r, r.Prime → r ∣ m → r ≤ q := fun r hr hrd =>
    hmax r (Nat.mem_primeFactors.2 ⟨hr, hrd, by omega⟩)
  have hqo : Odd q := Odd.of_dvd_nat hm hqd
  obtain ⟨t, ht⟩ := hqd
  by_cases hq5 : 5 ≤ q
  · obtain ⟨N, hN, hN4, hN3⟩ := quotient hq hq5
    obtain ⟨p, hp, hp4, hpN, hodd⟩ := exists_bad_prime hN4
    have hp3 : p ≠ 3 := by
      rintro rfl
      exact hN3 (Nat.mod_eq_zero_of_dvd hpN)
    have hd : p ∣ 2 ^ q + 1 := by rw [hN]; exact Dvd.dvd.mul_left hpN 3
    have hlt := large hp hp3 hq hd (Nat.odd_iff.2 (by omega))
    refine bad p q t ht hp hp4 hd ?_ ?_
    · intro hpt
      have := hle p hp (ht ▸ Dvd.dvd.mul_left hpt q)
      omega
    · have : Fact p.Prime := ⟨hp⟩
      have hN0 : N ≠ 0 := by rintro rfl; simp at hN4
      rw [hN, Nat.multiplicity_mul (by norm_num) hN0]
      have h3 : multiplicity p 3 = 0 := by
        apply multiplicity_eq_zero_of_not_dvd
        intro h
        exact hp3 ((Nat.prime_dvd_prime_iff_eq hp Nat.prime_three).1 h)
      rwa [h3, zero_add]
  · have hq3 : q = 3 := by
      have := hq.two_le
      have h2 := Nat.odd_iff.1 hqo
      omega
    subst hq3
    have ht1 : t ≠ 1 := by rintro rfl; omega
    have hr := Nat.minFac_prime ht1
    have hrm : t.minFac ∣ m := (Nat.minFac_dvd t).trans ⟨3, by rw [ht]; ring⟩
    have hr3 : t.minFac = 3 := by
      have h1 := hle _ hr hrm
      have h2 := hr.two_le
      have h3 := Nat.odd_iff.1 (Odd.of_dvd_nat hm hrm)
      omega
    obtain ⟨s, hs⟩ : 3 ∣ t := hr3 ▸ Nat.minFac_dvd t
    refine bad 19 9 s (by rw [ht, hs]; ring) (by norm_num) (by norm_num) (by norm_num) ?_ ?_
    · intro h19
      have := hle 19 (by norm_num) (h19.trans ⟨9, by rw [ht, hs]; ring⟩)
      omega
    · have : Fact (Nat.Prime 19) := ⟨by norm_num⟩
      have h1 : multiplicity 19 (2 ^ 9 + 1) = 1 := by
        rw [show 2 ^ 9 + 1 = 19 * 27 by norm_num, Nat.multiplicity_mul (by norm_num) (by norm_num),
          Nat.multiplicity_self (by norm_num), multiplicity_eq_zero_of_not_dvd (by norm_num)]
      rw [h1]
      decide

/-- No sum of two triangular numbers is `2^n` with `n > 1` odd. -/
theorem no_pairs : ∀ n : ℕ, Odd n → 1 < n → ∀ x y : ℕ, tri x + tri y ≠ 2 ^ n := by
  intro n hn h1 x y h
  obtain ⟨c, hc⟩ := hn
  exact not_sum_two_squares (m := n + 2) ⟨c + 1, by omega⟩ (by omega) (to_squares h)

/-- The conjecture: `a n = 0` for odd `n > 1`. -/
theorem conjecture : ∀ n : ℕ, Odd n → 1 < n → a n = 0 := by
  intro n hn h1
  have : {p : ℕ × ℕ | p.1 ≤ p.2 ∧ tri p.1 + tri p.2 = 2 ^ n} = ∅ := by
    ext p
    simp only [Set.mem_setOf_eq, Set.mem_empty_iff_false, iff_false, not_and]
    exact fun _ h => no_pairs n hn h1 _ _ h
  unfold a
  rw [this, Set.ncard_empty]

end A224928

#print axioms A224928.conjecture
