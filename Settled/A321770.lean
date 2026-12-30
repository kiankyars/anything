/-
OEIS A321770: Consider the tree of triples P(n, k) with n > 0 and 0 < k <= 3^(n-1), such that P(1, 1) = [3; 4; 5] and each triple t on some row branches to the triples A*t, B*t, C*t on the next row (with A = [1, -2, 2; 2, -1, 2; 2, -2, 3], B = [1, 2, 2; 2, 1, 2; 2, 2, 3] and C = [-1, 2, 2; -2, 1, 2; -2, 2, 3]); T(n, k) is the third component of P(n, k).
Conjecture (Rémy Sigrist, Nov 18 2018), verbatim from the entry:
  "Empirically:
   - T(n, 1) = A001844(n),
   - T(n, (3^(n-1) + 1)/2) = A001653(n+1),
   - T(n, 3^(n-1)) = A053755(n)."
Result: PROVED
Idea of the proof: The first, middle and last position of a row are reached by always taking the same
branch A, B or C. Along A the triple is (2n+1, 2n(n+1), 2n(n+1)+1), along C it is
(4n^2-1, 4n, 4n^2+1); both follow by induction. Along B the sum x of the two legs and the hypotenuse s
change to 3x+4s and 2x+3s, which is the step from one solution of x^2 = 2s^2 - 1 to the next. A descent
argument shows that this step produces all solutions, so the hypotenuses are exactly the numbers s
such that 2s^2 - 1 is a square, in increasing order (this is the definition of A001653).
-/
import Mathlib

namespace A321770

open Matrix

def MA : Matrix (Fin 3) (Fin 3) ℤ := !![1, -2, 2; 2, -1, 2; 2, -2, 3]
def MB : Matrix (Fin 3) (Fin 3) ℤ := !![1, 2, 2; 2, 1, 2; 2, 2, 3]
def MC : Matrix (Fin 3) (Fin 3) ℤ := !![-1, 2, 2; -2, 1, 2; -2, 2, 3]

/-- the tree with levels and positions counted from `0`: the children of position `j` are the
positions `3j`, `3j+1`, `3j+2` of the next level, obtained with the matrices `A`, `B`, `C` -/
def tree : ℕ → ℕ → (Fin 3 → ℤ)
  | 0, _ => ![3, 4, 5]
  | n + 1, j =>
    (if j % 3 = 0 then MA else if j % 3 = 1 then MB else MC) *ᵥ tree n (j / 3)

/-- `P(n, k)` for `n > 0` and `0 < k ≤ 3^(n-1)` -/
def P (n k : ℕ) : Fin 3 → ℤ := tree (n - 1) (k - 1)

/-- `T(n, k)` is the third component of `P(n, k)` -/
def T (n k : ℕ) : ℤ := P n k 2

#guard (List.range 4).map (fun n => (List.range (3 ^ n)).map (fun k => T (n + 1) (k + 1))) =
  [[5], [13, 29, 17], [25, 73, 53, 89, 169, 85, 65, 97, 37],
   [41,137,109,233,425,205,193,305,125,185,505,349,505,985,509,337,481,173,149,373,241,277,565,305,157,205,65]]

/-- A001844: centered square numbers `2n(n+1)+1` -/
def A001844 (n : ℕ) : ℕ := 2 * n * (n + 1) + 1

/-- A053755: `4n^2 + 1` -/
def A053755 (n : ℕ) : ℕ := 4 * n ^ 2 + 1

/-- A001653: numbers `k` such that `2k^2 - 1` is a square (in increasing order, offset 1) -/
noncomputable def A001653 (n : ℕ) : ℕ := Nat.nth (fun k => IsSquare (2 * (k : ℤ) ^ 2 - 1)) (n - 1)

/-! ### The three matrices -/

