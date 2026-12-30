/-
OEIS A260619: Arithmetic derivative of hyperfactorial(n).
Conjecture (no name given; the entry is by Matthew Campbell, Sep 17 2015), verbatim from the entry:
  "a(n) = A002109(n)*A190121(n) (conjectured)."
  Here A002109 is the hyperfactorial 1^1 * 2^2 * ... * n^n and A190121 is the sequence of partial sums
  1' + 2' + ... + n' of the arithmetic derivative.
Result: PROVED
Idea of the proof: The arithmetic derivative obeys the product rule (xy)' = x y' + y x', like an ordinary derivative.
Hence (k^k)' = k * k^(k-1) * k' = k^k * k'. Applying the product rule to 1^1 * 2^2 * ... * n^n, each factor k^k contributes
the whole product times k', and the sum of these contributions is the hyperfactorial times 1' + 2' + ... + n'.
-/
import Mathlib

namespace A260619

/-- The arithmetic derivative (OEIS A003415): `n' = n * Sum e/p` over the prime powers `p^e` exactly dividing `n`. -/
def ad (n : ℕ) : ℕ := ∑ p ∈ n.primeFactors, n.factorization p * (n / p)

/-- The hyperfactorial `1^1 * 2^2 * ... * n^n` (OEIS A002109). -/
def hyperfactorial (n : ℕ) : ℕ := ∏ k ∈ Finset.Icc 1 n, k ^ k

/-- Partial sums of the arithmetic derivative (OEIS A190121). -/
def partialSum (n : ℕ) : ℕ := ∑ k ∈ Finset.Icc 1 n, ad k

/-- The sequence: the arithmetic derivative of the hyperfactorial. -/
def a (n : ℕ) : ℕ := ad (hyperfactorial n)

-- agreement with the OEIS data
#guard (List.range 24).map ad = [0,0,1,1,4,1,5,1,12,6,7,1,16,1,9,8,32,1,21,1,24,10,13,1]
#guard (List.range 8).map a = [0,0,4,216,165888,604800000,48372940800000,43156963184025600000]
#guard (List.range 20).map (fun i => partialSum (i + 1)) = [0,1,2,6,7,12,13,25,31,38,39,55,56,65,73,105,106,127,128,152]

/-- The logarithmic form: `n'/n = Sum e/p`. -/
noncomputable def ld (n : ℕ) : ℚ := n.factorization.sum fun p e => (e : ℚ) / p

lemma ad_eq (n : ℕ) : (ad n : ℚ) = n * ld n := by
  unfold ad ld Finsupp.sum
  rw [Nat.support_factorization, Finset.mul_sum]
  push_cast
  refine Finset.sum_congr rfl fun p hp => ?_
  have hd := Nat.dvd_of_mem_primeFactors hp
  have h0 : (p : ℚ) ≠ 0 := by exact_mod_cast (Nat.prime_of_mem_primeFactors hp).ne_zero
  rw [Nat.cast_div hd h0]
  field_simp

lemma ld_mul {m n : ℕ} (hm : m ≠ 0) (hn : n ≠ 0) : ld (m * n) = ld m + ld n := by
  unfold ld
  rw [Nat.factorization_mul hm hn]
  refine Finsupp.sum_add_index' ?_ ?_
  · intro p; simp
  · intro p b c; push_cast; ring

/-- `0' = 0`, `1' = 0`, and `p' = 1` for primes: with the product rule these are the defining properties in A003415. -/
theorem ad_zero : ad 0 = 0 := by simp [ad]
theorem ad_one : ad 1 = 0 := by simp [ad]
theorem ad_prime {p : ℕ} (hp : p.Prime) : ad p = 1 := by
  unfold ad
  rw [hp.primeFactors, Finset.sum_singleton, hp.factorization_self, Nat.div_self hp.pos]

/-- The product rule. -/
theorem ad_mul (m n : ℕ) : ad (m * n) = m * ad n + n * ad m := by
  rcases Nat.eq_zero_or_pos m with rfl | hm
  · simp [ad_zero]
  rcases Nat.eq_zero_or_pos n with rfl | hn
  · simp [ad_zero]
  have h : ((ad (m * n) : ℕ) : ℚ) = ((m * ad n + n * ad m : ℕ) : ℚ) := by
    push_cast
    rw [ad_eq, ad_eq, ad_eq, ld_mul (by omega) (by omega)]
    push_cast
    ring
  exact_mod_cast h

/-- Derivative of a power, multiplied by the base. -/
lemma ad_pow (k j : ℕ) : k * ad (k ^ j) = j * k ^ j * ad k := by
  induction j with
  | zero => simp [ad_one]
  | succ j ih =>
    rw [pow_succ, ad_mul, mul_add]
    have : k * (k * ad (k ^ j)) = k * (j * k ^ j * ad k) := by rw [ih]
    rw [this]
    ring

/-- `(k^k)' = k^k * k'`. -/
lemma ad_self_pow {k : ℕ} (hk : 0 < k) : ad (k ^ k) = k ^ k * ad k := by
  have h := ad_pow k k
  apply Nat.eq_of_mul_eq_mul_left hk
  rw [h]
  ring

/-- The conjecture: `a(n) = A002109(n) * A190121(n)`. -/
theorem conjecture : ∀ n : ℕ, a n = hyperfactorial n * partialSum n := by
  intro n
  unfold a
  induction n with
  | zero => simp [hyperfactorial, partialSum, ad_one]
  | succ n ih =>
    have h1 : hyperfactorial (n + 1) = hyperfactorial n * (n + 1) ^ (n + 1) := by
      unfold hyperfactorial
      rw [Finset.prod_Icc_succ_top (by omega)]
    have h2 : partialSum (n + 1) = partialSum n + ad (n + 1) := by
      unfold partialSum
      rw [Finset.sum_Icc_succ_top (by omega)]
    rw [h1, h2, ad_mul, ih, ad_self_pow (by omega)]
    ring

end A260619

#print axioms A260619.conjecture
