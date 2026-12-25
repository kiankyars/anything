/-
OEIS A203299: Second elementary symmetric function of the first n terms of (2,2,3,3,4,4,5,5...).
Conjecture (R. J. Mathar, Oct 01 2016), verbatim from the entry:
  "Empirical: a(n) = n^3/3 +25*n^2/32 -23*n/24 -11/64 +n^4/32 +(-1)^n* (-n^2/32 -n/8 +11/64)."
Result: PROVED
Idea of the proof: Adding one more number y to a list raises the second elementary symmetric function
by y times the sum of the old list. The sum of the first 2m terms of 2,2,3,3,4,4,... is m(m+3).
So passing from 2m to 2m+1 and to 2m+2 terms adds two explicit polynomials in m, and the closed
form follows by induction on m, separately for even n = 2m and odd n = 2m+1.
-/
import Mathlib

namespace A203299

/-- the `n`-th term (`n = 1, 2, 3, ...`) of `2,2,3,3,4,4,5,5,...` -/
def x (n : ℕ) : ℕ := (n + 3) / 2

/-- second elementary symmetric function of the first `n` terms of `2,2,3,3,4,4,...` -/
def a (n : ℕ) : ℕ := ((Multiset.range n).map (fun i => x (i + 1))).esymm 2

-- agreement with the OEIS data
#guard (List.range 10).map (fun i => x (i + 1)) = [2,2,3,3,4,4,5,5,6,6]
#guard (List.range 14).map (fun i => a (i + 2)) = [4,16,37,77,133,223,338,506,710,990,1319,1751,2247,2877]

lemma esymm_two_cons (y : ℕ) (s : Multiset ℕ) :
    (y ::ₘ s).esymm 2 = s.esymm 2 + y * s.sum := by
  unfold Multiset.esymm
  rw [Multiset.powersetCard_cons, Multiset.map_add, Multiset.sum_add, Multiset.map_map]
  congr 1
  rw [Multiset.powersetCard_one, Multiset.map_map]
  have h := Multiset.sum_map_mul_left (s := s) (a := y) (f := fun i => i)
  simpa using h

/-- sum of the first `n` terms -/
def e (n : ℕ) : ℕ := ((Multiset.range n).map (fun i => x (i + 1))).sum

lemma e_succ (n : ℕ) : e (n + 1) = e n + x (n + 1) := by
  unfold e
  rw [Multiset.range_succ, Multiset.map_cons, Multiset.sum_cons]
  ring

lemma a_succ (n : ℕ) : a (n + 1) = a n + x (n + 1) * e n := by
  unfold a e
  rw [Multiset.range_succ, Multiset.map_cons, esymm_two_cons]

lemma both (m : ℕ) : (e (2 * m) : ℚ) = m * (m + 3) ∧
    (a (2 * m) : ℚ) = ((2 * m : ℕ) : ℚ) ^ 3 / 3 + 25 * ((2 * m : ℕ) : ℚ) ^ 2 / 32
      - 23 * ((2 * m : ℕ) : ℚ) / 24 - 11 / 64 + ((2 * m : ℕ) : ℚ) ^ 4 / 32
      + (-((2 * m : ℕ) : ℚ) ^ 2 / 32 - ((2 * m : ℕ) : ℚ) / 8 + 11 / 64) := by
  induction m with
  | zero =>
    have h0 : a (2 * 0) = 0 := by
      simp [a, Multiset.esymm, Multiset.powersetCard_zero_right]
    have h1 : e (2 * 0) = 0 := by simp [e]
    constructor
    · rw [h1]; norm_num
    · rw [h0]; norm_num
  | succ m ih =>
    obtain ⟨h1, h2⟩ := ih
    have hx1 : x (2 * m + 1) = m + 2 := by unfold x; omega
    have hx2 : x (2 * m + 1 + 1) = m + 2 := by unfold x; omega
    have he : e (2 * (m + 1)) = e (2 * m) + (m + 2) + (m + 2) := by
      rw [show 2 * (m + 1) = 2 * m + 1 + 1 by ring, e_succ, e_succ, hx1, hx2]
    have ha : a (2 * (m + 1)) = a (2 * m) + (m + 2) * e (2 * m) + (m + 2) * (e (2 * m) + (m + 2)) := by
      rw [show 2 * (m + 1) = 2 * m + 1 + 1 by ring, a_succ, a_succ, e_succ, hx1, hx2]
    constructor
    · rw [he]; push_cast; rw [h1]; ring
    · rw [ha]; push_cast; rw [h1, h2]; push_cast; ring

/-- The conjecture (it holds for all `n`; the entry starts at `n = 2`). -/
theorem conjecture (n : ℕ) :
    (a n : ℚ) = (n : ℚ) ^ 3 / 3 + 25 * (n : ℚ) ^ 2 / 32 - 23 * (n : ℚ) / 24 - 11 / 64
      + (n : ℚ) ^ 4 / 32 + (-1) ^ n * (-(n : ℚ) ^ 2 / 32 - (n : ℚ) / 8 + 11 / 64) := by
  rcases Nat.even_or_odd' n with ⟨m, rfl | rfl⟩
  · rw [(both m).2, pow_mul]
    norm_num
  · have hx1 : x (2 * m + 1) = m + 2 := by unfold x; omega
    have hs : (-1 : ℚ) ^ (2 * m + 1) = -1 := by rw [pow_succ, pow_mul]; norm_num
    rw [a_succ, hx1, hs]
    push_cast
    rw [(both m).1, (both m).2]
    push_cast
    ring

end A203299

#print axioms A203299.conjecture
