/-
OEIS A394343: Numbers k >= 2 not expressible as (x*y + gcd(x-1,y-1) + 1)/2 with x, y >= 3.
Conjecture (Sam Rocket Muirhead, May 31 2026), verbatim from the entry:
  "Empirically every term k > 5 also satisfies k == 2 (mod 6) (checked to 10000)."
Result: PROVED
Idea of the proof: For every other residue class an explicit representation exists. If k = 3m, take
x = 3, y = 2m-1 (the gcd is 2); if k = 3m+1, take x = 3, y = 2m (the gcd is 1); if k = 6j+5, take
x = 4, y = 3j+2 (the gcd is 1). For k > 5 these y are at least 3, so only k = 2 mod 6 is left.
-/
import Mathlib

namespace A394343

/-- `k` can be written as `(x*y + gcd(x-1,y-1) + 1)/2` (an exact fraction) with `x, y ≥ 3`. -/
def Expressible (k : ℕ) : Prop :=
  ∃ x y : ℕ, 3 ≤ x ∧ 3 ≤ y ∧ (k : ℚ) = ((x * y + Nat.gcd (x - 1) (y - 1) + 1 : ℕ) : ℚ) / 2

/-- A394343: numbers `k ≥ 2` that are not expressible in this way. -/
def IsTerm (k : ℕ) : Prop := 2 ≤ k ∧ ¬ Expressible k

lemma expressible_iff (k : ℕ) : Expressible k ↔
    ∃ x y : ℕ, 3 ≤ x ∧ 3 ≤ y ∧ 2 * k = x * y + Nat.gcd (x - 1) (y - 1) + 1 := by
  unfold Expressible
  constructor
  · rintro ⟨x, y, hx, hy, h⟩
    refine ⟨x, y, hx, hy, ?_⟩
    have : (2 * k : ℚ) = ((x * y + Nat.gcd (x - 1) (y - 1) + 1 : ℕ) : ℚ) := by rw [h]; ring
    exact_mod_cast this
  · rintro ⟨x, y, hx, hy, h⟩
    refine ⟨x, y, hx, hy, ?_⟩
    rw [← h]; push_cast; ring

/-- a finite search that decides membership -/
def isTermB (k : ℕ) : Bool :=
  decide (2 ≤ k) && (List.range (2 * k)).all fun x => (List.range (2 * k)).all fun y =>
    !(decide (3 ≤ x) && decide (3 ≤ y) && decide (2 * k = x * y + Nat.gcd (x - 1) (y - 1) + 1))

lemma isTermB_iff (k : ℕ) : isTermB k = true ↔ IsTerm k := by
  unfold isTermB IsTerm
  rw [expressible_iff]
  simp only [Bool.and_eq_true, decide_eq_true_eq, List.all_eq_true, List.mem_range,
    Bool.not_eq_true', Bool.and_eq_false_iff, decide_eq_false_iff_not]
  constructor
  · rintro ⟨h2, h⟩
    refine ⟨h2, ?_⟩
    rintro ⟨x, y, hx, hy, hxy⟩
    have h1 : x < 2 * k := by nlinarith
    have h3 : y < 2 * k := by nlinarith
    rcases h x h1 y h3 with (h | h) | h
    · exact h hx
    · exact h hy
    · exact h hxy
  · rintro ⟨h2, h⟩
    refine ⟨h2, fun x _ y _ => ?_⟩
    by_contra hc
    push Not at hc
    exact h ⟨x, y, hc.1.1, hc.1.2, hc.2⟩

-- agreement with the OEIS data
#guard (List.range 100).filter isTermB =
  [2,3,4,5,8,14,20,32,38,44,62,68,74,80,98]

/-- the conjecture -/
theorem conjecture (k : ℕ) (hk : IsTerm k) (h5 : 5 < k) : k ≡ 2 [MOD 6] := by
  obtain ⟨_, hne⟩ := hk
  rw [expressible_iff] at hne
  unfold Nat.ModEq
  by_contra hmod
  apply hne
  have hcases : k % 3 = 0 ∨ k % 3 = 1 ∨ k % 6 = 5 := by omega
  rcases hcases with h | h | h
  · obtain ⟨m, rfl⟩ : ∃ m, k = 3 * (m + 2) := ⟨k / 3 - 2, by omega⟩
    refine ⟨3, 2 * m + 3, le_refl _, by omega, ?_⟩
    have : Nat.gcd (3 - 1) (2 * m + 3 - 1) = 2 := by
      have : 2 * m + 3 - 1 = 2 * (m + 1) := by omega
      rw [this]; exact Nat.gcd_eq_left (Dvd.intro _ rfl)
    rw [this]; ring
  · obtain ⟨m, rfl⟩ : ∃ m, k = 3 * (m + 2) + 1 := ⟨k / 3 - 2, by omega⟩
    refine ⟨3, 2 * m + 4, le_refl _, by omega, ?_⟩
    have : Nat.gcd (3 - 1) (2 * m + 4 - 1) = 1 := by
      have : 2 * m + 4 - 1 = 1 + 2 * (m + 1) := by omega
      rw [this]; simp
    rw [this]; ring
  · obtain ⟨j, rfl⟩ : ∃ j, k = 6 * (j + 1) + 5 := ⟨k / 6 - 1, by omega⟩
    refine ⟨4, 3 * j + 5, by omega, by omega, ?_⟩
    have : Nat.gcd (4 - 1) (3 * j + 5 - 1) = 1 := by
      have : 3 * j + 5 - 1 = 1 + 3 * (j + 1) := by omega
      rw [this]; simp
    rw [this]; ring

end A394343

#print axioms A394343.conjecture