lemma MA_apply (v : Fin 3 → ℤ) : (MA *ᵥ v) 0 = v 0 - 2 * v 1 + 2 * v 2 ∧
    (MA *ᵥ v) 1 = 2 * v 0 - v 1 + 2 * v 2 ∧ (MA *ᵥ v) 2 = 2 * v 0 - 2 * v 1 + 3 * v 2 := by
  refine ⟨?_, ?_, ?_⟩ <;> simp [MA, Matrix.mulVec, dotProduct, Fin.sum_univ_three] <;> ring

lemma MB_apply (v : Fin 3 → ℤ) : (MB *ᵥ v) 0 = v 0 + 2 * v 1 + 2 * v 2 ∧
    (MB *ᵥ v) 1 = 2 * v 0 + v 1 + 2 * v 2 ∧ (MB *ᵥ v) 2 = 2 * v 0 + 2 * v 1 + 3 * v 2 := by
  refine ⟨?_, ?_, ?_⟩ <;> simp [MB, Matrix.mulVec, dotProduct, Fin.sum_univ_three]

lemma MC_apply (v : Fin 3 → ℤ) : (MC *ᵥ v) 0 = -v 0 + 2 * v 1 + 2 * v 2 ∧
    (MC *ᵥ v) 1 = -2 * v 0 + v 1 + 2 * v 2 ∧ (MC *ᵥ v) 2 = -2 * v 0 + 2 * v 1 + 3 * v 2 := by
  refine ⟨?_, ?_, ?_⟩ <;> simp [MC, Matrix.mulVec, dotProduct, Fin.sum_univ_three]

lemma tree_succ (n j : ℕ) : tree (n + 1) j =
    (if j % 3 = 0 then MA else if j % 3 = 1 then MB else MC) *ᵥ tree n (j / 3) := rfl

lemma left (n : ℕ) : tree n 0 0 = 2 * ((n : ℤ) + 1) + 1 ∧
    tree n 0 1 = 2 * ((n : ℤ) + 1) * ((n : ℤ) + 2) ∧
    tree n 0 2 = 2 * ((n : ℤ) + 1) * ((n : ℤ) + 2) + 1 := by
  induction n with
  | zero => refine ⟨?_, ?_, ?_⟩ <;> norm_num [tree]
  | succ n ih =>
    obtain ⟨h0, h1, h2⟩ := ih
    have h : tree (n + 1) 0 = MA *ᵥ tree n 0 := by rw [tree_succ]; rfl
    obtain ⟨e0, e1, e2⟩ := MA_apply (tree n 0)
    rw [h]
    refine ⟨?_, ?_, ?_⟩
    · rw [e0, h0, h1, h2]; push_cast; ring
    · rw [e1, h0, h1, h2]; push_cast; ring
    · rw [e2, h0, h1, h2]; push_cast; ring

lemma right (n : ℕ) : tree n (3 ^ n - 1) 0 = 4 * ((n : ℤ) + 1) ^ 2 - 1 ∧
    tree n (3 ^ n - 1) 1 = 4 * ((n : ℤ) + 1) ∧
    tree n (3 ^ n - 1) 2 = 4 * ((n : ℤ) + 1) ^ 2 + 1 := by
  induction n with
  | zero => refine ⟨?_, ?_, ?_⟩ <;> norm_num [tree]
  | succ n ih =>
    obtain ⟨h0, h1, h2⟩ := ih
    have h : tree (n + 1) (3 ^ (n + 1) - 1) = MC *ᵥ tree n (3 ^ n - 1) := by
      have hp : 0 < 3 ^ n := by positivity
      have m1 : (3 ^ (n + 1) - 1) % 3 = 2 := by rw [pow_succ]; omega
      have m2 : (3 ^ (n + 1) - 1) / 3 = 3 ^ n - 1 := by rw [pow_succ]; omega
      rw [tree_succ, m1, m2]; rfl
    obtain ⟨e0, e1, e2⟩ := MC_apply (tree n (3 ^ n - 1))
    rw [h]
    refine ⟨?_, ?_, ?_⟩
    · rw [e0, h0, h1, h2]; push_cast; ring
    · rw [e1, h0, h1, h2]; push_cast; ring
    · rw [e2, h0, h1, h2]; push_cast; ring

