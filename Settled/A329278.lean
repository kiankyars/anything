/-
OEIS A329278: Irregular table read by rows. The n-th row is the permutation of {0, 1, 2, ..., 2^n-1} given by
T(n,k) = k(k+1)/2 (mod 2^n).
Conjecture (Peter Kagey, Nov 11 2019), verbatim from the entry:
  "Conjecture: for n > 0, the n-th row has 2^(n-1)-1 descents."
Result: PROVED
Idea of the proof: Going from T(n,k) to T(n,k+1) one adds k+1 < 2^n and reduces modulo 2^n. So either nothing is
subtracted and the entry goes up, or 2^n is subtracted exactly once and the entry goes down. Hence the number of
descents among the first m steps is the number of times 2^n has been subtracted, i.e. the quotient of m(m+1)/2 by 2^n.
For the whole row m = 2^n - 1, and the quotient is (2^n - 1)/2 rounded down, which is 2^(n-1) - 1.
-/
import Mathlib

namespace A329278

/-- `T(n,k) = k(k+1)/2 mod 2^n`, the entry in column `k` (`0 ≤ k < 2^n`) of row `n`. -/
def T (n k : ℕ) : ℕ := k * (k + 1) / 2 % 2 ^ n

/-- Row `n` of the table. -/
def row (n : ℕ) : List ℕ := (List.range (2 ^ n)).map (T n)

#guard row 0 = [0]
#guard row 1 = [0, 1]
#guard row 2 = [0, 1, 3, 2]
#guard row 3 = [0, 1, 3, 6, 2, 7, 5, 4]
#guard row 4 = [0, 1, 3, 6, 10, 15, 5, 12, 4, 13, 7, 2, 14, 11, 9, 8]

/-- The number of descents of row `n`: positions `k` such that `k` and `k+1` are both columns of the row and
the entry in column `k` is larger than the entry in column `k+1`. -/
def descents (n : ℕ) : ℕ := ((Finset.range (2 ^ n - 1)).filter fun k => T n (k + 1) < T n k).card

#guard (List.range 7).map descents = [0, 0, 1, 3, 7, 15, 31]

theorem tri_succ (k : ℕ) : (k + 1) * (k + 1 + 1) / 2 = k * (k + 1) / 2 + (k + 1) := by
  have h : (k + 1) * (k + 1 + 1) = k * (k + 1) + 2 * (k + 1) := by ring
  rw [h, Nat.add_mul_div_left _ _ (by norm_num)]

/-- Counting descents is the same as counting subtractions of `2^n`. -/
theorem count (n m : ℕ) (hm : m < 2 ^ n) :
    ((Finset.range m).filter fun k => T n (k + 1) < T n k).card = m * (m + 1) / 2 / 2 ^ n := by
  induction m with
  | zero => simp
  | succ m ih =>
    rw [Finset.range_add_one, Finset.filter_insert]
    have ih := ih (by omega)
    have hN : 0 < 2 ^ n := by positivity
    have hT : T n (m + 1) = (m * (m + 1) / 2 + (m + 1)) % 2 ^ n := by unfold T; rw [tri_succ]
    have hT0 : T n m = (m * (m + 1) / 2) % 2 ^ n := rfl
    rw [tri_succ, hT, hT0]
    generalize m * (m + 1) / 2 = t at ih ⊢
    generalize 2 ^ n = N at hm hN ih ⊢
    have h1 : t = N * (t / N) + t % N := (Nat.div_add_mod t N).symm
    have h2 : t % N < N := Nat.mod_lt _ hN
    generalize t / N = q at h1 ih
    generalize t % N = r at h1 h2
    rcases Nat.lt_or_ge (r + (m + 1)) N with h | h
    · have e1 : (t + (m + 1)) % N = r + (m + 1) := by
        rw [h1, add_assoc, Nat.mul_add_mod, Nat.mod_eq_of_lt h]
      have e2 : (t + (m + 1)) / N = q := by
        rw [h1, add_assoc, Nat.mul_add_div hN, Nat.div_eq_of_lt h, add_zero]
      rw [e1, e2, ite_eq_right (by omega), ih]
    · obtain ⟨u, hu⟩ := Nat.exists_eq_add_of_le h
      have hu' : u < N := by omega
      have e0 : t + (m + 1) = N * (q + 1) + u := by rw [mul_add, mul_one]; omega
      have e1 : (t + (m + 1)) % N = u := by
        rw [e0, Nat.mul_add_mod, Nat.mod_eq_of_lt hu']
      have e2 : (t + (m + 1)) / N = q + 1 := by
        rw [e0, Nat.mul_add_div hN, Nat.div_eq_of_lt hu', add_zero]
      rw [e1, e2, ite_eq_left (by omega), Finset.card_insert_of_notMem (by simp), ih]

/-- the conjecture -/
theorem conjecture : ∀ n : ℕ, 0 < n → descents n = 2 ^ (n - 1) - 1 := by
  intro n hn
  obtain ⟨k, rfl⟩ : ∃ k, n = k + 1 := ⟨n - 1, by omega⟩
  have hN : 0 < 2 ^ (k + 1) := by positivity
  unfold descents
  rw [count (k + 1) _ (by omega)]
  have h2 : 2 ^ (k + 1) = 2 * 2 ^ k := by ring
  have hk : 0 < 2 ^ k := by positivity
  simp only [Nat.add_sub_cancel]
  rw [h2]
  obtain ⟨j, hj⟩ : ∃ j, 2 ^ k = j + 1 := ⟨2 ^ k - 1, by omega⟩
  rw [hj]
  have e : (2 * (j + 1) - 1) * (2 * (j + 1) - 1 + 1) / 2 = (2 * (j + 1)) * j + (j + 1) := by
    have : 2 * (j + 1) - 1 = 2 * j + 1 := by omega
    rw [this]
    have : (2 * j + 1) * (2 * j + 1 + 1) = 2 * ((2 * (j + 1)) * j + (j + 1)) := by ring
    rw [this, Nat.mul_div_cancel_left _ (by norm_num)]
  rw [e, Nat.mul_add_div (by omega), Nat.div_eq_of_lt (by omega)]
  omega

end A329278

#print axioms A329278.conjecture
