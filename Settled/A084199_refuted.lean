/-
OEIS A084199: Smallest prime q < prime(n) such that q+1 divides prime(n)+1, a(n) = 1 if no such q exists.

Conjecture in the entry (Reinhard Zumkeller, May 18 2003), verbatim:
  "Conjecture: A008578 is the range of values (or A000040 = range of values > 1)."
(A008578 = 1 together with the primes, A000040 = the primes.)

Result: DISPROVED.

Counterexample: the prime 5 is never a value (nor is 7, nor 11).
If 5+1 = 6 divides prime(n)+1, then 2+1 = 3 divides it as well, so the smallest q is 2, not 5.
If 7+1 = 8 divides prime(n)+1, then 3+1 = 4 divides it as well, so the smallest q is at most 3, not 7.
-/
import Mathlib

namespace A084199

/-- The value attached to the prime `p`: the smallest prime `q < p` with `q+1 ∣ p+1`, else 1. -/
def f (p : ℕ) : ℕ :=
  ((List.range p).find? (fun q => decide (q.Prime ∧ (q + 1) ∣ (p + 1)))).getD 1

/-- `a n` for `n ≥ 1` (offset 1): `prime(n)` is `Nat.nth Nat.Prime (n-1)`. -/
noncomputable def a (n : ℕ) : ℕ := f (Nat.nth Nat.Prime (n - 1))

-- the data of the entry (first 25 terms)
#guard ((List.range 98).filter (fun p => decide p.Prime)).map f =
  [1,1,2,3,2,1,2,3,2,2,3,1,2,3,2,2,2,1,3,2,1,3,2,2,13]

theorem f_spec {p m : ℕ} (hm : m ≠ 1) (h : f p = m) :
    (m + 1) ∣ (p + 1) ∧ ∀ q < m, q.Prime → ¬ (q + 1) ∣ (p + 1) := by
  unfold f at h
  cases hfind : (List.range p).find? (fun q => decide (q.Prime ∧ (q + 1) ∣ (p + 1))) with
  | none => rw [hfind] at h; simp at h; exact absurd h.symm hm
  | some q =>
    rw [hfind] at h
    simp only [Option.getD_some] at h
    subst h
    rw [List.find?_range_eq_some] at hfind
    obtain ⟨h1, _, h3⟩ := hfind
    simp only [decide_eq_true_eq] at h1
    refine ⟨h1.2, fun r hr hp hd => ?_⟩
    have := h3 r hr
    simp [hp, hd] at this

/-- 5 is not a value. -/
theorem f_ne_five (p : ℕ) : f p ≠ 5 := by
  intro h
  obtain ⟨h1, h2⟩ := f_spec (by norm_num) h
  exact h2 2 (by norm_num) Nat.prime_two (Dvd.dvd.trans (by norm_num) h1)

/-- 7 is not a value. -/
theorem f_ne_seven (p : ℕ) : f p ≠ 7 := by
  intro h
  obtain ⟨h1, h2⟩ := f_spec (by norm_num) h
  exact h2 3 (by norm_num) Nat.prime_three (Dvd.dvd.trans (by norm_num) h1)

/-- The conjecture "A008578 = {1} ∪ primes is the range of values" is false. -/
theorem conjecture_false :
    ¬ ({m : ℕ | ∃ n, 1 ≤ n ∧ a n = m} = {m : ℕ | m = 1 ∨ m.Prime}) := by
  intro h
  have h5 : (5 : ℕ) ∈ {m : ℕ | m = 1 ∨ m.Prime} := Or.inr (by norm_num)
  rw [← h] at h5
  obtain ⟨n, _, hn⟩ := h5
  exact f_ne_five _ hn

/-- The second form, "A000040 = range of values > 1", is false too. -/
theorem conjecture_false' :
    ¬ ({m : ℕ | 1 < m ∧ ∃ n, 1 ≤ n ∧ a n = m} = {m : ℕ | m.Prime}) := by
  intro h
  have h5 : (5 : ℕ) ∈ {m : ℕ | m.Prime} := by norm_num
  rw [← h] at h5
  obtain ⟨_, n, _, hn⟩ := h5
  exact f_ne_five _ hn

end A084199

#print axioms A084199.conjecture_false
#print axioms A084199.conjecture_false'
