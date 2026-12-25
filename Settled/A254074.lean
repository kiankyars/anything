/-
OEIS A254074: Numbers k such that the decimal expansions of both k and k^2 have 5 as the digit with the smallest value and 9 as the digit with the largest value.
Conjecture (Chai Wah Wu, Sep 10 2017), verbatim from the entry:
  "Conjecture: no term is a multiple of 5."
Result: PROVED
Idea of the proof: A multiple of 5 ends in the digit 0 or 5. A term has no digit
below 5, so a term divisible by 5 would have to end in 5. But the square of a number
ending in 5 always ends in 25, so the square contains the digit 2, which is smaller
than 5. This contradicts the requirement that 5 is the smallest digit of the square.
-/
import Mathlib

namespace A254074

/-- 5 is the smallest and 9 is the largest digit in the decimal expansion of `m`. -/
def MinFiveMaxNine (m : ℕ) : Prop :=
  (5 ∈ Nat.digits 10 m ∧ ∀ d ∈ Nat.digits 10 m, 5 ≤ d) ∧
  (9 ∈ Nat.digits 10 m ∧ ∀ d ∈ Nat.digits 10 m, d ≤ 9)

instance (m : ℕ) : Decidable (MinFiveMaxNine m) := by
  unfold MinFiveMaxNine; infer_instance

/-- `k` is a term of the sequence: both `k` and `k^2` have smallest digit 5 and largest digit 9. -/
def IsTerm (k : ℕ) : Prop := MinFiveMaxNine k ∧ MinFiveMaxNine (k ^ 2)

instance (k : ℕ) : Decidable (IsTerm k) := by
  unfold IsTerm; infer_instance

-- agreement with the OEIS data
#guard [759576, 97759786, 97957576, 887579686, 987759576, 987859786, 7599859786,
  7679576587, 8756697886, 8766958976, 9775989867, 9897756766, 9978965766,
  76797588887, 88766997576, 97978858887, 99777685676, 99789658666, 99879856766,
  767897685676, 869866586666].all (fun k => decide (IsTerm k))
#guard (List.range 100000).all (fun k => decide (¬ IsTerm k))

/-- the conjecture: no term of the sequence is a multiple of 5 -/
theorem conjecture : ∀ k : ℕ, IsTerm k → ¬ 5 ∣ k := by
  rintro k ⟨⟨⟨h5, hmin⟩, -⟩, ⟨⟨h5', hmin'⟩, -⟩⟩ hdvd
  have hk0 : k ≠ 0 := by
    rintro rfl
    simp at h5
  have hlast : k % 10 ∈ Nat.digits 10 k := by
    rw [Nat.digits_def' (by norm_num) (Nat.pos_of_ne_zero hk0)]
    exact List.mem_cons_self
  have h1 := hmin _ hlast
  have h2 : k % 10 = 5 := by omega
  obtain ⟨t, ht⟩ : ∃ t, k = 10 * t + 5 := ⟨k / 10, by omega⟩
  have hsq : k ^ 2 = 10 * (10 * (t * t + t) + 2) + 5 := by subst ht; ring
  have hd : 2 ∈ Nat.digits 10 (k ^ 2) := by
    rw [hsq, Nat.digits_def' (by norm_num) (by omega)]
    apply List.mem_cons_of_mem
    have e1 : (10 * (10 * (t * t + t) + 2) + 5) / 10 = 10 * (t * t + t) + 2 := by omega
    rw [e1, Nat.digits_def' (by norm_num) (by omega)]
    have e2 : (10 * (t * t + t) + 2) % 10 = 2 := by omega
    rw [e2]
    exact List.mem_cons_self
  have := hmin' _ hd
  omega

end A254074

#print axioms A254074.conjecture
