/-
OEIS A026002: a(n) = T(n,n+2), where T = Delannoy triangle (A008288).
Conjecture (J. M. Bergot, Apr 24 2013), verbatim from the entry:
  "Conjecture: define an infinite array to have m(n,1) = m(1,n) = n*(n-1)+1 in the first row and column,
   and m(i,j) = m(i,j-1) + m(i-1,j-1) + m(i-1,j); then m(n,n) = a(n)."
Result: PROVED
Idea of the proof: The Delannoy numbers D(i,j) obey the same rule "west + north-west + north".
The rule is linear and does not care about shifts, so the average of the two shifted arrays
D(i+2,j) and D(i,j+2) obeys it as well. On the border this average is (D(2,j) + 1)/2 = j^2 + j + 1,
which is exactly the prescribed border of m. Hence m is that average everywhere. On the main diagonal
the two shifted arrays agree, by the symmetry of D, and give the Delannoy number two steps off the diagonal.
-/
import Mathlib

namespace A026002

/-- Delannoy numbers (A008288 as a square array, rows and columns numbered from 0). -/
def D : ℕ → ℕ → ℕ
  | 0, _ => 1
  | _ + 1, 0 => 1
  | i + 1, j + 1 => D (i + 1) j + D i j + D i (j + 1)

/-- The Delannoy array with rows and columns numbered from 1, the numbering used in the name
of this sequence (its offset is 1 and its first term is `T 1 3 = 1`). -/
def T (i j : ℕ) : ℕ := D (i - 1) (j - 1)

/-- the sequence, `a(n) = T(n, n+2)` for `n ≥ 1`. -/
def a (n : ℕ) : ℕ := T n (n + 2)

#guard (List.range 9).map (fun n => a (n + 1)) = [1,7,41,231,1289,7183,40081,224143,1256465]

/-- The array of the conjecture, with rows and columns numbered from 0 (auxiliary). -/
def M : ℕ → ℕ → ℕ
  | 0, j => (j + 1) * j + 1
  | i + 1, 0 => (i + 2) * (i + 1) + 1
  | i + 1, j + 1 => M (i + 1) j + M i j + M i (j + 1)

/-- The array of the conjecture, with rows and columns numbered from 1. -/
def m (i j : ℕ) : ℕ := M (i - 1) (j - 1)

/-- `m` is the array described in the conjecture: first column, -/
theorem m_col (n : ℕ) (hn : 1 ≤ n) : m n 1 = n * (n - 1) + 1 := by
  obtain ⟨k, rfl⟩ := Nat.exists_eq_add_of_le' hn
  cases k <;> simp [m, M]

/-- first row, -/
theorem m_row (n : ℕ) (hn : 1 ≤ n) : m 1 n = n * (n - 1) + 1 := by
  obtain ⟨k, rfl⟩ := Nat.exists_eq_add_of_le' hn
  simp [m, M]

/-- and the recurrence. -/
theorem m_rec (i j : ℕ) (hi : 2 ≤ i) (hj : 2 ≤ j) :
    m i j = m i (j - 1) + m (i - 1) (j - 1) + m (i - 1) j := by
  obtain ⟨i, rfl⟩ := Nat.exists_eq_add_of_le' hi
  obtain ⟨j, rfl⟩ := Nat.exists_eq_add_of_le' hj
  simp [m, M]

theorem D_zero_right (i : ℕ) : D i 0 = 1 := by cases i <;> simp [D]

theorem D_symm : ∀ i j : ℕ, D i j = D j i
  | 0, j => by rw [D_zero_right]; simp [D]
  | i + 1, 0 => by simp [D]
  | i + 1, j + 1 => by
    simp only [D]
    rw [D_symm (i + 1) j, D_symm i j, D_symm i (j + 1)]
    ring

theorem D_succ (i j : ℕ) : D (i + 1) (j + 1) = D (i + 1) j + D i j + D i (j + 1) := by rw [D]

theorem D_one (j : ℕ) : D 1 j = 2 * j + 1 := by
  induction j with
  | zero => simp [D]
  | succ j ih =>
    have h : D 1 (j + 1) = D 1 j + D 0 j + D 0 (j + 1) := D_succ 0 j
    have h1 : D 0 j = 1 := by simp [D]
    have h2 : D 0 (j + 1) = 1 := by simp [D]
    rw [h, ih, h1, h2]; ring

theorem D_two (j : ℕ) : D 2 j = 2 * j * j + 2 * j + 1 := by
  induction j with
  | zero => simp [D]
  | succ j ih =>
    have h1 := D_one j
    have h2 := D_one (j + 1)
    have h : D 2 (j + 1) = D 2 j + D 1 j + D 1 (j + 1) := D_succ 1 j
    rw [h, ih, h1, h2]; ring

theorem M_eq : ∀ i j : ℕ, 2 * M i j = D (i + 2) j + D i (j + 2)
  | 0, j => by
    have h := D_two j
    simp only [M, Nat.zero_add]
    rw [h]
    simp only [D]
    ring
  | i + 1, 0 => by
    have h := D_two (i + 1)
    rw [D_symm (i + 1) (0 + 2), Nat.zero_add, h, D_zero_right]
    simp only [M]
    ring
  | i + 1, j + 1 => by
    have h1 := M_eq (i + 1) j
    have h2 := M_eq i j
    have h3 := M_eq i (j + 1)
    have e1 : D (i + 1 + 2) (j + 1) = D (i + 1 + 2) j + D (i + 2) j + D (i + 2) (j + 1) := D_succ (i + 2) j
    have e2 : D (i + 1) (j + 1 + 2) = D (i + 1) (j + 2) + D i (j + 2) + D i (j + 1 + 2) := D_succ i (j + 2)
    rw [e1, e2]
    simp only [M]
    omega

/-- the conjecture -/
theorem conjecture : ∀ n : ℕ, 1 ≤ n → m n n = a n := by
  intro n hn
  obtain ⟨k, rfl⟩ := Nat.exists_eq_add_of_le' hn
  have h := M_eq k k
  have hs := D_symm (k + 2) k
  have e1 : m (k + 1) (k + 1) = M k k := by simp [m]
  have e2 : a (k + 1) = D k (k + 2) := by simp [a, T]
  rw [e1, e2]
  omega

end A026002

#print axioms A026002.conjecture