/-! ### The Pell equation `x^2 + 1 = 2 s^2` -/

/-- the solutions `(x, s)` of `x^2 + 1 = 2 s^2` -/
def pell : ℕ → ℕ × ℕ
  | 0 => (1, 1)
  | m + 1 => (3 * (pell m).1 + 4 * (pell m).2, 2 * (pell m).1 + 3 * (pell m).2)

lemma pell_eq (m : ℕ) : (pell m).1 ^ 2 + 1 = 2 * (pell m).2 ^ 2 := by
  induction m with
  | zero => rfl
  | succ m ih => simp only [pell]; nlinarith [ih]

lemma pell_complete (k : ℕ) : ∀ x : ℕ, x ^ 2 + 1 = 2 * k ^ 2 → ∃ m, pell m = (x, k) := by
  induction k using Nat.strong_induction_on with
  | _ k ih =>
    intro x hx
    have hk0 : k ≠ 0 := by rintro rfl; simp at hx
    rcases Nat.lt_or_ge k 3 with hk | hk
    · have hk' : k = 1 ∨ k = 2 := by omega
      rcases hk' with rfl | rfl
      · have hx1 : x = 1 := by nlinarith
        exact ⟨0, by rw [hx1]; rfl⟩
      · exfalso
        have hx3 : x < 3 := by nlinarith
        interval_cases x <;> omega
    · have h1 : 4 * k ≤ 3 * x := by nlinarith
      have h2 : 2 * x ≤ 3 * k := by nlinarith
      have h3 : k < x := by nlinarith
      obtain ⟨u, hu⟩ := Nat.exists_eq_add_of_le h1
      obtain ⟨v, hv⟩ := Nat.exists_eq_add_of_le h2
      have hu' : (u : ℤ) = 3 * x - 4 * k := by
        have : ((3 * x : ℕ) : ℤ) = ((4 * k + u : ℕ) : ℤ) := by rw [hu]
        push_cast at this; linarith
      have hv' : (v : ℤ) = 3 * k - 2 * x := by
        have : ((3 * k : ℕ) : ℤ) = ((2 * x + v : ℕ) : ℤ) := by rw [hv]
        push_cast at this; linarith
      have hx' : (x : ℤ) ^ 2 + 1 = 2 * (k : ℤ) ^ 2 := by exact_mod_cast hx
      have huv : u ^ 2 + 1 = 2 * v ^ 2 := by
        have : (u : ℤ) ^ 2 + 1 = 2 * (v : ℤ) ^ 2 := by
          rw [hu', hv']; linear_combination hx'
        exact_mod_cast this
      obtain ⟨m, hm⟩ := ih v (by omega) u huv
      refine ⟨m + 1, ?_⟩
      simp only [pell, hm, Prod.mk.injEq]
      constructor <;> omega

lemma pell_strictMono : StrictMono (fun m => (pell m).2) := by
  apply strictMono_nat_of_lt_succ
  intro m
  have h : 0 < (pell m).2 := by
    rcases Nat.eq_zero_or_pos (pell m).2 with h | h
    · have := pell_eq m; rw [h] at this; simp at this
    · exact h
  simp only [pell]; omega

