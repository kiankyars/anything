/-
OEIS A266753: Decimal representation of the n-th iteration of the "Rule 163" elementary cellular
automaton starting with a single ON (black) cell.
Conjectures, verbatim from the entry:
  "Conjectures from Colin Barker, Jan 20 2016 and Apr 20 2019: a(n) = 5*a(n-1)-4*a(n-2) for n>2.
   G.f.: (1-x+2*x^2) / ((1-x)*(1-4*x))."
  "Empirical a(n) = (7*4^n - 4)/6 for n>1. - Colin Barker, Nov 25 2016 and Apr 20 2019"
  "a(n) = 4*a(n-1) + 2, n>1, conjectured. - Yosu Yurramendi, Jan 22 2017"
  "a(n) = 2*A020988(n) - A020988(n-1) = A020988(n) + 2^(2n-1) for n > 0, conjectured.
   - Yosu Yurramendi, Jan 24 2017"
  "a(n) = A072197(n-1) + A002450(n), n > 0, conjectured. - Yosu Yurramendi, Mar 03 2017"
Result: PROVED (all of them)
Idea of the proof: By induction, after n >= 1 steps of Rule 163 the cells -n, ..., n read
1 0 0 1 0 1 0 1 0 ... 1 0 (and everything outside is ON). So the row of step n+1 is the row of
step n followed by the two digits 1 0, which means a(n+1) = 4*a(n) + 2 for n >= 1. With a(1) = 4
this gives a(n) = (7*4^n - 4)/6, and all other formulas follow.
-/
import Mathlib

namespace A266753

open Finset

/-- the local rule of the elementary cellular automaton with Wolfram number `r`: the new colour of a
cell is the binary digit of `r` with index `4a+2b+c`, where `a, b, c` are the old colours of the left
neighbour, the cell itself and the right neighbour -/
def rule (r : ℕ) (a b c : Bool) : Bool := r.testBit (4 * a.toNat + 2 * b.toNat + c.toNat)

/-- the `k`-th state of "Rule r" on the integer line, started with a single ON cell at `0` -/
def state (r : ℕ) : ℕ → ℤ → Bool
  | 0, i => decide (i = 0)
  | k + 1, i => rule r (state r k (i - 1)) (state r k i) (state r k (i + 1))

/-- the number whose binary digits are the `2n+1` cells `-n, ..., n` of the `n`-th state -/
def a (n : ℕ) : ℕ := ∑ j ∈ range (2 * n + 1), (state 163 n ((j : ℤ) - n)).toNat * 2 ^ (2 * n - j)

-- agreement with the OEIS data
#guard (List.range 9).map a = [1, 4, 18, 74, 298, 1194, 4778, 19114, 76458]

/-- the state after `k ≥ 1` steps -/
lemma state163 (k : ℕ) (hk : 1 ≤ k) (i : ℤ) :
    state 163 k i = decide (i ≤ -k ∨ k < i ∨ (-k + 3 ≤ i ∧ (i + k) % 2 = 1)) := by
  induction k, hk using Nat.le_induction generalizing i with
  | base =>
    simp only [state]
    by_cases h1 : i = -1
    · subst h1; decide
    by_cases h2 : i = 0
    · subst h2; decide
    by_cases h3 : i = 1
    · subst h3; decide
    have e1 : ¬ (i - 1 = 0) := by omega
    have e3 : ¬ (i + 1 = 0) := by omega
    have e4 : i ≤ -((1 : ℕ) : ℤ) ∨ ((1 : ℕ) : ℤ) < i ∨
        (-((1 : ℕ) : ℤ) + 3 ≤ i ∧ (i + ((1 : ℕ) : ℤ)) % 2 = 1) := by push_cast; omega
    simp only [e1, e3, h2, e4, decide_true, decide_false]
    rfl
  | succ k hk ih =>
    simp only [state, ih]
    by_cases h1 : i - 1 ≤ -k ∨ k < i - 1 ∨ (-k + 3 ≤ i - 1 ∧ (i - 1 + k) % 2 = 1) <;>
    by_cases h2 : i ≤ -k ∨ k < i ∨ (-k + 3 ≤ i ∧ (i + k) % 2 = 1) <;>
    by_cases h3 : i + 1 ≤ -k ∨ k < i + 1 ∨ (-k + 3 ≤ i + 1 ∧ (i + 1 + k) % 2 = 1) <;>
    by_cases h : i ≤ -((k + 1 : ℕ) : ℤ) ∨ ((k + 1 : ℕ) : ℤ) < i ∨
      (-((k + 1 : ℕ) : ℤ) + 3 ≤ i ∧ (i + ((k + 1 : ℕ) : ℤ)) % 2 = 1) <;>
    simp only [h1, h2, h3, h, decide_true, decide_false] <;>
    first | rfl | (exfalso; push_cast at *; omega)

/-- the digits of the rows, counted from the left, do not depend on the row -/
def digit (j : ℕ) : ℕ := if j = 0 ∨ (3 ≤ j ∧ j % 2 = 1) then 1 else 0

