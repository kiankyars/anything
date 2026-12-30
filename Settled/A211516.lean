/-
OEIS A211516: Number of ordered triples (w,x,y) with all terms in {1,...,n} and w^2=x+y.
Conjecture (Velin Yanev, Nov 16 2021), verbatim from the entry:
  "Conjecture: a(n) = -(2*n + 5/3)*w(n) + w(n)^2 + (2/3)*w(n)^3 + (2*n + 5/6)*w(2*n) - (1/2)*w(2*n)^2 - (1/3)*w(2*n)^3, where w = A000196."
Result: PROVED   (A000196(n) is the integer part of the square root of n)
Idea of the proof: fix w and count the x with 1 <= x <= n and 1 <= w^2 - x <= n. If w^2 <= n
there are w^2 - 1 of them, if n < w^2 <= 2n there are 2n+1-w^2, and if w^2 > 2n there are none.
So a(n) is the sum of w^2-1 over 1 <= w <= s plus the sum of 2n+1-w^2 over s < w <= t, where s and
t are the integer square roots of n and 2n. The formula 1^2+...+m^2 = m^3/3+m^2/2+m/6 turns this
into the conjectured expression.
-/
import Mathlib

namespace A211516

/-- number of triples (w,x,y) with all terms in {1,...,n} and w^2 = x+y -/
def a (n : ℕ) : ℕ :=
  ((Finset.Icc 1 n ×ˢ Finset.Icc 1 n ×ˢ Finset.Icc 1 n).filter
    (fun p => p.1 ^ 2 = p.2.1 + p.2.2)).card

-- agreement with the OEIS data (offset 0)
#guard (List.range 36).map a =
  [0,0,1,3,3,5,7,9,12,14,16,18,20,24,28,32,34,36,39,43,47,51,55,59,63,
   67,71,75,79,83,87,91,96,102,108,114]

/-- number of pairs for a fixed w -/
def c (n w : ℕ) : ℕ :=
  ((Finset.Icc 1 n ×ˢ Finset.Icc 1 n).filter (fun q => w ^ 2 = q.1 + q.2)).card

lemma a_eq_sum (n : ℕ) : a n = ∑ w ∈ Finset.Icc 1 n, c n w := by
  unfold a c
  simp only [Finset.card_filter]
  rw [Finset.sum_product]

lemma c_eq (n w : ℕ) :
    c n w = min n (w ^ 2 - 1) + 1 - max 1 (w ^ 2 - n) := by
  unfold c
  rw [← Nat.card_Icc]
  refine Finset.card_nbij' (fun q => q.1) (fun x => (x, w ^ 2 - x)) ?_ ?_ ?_ ?_
  · intro q hq
    simp only [Finset.coe_filter, Finset.mem_product, Finset.mem_Icc, Set.mem_setOf_eq,
      Finset.coe_Icc, Set.mem_Icc] at hq ⊢
    omega
  · intro x hx
    simp only [Finset.coe_filter, Finset.mem_product, Finset.mem_Icc, Set.mem_setOf_eq,
      Finset.coe_Icc, Set.mem_Icc] at hx ⊢
    omega
  · intro q hq
    simp only [Finset.coe_filter, Finset.mem_product, Finset.mem_Icc, Set.mem_setOf_eq] at hq
    ext
    · rfl
    · simp only; omega
  · intro x hx
    rfl

/-- 1^2 + ... + m^2 as a rational polynomial -/
def P (m : ℕ) : ℚ := (m : ℚ) ^ 3 / 3 + (m : ℚ) ^ 2 / 2 + (m : ℚ) / 6

