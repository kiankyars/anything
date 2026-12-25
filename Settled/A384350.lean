/-
OEIS A384350: Number of subsets of {1..n} containing at least one element that is a sum of distinct non-elements.
Conjecture (Gus Wiseman, Jun 05 2025), verbatim from the entry:
  "Conjecture: Also the number of subsets of {1..n} such that it is possible in more than one way to choose a disjoint family of strict integer partitions, one of each element."
Result: PROVED
Idea of the proof: The two properties pick out the same subsets S. One choice is always available:
give every element s of S the one-part partition {s}. If some s in S is a sum of distinct
non-elements, replacing {s} by those non-elements gives a second disjoint family. Conversely, take a
family different from the trivial one and look at the smallest s whose partition is not {s}. All its
parts are smaller than s; if a part t were in S, then t has the trivial partition {t} by minimality,
and the partitions of s and t would share the part t. So all parts of s are non-elements of S.
-/
import Mathlib

namespace A384350

/-- all sums of distinct non-elements of `S` within `{1..n}` (larger non-elements cannot occur in a
sum that is equal to an element of `S`) -/
def nonElementSums (n : ℕ) (S : Finset ℕ) : Finset ℕ :=
  (Finset.Icc 1 n \ S).powerset.image (fun T => ∑ t ∈ T, t)

/-- number of subsets `S` of `{1..n}` containing at least one element that is a sum of distinct
non-elements -/
def a (n : ℕ) : ℕ :=
  ((Finset.Icc 1 n).powerset.filter (fun S => S ∩ nonElementSums n S ≠ ∅)).card

-- agreement with the OEIS data
#guard (List.range 9).map a = [0,0,0,1,4,13,33,81,183]

/-- `P` chooses, for each element `s` of `S`, a strict integer partition of `s` (a finite set of
positive integers with sum `s`), and the chosen partitions are pairwise disjoint -/
structure IsDisjointFamily (S : Finset ℕ) (P : S → Finset ℕ) : Prop where
  pos : ∀ s, ∀ t ∈ P s, 0 < t
  sum : ∀ s : S, ∑ t ∈ P s, t = (s : ℕ)
  disjoint : ∀ s s' : S, s ≠ s' → Disjoint (P s) (P s')

lemma trivial_family {S : Finset ℕ} (hS : ∀ s ∈ S, 0 < s) :
    IsDisjointFamily S (fun s => {(s : ℕ)}) where
  pos := by
    intro s t ht
    rw [Finset.mem_singleton] at ht
    rw [ht]; exact hS _ s.2
  sum := by intro s; simp
  disjoint := by
    intro s s' h
    rw [Finset.disjoint_singleton]
    exact fun h' => h (Subtype.ext h')