lemma a_eq_digits (n : ℕ) (hn : 1 ≤ n) :
    a n = ∑ j ∈ range (2 * n + 1), digit j * 2 ^ (2 * n - j) := by
  unfold a
  refine sum_congr rfl fun j hj => ?_
  have hj' := mem_range.1 hj
  rw [state163 n hn]
  congr 1
  unfold digit
  by_cases h : j = 0 ∨ (3 ≤ j ∧ j % 2 = 1)
  · have h' : (j : ℤ) - n ≤ -n ∨ (n : ℤ) < j - n ∨
        (-(n : ℤ) + 3 ≤ j - n ∧ ((j : ℤ) - n + n) % 2 = 1) := by omega
    simp only [h, h', ite_true, decide_true, Bool.toNat_true]
  · have h' : ¬ ((j : ℤ) - n ≤ -n ∨ (n : ℤ) < j - n ∨
        (-(n : ℤ) + 3 ≤ j - n ∧ ((j : ℤ) - n + n) % 2 = 1)) := by omega
    simp only [h, h', ite_false, decide_false, Bool.toNat_false]

lemma a_succ (n : ℕ) (hn : 1 ≤ n) : a (n + 1) = 4 * a n + 2 := by
  rw [a_eq_digits n hn, a_eq_digits (n + 1) (by omega)]
  have h : 2 * (n + 1) + 1 = 2 * n + 1 + 1 + 1 := by ring
  rw [h, sum_range_succ, sum_range_succ, mul_sum]
  have h1 : ∀ j ∈ range (2 * n + 1), digit j * 2 ^ (2 * (n + 1) - j) =
      4 * (digit j * 2 ^ (2 * n - j)) := by
    intro j hj
    have hj' := mem_range.1 hj
    have : 2 * (n + 1) - j = 2 * n - j + 2 := by omega
    rw [this, pow_add]; ring
  rw [sum_congr rfl h1]
  have d1 : digit (2 * n + 1) = 1 := by unfold digit; rw [ite_eq_left]; omega
  have d2 : digit (2 * n + 1 + 1) = 0 := by unfold digit; rw [ite_eq_right]; omega
  have e1 : 2 * (n + 1) - (2 * n + 1) = 1 := by omega
  rw [d1, d2, e1]
  ring

/-- `A020988(n) = (2/3)*(4^n-1)` -/
def A020988 (n : ℕ) : ℕ := 2 * (4 ^ n - 1) / 3

/-- `A072197`: `a(n) = 4*a(n-1) + 1` with `a(0) = 3` -/
def A072197 : ℕ → ℕ
  | 0 => 3
  | n + 1 => 4 * A072197 n + 1

/-- `A002450(n) = (4^n - 1)/3` -/
def A002450 (n : ℕ) : ℕ := (4 ^ n - 1) / 3

#guard (List.range 6).map A020988 = [0, 2, 10, 42, 170, 682]
#guard (List.range 6).map A072197 = [3, 13, 53, 213, 853, 3413]
#guard (List.range 6).map A002450 = [0, 1, 5, 21, 85, 341]

lemma closed (n : ℕ) (hn : 1 ≤ n) : 6 * a n + 4 = 7 * 4 ^ n := by
  induction n, hn using Nat.le_induction with
  | base => decide
  | succ n hn ih => rw [a_succ n hn, pow_succ]; omega

lemma A002450_spec (n : ℕ) : 3 * A002450 n + 1 = 4 ^ n := by
  have h : 4 ^ n % 3 = 1 := by rw [Nat.pow_mod]; simp
  have h0 : 0 < 4 ^ n := by positivity
  unfold A002450; omega

lemma A020988_spec (n : ℕ) : 3 * A020988 n + 2 = 2 * 4 ^ n := by
  have h : 4 ^ n % 3 = 1 := by rw [Nat.pow_mod]; simp
  have h0 : 0 < 4 ^ n := by positivity
  unfold A020988; omega

lemma A072197_spec (n : ℕ) : 3 * A072197 n + 1 = 10 * 4 ^ n := by
  induction n with
  | zero => decide
  | succ n ih => rw [A072197, pow_succ]; omega

open PowerSeries in
/-- all the conjectured formulas of the entry -/
theorem conjecture :
    (∀ n, 2 < n → (a n : ℤ) = 5 * a (n - 1) - 4 * a (n - 2)) ∧
    (PowerSeries.mk (fun n => (a n : ℤ)) * ((1 - X) * (1 - C 4 * X)) = 1 - X + C 2 * X ^ 2) ∧
    (∀ n, 1 < n → (a n : ℚ) = (7 * 4 ^ n - 4) / 6) ∧
    (∀ n, 1 < n → a n = 4 * a (n - 1) + 2) ∧
    (∀ n, 0 < n → (a n : ℤ) = 2 * A020988 n - A020988 (n - 1)) ∧
    (∀ n, 0 < n → a n = A020988 n + 2 ^ (2 * n - 1)) ∧
    (∀ n, 0 < n → a n = A072197 (n - 1) + A002450 n) := by
  refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_⟩
  · intro n hn
    obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 + 1 := ⟨n - 2, by omega⟩
    have h1 := a_succ (m + 1) (by omega)
    have h2 := a_succ m (by omega)
    simp only [Nat.add_sub_cancel, show m + 1 + 1 - 2 = m by omega]
    omega
  · have e : ((1 : ℤ⟦X⟧) - X) * (1 - C 4 * X) = 1 - C 5 * X + C 4 * X ^ 2 := by
      have : (C 5 : ℤ⟦X⟧) = C 4 + 1 := by rw [← map_one C, ← map_add]; norm_num
      rw [this]; ring
    rw [e]
    ext n
    rcases n with _ | _ | _ | n
    · simp [mul_add, mul_sub]
      decide
    · simp only [mul_add, mul_sub, mul_one, map_add, map_sub]
      rw [show (PowerSeries.mk (fun n => (a n : ℤ))) * (C 5 * X) =
        C 5 * (PowerSeries.mk (fun n => (a n : ℤ)) * X) by ring,
        show (PowerSeries.mk (fun n => (a n : ℤ))) * (C 4 * X ^ 2) =
        C 4 * (PowerSeries.mk (fun n => (a n : ℤ)) * X ^ 2) by ring]
      have a0 : a 0 = 1 := by decide
      have a1 : a 1 = 4 := by decide
      have a2 : a 2 = 18 := by decide
      simp [coeff_C_mul, coeff_succ_mul_X, coeff_mk, coeff_mul_X_pow', coeff_one, coeff_X, coeff_C,
        a0, a1, a2]
    · simp only [mul_add, mul_sub, mul_one, map_add, map_sub]
      rw [show (PowerSeries.mk (fun n => (a n : ℤ))) * (C 5 * X) =
        C 5 * (PowerSeries.mk (fun n => (a n : ℤ)) * X) by ring,
        show (PowerSeries.mk (fun n => (a n : ℤ))) * (C 4 * X ^ 2) =
        C 4 * (PowerSeries.mk (fun n => (a n : ℤ)) * X ^ 2) by ring]
      have a0 : a 0 = 1 := by decide
      have a1 : a 1 = 4 := by decide
      have a2 : a 2 = 18 := by decide
      simp [coeff_C_mul, coeff_succ_mul_X, coeff_mk, coeff_mul_X_pow', coeff_one, coeff_X, coeff_C,
        a0, a1, a2]
    · simp only [mul_add, mul_sub, mul_one, map_add, map_sub]
      rw [show (PowerSeries.mk (fun n => (a n : ℤ))) * (C 5 * X) =
        C 5 * (PowerSeries.mk (fun n => (a n : ℤ)) * X) by ring,
        show (PowerSeries.mk (fun n => (a n : ℤ))) * (C 4 * X ^ 2) =
        C 4 * (PowerSeries.mk (fun n => (a n : ℤ)) * X ^ 2) by ring]
      simp only [coeff_C_mul, coeff_succ_mul_X, coeff_mk, coeff_mul_X_pow', coeff_one, coeff_X,
        coeff_C]
      have h1 : a (n + 2) = 4 * a (n + 1) + 2 := a_succ (n + 1) (by omega)
      have h2 : a (n + 1 + 1 + 1) = 4 * a (n + 2) + 2 := a_succ (n + 2) (by omega)
      have e1 : n + 1 + 1 + 1 - 2 = n + 1 := by omega
      simp [e1]
      omega
  · intro n hn
    have := closed n (by omega)
    have h : (6 * (a n : ℚ) + 4) = 7 * 4 ^ n := by exact_mod_cast this
    linarith
  · intro n hn
    obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 := ⟨n - 1, by omega⟩
    exact a_succ m (by omega)
  · intro n hn
    obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 := ⟨n - 1, by omega⟩
    have h1 := closed (m + 1) (by omega)
    have h2 := A020988_spec (m + 1)
    have h3 := A020988_spec m
    simp only [Nat.add_sub_cancel]
    rw [pow_succ] at h1 h2
    omega
  · intro n hn
    obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 := ⟨n - 1, by omega⟩
    have h1 := closed (m + 1) (by omega)
    have h2 := A020988_spec (m + 1)
    have h3 : 2 ^ (2 * (m + 1) - 1) = 2 * 4 ^ m := by
      rw [show 2 * (m + 1) - 1 = 2 * m + 1 by omega, pow_succ, pow_mul]; norm_num; ring
    rw [h3]
    rw [pow_succ] at h1 h2
    omega
  · intro n hn
    obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 := ⟨n - 1, by omega⟩
    have h1 := closed (m + 1) (by omega)
    have h2 := A072197_spec m
    have h3 := A002450_spec (m + 1)
    simp only [Nat.add_sub_cancel]
    rw [pow_succ] at h1 h3
    omega

end A266753

#print axioms A266753.conjecture
