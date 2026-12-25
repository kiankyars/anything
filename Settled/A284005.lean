/-
OEIS A284005: a(0) = 1, and for n > 1, a(n) = (1 + A000120(n))*a(floor(n/2)); also a(n) = A000005(A283477(n)).
Conjecture (Mikhail Kurkov, Apr 24 2023), verbatim from the entry:
  "Conjecture: a(2^m*(2n+1)) = Sum_{k=0..m+1} binomial(m+1, k)*a(2^k*n) for m >= 0, n >= 0 with a(0) = 1."
Result: PROVED
Idea of the proof: Let w be the number of ones in the binary expansion of n. Appending a zero to the
binary expansion keeps w, so the recurrence gives a(2^k*n) = (1+w)^k * a(n). Appending a one gives
a(2n+1) = (2+w)*a(n), and then m zeros give a(2^m*(2n+1)) = (2+w)^(m+1) * a(n).
The conjectured formula is therefore the binomial theorem for (1 + (1+w))^(m+1), times a(n).
-/
import Mathlib

namespace A284005

/-- A000120: the number of ones in the binary expansion of `n`. -/
def wt (n : ℕ) : ℕ := (Nat.digits 2 n).count 1

/-- The sequence: `a 0 = 1` and `a n = (1 + A000120 n) * a (n / 2)` for `n ≥ 1`. -/
def a : ℕ → ℕ
  | 0 => 1
  | n + 1 => (1 + wt (n + 1)) * a ((n + 1) / 2)
decreasing_by omega

-- agreement with the OEIS data (offset 0)
#guard (List.range 61).map a = [1,2,4,6,8,12,18,24,16,24,36,48,54,72,96,120,32,48,72,96,108,144,192,
  240,162,216,288,360,384,480,600,720,64,96,144,192,216,288,384,480,
  324,432,576,720,768,960,1200,1440,486,648,864,1080,1152,1440,1800,2160,1536,1920,2400,2880,3000]

theorem a_zero : a 0 = 1 := by rw [a]

theorem a_pos_eq (n : ℕ) (hn : 0 < n) : a n = (1 + wt n) * a (n / 2) := by
  obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 := ⟨n - 1, by omega⟩
  rw [a]

theorem wt_zero : wt 0 = 0 := by simp [wt]

theorem wt_two_mul (n : ℕ) : wt (2 * n) = wt n := by
  rcases Nat.eq_zero_or_pos n with rfl | hn
  · simp
  · unfold wt
    rw [Nat.digits_def' (by norm_num) (by omega : 0 < 2 * n)]
    simp

theorem wt_two_mul_add_one (n : ℕ) : wt (2 * n + 1) = wt n + 1 := by
  unfold wt
  rw [Nat.digits_def' (by norm_num) (by omega : 0 < 2 * n + 1)]
  have h1 : (2 * n + 1) % 2 = 1 := by omega
  have h2 : (2 * n + 1) / 2 = n := by omega
  rw [h1, h2]
  simp

theorem a_two_mul (n : ℕ) : a (2 * n) = (1 + wt n) * a n := by
  rcases Nat.eq_zero_or_pos n with rfl | hn
  · simp [a_zero, wt_zero]
  · rw [a_pos_eq _ (by omega : 0 < 2 * n), wt_two_mul]
    congr 2
    omega

theorem a_two_mul_add_one (n : ℕ) : a (2 * n + 1) = (2 + wt n) * a n := by
  rw [a_pos_eq _ (by omega : 0 < 2 * n + 1), wt_two_mul_add_one]
  have h2 : (2 * n + 1) / 2 = n := by omega
  rw [h2]
  ring

theorem wt_pow_mul (k n : ℕ) : wt (2 ^ k * n) = wt n := by
  induction k with
  | zero => simp
  | succ k ih => rw [pow_succ', mul_assoc, wt_two_mul, ih]

theorem a_pow_mul (k n : ℕ) : a (2 ^ k * n) = (1 + wt n) ^ k * a n := by
  induction k with
  | zero => simp
  | succ k ih => rw [pow_succ', mul_assoc, a_two_mul, wt_pow_mul, ih, pow_succ', mul_assoc]

/-- The conjecture of Mikhail Kurkov (Apr 24 2023). -/
theorem conjecture (m n : ℕ) :
    a (2 ^ m * (2 * n + 1)) =
      ∑ k ∈ Finset.range (m + 2), (m + 1).choose k * a (2 ^ k * n) := by
  rw [a_pow_mul, a_two_mul_add_one, wt_two_mul_add_one]
  have h : ∑ k ∈ Finset.range (m + 2), (m + 1).choose k * a (2 ^ k * n)
      = ((1 + wt n) + 1) ^ (m + 1) * a n := by
    rw [add_pow, Finset.sum_mul]
    apply Finset.sum_congr rfl
    intro k _
    rw [a_pow_mul]
    simp only [Nat.cast_id, one_pow, mul_one]
    ring
  rw [h]
  ring

end A284005

#print axioms A284005.conjecture
