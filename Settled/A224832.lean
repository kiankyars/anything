/-
OEIS A224832: Numbers k such that the sum of reciprocals of even divisors of k is an integer.
Conjecture (Michel Lagneau, Jul 21 2013), verbatim from the entry:
  "Conjecture: if a(n) is a non-twice even perfect numbers, the sum of reciprocals of even divisors equals 2."
(That is: every term which is not twice an even perfect number has reciprocal sum exactly 2.)
Result: DISPROVED
Idea of the proof: The even divisors of 2m are the numbers 2d with d | m, so the sum of their
reciprocals is sigma(m)/(2m). It is an integer exactly when m is multiply perfect with an even
abundancy sigma(m)/m, and it equals 2 only for the 4-perfect numbers m. A 6-perfect number m gives 3
instead. The number m = 154345556085770649600 = 2^15*3^5*5^2*7^2*11*13*17*19*31*43*257 satisfies
sigma(m) = 6m, so k = 2m = 308691112171541299200 is a term, it is not twice a perfect number,
and its sum of reciprocals of even divisors is 3, not 2.
-/
import Mathlib

namespace A224832

open Finset ArithmeticFunction

/-- the sum of the reciprocals of the even divisors of `k` -/
def s (k : ℕ) : ℚ := ∑ d ∈ k.divisors with 2 ∣ d, (1 / d : ℚ)

/-- the terms of the sequence: positive `k` for which the sum of the reciprocals of the even divisors
is an integer (as in the entry's program, `k` must have an even divisor, i.e. the sum is positive) -/
def IsTerm (k : ℕ) : Prop := 0 < s k ∧ ∃ z : ℤ, s k = z

/-- executable version of `IsTerm` -/
def isTermB (k : ℕ) : Bool := decide (0 < s k) && ((s k).den == 1)

-- agreement with the OEIS data: the first three terms are 12, 56, 992
#guard (List.range 1000).filter isTermB = [12, 56, 992]
#guard s 12 = 1 ∧ s 56 = 1 ∧ s 60480 = 2 ∧ s 65520 = 2

/-- the sum over the even divisors of `2m` in terms of sigma -/
lemma s_two_mul (m : ℕ) (hm : 0 < m) : s (2 * m) = (∑ d ∈ m.divisors, (d : ℚ)) / (2 * m) := by
  have h1 : (2 * m).divisors.filter (fun d => 2 ∣ d) = m.divisors.image (fun d => 2 * d) := by
    ext d
    simp only [mem_filter, Nat.mem_divisors, mem_image]
    constructor
    · rintro ⟨⟨h, h0⟩, ⟨e, rfl⟩⟩
      exact ⟨e, ⟨Nat.dvd_of_mul_dvd_mul_left (by norm_num) h, hm.ne'⟩, rfl⟩
    · rintro ⟨e, ⟨h, h0⟩, rfl⟩
      exact ⟨⟨Nat.mul_dvd_mul_left 2 h, by positivity⟩, dvd_mul_right _ _⟩
  unfold s
  rw [h1, sum_image (by intro a _ b _ h; simpa using h)]
  have h2 := Nat.sum_div_divisors m (fun d => (d : ℚ))
  rw [← h2, sum_div]
  refine sum_congr rfl fun d hd => ?_
  have hd' := Nat.mem_divisors.1 hd
  have hd0 : (d : ℚ) ≠ 0 := by
    have := Nat.pos_of_mem_divisors hd
    positivity
  have hm0 : (m : ℚ) ≠ 0 := by positivity
  rw [Nat.cast_div hd'.1 hd0]
  push_cast
  field_simp

/-- the 6-perfect number used as counterexample -/
def m : ℕ := 154345556085770649600

lemma sigma_m : ∑ d ∈ m.divisors, d = 6 * m := by
  have hm : m = 2 ^ 15 * (3 ^ 5 * (5 ^ 2 * (7 ^ 2 * (11 ^ 1 * (13 ^ 1 * (17 ^ 1 * (19 ^ 1 *
      (31 ^ 1 * (43 ^ 1 * 257 ^ 1))))))))) := by norm_num [m]
  rw [← sigma_one_apply, hm]
  repeat rw [isMultiplicative_sigma.map_mul_of_coprime (by norm_num)]
  rw [sigma_one_apply_prime_pow (by norm_num), sigma_one_apply_prime_pow (by norm_num),
    sigma_one_apply_prime_pow (by norm_num), sigma_one_apply_prime_pow (by norm_num),
    sigma_one_apply_prime_pow (by norm_num), sigma_one_apply_prime_pow (by norm_num),
    sigma_one_apply_prime_pow (by norm_num), sigma_one_apply_prime_pow (by norm_num),
    sigma_one_apply_prime_pow (by norm_num), sigma_one_apply_prime_pow (by norm_num),
    sigma_one_apply_prime_pow (by norm_num)]
  norm_num [sum_range_succ]

lemma s_of_sigma (n c : ℕ) (hn : 0 < n) (h : ∑ d ∈ n.divisors, d = c * n) :
    s (2 * n) = c / 2 := by
  have h' : (∑ d ∈ n.divisors, (d : ℚ)) = c * n := by
    have h2 := congrArg (Nat.cast : ℕ → ℚ) h
    rw [Nat.cast_sum, Nat.cast_mul] at h2
    exact h2
  have hn0 : (n : ℚ) ≠ 0 := by positivity
  rw [s_two_mul n hn, h']
  field_simp

lemma s_two_m : s (2 * m) = 3 := by
  rw [s_of_sigma m 6 (by norm_num [m]) sigma_m]
  norm_num

/-- the negation of the conjecture: it is not true that every term which is not twice an even perfect
number has reciprocal sum 2 -/
theorem conjecture :
    ¬ ∀ k, IsTerm k → (¬ ∃ P, Nat.Perfect P ∧ Even P ∧ k = 2 * P) → s k = 2 := by
  intro H
  have h := H (2 * m) ⟨by rw [s_two_m]; norm_num, 3, by rw [s_two_m]; norm_num⟩ ?_
  · rw [s_two_m] at h
    norm_num at h
  · rintro ⟨P, hP, _, hk⟩
    have hPm : P = m := by omega
    subst hPm
    have := (Nat.perfect_iff_sum_divisors_eq_two_mul (by norm_num [m])).1 hP
    rw [sigma_m] at this
    norm_num [m] at this

/-- the explicit counterexample -/
theorem counterexample : IsTerm 308691112171541299200 ∧ s 308691112171541299200 = 3 := by
  have h : s 308691112171541299200 = 3 := s_two_m
  exact ⟨⟨by rw [h]; norm_num, 3, by rw [h]; norm_num⟩, h⟩

end A224832

#print axioms A224832.conjecture
