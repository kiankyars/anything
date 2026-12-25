/-
OEIS A390088: a(n) is the least integer base b > 1 in which the representation of n uses only prime digits; or 0 if no such base exists.
Conjecture (Felix Huber, Oct 29 2025), verbatim from the entry:
  "Conjecture: Exactly the values k = 0, 1, 4, 6, 9 satisfy a(k) = 0."
Result: PROVED
Idea of the proof: An even number n >= 8 equals 2*b + 2 for the base b = (n-2)/2 >= 3, so it is written "22" there.
An odd number n >= 11 equals 2*b + 3 for the base b = (n-3)/2 >= 4, so it is written "23" there.
The primes 2, 3, 5, 7 are single digits in the next larger base. That leaves 0, 1, 4, 6, 9: in every base
larger than the number it is a single digit that is not prime, and the finitely many smaller bases are checked one by one.
-/
import Mathlib

namespace A390088

/-- The representation of `n` in base `b` as a list of digits (least significant first);
the number 0 is written with the single digit 0. -/
def rep (b n : ℕ) : List ℕ := if n = 0 then [0] else Nat.digits b n

/-- `b > 1` is a base in which the representation of `n` uses only prime digits. -/
def Good (n b : ℕ) : Prop := 1 < b ∧ ∀ d ∈ rep b n, d.Prime

open Classical in
/-- The sequence: the least good base, or 0 if there is none. -/
noncomputable def a (n : ℕ) : ℕ := if h : ∃ b, Good n b then Nat.find h else 0

theorem a_eq_zero_iff (n : ℕ) : a n = 0 ↔ ¬ ∃ b, Good n b := by
  classical
  unfold a
  split_ifs with h
  · have h1 : 1 < Nat.find h := (Nat.find_spec h).1
    constructor
    · intro h0; omega
    · intro h0; exact absurd h h0
  · simp [h]

/-- A computable version, used to compare with the data of the entry. -/
def aC (n : ℕ) : ℕ :=
  ((List.range (n + 2)).find? (fun b => decide (1 < b) && (rep b n).all (fun d => decide d.Prime))).getD 0

#guard (List.range 79).map aC = [0,0,3,4,0,6,0,8,3,0,4,4,5,5,4,4,7,5,5,7,6,6,10,6,7,9,3,8,13,8,9,8,6,
  6,9,6,11,7,7,12,7,12,4,4,13,8,4,4,9,14,9,16,9,10,17,10,15,10,4,4,11,
  8,4,4,17,9,9,5,5,22,9,12,10,10,19,10,13,10,15]

theorem rep_of_lt {b n : ℕ} (h : n < b) : rep b n = [n] := by
  unfold rep
  split_ifs with h0
  · rw [h0]
  · exact Nat.digits_of_lt b n h0 h

/-- The computable version agrees with the definition. -/
theorem aC_eq (n : ℕ) : aC n = a n := by
  classical
  have key : ∀ b, (decide (1 < b) && (rep b n).all (fun d => decide d.Prime)) = true ↔ Good n b := by
    intro b; simp [Good]
  unfold aC
  cases hf : (List.range (n + 2)).find?
      (fun b => decide (1 < b) && (rep b n).all (fun d => decide d.Prime)) with
  | none =>
    rw [List.find?_eq_none] at hf
    symm
    simp only [Option.getD_none]
    rw [a_eq_zero_iff]
    rintro ⟨b, hb⟩
    by_cases hbn : b < n + 2
    · exact hf b (List.mem_range.2 hbn) ((key b).2 hb)
    · have hp : n.Prime := by
        have := hb.2
        rw [rep_of_lt (by omega : n < b)] at this
        exact this n (by simp)
      refine hf (n + 1) (List.mem_range.2 (by omega)) ((key _).2 ⟨?_, ?_⟩)
      · have := hp.two_le; omega
      · rw [rep_of_lt (by omega : n < n + 1)]
        simpa using hp
  | some b =>
    rw [List.find?_range_eq_some] at hf
    obtain ⟨h1, h2, h3⟩ := hf
    have hg : Good n b := (key b).1 h1
    have hex : ∃ b, Good n b := ⟨b, hg⟩
    simp only [Option.getD_some]
    unfold a
    rw [dite_eq_left hex]
    symm
    rw [Nat.find_eq_iff]
    refine ⟨hg, fun m hm hgm => ?_⟩
    have := h3 m hm
    rw [(key m).2 hgm] at this
    simp at this

/-- The conjecture: `a k = 0` exactly for `k = 0, 1, 4, 6, 9`. -/
theorem conjecture (k : ℕ) : a k = 0 ↔ k = 0 ∨ k = 1 ∨ k = 4 ∨ k = 6 ∨ k = 9 := by
  rw [a_eq_zero_iff]
  constructor
  · intro h
    by_contra hk
    push Not at hk
    apply h
    by_cases h8 : k < 8
    · have hp : k.Prime := by
        have : k = 2 ∨ k = 3 ∨ k = 5 ∨ k = 7 := by omega
        rcases this with rfl | rfl | rfl | rfl <;> norm_num
      refine ⟨k + 1, by have := hp.two_le; omega, ?_⟩
      rw [rep_of_lt (by omega : k < k + 1)]
      simpa using hp
    · rcases Nat.even_or_odd' k with ⟨c, hc | hc⟩
      · -- k = 2 * (c - 1) + 2
        refine ⟨c - 1, by omega, ?_⟩
        have hrep : rep (c - 1) k = [2, 2] := by
          unfold rep
          rw [ite_eq_right (by omega), Nat.digits_def' (by omega) (by omega)]
          have h1 : k = 2 + (c - 1) * 2 := by omega
          have h2 : k % (c - 1) = 2 := by
            rw [h1, Nat.add_mul_mod_self_left, Nat.mod_eq_of_lt (by omega)]
          have h3 : k / (c - 1) = 2 := by
            rw [h1, Nat.add_mul_div_left _ _ (by omega), Nat.div_eq_of_lt (by omega)]
          rw [h2, h3, Nat.digits_of_lt _ 2 (by norm_num) (by omega)]
        rw [hrep]
        simp [Nat.prime_two]
      · -- k = 2 * (c - 1) + 3
        refine ⟨c - 1, by omega, ?_⟩
        have hrep : rep (c - 1) k = [3, 2] := by
          unfold rep
          rw [ite_eq_right (by omega), Nat.digits_def' (by omega) (by omega)]
          have h1 : k = 3 + (c - 1) * 2 := by omega
          have h2 : k % (c - 1) = 3 := by
            rw [h1, Nat.add_mul_mod_self_left, Nat.mod_eq_of_lt (by omega)]
          have h3 : k / (c - 1) = 2 := by
            rw [h1, Nat.add_mul_div_left _ _ (by omega), Nat.div_eq_of_lt (by omega)]
          rw [h2, h3, Nat.digits_of_lt _ 2 (by norm_num) (by omega)]
        rw [hrep]
        simp [Nat.prime_two, Nat.prime_three]
  · intro hk
    rintro ⟨b, hb1, hb⟩
    by_cases hlt : k < b
    · rw [rep_of_lt hlt] at hb
      have hp : k.Prime := hb k (by simp)
      rcases hk with rfl | rfl | rfl | rfl | rfl <;> revert hp <;> decide
    · have hle : b ≤ k := by omega
      rcases hk with rfl | rfl | rfl | rfl | rfl
      · omega
      · omega
      all_goals
        interval_cases b <;> revert hb <;> simp [rep] <;> decide

end A390088

#print axioms A390088.conjecture
#print axioms A390088.aC_eq