lemma nth_eq (m : ℕ) : Nat.nth (fun k => IsSquare (2 * (k : ℤ) ^ 2 - 1)) m = (pell m).2 := by
  have hset : Set.range (fun m => (pell m).2) = Set.ofPred (fun k : ℕ => IsSquare (2 * (k : ℤ) ^ 2 - 1)) := by
    ext k
    constructor
    · rintro ⟨m, rfl⟩
      refine ⟨((pell m).1 : ℤ), ?_⟩
      show 2 * ((pell m).2 : ℤ) ^ 2 - 1 = ((pell m).1 : ℤ) * ((pell m).1 : ℤ)
      have h : ((pell m).1 : ℤ) ^ 2 + 1 = 2 * ((pell m).2 : ℤ) ^ 2 := by exact_mod_cast pell_eq m
      linear_combination -h
    · rintro ⟨x, hx⟩
      have h : x.natAbs ^ 2 + 1 = 2 * k ^ 2 := by
        have : ((x.natAbs : ℕ) : ℤ) ^ 2 + 1 = 2 * (k : ℤ) ^ 2 := by
          rw [Int.natAbs_sq]; linear_combination -hx
        exact_mod_cast this
      obtain ⟨m, hm⟩ := pell_complete k _ h
      exact ⟨m, by show (pell m).2 = k; rw [hm]⟩
  have hinf : (Set.ofPred (fun k : ℕ => IsSquare (2 * (k : ℤ) ^ 2 - 1))).Infinite := by
    rw [← hset]; exact Set.infinite_range_of_injective pell_strictMono.injective
  have h := (StrictMono.range_inj_of_wellFoundedLT (Nat.nth_strictMono hinf) pell_strictMono).1
    ((Nat.range_nth_of_infinite hinf).trans hset.symm)
  exact congrFun h m

lemma middle (n : ℕ) : tree n ((3 ^ n - 1) / 2) 0 + tree n ((3 ^ n - 1) / 2) 1 = ((pell (n + 1)).1 : ℤ) ∧
    tree n ((3 ^ n - 1) / 2) 2 = ((pell (n + 1)).2 : ℤ) := by
  induction n with
  | zero => constructor <;> norm_num [tree, pell]
  | succ n ih =>
    obtain ⟨h0, h2⟩ := ih
    have h : tree (n + 1) ((3 ^ (n + 1) - 1) / 2) = MB *ᵥ tree n ((3 ^ n - 1) / 2) := by
      obtain ⟨j, hj⟩ : Odd (3 ^ n) := Odd.pow (by decide)
      have m1 : (3 ^ (n + 1) - 1) / 2 % 3 = 1 := by rw [pow_succ, hj]; omega
      have m2 : (3 ^ (n + 1) - 1) / 2 / 3 = (3 ^ n - 1) / 2 := by rw [pow_succ, hj]; omega
      rw [tree_succ, m1, m2]; rfl
    obtain ⟨e0, e1, e2⟩ := MB_apply (tree n ((3 ^ n - 1) / 2))
    have hp : pell (n + 1 + 1) = (3 * (pell (n + 1)).1 + 4 * (pell (n + 1)).2,
        2 * (pell (n + 1)).1 + 3 * (pell (n + 1)).2) := rfl
    rw [h, hp]
    constructor
    · rw [e0, e1]; push_cast; rw [← h0, ← h2]; ring
    · rw [e2]; push_cast; rw [← h0, ← h2]; ring

/-- The conjecture: the three empirical formulas, for every row `n ≥ 1`. -/
theorem conjecture (n : ℕ) (hn : 0 < n) :
    T n 1 = A001844 n ∧ T n ((3 ^ (n - 1) + 1) / 2) = A001653 (n + 1) ∧
      T n (3 ^ (n - 1)) = A053755 n := by
  obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 := ⟨n - 1, by omega⟩
  unfold T P A001844 A001653 A053755
  rw [Nat.add_sub_cancel, Nat.add_sub_cancel]
  refine ⟨?_, ?_, ?_⟩
  · rw [Nat.sub_self, (left m).2.2]; push_cast; ring
  · obtain ⟨j, hj⟩ : Odd (3 ^ m) := Odd.pow (by decide)
    have h1 : (3 ^ m + 1) / 2 - 1 = (3 ^ m - 1) / 2 := by rw [hj]; omega
    rw [h1, (middle m).2, nth_eq]
  · rw [(right m).2.2]; push_cast; ring

end A321770

#print axioms A321770.conjecture
