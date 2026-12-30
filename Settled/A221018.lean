/-
OEIS A221018: Number k such that Fibonacci(k) is divisible by k, k + 1 and k - 1.
Conjecture (Chai Wah Wu, Aug 06 2026), verbatim from the entry:
  "a(n) % 10 == 0, 2, or 8 (conjectured)."
Result: PROVED
Idea of the proof: From gcd(F(m), F(k)) = F(gcd(m, k)) one gets: 5 | F(k) forces 5 | k, and
4 | F(k) forces 6 | k (because F(6) = 8 while F(1), F(2), F(3) are not divisible by 4).
If k were odd, one of the two consecutive even numbers k - 1, k + 1 would be divisible by 4,
so 4 | F(k), so 6 | k, a contradiction; hence k is even. If k ended in 4 then 5 | k + 1 | F(k),
and if k ended in 6 then 5 | k - 1 | F(k); both give 5 | k, a contradiction.
So the last digit of k is 0, 2 or 8.
-/
import Mathlib

namespace A221018

/-- `k` belongs to the sequence: Fibonacci(k) is divisible by `k`, `k + 1` and `k - 1`.
(For `k = 0` the truncated `k - 1 = 0` divides `F(0) = 0`, just as `-1` does, so the statement
below, which is proved for every natural number `k`, loses nothing by using natural numbers.) -/
def IsTerm (k : ℕ) : Prop :=
  k ∣ Nat.fib k ∧ (k + 1) ∣ Nat.fib k ∧ (k - 1) ∣ Nat.fib k

instance (k : ℕ) : Decidable (IsTerm k) := by unfold IsTerm; infer_instance

-- agreement with the OEIS data (the entry starts at k ≥ 2)
#guard ((List.range 2700).filter (fun k => 2 ≤ k ∧ IsTerm k)) = [108, 2688]
#guard [3528, 4968, 6480, 15288, 18048, 20808, 21000].all (fun k => decide (IsTerm k))

lemma five_dvd {k : ℕ} (h : 5 ∣ Nat.fib k) : 5 ∣ k := by
  have h1 : Nat.fib (Nat.gcd 5 k) = Nat.gcd (Nat.fib 5) (Nat.fib k) := Nat.fib_gcd 5 k
  have h5 : Nat.fib 5 = 5 := by decide
  rw [h5, Nat.gcd_eq_left h] at h1
  rcases (Nat.dvd_prime (by norm_num : Nat.Prime 5)).1 (Nat.gcd_dvd_left 5 k) with h2 | h2
  · rw [h2] at h1
    simp at h1
  · rw [← h2]
    exact Nat.gcd_dvd_right 5 k

lemma six_dvd {k : ℕ} (h : 4 ∣ Nat.fib k) : 6 ∣ k := by
  have h1 : Nat.fib (Nat.gcd 6 k) = Nat.gcd (Nat.fib 6) (Nat.fib k) := Nat.fib_gcd 6 k
  have h6 : Nat.fib 6 = 8 := by decide
  have h4 : 4 ∣ Nat.fib (Nat.gcd 6 k) := by
    rw [h1, h6]
    exact Nat.dvd_gcd (by norm_num) h
  have hd : Nat.gcd 6 k ∣ 6 := Nat.gcd_dvd_left 6 k
  have hle : Nat.gcd 6 k ≤ 6 := Nat.le_of_dvd (by norm_num) hd
  have hr : Nat.gcd 6 k ∣ k := Nat.gcd_dvd_right 6 k
  generalize Nat.gcd 6 k = g at *
  interval_cases g
  · exact absurd hd (by decide)
  · exact absurd h4 (by decide)
  · exact absurd h4 (by decide)
  · exact absurd h4 (by decide)
  · omega
  · omega
  · exact hr

/-- The conjecture: every term of the sequence ends in the decimal digit 0, 2 or 8. -/
theorem conjecture (k : ℕ) (hk : IsTerm k) : k % 10 = 0 ∨ k % 10 = 2 ∨ k % 10 = 8 := by
  obtain ⟨-, h2, h3⟩ := hk
  have heven : k % 2 = 0 := by
    by_contra hodd
    have h4 : 4 ∣ k + 1 ∨ 4 ∣ k - 1 := by omega
    have h6 : 6 ∣ k := by
      rcases h4 with h4 | h4
      · exact six_dvd (h4.trans h2)
      · exact six_dvd (h4.trans h3)
    omega
  have ha : ¬ k % 10 = 4 := by
    intro h
    have h5 : 5 ∣ k := five_dvd ((by omega : 5 ∣ k + 1).trans h2)
    omega
  have hb : ¬ k % 10 = 6 := by
    intro h
    have h5 : 5 ∣ k := five_dvd ((by omega : 5 ∣ k - 1).trans h3)
    omega
  omega

end A221018

#print axioms A221018.conjecture
