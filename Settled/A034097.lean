/-
OEIS A034097: Fractional part of square root of a(n) starts with digit 1.
Conjecture (Dimitri Papadopoulos, Oct 28 2016), verbatim from the entry:
  "For any a(n) in this sequence, letting k = integer part of sqrt( a(n) ), a(n) belongs to a run of
   round( 1/25 + 1/5 k ) consecutive terms that differ by one (conjectured). E.g.
   round( 1/25  + 1/5 floor( sqrt( 330 ) ) ) =4 and 330 is in the run 328, 329, 330, 331,
   consecutive terms of the series differing by one."
Result: PROVED
Idea of the proof: Write m = k^2 + j with 0 <= j <= 2k, where k is the integer part of sqrt(m).
The first decimal of sqrt(m) is 1 exactly when (10k+1)^2 <= 100m < (10k+2)^2, and for integers this
says k < 5j <= 2k.  So the terms belonging to k are the numbers k^2 + j with
floor(k/5) < j <= floor(2k/5); they form one block, the numbers just before and just after it are
not terms, and its length floor(2k/5) - floor(k/5) equals round(1/25 + k/5) (check k modulo 5).
-/
import Mathlib

namespace A034097

/-- `m` is a term: the first digit after the decimal point of `√m` is 1 -/
def IsTerm (m : ℕ) : Prop := ⌊10 * Int.fract (Real.sqrt m)⌋ = 1

/-- in terms of `k = ⌊√m⌋` this is a condition on integers -/
lemma isTerm_iff (m : ℕ) : IsTerm m ↔
    (10 * Nat.sqrt m + 1) ^ 2 ≤ 100 * m ∧ 100 * m < (10 * Nat.sqrt m + 2) ^ 2 := by
  unfold IsTerm
  have hfl : ⌊Real.sqrt m⌋ = (Nat.sqrt m : ℤ) := Real.floor_real_sqrt_eq_nat_sqrt
  rw [Int.fract, hfl, Int.floor_eq_iff]
  have hm : (0 : ℝ) ≤ m := Nat.cast_nonneg m
  have hs := Real.sq_sqrt hm
  have hs0 := Real.sqrt_nonneg (m : ℝ)
  have hk : (0 : ℝ) ≤ (Nat.sqrt m : ℝ) := Nat.cast_nonneg _
  generalize Real.sqrt (m : ℝ) = t at *
  generalize Nat.sqrt m = k at *
  constructor
  · rintro ⟨h1, h2⟩
    push_cast at h1 h2
    constructor
    · have : ((10 * k + 1 : ℕ) : ℝ) ^ 2 ≤ ((100 * m : ℕ) : ℝ) := by
        push_cast
        rw [← hs]
        nlinarith
      exact_mod_cast this
    · have : ((100 * m : ℕ) : ℝ) < ((10 * k + 2 : ℕ) : ℝ) ^ 2 := by
        push_cast
        rw [← hs]
        nlinarith
      exact_mod_cast this
  · rintro ⟨h1, h2⟩
    have h1' : ((10 * k + 1 : ℕ) : ℝ) ^ 2 ≤ ((100 * m : ℕ) : ℝ) := by exact_mod_cast h1
    have h2' : ((100 * m : ℕ) : ℝ) < ((10 * k + 2 : ℕ) : ℝ) ^ 2 := by exact_mod_cast h2
    push_cast at h1' h2' ⊢
    rw [← hs] at h1' h2'
    constructor
    · have : (10 * (k : ℝ) + 1) ^ 2 ≤ (10 * t) ^ 2 := by nlinarith
      have := (pow_le_pow_iff_left₀ (by positivity) (by positivity) (by norm_num)).1 this
      linarith
    · have : (10 * t) ^ 2 < (10 * (k : ℝ) + 2) ^ 2 := by nlinarith
      have := (pow_lt_pow_iff_left₀ (by positivity) (by positivity) (by norm_num)).1 this
      linarith

/-- the integer form, used to compare with the data -/
def isTermBool (m : ℕ) : Bool :=
  decide ((10 * Nat.sqrt m + 1) ^ 2 ≤ 100 * m ∧ 100 * m < (10 * Nat.sqrt m + 2) ^ 2)

