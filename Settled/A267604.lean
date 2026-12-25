/-
OEIS A267604: Decimal representation of the middle column of the "Rule 175" elementary cellular
automaton starting with a single ON (black) cell.
Conjecture (Altug Alkan, Jan 18 2016), verbatim from the entry:
  "a(n) = A086224(n-2), for n > 1.
   a(n) = ceiling((7/4)*2^n - 1)."
(A086224(n) = 7*2^n - 1.)
Result: PROVED
Idea of the proof: Under Rule 175 a cell becomes white (0) exactly when its left neighbour is black
and its right neighbour is white. After one step from a single black cell every cell is black except
the one at position 1; after that there is always exactly one white cell, and it moves one place to
the left at each step (at time n+1 it sits at position 1-n). So the middle column is 1,1,0,1,1,1,...
with a single 0 at time 2, and reading its first n+1 entries in base 2 gives 7*2^(n-2) - 1.
-/
import Mathlib

namespace A267604

/-- One step of the elementary cellular automaton with Wolfram rule number `r`: the new value of
cell `i` is the binary digit of `r` at place `4*left + 2*middle + right`. -/
def step (r : ℕ) (x : ℤ → Bool) : ℤ → Bool := fun i =>
  r.testBit (4 * (x (i - 1)).toNat + 2 * (x i).toNat + (x (i + 1)).toNat)

/-- Row `n` of the automaton with rule number `r`, started from a single ON cell at position 0. -/
def row (r : ℕ) : ℕ → ℤ → Bool
  | 0 => fun i => decide (i = 0)
  | n + 1 => step r (row r n)

/-- The middle column of Rule 175 up to time `n`, read as a number in base 2. -/
def a : ℕ → ℕ
  | 0 => (row 175 0 0).toNat
  | n + 1 => 2 * a n + (row 175 (n + 1) 0).toNat

/-- A086224: 7*2^n - 1 -/
def A086224 (n : ℕ) : ℕ := 7 * 2 ^ n - 1

-- agreement with the OEIS data
#guard (List.range 9).map a = [1, 3, 6, 13, 27, 55, 111, 223, 447]
#guard (List.range 9).map A086224 = [6, 13, 27, 55, 111, 223, 447, 895, 1791]

lemma row_eq (n : ℕ) (i : ℤ) : row 175 (n + 1) i = !decide (i = 1 - n) := by
  induction n generalizing i with
  | zero =>
    simp only [row, step]
    by_cases h1 : i = 1
    · subst h1; decide
    · by_cases h0 : i = 0
      · subst h0; decide
      · by_cases h2 : i = -1
        · subst h2; decide
        · have e1 : ¬ (i - 1 = 0) := by omega
          have e2 : ¬ (i + 1 = 0) := by omega
          simp [h1, h0, e1, e2]
  | succ n ih =>
    rw [row, step, ih, ih, ih]
    by_cases h : i = 1 - ((n + 1 : ℕ) : ℤ)
    · have e1 : ¬ (i - 1 = 1 - (n : ℤ)) := by push_cast at h; omega
      have e2 : ¬ (i = 1 - (n : ℤ)) := by push_cast at h; omega
      have e3 : i + 1 = 1 - (n : ℤ) := by push_cast at h; omega
      rw [decide_eq_false e1, decide_eq_false e2, decide_eq_true e3, decide_eq_true h]
      decide
    · have e3 : ¬ (i + 1 = 1 - (n : ℤ)) := by push_cast at h; omega
      rw [decide_eq_false e3, decide_eq_false h]
      generalize decide (i - 1 = 1 - (n : ℤ)) = p
      generalize decide (i = 1 - (n : ℤ)) = q
      revert p q; decide

lemma a_formula (n : ℕ) : a (n + 2) + 1 = 7 * 2 ^ n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h : row 175 (n + 2 + 1) 0 = true := by
      rw [row_eq]
      have : ¬ ((0 : ℤ) = 1 - ((n + 2 : ℕ) : ℤ)) := by push_cast; omega
      rw [decide_eq_false this]; rfl
    have h2 : a (n + 1 + 2) = 2 * a (n + 2) + (row 175 (n + 2 + 1) 0).toNat := rfl
    rw [h2, h, pow_succ]
    simp only [Bool.toNat_true]
    omega

/-- the conjecture -/
theorem conjecture :
    (∀ n > 1, a n = A086224 (n - 2)) ∧
    (∀ n, (a n : ℤ) = ⌈(7 / 4 : ℚ) * 2 ^ n - 1⌉) := by
  refine ⟨?_, ?_⟩
  · intro n hn
    obtain ⟨m, rfl⟩ : ∃ m, n = m + 2 := ⟨n - 2, by omega⟩
    have := a_formula m
    unfold A086224
    rw [Nat.add_sub_cancel]
    omega
  · intro n
    match n with
    | 0 =>
      have h : a 0 = 1 := by decide
      rw [h, eq_comm, Int.ceil_eq_iff]; norm_num
    | 1 =>
      have h : a 1 = 3 := by decide
      rw [h, eq_comm, Int.ceil_eq_iff]; norm_num
    | m + 2 =>
      have h := a_formula m
      have h' : (a (m + 2) : ℤ) = 7 * 2 ^ m - 1 := by
        have : ((a (m + 2) + 1 : ℕ) : ℤ) = ((7 * 2 ^ m : ℕ) : ℤ) := by rw [h]
        push_cast at this
        linarith
      have h2 : (7 / 4 : ℚ) * 2 ^ (m + 2) - 1 = ((7 * 2 ^ m - 1 : ℤ) : ℚ) := by
        push_cast; ring
      rw [h2, Int.ceil_intCast, h']

end A267604

#print axioms A267604.conjecture
