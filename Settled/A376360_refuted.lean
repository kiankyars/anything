/-
A376360: Positions of numbers in A007961 that end in 3.
(A007961: n written in the base whose place values are the positive squares, greedy digits.)

Conjecture (verbatim, Clark Kimberling, Sep 25 2024):
  "Conjecture: {a(n+1) - a(n) : n >= 1} = {4,5,6,7,8,9,10,11,13}. It has been checked that
   a(n+1) - a(n) is not 12 for 1<=n<=300000."

Result: DISPROVED.
Counterexample: 336391 and 336403 are consecutive terms, and their difference is 12.
(Also 1830598 and 1830612 are consecutive terms with difference 14, which is not in the set either.)
-/
import Mathlib

namespace A376360

/-- Reduce `n` successively modulo `k^2, (k-1)^2, ..., 2^2`; what remains is the digit at place value 1. -/
def reduce : ℕ → ℕ → ℕ
  | 0, n => n
  | 1, n => n
  | k + 2, n => reduce (k + 1) (n % (k + 2) ^ 2)

/-- Last digit (place value 1) of `n` written in the base of squares (A007961).
Starting at `k = n` is enough, because larger squares do not occur in `n`. -/
def lastDigit (n : ℕ) : ℕ := reduce n n

/-- The terms of A376360: positive integers whose A007961-representation ends in 3. -/
def Term (n : ℕ) : Prop := 1 ≤ n ∧ lastDigit n = 3

/-- `p`, `q` are consecutive terms. -/
def Consecutive (p q : ℕ) : Prop := Term p ∧ Term q ∧ p < q ∧ ∀ r, p < r → r < q → ¬ Term r

lemma reduce_skip (K n : ℕ) (hK : 1 ≤ K) (h : n < (K + 1) ^ 2) : ∀ j, reduce (K + j) n = reduce K n := by
  intro j
  induction j with
  | zero => rfl
  | succ j ih =>
    obtain ⟨K', rfl⟩ : ∃ K', K = K' + 1 := ⟨K - 1, by omega⟩
    have e : K' + 1 + (j + 1) = (K' + j) + 2 := by ring
    rw [e, reduce]
    have hlt : n < (K' + j + 2) ^ 2 := lt_of_lt_of_le h (Nat.pow_le_pow_left (by omega) 2)
    rw [Nat.mod_eq_of_lt hlt]
    have e2 : K' + j + 1 = K' + 1 + j := by ring
    rw [e2, ih]

lemma lastDigit_eq (K n : ℕ) (hK : 1 ≤ K) (h : n < (K + 1) ^ 2) (hn : K ≤ n) :
    lastDigit n = reduce K n := by
  obtain ⟨j, rfl⟩ := Nat.exists_eq_add_of_le hn
  exact reduce_skip K _ hK h j

-- comparison with the data of the entry
#guard ((List.range 300).filter (fun n => decide (1 ≤ n) && lastDigit n == 3)) =
  [3,7,12,19,23,28,32,39,43,48,52,56,61,67,71,76,84,88,93,103,107,112,
   119,124,128,133,140,147,151,156,163,167,172,176,181,188,192,199,203,
   208,215,219,224,228,232,237,244,248,253,259,263,268,275,279,284,288] ++
  ((List.range 300).filter (fun n => decide (288 < n) && lastDigit n == 3))

lemma val (n : ℕ) (h1 : 580 ≤ n) (h2 : n < 581 ^ 2) : lastDigit n = reduce 580 n :=
  lastDigit_eq 580 n (by norm_num) h2 h1

set_option maxRecDepth 100000 in
theorem consecutive_gap_12 : Consecutive 336391 336403 := by
  refine ⟨⟨by norm_num, ?_⟩, ⟨by norm_num, ?_⟩, by norm_num, ?_⟩
  · rw [val _ (by norm_num) (by norm_num)]; decide +kernel
  · rw [val _ (by norm_num) (by norm_num)]; decide +kernel
  · intro r h1 h2 ht
    have h := ht.2
    rw [val _ (by omega) (by norm_num; omega)] at h
    have key : ∀ i < 11, reduce 580 (336392 + i) ≠ 3 := by decide +kernel
    exact key (r - 336392) (by omega) (by rwa [show 336392 + (r - 336392) = r by omega])

/-- The conjecture says that the set of differences of consecutive terms is {4,...,11,13}. It is false. -/
theorem A376360_conjecture_false :
    ¬ ({d | ∃ p q, Consecutive p q ∧ d = q - p} = ({4,5,6,7,8,9,10,11,13} : Set ℕ)) := by
  intro h
  have h12 : (12 : ℕ) ∈ {d | ∃ p q, Consecutive p q ∧ d = q - p} :=
    ⟨336391, 336403, consecutive_gap_12, by norm_num⟩
  rw [h] at h12
  simp at h12

end A376360

#print axioms A376360.A376360_conjecture_false
