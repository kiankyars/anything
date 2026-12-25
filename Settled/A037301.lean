/-
OEIS A037301: Numbers whose base-2 and base-3 expansions have the same digit sum.
Conjecture (Thomas König, Aug 15 2020), verbatim from the entry:
  "a(5) = 10, a(6) = 11, a(7) = 12 and a(8) = 13 is the first time that four consecutive terms appear in this sequence. Conjecture: There is no occurrence of five or more consecutive terms of a(n). Tested by exhaustive search up to a(n) = 3^29."
Result: PROVED
Idea of the proof: Among any five consecutive integers n, ..., n+4 there is a number m of the form 4q+2 whose
predecessor m-1 = 4q+1 is also in the block. In binary, 4q+1 ends in 01 and 4q+2 ends in 10, so the two numbers have the
same binary digit sum. The ternary digit sum of a number has the same parity as the number itself (because 3 is odd),
so the ternary digit sums of m-1 and m have different parity and cannot be equal. Hence m-1 and m are never both in the
sequence, and a run of consecutive integers in the sequence has length at most four.
-/
import Mathlib

namespace A037301

/-- `n` is a term of the sequence: its base-2 and base-3 expansions have the same digit sum. -/
def IsTerm (n : ℕ) : Prop := (Nat.digits 2 n).sum = (Nat.digits 3 n).sum

instance : DecidablePred IsTerm := fun n => by unfold IsTerm; infer_instance

-- agreement with the OEIS data (all listed terms)
#guard (List.range 319).filter (fun n => decide (IsTerm n)) =
  [0,1,6,7,10,11,12,13,18,19,21,36,37,46,47,58,59,60,61,86,92,102,103,
   114,115,120,121,166,167,172,173,180,181,198,199,216,217,222,223,261,
   273,282,283,285,298,299,300,301,306,307,309,318]

/-- `4q+1` and `4q+2` have the same binary digit sum. -/
lemma binary_sum (q : ℕ) : (Nat.digits 2 (4 * q + 1)).sum = (Nat.digits 2 (4 * q + 2)).sum := by
  have h1 : Nat.digits 2 (4 * q + 1) = 1 :: Nat.digits 2 (2 * q) := by
    rw [Nat.digits_def' (by norm_num) (by omega)]
    congr 1
    · omega
    · congr 1; omega
  have h2 : Nat.digits 2 (4 * q + 2) = 0 :: Nat.digits 2 (2 * q + 1) := by
    rw [Nat.digits_def' (by norm_num) (by omega)]
    congr 1
    · omega
    · congr 1; omega
  have h3 : Nat.digits 2 (2 * q + 1) = 1 :: Nat.digits 2 q := by
    rw [Nat.digits_def' (by norm_num) (by omega)]
    congr 1
    · omega
    · congr 1; omega
  have h4 : (Nat.digits 2 (2 * q)).sum = (Nat.digits 2 q).sum := by
    rcases Nat.eq_zero_or_pos q with h | h
    · subst h; simp
    · rw [Nat.digits_def' (by norm_num) (by omega)]
      have e1 : 2 * q % 2 = 0 := by omega
      have e2 : 2 * q / 2 = q := by omega
      rw [e1, e2]; simp
  rw [h1, h2, h3]
  simp [h4]

/-- The ternary digit sum has the parity of the number. -/
lemma ternary_parity (n : ℕ) : (Nat.digits 3 n).sum % 2 = n % 2 :=
  (Nat.modEq_digits_sum 2 3 (by norm_num) n).symm

/-- `4q+1` and `4q+2` are never both terms. -/
lemma not_both (q : ℕ) : ¬ (IsTerm (4 * q + 1) ∧ IsTerm (4 * q + 2)) := by
  rintro ⟨h1, h2⟩
  unfold IsTerm at h1 h2
  have h := binary_sum q
  have p1 := ternary_parity (4 * q + 1)
  have p2 := ternary_parity (4 * q + 2)
  rw [← h1] at p1
  rw [← h2, ← h] at p2
  omega

/-- The conjecture: no block of five or more consecutive integers consists of terms of the sequence. -/
theorem conjecture : ∀ n L : ℕ, 5 ≤ L → ¬ (∀ i < L, IsTerm (n + i)) := by
  intro n L hL h
  have key : ∀ m, n ≤ m → m ≤ n + 4 → IsTerm m := by
    intro m h1 h2
    have := h (m - n) (by omega)
    rwa [show n + (m - n) = m by omega] at this
  obtain ⟨q, hq1, hq2⟩ : ∃ q, n ≤ 4 * q + 1 ∧ 4 * q + 2 ≤ n + 4 := by
    refine ⟨(n + 2) / 4, ?_, ?_⟩ <;> omega
  exact not_both q ⟨key _ hq1 (by omega), key _ (by omega) hq2⟩

/-- The run 10, 11, 12, 13 mentioned in the entry: runs of length four do occur. -/
theorem four_occur : ∀ i < 4, IsTerm (10 + i) := by decide

/-- The same statement for the increasing enumeration `a 0 < a 1 < ...` of the terms: five successive terms are
never five consecutive integers. -/
theorem conjecture_enumerated (a : ℕ → ℕ) (ha : ∀ n, IsTerm (a n)) :
    ¬ ∃ k, a (k + 1) = a k + 1 ∧ a (k + 2) = a k + 2 ∧ a (k + 3) = a k + 3 ∧ a (k + 4) = a k + 4 := by
  rintro ⟨k, h1, h2, h3, h4⟩
  refine conjecture (a k) 5 le_rfl ?_
  intro i hi
  interval_cases i
  · exact ha k
  · rw [← h1]; exact ha _
  · rw [← h2]; exact ha _
  · rw [← h3]; exact ha _
  · rw [← h4]; exact ha _

end A037301

#print axioms A037301.conjecture
