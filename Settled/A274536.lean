/-
OEIS A274536: a(n) = 6 * sigma(n).
Conjecture (Omar E. Pol, Oct 02 2018), verbatim from the entry:
  "Conjecture: a(n) = sigma(5*n) = A283118(n) iff n is not a multiple of 5."
  (A283118(n) is sigma(5*n) by definition.)
Result: PROVED
Idea of the proof: Write n = 5^k * m with m not divisible by 5.  The sum of divisors is
multiplicative, so sigma(5n) = sigma(5^(k+1)) * sigma(m) and sigma(n) = sigma(5^k) * sigma(m).
Since sigma(5^(k+1)) = 1 + 5*sigma(5^k), the equation 6*sigma(n) = sigma(5n) says exactly that
sigma(5^k) = 1, that is k = 0, that is, n is not a multiple of 5.
-/
import Mathlib

open ArithmeticFunction

namespace A274536

/-- the sequence: six times the sum of the divisors of `n` -/
def a (n : ℕ) : ℕ := 6 * sigma 1 n

#guard (List.range 20).map (fun i => a (i + 1)) =
  [6,18,24,42,36,72,48,90,78,108,72,168,84,144,144,186,108,234,120,252]

lemma sigma_five_pow_succ (k : ℕ) : sigma 1 (5 ^ (k + 1)) = 1 + 5 * sigma 1 (5 ^ k) := by
  rw [sigma_one_apply_prime_pow (by norm_num), sigma_one_apply_prime_pow (by norm_num),
    Finset.sum_range_succ', Finset.mul_sum]
  simp [pow_succ, add_comm, mul_comm]

lemma sigma_five_pow_pos (k : ℕ) : 1 ≤ sigma 1 (5 ^ k) := by
  cases k with
  | zero => simp
  | succ k => rw [sigma_five_pow_succ]; omega

/-- the conjecture -/
theorem conjecture : ∀ n : ℕ, 1 ≤ n → (a n = sigma 1 (5 * n) ↔ ¬ 5 ∣ n) := by
  intro n hn
  obtain ⟨k, m, hm, rfl⟩ :=
    Nat.exists_eq_pow_mul_and_not_dvd (show n ≠ 0 by omega) 5 (by norm_num)
  have hcop : Nat.Coprime 5 m := (Nat.Prime.coprime_iff_not_dvd (by norm_num)).2 hm
  have e1 : sigma 1 (5 ^ k * m) = sigma 1 (5 ^ k) * sigma 1 m :=
    isMultiplicative_sigma.map_mul_of_coprime (hcop.pow_left k)
  have e2 : sigma 1 (5 * (5 ^ k * m)) = sigma 1 (5 ^ (k + 1)) * sigma 1 m := by
    rw [← mul_assoc, ← pow_succ']
    exact isMultiplicative_sigma.map_mul_of_coprime (hcop.pow_left _)
  have hm0 : m ≠ 0 := by rintro rfl; exact hm (dvd_zero 5)
  have hpos : 1 ≤ sigma 1 m := by
    rw [sigma_one_apply]
    exact le_trans (Nat.one_le_iff_ne_zero.2 hm0)
      (Finset.single_le_sum (f := fun d => d) (fun _ _ => Nat.zero_le _)
        (Nat.mem_divisors_self m hm0))
  unfold a
  rw [e1, e2, sigma_five_pow_succ]
  cases k with
  | zero =>
    simp only [pow_zero, one_mul]
    constructor
    · intro _; exact hm
    · intro _; simp
  | succ k =>
    have hd : 5 ∣ 5 ^ (k + 1) * m := Dvd.dvd.mul_right (dvd_pow_self 5 (by omega)) m
    constructor
    · intro h
      exfalso
      rw [sigma_five_pow_succ] at h
      have hk := sigma_five_pow_pos k
      generalize sigma 1 (5 ^ k) = s at *
      generalize sigma 1 m = t at *
      nlinarith
    · intro h; exact absurd hd h

end A274536

#print axioms A274536.conjecture
