/-
OEIS A144837: a(n) = Lucas(5^n).
Conjecture (Peter Bala, Nov 14 2022), verbatim from the entry:
  "Conjecture: a(n+1) == a(n) (mod 5^(n+r+1)) for n >= r."
Result: PROVED
Idea of the proof: Write F for the Fibonacci and L for the Lucas numbers. For every k one has the identity
L(5k) - L(k) = 5 F(3k) F(2k). Also F(5k) is a multiple of 5 F(k), so by induction 5^n divides F(5^n). Now F(5^n) divides
both F(2*5^n) and F(3*5^n). With k = 5^n this gives that 5 * 5^n * 5^n = 5^(2n+1) divides a(n+1) - a(n). For r <= n the
number 5^(n+r+1) divides 5^(2n+1).
-/
import Mathlib

namespace A144837

open Nat (fib)

/-- Lucas numbers: `L 0 = 2`, `L 1 = 1`, `L (n+2) = L n + L (n+1)` (see `L_zero`, `L_one`, `L_add_two`). -/
def L (n : ℕ) : ℕ := ((fun p : ℕ × ℕ => (p.2, p.1 + p.2))^[n] (2, 1)).1

/-- `a n = Lucas(5^n)`. -/
def a (n : ℕ) : ℕ := L (5 ^ n)

-- agreement with the OEIS data
#guard (List.range 12).map L = [2,1,3,4,7,11,18,29,47,76,123,199]
#guard a 1 = 11 && a 2 = 167761 && a 3 = 132878596168524201724674011

