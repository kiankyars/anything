/-
OEIS A163617: a(2*n) = 2*a(n), a(2*n + 1) = 2*a(n) + 2 + (-1)^n, for all n in Z.
Conjecture (Velin Yanev, Dec 17 2016), verbatim from the entry:
  "Conjecture: a(n) = A003188(n) + (6*n + 1 - (-1)^n)/4."
Result: PROVED (for the terms of the sequence, n >= 0)
Idea of the proof: A003188(n) = n XOR floor(n/2) is the Gray code of n. Looking at the last binary
digit gives g(n) = 2*g(floor(n/2)) + (n + floor(n/2) mod 2). The number (6n+1-(-1)^n)/4 is 3n/2
rounded up. Both sides of the claim therefore satisfy the same doubling rules, and strong induction
on n finishes the proof.
-/
import Mathlib

namespace A163617

/-- A163617: `a(2n) = 2 a(n)`, `a(2n+1) = 2 a(n) + 2 + (-1)^n` (with `a(0) = 0`, which is forced by
the first rule at `n = 0`). -/
def a : ℕ → ℤ
  | 0 => 0
  | n + 1 =>
    if (n + 1) % 2 = 0 then 2 * a ((n + 1) / 2)
    else 2 * a ((n + 1) / 2) + 2 + (-1) ^ ((n + 1) / 2)
termination_by n => n
decreasing_by all_goals omega

-- agreement with the OEIS data
#guard (List.range 32).map a =
  [0,3,6,7,12,15,14,15,24,27,30,31,28,31,30,31,48,51,54,55,60,63,62,63,56,59,62,63,60,63,62,63]

/-- the two defining rules of the entry's name -/
theorem a_even (n : ℕ) : a (2 * n) = 2 * a n := by
  rcases n with _ | n
  · simp [a]
  · have h : 2 * (n + 1) = (2 * n + 1) + 1 := by ring
    rw [h, a, if_pos (by omega)]
    congr 2; omega

theorem a_odd (n : ℕ) : a (2 * n + 1) = 2 * a n + 2 + (-1) ^ n := by
  rw [a, if_neg (by omega)]
  have h : (2 * n + 1) / 2 = n := by omega
  rw [h]

/-- A003188, the binary reflected Gray code of `n`: `n XOR floor(n/2)`. -/
def gray (n : ℕ) : ℕ := n ^^^ (n / 2)

#guard (List.range 20).map gray = [0,1,3,2,6,7,5,4,12,13,15,14,10,11,9,8,24,25,27,26]

lemma gray_rec (m : ℕ) : gray m = 2 * gray (m / 2) + (m + m / 2) % 2 := by
  unfold gray
  have h1 : (m ^^^ m / 2) / 2 = m / 2 ^^^ m / 2 / 2 := Nat.xor_div_two
  have h2 : (m ^^^ m / 2) % 2 = (m + m / 2) % 2 := Nat.xor_mod_two_eq
  have := Nat.div_add_mod (m ^^^ m / 2) 2
  rw [h1, h2] at this
  exact this.symm

lemma main (n : ℕ) : a n = gray n + ((3 * n + n % 2) / 2 : ℕ) := by
  induction n using Nat.strong_induction_on with
  | _ n ih =>
    rcases Nat.eq_zero_or_pos n with rfl | hn
    · simp [a, gray]
    have ih' := ih (n / 2) (by omega)
    have hg := gray_rec n
    rcases Nat.even_or_odd' n with ⟨m, rfl | rfl⟩
    · have h2 : 2 * m / 2 = m := by omega
      rw [h2] at ih' hg
      rw [a_even, ih', hg]
      omega
    · have h2 : (2 * m + 1) / 2 = m := by omega
      rw [h2] at ih' hg
      rw [a_odd, ih', hg]
      rcases Nat.even_or_odd m with hm | hm
      · rw [hm.neg_one_pow]
        obtain ⟨r, rfl⟩ := hm
        omega
      · rw [hm.neg_one_pow]
        obtain ⟨r, rfl⟩ := hm
        omega

/-- the conjecture (the division by 4 is a division of rational numbers) -/
theorem conjecture (n : ℕ) :
    (a n : ℚ) = (gray n : ℚ) + (6 * (n : ℚ) + 1 - (-1) ^ n) / 4 := by
  have hm := main n
  rcases Nat.even_or_odd' n with ⟨r, h | h⟩
  · have h3 : (3 * n + n % 2) / 2 = 3 * r := by omega
    have hp : (-1 : ℚ) ^ n = 1 := by rw [h, pow_mul]; norm_num
    have hq : (n : ℚ) = 2 * r := by exact_mod_cast h
    rw [h3] at hm
    rw [hm, hp, hq]; push_cast; ring
  · have h3 : (3 * n + n % 2) / 2 = 3 * r + 2 := by omega
    have hp : (-1 : ℚ) ^ n = -1 := by rw [h, pow_succ, pow_mul]; norm_num
    have hq : (n : ℚ) = 2 * r + 1 := by exact_mod_cast h
    rw [h3] at hm
    rw [hm, hp, hq]; push_cast; ring

end A163617

#print axioms A163617.conjecture
