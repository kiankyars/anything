/-
OEIS A233656: a(n) = 3*a(n-1) - 2*(n-1), with a(0) = 1.
Conjecture (Richard R. Forberg, the author of the entry, Dec 14 2013), verbatim from the entry:
  "Conjecture: Last digit of a(n) has repeating pattern of 20 digits as follows: {1, 3, 7, 7, 5, 7, 1, 1, 9, 1, 5, 5, 3, 5, 9, 9, 7, 9, 3, 3}, with an equal frequency of the five odd digits."
Result: PROVED
Idea of the proof: the last digit of a(n+1) = 3*a(n) - 2*n depends only on the last digit of a(n)
and on n modulo 10. So the pair (last digit of a(n), n mod 20) moves through a finite table;
running once through the 20 residues of n modulo 20 reproduces the listed digits and returns to
the starting digit 1, so the pattern repeats for ever. In the list every odd digit occurs 4 times.
-/
import Mathlib

namespace A233656

/-- a(0) = 1 and a(n) = 3*a(n-1) - 2*(n-1); written with n+1 in place of n. Values are integers,
so the subtraction is the ordinary one. -/
def a : ℕ → ℤ
  | 0 => 1
  | n + 1 => 3 * a n - 2 * (((n + 1 : ℕ) : ℤ) - 1)

-- agreement with the OEIS data
#guard (List.range 30).map a =
  [1,3,7,17,45,127,371,1101,3289,9851,29535,88585,265733,797175,2391499,
   7174469,21523377,64570099,193710263,581130753,1743392221,5230176623,
   15690529827,47071589437,141214768265,423644304747,1270932914191,3812798742521,
   11438396227509,34315188682471]

/-- the 20 digits listed in the conjecture -/
def pattern : List ℤ := [1, 3, 7, 7, 5, 7, 1, 1, 9, 1, 5, 5, 3, 5, 9, 9, 7, 9, 3, 3]

/-- the conjecture: the last digit of a(n) is the entry number n mod 20 of the listed pattern,
for every n, the terms are positive (so that "last digit" is the remainder modulo 10), and each of
the five odd digits occurs equally often (4 times) in the pattern of length 20. -/
theorem conjecture :
    (∀ n : ℕ, 0 < a n ∧ a n % 10 = pattern.getD (n % 20) 0) ∧
    pattern.length = 20 ∧
    (∀ d ∈ [(1 : ℤ), 3, 5, 7, 9], pattern.count d = 4) := by
  refine ⟨?_, by decide, by decide⟩
  have pos : ∀ n : ℕ, (n : ℤ) + 1 ≤ a n := by
    intro n
    induction n with
    | zero => simp [a]
    | succ n ih =>
      simp only [a]
      push_cast
      linarith
  intro n
  refine ⟨by have := pos n; omega, ?_⟩
  induction n with
  | zero => simp [a, pattern]
  | succ n ih =>
    have hr : n % 20 < 20 := Nat.mod_lt _ (by norm_num)
    have hs : (n + 1) % 20 = (n % 20 + 1) % 20 := by omega
    rw [hs]
    simp only [a]
    push_cast
    generalize hq : n % 20 = r at *
    interval_cases r <;> simp [pattern] at ih ⊢ <;> omega

end A233656

#print axioms A233656.conjecture