lemma isTermBool_iff (m : ℕ) : isTermBool m = true ↔ IsTerm m := by
  rw [isTerm_iff, isTermBool, decide_eq_true_iff]

#guard (List.range 537).filter isTermBool =
  [10,17,27,38,51,66,67,83,84,103,104,124,125,147,148,172,173,174,199,
   200,201,229,230,231,260,261,262,293,294,295,328,329,330,331,365,366,
   367,368,405,406,407,408,446,447,448,449,489,490,491,492,534,535,536]

/-- for `m = k² + j` with `j ≤ 2k` the condition is `k < 5j ≤ 2k` -/
lemma isTerm_add (k j : ℕ) (hj : j ≤ 2 * k) : IsTerm (k * k + j) ↔ k < 5 * j ∧ 5 * j ≤ 2 * k := by
  have hs : Nat.sqrt (k * k + j) = k := Nat.sqrt_add_eq k (by omega)
  rw [isTerm_iff, hs]
  constructor
  · rintro ⟨h1, h2⟩
    have h1' : 20 * k + 1 ≤ 100 * j := by nlinarith
    have h2' : 100 * j < 40 * k + 4 := by nlinarith
    omega
  · rintro ⟨h1, h2⟩
    constructor <;> nlinarith

lemma round_len (k : ℕ) : round ((1 : ℚ) / 25 + 1 / 5 * k) = ((2 * k / 5 - k / 5 : ℕ) : ℤ) := by
  rw [round_eq, Int.floor_eq_iff]
  obtain ⟨q, r, hr, rfl⟩ : ∃ q r, r < 5 ∧ k = 5 * q + r :=
    ⟨k / 5, k % 5, Nat.mod_lt _ (by norm_num), (Nat.div_add_mod k 5).symm⟩
  have h1 : 2 * (5 * q + r) / 5 - (5 * q + r) / 5 = q + 2 * r / 5 := by omega
  rw [h1]
  interval_cases r <;> push_cast <;> constructor <;> norm_num <;> linarith

/-- the conjecture: every term `m`, with `k = ⌊√m⌋`, lies in a maximal run
`s, s+1, ..., s+L-1` of consecutive integers that are terms, of length `L = round(1/25 + k/5)` -/
theorem conjecture : ∀ m : ℕ, IsTerm m →
    ∃ s L : ℕ, (L : ℤ) = round ((1 : ℚ) / 25 + 1 / 5 * (⌊Real.sqrt m⌋₊ : ℕ)) ∧
      s ≤ m ∧ m < s + L ∧ (∀ i, s ≤ i → i < s + L → IsTerm i) ∧
      1 ≤ s ∧ ¬ IsTerm (s - 1) ∧ ¬ IsTerm (s + L) := by
  intro m hm
  have hfl : ⌊Real.sqrt m⌋₊ = Nat.sqrt m := Real.nat_floor_real_sqrt_eq_nat_sqrt
  rw [hfl]
  obtain ⟨j, hj⟩ := Nat.exists_eq_add_of_le (Nat.sqrt_le m)
  have hj2 : j ≤ 2 * Nat.sqrt m := by
    have := Nat.sqrt_le_add m
    omega
  generalize Nat.sqrt m = k at *
  subst hj
  rw [isTerm_add k j hj2] at hm
  refine ⟨k * k + (k / 5 + 1), 2 * k / 5 - k / 5, (round_len k).symm, by omega, by omega, ?_,
    by omega, ?_, ?_⟩
  · intro i h1 h2
    obtain ⟨c, rfl⟩ := Nat.exists_eq_add_of_le (show k * k ≤ i by omega)
    rw [isTerm_add k c (by omega)]
    omega
  · rw [show k * k + (k / 5 + 1) - 1 = k * k + k / 5 by omega, isTerm_add k _ (by omega)]
    omega
  · rw [show k * k + (k / 5 + 1) + (2 * k / 5 - k / 5) = k * k + (2 * k / 5 + 1) by omega,
      isTerm_add k _ (by omega)]
    omega

end A034097

#print axioms A034097.conjecture