theorem L_zero : L 0 = 2 := rfl
theorem L_one : L 1 = 1 := rfl
theorem L_add_two (n : ℕ) : L (n + 2) = L n + L (n + 1) := by
  simp only [L, Function.iterate_succ_apply']

/-- Lucas numbers in terms of Fibonacci numbers. -/
lemma L_eq (n : ℕ) : (L n : ℤ) = 2 * fib (n + 1) - fib n := by
  induction n using Nat.twoStepInduction with
  | zero => rw [L_zero]; simp
  | one => rw [L_one]; norm_num
  | more n h1 h2 =>
    rw [L_add_two]
    have e1 : fib (n + 2) = fib n + fib (n + 1) := Nat.fib_add_two
    have e2 : fib (n + 2 + 1) = fib (n + 1) + fib (n + 2) := Nat.fib_add_two
    push_cast
    rw [h1, h2, e2, show n + 1 + 1 = n + 2 from rfl, e1]
    push_cast
    ring

/-- Cassini's identity. -/
lemma cassini (n : ℕ) : (fib (n + 1) : ℤ) ^ 2 - fib n * fib (n + 1) - (fib n : ℤ) ^ 2 = (-1) ^ n := by
  induction n with
  | zero => simp
  | succ n ih =>
    have e1 : fib (n + 1 + 1) = fib n + fib (n + 1) := Nat.fib_add_two
    rw [e1, pow_succ]
    push_cast
    linear_combination -ih

/-- Addition formulas. -/
lemma add1 (m n : ℕ) : (fib (m + n + 1) : ℤ) = fib m * fib n + fib (m + 1) * fib (n + 1) := by
  exact_mod_cast Nat.fib_add m n

lemma add0 (m n : ℕ) : (fib (m + n) : ℤ) = fib m * fib (n + 1) + fib (m + 1) * fib n - fib m * fib n := by
  have h1 := add1 m n
  have h2 := add1 m (n + 1)
  have e1 : fib (m + (n + 1) + 1) = fib (m + n) + fib (m + n + 1) := Nat.fib_add_two
  have e2 : fib (n + 1 + 1) = fib n + fib (n + 1) := Nat.fib_add_two
  rw [e1, e2] at h2
  push_cast at h2
  linear_combination h2 - h1

/-- `L(m+2b) = L(m) + 5 F(m+b) F(b)` for even `b`. -/
lemma L_shift (b : ℕ) (hb : Even b) (m : ℕ) : (L (m + 2 * b) : ℤ) = L m + 5 * fib (m + b) * fib b := by
  have hc := cassini b
  rw [hb.neg_one_pow] at hc
  have d0 := add0 b b
  have d1 := add1 b b
  induction m using Nat.twoStepInduction with
  | zero =>
    rw [L_eq, L_zero, zero_add, zero_add, show 2 * b = b + b by ring, d0, d1]
    push_cast
    linear_combination 2 * hc
  | one =>
    have e : fib (1 + 2 * b + 1) = fib (b + b) + fib (b + b + 1) := by
      rw [show 1 + 2 * b + 1 = b + b + 2 by ring]; exact Nat.fib_add_two
    rw [L_eq, L_one, e, show 1 + 2 * b = b + b + 1 by ring, add_comm 1 b]
    push_cast
    rw [d0, d1]
    linear_combination hc
  | more m h1 h2 =>
    have e1 : L (m + 2 + 2 * b) = L (m + 2 * b) + L (m + 1 + 2 * b) := by
      rw [show m + 2 + 2 * b = m + 2 * b + 2 by ring, L_add_two, show m + 2 * b + 1 = m + 1 + 2 * b by ring]
    have e2 : fib (m + 2 + b) = fib (m + b) + fib (m + 1 + b) := by
      rw [show m + 2 + b = m + b + 2 by ring, Nat.fib_add_two, show m + b + 1 = m + 1 + b by ring]
    rw [e1, e2, L_add_two]
    push_cast
    rw [h1, h2]
    ring

/-- `L(5k) - L(k) = 5 F(3k) F(2k)`. -/
lemma L_five (k : ℕ) : (L (5 * k) : ℤ) - L k = 5 * fib (3 * k) * fib (2 * k) := by
  have h := L_shift (2 * k) (even_two_mul k) k
  rw [show k + 2 * (2 * k) = 5 * k by ring, show k + 2 * k = 3 * k by ring] at h
  linear_combination h

/-- `5 F(k)` divides `F(5k)`. -/
lemma fib_five (k : ℕ) : 5 * (fib k : ℤ) ∣ fib (5 * k) := by
  have a0 := add0 k k
  have a1 := add1 k k
  have b0 := add0 (k + k) (k + k)
  have b1 := add1 (k + k) (k + k)
  have c0 := add0 (k + k + (k + k)) k
  rw [show 5 * k = k + k + (k + k) + k by ring, c0, b0, b1, a0, a1]
  refine ⟨5 * (fib k : ℤ) ^ 4 + 5 * (fib k : ℤ) ^ 2 * ((fib (k + 1) : ℤ) ^ 2 - fib k * fib (k + 1) - (fib k : ℤ) ^ 2)
    + ((fib (k + 1) : ℤ) ^ 2 - fib k * fib (k + 1) - (fib k : ℤ) ^ 2) ^ 2, ?_⟩
  ring

/-- `5^n` divides `F(5^n)`. -/
lemma pow_dvd_fib (n : ℕ) : 5 ^ n ∣ fib (5 ^ n) := by
  induction n with
  | zero => simp
  | succ n ih =>
    have h1 : 5 * fib (5 ^ n) ∣ fib (5 * 5 ^ n) := by exact_mod_cast fib_five (5 ^ n)
    rw [pow_succ']
    exact (Nat.mul_dvd_mul_left 5 ih).trans h1

/-- The sharp form: `a(n+1) - a(n)` is divisible by `5^(2n+1)`. -/
theorem sharp (n : ℕ) : (5 : ℤ) ^ (2 * n + 1) ∣ (a (n + 1) : ℤ) - a n := by
  have h2 : (5 : ℤ) ^ n ∣ fib (2 * 5 ^ n) := by
    exact_mod_cast (pow_dvd_fib n).trans (Nat.fib_dvd _ _ ⟨2, by ring⟩)
  have h3 : (5 : ℤ) ^ n ∣ fib (3 * 5 ^ n) := by
    exact_mod_cast (pow_dvd_fib n).trans (Nat.fib_dvd _ _ ⟨3, by ring⟩)
  unfold a
  rw [pow_succ' 5 n, L_five]
  have : (5 : ℤ) ^ (2 * n + 1) = 5 * 5 ^ n * 5 ^ n := by ring
  rw [this]
  exact mul_dvd_mul (mul_dvd_mul_left 5 h3) h2

/-- The conjecture: `a(n+1) ≡ a(n) (mod 5^(n+r+1))` whenever `n ≥ r`. -/
theorem conjecture : ∀ n r : ℕ, r ≤ n → a (n + 1) ≡ a n [MOD 5 ^ (n + r + 1)] := by
  intro n r hr
  have h1 : (5 : ℤ) ^ (n + r + 1) ∣ (a (n + 1) : ℤ) - a n :=
    (pow_dvd_pow 5 (by omega)).trans (sharp n)
  refine ((Nat.modEq_iff_dvd).2 ?_).symm
  push_cast
  exact h1

end A144837

#print axioms A144837.conjecture