lemma main {n : ℕ} {S : Finset ℕ} (hS : S ⊆ Finset.Icc 1 n) :
    (∃ s ∈ S, ∃ T ∈ (Finset.Icc 1 n \ S).powerset, ∑ t ∈ T, t = s) ↔
      {P : S → Finset ℕ | IsDisjointFamily S P}.Nontrivial := by
  classical
  have hpos : ∀ s ∈ S, 0 < s := fun s hs => by
    have := Finset.mem_Icc.1 (hS hs); omega
  constructor
  · rintro ⟨s, hs, T, hT, hsum⟩
    rw [Finset.mem_powerset] at hT
    have hTS : ∀ t ∈ T, t ∉ S := fun t ht => (Finset.mem_sdiff.1 (hT ht)).2
    have hTpos : ∀ t ∈ T, 0 < t := fun t ht => by
      have := Finset.mem_Icc.1 (Finset.mem_sdiff.1 (hT ht)).1; omega
    refine ⟨fun s => {(s : ℕ)}, trivial_family hpos,
      fun r => if (r : ℕ) = s then T else {(r : ℕ)}, ?_, ?_⟩
    · refine ⟨?_, ?_, ?_⟩
      · intro r t ht
        by_cases hr : (r : ℕ) = s
        · simp only [hr, ite_true] at ht; exact hTpos t ht
        · simp only [hr, ite_false, Finset.mem_singleton] at ht
          rw [ht]; exact hpos _ r.2
      · intro r
        by_cases hr : (r : ℕ) = s
        · simp only [hr, ite_true]; exact hsum
        · simp only [hr, ite_false, Finset.sum_singleton]
      · intro r r' hrr'
        have hne : (r : ℕ) ≠ r' := fun h => hrr' (Subtype.ext h)
        by_cases hr : (r : ℕ) = s
        · have hr' : (r' : ℕ) ≠ s := fun h => hne (hr.trans h.symm)
          simp only [hr, hr', ite_true, ite_false]
          rw [Finset.disjoint_singleton_right]
          exact fun h => hTS _ h r'.2
        · by_cases hr' : (r' : ℕ) = s
          · simp only [hr, hr', ite_true, ite_false]
            rw [Finset.disjoint_singleton_left]
            exact fun h => hTS _ h r.2
          · simp only [hr, hr', ite_false]
            rw [Finset.disjoint_singleton]
            exact hne
    · intro h
      have h1 := congrFun h ⟨s, hs⟩
      simp only [ite_true] at h1
      exact hTS s (h1 ▸ Finset.mem_singleton_self s) hs
  · intro hnt
    -- a family different from the trivial one
    obtain ⟨P, hP, hne⟩ := hnt.exists_ne (fun s => {(s : ℕ)})
    have hex : ∃ m, ∃ h : m ∈ S, P ⟨m, h⟩ ≠ {m} := by
      by_contra hcon
      push Not at hcon
      exact hne (funext fun s => hcon s s.2)
    obtain ⟨hs, hPs⟩ := Nat.find_spec hex
    have hmin : ∀ m, m < Nat.find hex → ∀ h : m ∈ S, P ⟨m, h⟩ = {m} := by
      intro m hm h
      by_contra hc
      exact Nat.find_min hex hm ⟨h, hc⟩
    generalize Nat.find hex = s at hs hPs hmin
    have hsum : ∑ t ∈ P ⟨s, hs⟩, t = s := hP.sum ⟨s, hs⟩
    have hle : ∀ t ∈ P ⟨s, hs⟩, t ≤ s := by
      intro t ht
      calc t ≤ ∑ t ∈ P ⟨s, hs⟩, t := Finset.single_le_sum (f := fun t => t) (fun _ _ => Nat.zero_le _) ht
        _ = s := hsum
    have hsnot : s ∉ P ⟨s, hs⟩ := by
      intro hmem
      apply hPs
      have h1 : ∑ t ∈ (P ⟨s, hs⟩).erase s, t + s = ∑ t ∈ P ⟨s, hs⟩, t := Finset.sum_erase_add _ _ hmem
      have h2 : ∑ t ∈ (P ⟨s, hs⟩).erase s, t = 0 := by omega
      ext t
      rw [Finset.mem_singleton]
      constructor
      · intro ht
        by_contra hts
        have h3 : t = 0 := (Finset.sum_eq_zero_iff.1 h2) t (Finset.mem_erase.2 ⟨hts, ht⟩)
        have h4 := hP.pos _ t ht
        omega
      · rintro rfl; exact hmem
    refine ⟨s, hs, P ⟨s, hs⟩, ?_, hsum⟩
    rw [Finset.mem_powerset]
    intro t ht
    have h1 := hle t ht
    have h2 := hP.pos _ t ht
    have h3 := Finset.mem_Icc.1 (hS hs)
    rw [Finset.mem_sdiff, Finset.mem_Icc]
    refine ⟨⟨h2, by omega⟩, ?_⟩
    intro htS
    have hts : t < s := lt_of_le_of_ne h1 (fun h => hsnot (h ▸ ht))
    have h4 := hmin t hts htS
    have h5 := hP.disjoint ⟨s, hs⟩ ⟨t, htS⟩ (fun h => by
      have := congrArg Subtype.val h
      simp only at this
      omega)
    rw [h4, Finset.disjoint_singleton_right] at h5
    exact h5 ht

lemma counted_iff (n : ℕ) (S : Finset ℕ) : S ∩ nonElementSums n S ≠ ∅ ↔
    ∃ s ∈ S, ∃ T ∈ (Finset.Icc 1 n \ S).powerset, ∑ t ∈ T, t = s := by
  rw [← Finset.nonempty_iff_ne_empty]
  constructor
  · rintro ⟨s, hs⟩
    rw [Finset.mem_inter, nonElementSums, Finset.mem_image] at hs
    obtain ⟨h1, T, h2, h3⟩ := hs
    exact ⟨s, h1, T, h2, h3⟩
  · rintro ⟨s, h1, T, h2, h3⟩
    refine ⟨s, ?_⟩
    rw [Finset.mem_inter, nonElementSums, Finset.mem_image]
    exact ⟨h1, T, h2, h3⟩

/-- The conjecture: `a n` is also the number of subsets `S` of `{1..n}` that admit more than one
disjoint family of strict integer partitions, one of each element of `S`. -/
theorem conjecture (n : ℕ) :
    a n = {S : Finset ℕ | S ⊆ Finset.Icc 1 n ∧
      {P : S → Finset ℕ | IsDisjointFamily S P}.Nontrivial}.ncard := by
  rw [a, ← Set.ncard_coe_finset]
  congr 1
  ext S
  constructor
  · intro h
    have h' := Finset.mem_filter.1 (Finset.mem_coe.1 h)
    have h1 := Finset.mem_powerset.1 h'.1
    exact ⟨h1, (main h1).1 ((counted_iff n S).1 h'.2)⟩
  · intro h
    obtain ⟨h1, h2⟩ := h
    exact Finset.mem_coe.2 (Finset.mem_filter.2
      ⟨Finset.mem_powerset.2 h1, (counted_iff n S).2 ((main h1).2 h2)⟩)

end A384350

#print axioms A384350.conjecture
