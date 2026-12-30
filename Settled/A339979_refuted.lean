/-
OEIS A339979: Coreful Zumkeller numbers: numbers whose set of coreful divisors can be partitioned into two disjoint
sets of equal sum. (A coreful divisor d of k is a divisor with the same set of prime factors as k.)
Conjecture (Ivan N. Ianakiev, Jun 01 2026), verbatim from the entry:
  "Proposition: If k is a term, then so is 2*k. Conjecture: The present sequence coincides with the coreful half-Zumkeller
   numbers; i.e., the numbers whose set of proper coreful divisors can be partitioned into two disjoint sets of equal sum."
Result: DISPROVED
Counterexample: k = 3375 = 15^3. Its proper coreful divisors are 15, 45, 75, 135, 225, 375, 675, 1125, and
75 + 135 + 1125 = 15 + 45 + 225 + 375 + 675 = 1335, so 3375 is coreful half-Zumkeller. All coreful divisors together
(3375 included) have the odd sum 6045, so 3375 is not a coreful Zumkeller number.
The squarefree numbers, which have no proper coreful divisor at all, are excluded here (`Nonempty` in `IsHalf`), so that the
refutation does not rest on the empty partition. Up to 5000 the number 3375 is the only counterexample (search by program).
The two sequences also differ in the other direction: 99225 = 315^2 is a term, but its proper coreful divisors have an odd sum.
-/
import Mathlib

namespace A339979

/-- The coreful divisors of `n`: the divisors with the same set of prime factors as `n`. -/
def coreful (n : ℕ) : Finset ℕ := n.divisors.filter (fun d => d.primeFactors = n.primeFactors)

/-- `S` can be partitioned into two disjoint sets (`A` and the rest) of equal sum. -/
def Splits (S : Finset ℕ) : Prop := ∃ A ∈ S.powerset, A.sum id = (S \ A).sum id

instance (S : Finset ℕ) : Decidable (Splits S) := by unfold Splits; infer_instance

/-- Coreful Zumkeller numbers (the present sequence). -/
def IsTerm (n : ℕ) : Prop := 0 < n ∧ Splits (coreful n)

/-- Coreful half-Zumkeller numbers: only the proper coreful divisors are used. -/
def IsHalf (n : ℕ) : Prop := 0 < n ∧ ((coreful n).erase n).Nonempty ∧ Splits ((coreful n).erase n)

instance (n : ℕ) : Decidable (IsTerm n) := by unfold IsTerm; infer_instance

-- agreement with the OEIS data: all terms up to 400
#guard (List.range 401).filter (fun n => decide (IsTerm n)) = [36,72,144,180,200,252,288,324,360,392,396,400]

lemma core (d : ℕ) (hd : d ∣ 3375) : d.primeFactors = Nat.primeFactors 3375 ↔ 15 ∣ d := by
  have hd0 : d ≠ 0 := by rintro rfl; norm_num at hd
  constructor
  · intro h
    have h3 : 3 ∈ d.primeFactors := by
      rw [h]; exact Nat.mem_primeFactors.2 ⟨by norm_num, by norm_num, by norm_num⟩
    have h5 : 5 ∈ d.primeFactors := by
      rw [h]; exact Nat.mem_primeFactors.2 ⟨by norm_num, by norm_num, by norm_num⟩
    have a := Nat.dvd_of_mem_primeFactors h3
    have b := Nat.dvd_of_mem_primeFactors h5
    omega
  · intro h
    apply Finset.Subset.antisymm (Nat.primeFactors_mono hd (by norm_num))
    intro p hp
    have hp' := Nat.mem_primeFactors.1 hp
    have h15 : p ∣ 15 := hp'.1.dvd_of_dvd_pow (show p ∣ 15 ^ 3 from by norm_num; exact hp'.2.1)
    exact Nat.mem_primeFactors.2 ⟨hp'.1, h15.trans h, hd0⟩

lemma coreful_eq : coreful 3375 = {15, 45, 75, 135, 225, 375, 675, 1125, 3375} := by
  have h1 : coreful 3375 = (Nat.divisors 3375).filter (fun d => 15 ∣ d) := by
    unfold coreful
    apply Finset.filter_congr
    intro d hd
    exact core d (Nat.dvd_of_mem_divisors hd)
  rw [h1]
  decide +kernel

theorem not_term : ¬ IsTerm 3375 := by
  rintro ⟨-, A, hA, h⟩
  have h2 : (coreful 3375 \ A).sum id + A.sum id = (coreful 3375).sum id :=
    Finset.sum_sdiff (Finset.mem_powerset.1 hA)
  have h3 : (coreful 3375).sum id = 6045 := by rw [coreful_eq]; decide +kernel
  rw [← h, h3, ← two_mul] at h2
  have h4 := congrArg (· % 2) h2
  simp at h4

theorem half : IsHalf 3375 := by
  unfold IsHalf
  rw [coreful_eq]
  refine ⟨by norm_num, ⟨15, by decide +kernel⟩, {75, 135, 1125}, by decide +kernel, by decide +kernel⟩

/-- The conjecture is false. -/
theorem conjecture_false : ¬ ∀ n : ℕ, IsTerm n ↔ IsHalf n := fun H => not_term ((H 3375).2 half)

end A339979

#print axioms A339979.conjecture_false
