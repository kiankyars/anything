/-
OEIS A025060: Numbers of the form i*j + j*k + k*i, where 1 <= i < j < k.
Conjecture (Jon Perry, Apr 21 2013), verbatim from the entry:
  "Conjecture: If i, j and k are allowed to be negative, but not zero, and are still distinct, then the sequence is all the integers."
Result: PROVED
Idea of the proof: Choose i and j with i + j = 1, say i = t and j = 1 - t. Then
i*j + j*k + k*i = t*(1 - t) + k, so k = N + t*(t - 1) produces the integer N, whatever t is.
Taking t = |N| + 3 makes the three numbers nonzero and pairwise different, because then
k is at least t + 1 (so it is larger than i > 0 > j).
-/
import Mathlib

namespace A025060

/-- The set listed by the sequence: numbers `i*j + j*k + k*i` with `1 ≤ i < j < k`. -/
def A : Set ℤ := {N | ∃ i j k : ℤ, 1 ≤ i ∧ i < j ∧ j < k ∧ i * j + j * k + k * i = N}

/-- The variant of the conjecture: `i, j, k` are integers, not zero, and distinct. -/
def V : Set ℤ := {N | ∃ i j k : ℤ, i ≠ 0 ∧ j ≠ 0 ∧ k ≠ 0 ∧ i ≠ j ∧ j ≠ k ∧ i ≠ k ∧
  i * j + j * k + k * i = N}

/-- A computable list of the terms up to `B`, used only to compare with the OEIS data. -/
def terms (B : ℕ) : List ℕ :=
  (List.range (B + 1)).filter fun N =>
    (List.range (B + 1)).any fun i => (List.range (B + 1)).any fun j =>
      decide (1 ≤ i ∧ i < j ∧ i * j < N) && decide ((N - i * j) % (i + j) = 0 ∧
        j < (N - i * j) / (i + j))

#guard terms 56 = [11,14,17,19,20,23,26,27,29,31,32,34,35,36,38,39,41,43,44,46,47,49,50,
  51,52,53,54,55,56]

/-- The original sequence is contained in the variant. -/
theorem A_subset_V : A ⊆ V := by
  rintro N ⟨i, j, k, h1, h2, h3, h⟩
  exact ⟨i, j, k, by omega, by omega, by omega, by omega, by omega, by omega, h⟩

/-- the conjecture: every integer has the form `i*j + j*k + k*i` with distinct nonzero
integers `i, j, k`. -/
theorem conjecture : V = Set.univ := by
  ext N
  simp only [Set.mem_univ, iff_true]
  have h0 : 0 ≤ |N| := abs_nonneg N
  have h1 : -|N| ≤ N := neg_abs_le N
  have hk : |N| + 3 < N + (|N| + 3) * (|N| + 2) := by nlinarith
  refine ⟨|N| + 3, -(|N| + 2), N + (|N| + 3) * (|N| + 2), ?_, ?_, ?_, ?_, ?_, ?_, ?_⟩
  · omega
  · omega
  · intro h; linarith
  · omega
  · intro h; linarith
  · intro h; linarith
  · ring

end A025060

#print axioms A025060.conjecture
