/-
OEIS A133212: a(n) = 4*a(n-1) - 6*a(n-2) + 4*a(n-3), n > 3; a(0) = 1, a(1) = 4, a(2) = 12, a(3) = 32.
Conjecture (R. J. Mathar, Oct 23 2007), verbatim from the entry:
  "Conjecture: a(n) = 2*A038503(n+3) if n > 0."
  where A038503 is "Sum of every 4th entry of row n in Pascal's triangle, starting at 'n choose 0'".
Result: PROVED
Idea of the proof: for a function f put F(n,f) = Sum_k binomial(n,k) f(k). Pascal's rule says that F(n+1,f) = F(n,f+Ef),
  where E is the shift (Ef)(k) = f(k+1). Hence the fourth difference of F(n,f) in n is F(n,E^4 f), and this is
  F(n,f) again when f has period 4. That is exactly the recurrence F(n+4) = 4F(n+3) - 6F(n+2) + 4F(n+1).
  Taking for f the indicator function of the multiples of 4 gives A038503, so both sides of the conjecture
  satisfy the same recurrence, and they agree for n = 1, 2, 3.
-/
import Mathlib

namespace A133212

/-- the sequence, by its defining recurrence -/
def a : ℕ → ℤ
  | 0 => 1
  | 1 => 4
  | 2 => 12
  | 3 => 32
  | n + 4 => 4 * a (n + 3) - 6 * a (n + 2) + 4 * a (n + 1)

/-- A038503: sum of every 4th entry of row `n` of Pascal's triangle, starting at `n choose 0` -/
def A038503 (n : ℕ) : ℕ := ∑ k ∈ (Finset.range (n + 1)).filter (fun k => 4 ∣ k), n.choose k

-- agreement with the OEIS data of both sequences
#guard (List.range 22).map a = [1,4,12,32,72,144,272,512,992,1984,4032,8192,16512,33024,65792,131072,
  261632,523264,1047552,2097152,4196352,8392704]
#guard (List.range 24).map A038503 = [1,1,1,1,2,6,16,36,72,136,256,496,992,2016,4096,8256,16512,32896,
  65536,130816,261632,523776,1048576,2098176]

/-- binomial transform of `f` -/
def F (n : ℕ) (f : ℕ → ℤ) : ℤ := ∑ k ∈ Finset.range (n + 1), (n.choose k : ℤ) * f k

lemma F_succ (n : ℕ) (f : ℕ → ℤ) : F (n + 1) f = F n (fun k => f k + f (k + 1)) := by
  unfold F
  rw [Finset.sum_range_succ']
  have h1 : ∀ k ∈ Finset.range (n + 1), ((n + 1).choose (k + 1) : ℤ) * f (k + 1)
      = (n.choose k : ℤ) * f (k + 1) + (n.choose (k + 1) : ℤ) * f (k + 1) := by
    intro k _
    rw [Nat.choose_succ_succ]; push_cast; ring
  rw [Finset.sum_congr rfl h1, Finset.sum_add_distrib]
  have h2 : ∑ k ∈ Finset.range (n + 1), (n.choose k : ℤ) * (f k + f (k + 1))
      = ∑ k ∈ Finset.range (n + 1), (n.choose k : ℤ) * f k
        + ∑ k ∈ Finset.range (n + 1), (n.choose k : ℤ) * f (k + 1) := by
    rw [← Finset.sum_add_distrib]; exact Finset.sum_congr rfl fun k _ => by ring
  have h3 : ∑ k ∈ Finset.range (n + 1), (n.choose (k + 1) : ℤ) * f (k + 1) + (n.choose 0 : ℤ) * f 0
      = ∑ k ∈ Finset.range (n + 1), (n.choose k : ℤ) * f k := by
    rw [← Finset.sum_range_succ' (fun k => (n.choose k : ℤ) * f k) (n + 1), Finset.sum_range_succ]
    simp
  rw [h2, ← h3]
  simp
  ring

lemma F_rec (n : ℕ) (f : ℕ → ℤ) (hf : ∀ k, f (k + 4) = f k) :
    F (n + 4) f = 4 * F (n + 3) f - 6 * F (n + 2) f + 4 * F (n + 1) f := by
  have e4 : F (n + 4) f = F n (fun k => f k + 4 * f (k + 1) + 6 * f (k + 2) + 4 * f (k + 3) + f (k + 4)) := by
    rw [F_succ, F_succ, F_succ, F_succ]; congr 1; funext k; ring_nf
  have e3 : F (n + 3) f = F n (fun k => f k + 3 * f (k + 1) + 3 * f (k + 2) + f (k + 3)) := by
    rw [F_succ, F_succ, F_succ]; congr 1; funext k; ring_nf
  have e2 : F (n + 2) f = F n (fun k => f k + 2 * f (k + 1) + f (k + 2)) := by
    rw [F_succ, F_succ]; congr 1; funext k; ring_nf
  rw [e4, e3, e2, F_succ]
  unfold F
  rw [Finset.mul_sum, Finset.mul_sum, Finset.mul_sum, ← Finset.sum_sub_distrib, ← Finset.sum_add_distrib]
  refine Finset.sum_congr rfl fun k _ => ?_
  simp only [hf]; ring

/-- indicator function of the multiples of 4 -/
def ind (k : ℕ) : ℤ := if 4 ∣ k then 1 else 0

lemma A038503_eq (n : ℕ) : (A038503 n : ℤ) = F n ind := by
  unfold A038503 F ind
  rw [Finset.sum_filter]
  push_cast
  refine Finset.sum_congr rfl fun k _ => ?_
  split_ifs <;> simp

lemma ind_period (k : ℕ) : ind (k + 4) = ind k := by
  unfold ind
  simp

/-- the conjecture -/
theorem conjecture : ∀ n : ℕ, 0 < n → a n = 2 * (A038503 (n + 3) : ℤ) := by
  intro n
  induction n using Nat.strong_induction_on with
  | _ n ih =>
    intro hn
    match n, hn with
    | 1, _ => decide
    | 2, _ => decide
    | 3, _ => decide
    | m + 4, _ =>
      rw [a, ih (m + 3) (by omega) (by omega), ih (m + 2) (by omega) (by omega), ih (m + 1) (by omega) (by omega)]
      simp only [A038503_eq]
      have := F_rec (m + 3) ind ind_period
      rw [show m + 4 + 3 = m + 3 + 4 by ring, this, show m + 3 + 3 = m + 3 + 3 by rfl,
        show m + 2 + 3 = m + 3 + 2 by ring, show m + 1 + 3 = m + 3 + 1 by ring]
      ring

end A133212

#print axioms A133212.conjecture