lemma part1 (n m : ℕ) (hm : m ≤ Nat.sqrt n) :
    ((∑ w ∈ Finset.Icc 1 m, c n w : ℕ) : ℚ) = P m - m := by
  induction m with
  | zero => simp [P]
  | succ m ih =>
    rw [Finset.sum_Icc_succ_top (by omega), Nat.cast_add, ih (by omega)]
    have h1 : (m + 1) ^ 2 ≤ n := by
      have := Nat.le_sqrt'.1 hm
      exact this
    have h0 : 1 ≤ (m + 1) ^ 2 := Nat.one_le_pow _ _ (by omega)
    have h2 : c n (m + 1) + 1 = (m + 1) ^ 2 := by
      rw [c_eq]; omega
    have h3 : ((c n (m + 1) : ℕ) : ℚ) + 1 = ((m : ℚ) + 1) ^ 2 := by exact_mod_cast h2
    have h4 : ((c n (m + 1) : ℕ) : ℚ) = ((m : ℚ) + 1) ^ 2 - 1 := by linarith
    rw [h4]
    unfold P
    push_cast
    ring

lemma part2 (n m : ℕ) (hs : Nat.sqrt n ≤ m) (hm : m ≤ Nat.sqrt (2 * n)) :
    ((∑ w ∈ Finset.Icc 1 m, c n w : ℕ) : ℚ) =
      P (Nat.sqrt n) - (Nat.sqrt n : ℕ) + (2 * n + 1) * ((m : ℚ) - (Nat.sqrt n : ℕ))
        - (P m - P (Nat.sqrt n)) := by
  induction m, hs using Nat.le_induction with
  | base => rw [part1 n _ le_rfl]; ring
  | succ m hs ih =>
    rw [Finset.sum_Icc_succ_top (by omega), Nat.cast_add, ih (by omega)]
    have h1 : (m + 1) ^ 2 ≤ 2 * n := Nat.le_sqrt'.1 hm
    have h0 : n < (m + 1) ^ 2 := Nat.sqrt_lt'.1 (by omega)
    have h2 : c n (m + 1) + (m + 1) ^ 2 = 2 * n + 1 := by
      rw [c_eq]; omega
    have h3 : ((c n (m + 1) : ℕ) : ℚ) + ((m : ℚ) + 1) ^ 2 = 2 * n + 1 := by exact_mod_cast h2
    have h4 : ((c n (m + 1) : ℕ) : ℚ) = 2 * n + 1 - ((m : ℚ) + 1) ^ 2 := by linarith
    rw [h4]
    unfold P
    push_cast
    ring

lemma part3 (n m : ℕ) (hm : Nat.sqrt (2 * n) ≤ m) :
    ∑ w ∈ Finset.Icc 1 m, c n w = ∑ w ∈ Finset.Icc 1 (Nat.sqrt (2 * n)), c n w := by
  induction m, hm using Nat.le_induction with
  | base => rfl
  | succ m hs ih =>
    rw [Finset.sum_Icc_succ_top (by omega), ih]
    have h0 : 2 * n < (m + 1) ^ 2 := Nat.sqrt_lt'.1 (by omega)
    have h2 : c n (m + 1) = 0 := by
      rw [c_eq]; omega
    rw [h2, Nat.add_zero]

lemma sqrt_le (n : ℕ) : Nat.sqrt (2 * n) ≤ n := by
  rcases Nat.eq_zero_or_pos n with h | h
  · subst h; simp
  · have : Nat.sqrt (2 * n) < n + 1 := by
      rw [Nat.sqrt_lt']
      nlinarith
    omega

/-- the conjecture, for every n >= 0, as an identity of rational numbers -/
theorem conjecture (n : ℕ) :
    (a n : ℚ) = -(2 * n + 5 / 3) * (Nat.sqrt n : ℚ) + (Nat.sqrt n : ℚ) ^ 2
      + (2 / 3) * (Nat.sqrt n : ℚ) ^ 3 + (2 * n + 5 / 6) * (Nat.sqrt (2 * n) : ℚ)
      - (1 / 2) * (Nat.sqrt (2 * n) : ℚ) ^ 2 - (1 / 3) * (Nat.sqrt (2 * n) : ℚ) ^ 3 := by
  rw [a_eq_sum, part3 n n (sqrt_le n),
    part2 n (Nat.sqrt (2 * n)) (Nat.sqrt_le_sqrt (by omega)) le_rfl]
  unfold P
  ring

end A211516

#print axioms A211516.conjecture
