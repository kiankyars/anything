/-
OEIS A171482: a(n) = a(a(n-1)) + a(n - a(n-1) - 2) with a(0) = a(1) = a(2) = 1.
Conjecture (Jaroslav Krizek, Dec 09 2009), verbatim from the entry:
  "Hofstadter-Conway-like sequence (see A004001). Conjecture 1: a(n) - a(n-1) = 0 or 1."
(The same comment continues with a separate "Conjecture 2: lim n ->infinity a(n)/n = 1/3", which is NOT treated here.)
Result: Conjecture 1 PROVED
Idea of the proof: Induction on n. Compare a(n+1) = a(a(n)) + a(n-1-a(n)) with a(n) = a(a(n-1)) + a(n-2-a(n-1)).
If a(n) = a(n-1), the first summands agree and the second ones are neighbouring terms of the sequence.
If a(n) = a(n-1) + 1, the second summands agree and the first ones are neighbouring terms.
In both cases the difference is a difference of two earlier neighbours, hence 0 or 1.
The same induction gives a(n) <= n-1 for n >= 2, so the recursion never refers to a negative index.
-/
import Mathlib

namespace A171482

/-- The recursion, carrying along the bound that makes it well-founded. -/
def aux (n : ℕ) : {x : ℕ // 1 ≤ x ∧ x ≤ max 1 n} :=
  if h : n < 3 then ⟨1, by omega⟩
  else
    match aux (n - 1) with
    | ⟨x, hx⟩ => ⟨(aux x).1 + (aux (n - x - 2)).1, by
        have h1 := (aux x).2
        have h2 := (aux (n - x - 2)).2
        omega⟩
termination_by n
decreasing_by all_goals omega

/-- the sequence -/
def a (n : ℕ) : ℕ := (aux n).1

#guard (List.range 51).map a = [1,1,1,2,2,2,2,3,4,4,4,4,4,5,5,6,6,6,6,6,6,7,8,9,9,9,10,10,10,10,10,
  10,10,11,11,12,12,13,14,14,14,14,15,16,16,16,16,16,16,16,16]

/-- the initial values of the definition -/
theorem a_init (n : ℕ) (h : n < 3) : a n = 1 := by
  unfold a; rw [aux]; simp [h]

/-- the recursion of the definition -/
theorem a_rec (n : ℕ) (h : 3 ≤ n) : a n = a (a (n - 1)) + a (n - a (n - 1) - 2) := by
  have h' : ¬ n < 3 := by omega
  conv_lhs => unfold a; rw [aux]
  simp only [h']
  rfl

theorem step : ∀ n : ℕ, (a (n + 1) = a n ∨ a (n + 1) = a n + 1) ∧ (2 ≤ n → a n + 1 ≤ n) := by
  intro n
  induction n using Nat.strong_induction_on with
  | _ n ih =>
    have hb : 2 ≤ n → a n + 1 ≤ n := by
      intro hn
      rcases Nat.lt_or_ge n 3 with h | h
      · rw [a_init n h]; omega
      · have h1 := ih (n - 1) (by omega)
        have h2 := h1.2 (by omega)
        have h3 := h1.1
        rw [show n - 1 + 1 = n by omega] at h3
        omega
    refine ⟨?_, hb⟩
    rcases Nat.lt_or_ge n 2 with h | h
    · rw [a_init n (by omega), a_init (n + 1) (by omega)]; simp
    · have hr := a_rec (n + 1) (by omega)
      rw [Nat.add_sub_cancel] at hr
      rcases Nat.lt_or_ge n 3 with h3 | h3
      · have : n = 2 := by omega
        subst this
        rw [a_init 2 (by omega)] at hr ⊢
        rw [a_init 1 (by omega), a_init (2 + 1 - 1 - 2) (by omega)] at hr
        omega
      · have hr' := a_rec n h3
        have hb' := hb h
        have h1 := ih (n - 1) (by omega)
        have h2 := h1.2 (by omega)
        have h4 := h1.1
        rw [show n - 1 + 1 = n by omega] at h4
        generalize hx : a (n - 1) = x at *
        rcases h4 with h4 | h4
        · -- a n = a (n-1)
          have h5 := (ih (n - x - 2) (by omega)).1
          rw [h4, show n + 1 - x - 2 = n - x - 2 + 1 by omega] at hr
          omega
        · -- a n = a (n-1) + 1
          have h5 := (ih x (by omega)).1
          rw [h4, show n + 1 - (x + 1) - 2 = n - x - 2 by omega] at hr
          omega

/-- The index `n - a(n-1) - 2` in the recursion is never negative. -/
theorem index_nonneg (n : ℕ) (hn : 3 ≤ n) : a (n - 1) + 2 ≤ n := by
  have := (step (n - 1)).2 (by omega)
  omega

/-- the conjecture (Conjecture 1 of the entry) -/
theorem conjecture : ∀ n : ℕ, 1 ≤ n → (a n : ℤ) - a (n - 1) = 0 ∨ (a n : ℤ) - a (n - 1) = 1 := by
  intro n hn
  have h := (step (n - 1)).1
  rw [show n - 1 + 1 = n by omega] at h
  omega

end A171482

#print axioms A171482.conjecture
