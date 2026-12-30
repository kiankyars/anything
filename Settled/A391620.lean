/-
OEIS A391620: Number of integer partitions of n > 0 that are not the first sums of any composition with all parts > 1.
Conjecture (Gus Wiseman, Dec 30 2025), verbatim from the entry:
  "Conjecture: These are integer partitions of n whose least part is < 4."
Result: PROVED
Idea of the proof: the first sums of a sequence (c1, c2, c3, ...) are c1+c2, c2+c3, ...; if all
c's are at least 2, every first sum is at least 4, so a partition with a part below 4 is never
reached. Conversely let y1 >= y2 >= ... >= ym >= 4. Build the c's from the right: start with 2 and
put c_i = y_i - c_(i+1). One keeps the invariant 2 <= c_i <= y_i - 2: since the y's weakly decrease,
c_i = y_i - c_(i+1) >= y_(i+1) - c_(i+1) >= 2, and c_i <= y_i - 2 because c_(i+1) >= 2.
-/
import Mathlib

namespace A391620

/-- first sums of a sequence: (a+b, b+c, c+d, ...) -/
def firstSums (c : List ℕ) : List ℕ := List.zipWith (· + ·) c c.tail

#guard firstSums [3, 2, 2] = [5, 4]

/-- the partition, written as a weakly decreasing sequence, is the first sums of some composition
(nonempty finite sequence of positive integers) with all parts > 1 -/
def IsFirstSums {n : ℕ} (p : n.Partition) : Prop :=
  ∃ c : List ℕ, c ≠ [] ∧ (∀ x ∈ c, 1 < x) ∧ firstSums c = p.parts.sort (· ≥ ·)

open Classical in
/-- number of integer partitions of n that are not the first sums of any composition with all
parts > 1 -/
noncomputable def a (n : ℕ) : ℕ :=
  ((Finset.univ : Finset n.Partition).filter (fun p => ¬ IsFirstSums p)).card

lemma four_le (c : List ℕ) (hc : ∀ x ∈ c, 1 < x) : ∀ y ∈ firstSums c, 4 ≤ y := by
  induction c with
  | nil => simp [firstSums]
  | cons u c ih =>
    cases c with
    | nil => simp [firstSums]
    | cons v c =>
      intro y hy
      have h1 := hc u (by simp)
      have h2 := hc v (by simp)
      have e : firstSums (u :: v :: c) = (u + v) :: firstSums (v :: c) := by simp [firstSums]
      rw [e] at hy
      rcases List.mem_cons.1 hy with h | h
      · omega
      · exact ih (fun x hx => hc x (List.mem_cons_of_mem _ hx)) y h

lemma build (l : List ℕ) (hs : l.Pairwise (· ≥ ·)) (h4 : ∀ y ∈ l, 4 ≤ y) :
    ∃ (u : ℕ) (c : List ℕ), (∀ x ∈ u :: c, 1 < x) ∧ firstSums (u :: c) = l ∧
      ∀ z, 4 ≤ z → (∀ y ∈ l, y ≤ z) → u + 2 ≤ z := by
  induction l with
  | nil => exact ⟨2, [], by simp, by simp [firstSums], by intro z hz _; omega⟩
  | cons y l ih =>
    rw [List.pairwise_cons] at hs
    obtain ⟨u, c, h1, h2, h3⟩ := ih hs.2 (fun x hx => h4 x (List.mem_cons_of_mem _ hx))
    have hy4 := h4 y (by simp)
    have hu := h3 y hy4 (fun x hx => hs.1 x hx)
    have hu2 := h1 u (by simp)
    refine ⟨y - u, u :: c, ?_, ?_, ?_⟩
    · intro x hx
      rcases List.mem_cons.1 hx with h | h
      · omega
      · exact h1 x h
    · have e : firstSums ((y - u) :: u :: c) = (y - u + u) :: firstSums (u :: c) := by
        simp [firstSums]
      rw [e, h2]
      congr 1
      omega
    · intro z _ hz2
      have := hz2 y (by simp)
      omega

/-- the conjecture: a partition of n > 0 is counted (that is, it is not the first sums of any
composition with all parts > 1) if and only if its least part is < 4 -/
theorem conjecture (n : ℕ) (_hn : 0 < n) (p : n.Partition) :
    ¬ IsFirstSums p ↔ ∃ m ∈ p.parts, (∀ x ∈ p.parts, m ≤ x) ∧ m < 4 := by
  constructor
  · intro h
    by_contra hcon
    push Not at hcon
    apply h
    have h4 : ∀ x ∈ p.parts, 4 ≤ x := by
      intro x hx
      by_contra hx4
      -- the least part
      have hne : p.parts.toFinset.Nonempty := ⟨x, by simpa using hx⟩
      have hm := Finset.min'_mem _ hne
      have hle : ∀ z ∈ p.parts, p.parts.toFinset.min' hne ≤ z := fun z hz =>
        Finset.min'_le _ _ (by simpa using hz)
      have := hcon _ (by simpa using hm) hle
      have := hle x hx
      omega
    obtain ⟨u, c, h1, h2, _⟩ := build (p.parts.sort (· ≥ ·)) (Multiset.pairwise_sort _ _)
      (fun y hy => h4 y (by simpa using hy))
    exact ⟨u :: c, by simp, h1, h2⟩
  · rintro ⟨m, hm, _, hm4⟩ ⟨c, _, hc, he⟩
    have := four_le c hc m (by rw [he]; simpa using hm)
    omega

/-- consequence for the counting sequence: a(n) is the number of partitions of n that have at least
one part < 4 -/
theorem a_eq (n : ℕ) (hn : 0 < n) :
    a n = ((Finset.univ : Finset n.Partition).filter
      (fun p => 0 < p.parts.countP (fun x => x < 4))).card := by
  classical
  unfold a
  congr 1
  ext p
  simp only [Finset.mem_filter, Finset.mem_univ, true_and]
  rw [conjecture n hn p, Multiset.countP_pos]
  constructor
  · rintro ⟨m, hm, _, h⟩; exact ⟨m, hm, h⟩
  · rintro ⟨x, hx, hx4⟩
    have hne : p.parts.toFinset.Nonempty := ⟨x, by simpa using hx⟩
    have hm := Finset.min'_mem _ hne
    have hle : ∀ z ∈ p.parts, p.parts.toFinset.min' hne ≤ z := fun z hz =>
      Finset.min'_le _ _ (by simpa using hz)
    exact ⟨_, by simpa using hm, hle, lt_of_le_of_lt (hle x hx) hx4⟩

-- agreement with the OEIS data for n = 1..8, through `a_eq`
#guard (List.range 8).map (fun k =>
    ((Finset.univ : Finset (k + 1).Partition).filter
      (fun p => 0 < p.parts.countP (fun x => x < 4))).card) =
  [1, 2, 3, 4, 6, 10, 14, 20]

end A391620

#print axioms A391620.conjecture
