/-
Sequence: A382074, a(n) is the number of solutions to phi(x) + phi(n-x) = phi(n) where 1 <= x <= floor(n/2).
Conjecture (Felix Huber, A382074, Mar 22 2025): "Conjecture: a(2*A065381(n)) = 0 for n > 1."
  (A065381 = primes not of the form p + 2^k, p prime and k >= 0; A065381(1) = 2.)
Result: DISPROVED
Counterexample: p = 3697 is prime and 3697 - 2^k is composite for every k with 2^k < 3697,
so 3697 is a term of A065381 (other than 2). But x = 959 gives
phi(959) + phi(7394 - 959) = 816 + 2880 = 3696 = phi(7394), so a(2*3697) = a(7394) >= 1
(in fact a(7394) = 1). 3697 is the smallest such term (checked by computer).
-/
import Mathlib

/-- A382074 -/
def a (n : ℕ) : ℕ :=
  ((Finset.Icc 1 (n / 2)).filter
    (fun x => Nat.totient x + Nat.totient (n - x) = Nat.totient n)).card

/-- membership in A065381: primes not of the form q + 2^k with q prime, k >= 0 -/
def inA065381 (p : ℕ) : Prop := p.Prime ∧ ∀ k : ℕ, 2 ^ k < p → ¬ (p - 2 ^ k).Prime

#guard (List.range 14).map (fun i => a (i + 1)) = [0,0,1,1,0,0,0,1,1,1,0,1,0,2]
#guard (List.range 20).map (fun i => a (i + 15)) = [2,1,0,1,0,3,2,2,0,2,2,2,2,4,0,0,0,1,3,1]

theorem phi959 : Nat.totient 959 = 816 := by
  rw [show (959:ℕ) = 7 * 137 by norm_num, Nat.totient_mul (by norm_num : Nat.Coprime 7 137),
    Nat.totient_prime (by norm_num : Nat.Prime 7), Nat.totient_prime (by norm_num : Nat.Prime 137)]

theorem phi9 : Nat.totient 9 = 6 := by
  rw [show (9:ℕ) = 3 ^ 2 by norm_num,
    Nat.totient_prime_pow (by norm_num : Nat.Prime 3) (by norm_num : 0 < 2)]
  norm_num

theorem phi143 : Nat.totient 143 = 120 := by
  rw [show (143:ℕ) = 11 * 13 by norm_num, Nat.totient_mul (by norm_num : Nat.Coprime 11 13),
    Nat.totient_prime (by norm_num : Nat.Prime 11), Nat.totient_prime (by norm_num : Nat.Prime 13)]

theorem phi715 : Nat.totient 715 = 480 := by
  rw [show (715:ℕ) = 5 * 143 by norm_num, Nat.totient_mul (by norm_num : Nat.Coprime 5 143),
    Nat.totient_prime (by norm_num : Nat.Prime 5), phi143]

theorem phi6435 : Nat.totient 6435 = 2880 := by
  rw [show (6435:ℕ) = 9 * 715 by norm_num, Nat.totient_mul (by norm_num : Nat.Coprime 9 715),
    phi9, phi715]

theorem phi7394 : Nat.totient 7394 = 3696 := by
  rw [show (7394:ℕ) = 2 * 3697 by norm_num, Nat.totient_mul (by norm_num : Nat.Coprime 2 3697),
    Nat.totient_prime (by norm_num : Nat.Prime 2), Nat.totient_prime (by norm_num : Nat.Prime 3697)]

theorem a7394_pos : 0 < a 7394 := by
  unfold a
  apply Finset.card_pos.mpr
  refine ⟨959, ?_⟩
  rw [Finset.mem_filter, Finset.mem_Icc]
  refine ⟨⟨by norm_num, by norm_num⟩, ?_⟩
  rw [show (7394:ℕ) - 959 = 6435 by norm_num, phi959, phi6435, phi7394]

theorem mem3697 : inA065381 3697 := by
  refine ⟨by norm_num, fun k hk => ?_⟩
  have hk12 : k < 12 := by
    by_contra hc
    have hc' : 12 ≤ k := by omega
    have : 2 ^ 12 ≤ 2 ^ k := Nat.pow_le_pow_right (by norm_num) hc'
    omega
  interval_cases k <;> norm_num

theorem A382074_conjecture_false :
    ¬ (∀ p : ℕ, inA065381 p → 2 < p → a (2 * p) = 0) := by
  intro h
  have h1 : a 7394 = 0 := h 3697 mem3697 (by norm_num)
  have h2 := a7394_pos
  omega

#print axioms A382074_conjecture_false
