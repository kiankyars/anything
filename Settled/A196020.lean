/-
OEIS A196020: Irregular triangle read by rows: T(n,k), n >= 1, k >= 1, in which column k lists the odd numbers interleaved with k-1 zeros, and the first element of column k is in row k(k+1)/2.
Conjecture (Omar E. Pol, Feb 14 2018), verbatim from the entry:
  "Conjecture: T(n,k) is the difference between the square of the total number of partitions of all positive integers <= n into exactly k consecutive parts, and the square of the total number of partitions of all positive integers < n into exactly k consecutive parts."
Result: PROVED
Idea of the proof: a partition into exactly k consecutive parts is s + (s+1) + ... + (s+k-1) with
s >= 1, and its sum is k(k+1)/2 + (s-1)k. So the partitions of all positive integers <= n into k
consecutive parts are counted by the s with k(k+1)/2 + (s-1)k <= n. This count N(n) goes up by one,
from j-1 to j, exactly in the rows n = k(k+1)/2 + (j-1)k, where the triangle has the j-th odd number
2j-1 = j^2 - (j-1)^2; in all other rows the count does not change and the triangle has a zero.
-/
import Mathlib

namespace A196020

/-- The triangle: column k (k >= 1) starts in row k(k+1)/2 and lists there the odd numbers
1, 3, 5, ... interleaved with k-1 zeros; that is, the j-th odd number 2j+1 (j = 0, 1, ...) stands in
row k(k+1)/2 + j*k and all other entries are 0. -/
def T (n k : ℕ) : ℕ :=
  if k * (k + 1) / 2 ≤ n ∧ k ∣ n - k * (k + 1) / 2 then 2 * ((n - k * (k + 1) / 2) / k) + 1 else 0

-- agreement with the OEIS data: the rows n = 1..15 (row n consists of the k with k(k+1)/2 <= n)
#guard (List.range 15).map (fun i => ((List.range (i + 2)).filter
    (fun k => decide (1 ≤ k ∧ k * (k + 1) / 2 ≤ i + 1))).map (T (i + 1))) =
  [[1], [3], [5, 1], [7, 0], [9, 3], [11, 0, 1], [13, 5, 0], [15, 0, 0], [17, 7, 3],
   [19, 0, 0, 1], [21, 9, 0, 0], [23, 0, 5, 0], [25, 11, 0, 0], [27, 0, 0, 3], [29, 13, 7, 0, 1]]

/-- a partition is a partition into exactly k consecutive parts if its parts are
s, s+1, ..., s+k-1 for some s (s >= 1 because parts are positive) -/
def IsConsec (k : ℕ) {m : ℕ} (p : m.Partition) : Prop :=
  ∃ s, 1 ≤ s ∧ p.parts = (Multiset.range k).map (fun i => s + i)

open Classical in
/-- number of partitions of m into exactly k consecutive parts -/
noncomputable def cnt (k m : ℕ) : ℕ :=
  ((Finset.univ : Finset m.Partition).filter (fun p => IsConsec k p)).card

/-- total number of partitions of all positive integers <= n into exactly k consecutive parts -/
noncomputable def total (k n : ℕ) : ℕ := ∑ m ∈ Finset.Icc 1 n, cnt k m

lemma sum_run (k s : ℕ) :
    ((Multiset.range k).map (fun i => s + i)).sum = ∑ i ∈ Finset.range k, (s + i) := rfl

lemma tri_succ (k : ℕ) : (k + 1) * (k + 1 + 1) / 2 = k * (k + 1) / 2 + (k + 1) := by
  have : (k + 1) * (k + 1 + 1) = k * (k + 1) + 2 * (k + 1) := by ring
  rw [this]; omega

lemma sum_consec (k s : ℕ) :
    ∑ i ∈ Finset.range k, (s + 1 + i) = k * (k + 1) / 2 + s * k := by
  induction k with
  | zero => simp
  | succ k ih => rw [Finset.sum_range_succ, ih, tri_succ]; ring

lemma run_inj (k : ℕ) (hk : 1 ≤ k) (s t : ℕ)
    (h : ∑ i ∈ Finset.range k, (s + 1 + i) = ∑ i ∈ Finset.range k, (t + 1 + i)) : s = t := by
  rw [sum_consec, sum_consec] at h
  have : s * k = t * k := by omega
  exact Nat.eq_of_mul_eq_mul_right hk this

/-- m has one partition into k >= 1 consecutive parts if m = k(k+1)/2 + j*k, and none otherwise -/
lemma cnt_eq (k m : ℕ) (hk : 1 ≤ k) :
    cnt k m = if k * (k + 1) / 2 ≤ m ∧ k ∣ m - k * (k + 1) / 2 then 1 else 0 := by
  classical
  unfold cnt
  split_ifs with h
  · obtain ⟨h1, j, hj⟩ := h
    have hm : m = k * (k + 1) / 2 + j * k := by rw [Nat.mul_comm j k]; omega
    rw [Finset.card_eq_one]
    refine ⟨⟨(Multiset.range k).map (fun i => (j + 1) + i), ?_, ?_⟩, ?_⟩
    · intro i hi
      obtain ⟨x, _, rfl⟩ := Multiset.mem_map.1 hi
      omega
    · rw [sum_run, sum_consec, hm]
    · ext p
      simp only [Finset.mem_filter, Finset.mem_univ, true_and, Finset.mem_singleton]
      constructor
      · rintro ⟨s, hs, hp⟩
        obtain ⟨s', rfl⟩ : ∃ s', s = s' + 1 := ⟨s - 1, by omega⟩
        have h2 := p.parts_sum
        rw [hp, sum_run, sum_consec] at h2
        have h3 : s' = j := by
          have : s' * k = j * k := by omega
          exact Nat.eq_of_mul_eq_mul_right hk this
        subst h3
        exact Nat.Partition.ext hp
      · rintro rfl
        exact ⟨j + 1, by omega, rfl⟩
  · rw [Finset.card_eq_zero, Finset.filter_eq_empty_iff]
    rintro p - ⟨s, hs, hp⟩
    obtain ⟨s', rfl⟩ : ∃ s', s = s' + 1 := ⟨s - 1, by omega⟩
    have h2 := p.parts_sum
    rw [hp, sum_run, sum_consec] at h2
    apply h
    refine ⟨by omega, ⟨s', ?_⟩⟩
    rw [Nat.mul_comm k s']; omega

/-- closed form of the total number -/
lemma total_eq (k n : ℕ) (hk : 1 ≤ k) :
    total k n = if k * (k + 1) / 2 ≤ n then (n - k * (k + 1) / 2) / k + 1 else 0 := by
  have htri : 1 ≤ k * (k + 1) / 2 := by
    have : 2 ≤ k * (k + 1) := by nlinarith
    omega
  induction n with
  | zero =>
    have : ¬ k * (k + 1) / 2 ≤ 0 := by omega
    simp [total, this]
  | succ n ih =>
    have e : total k (n + 1) = total k n + cnt k (n + 1) := by
      unfold total; rw [Finset.sum_Icc_succ_top (by omega)]
    rw [e, ih, cnt_eq k (n + 1) hk]
    generalize k * (k + 1) / 2 = t at *
    rcases Nat.lt_trichotomy (n + 1) t with h | h | h
    · have h1 : ¬ t ≤ n := by omega
      have h2 : ¬ t ≤ n + 1 := by omega
      simp [h1, h2]
    · have h1 : ¬ t ≤ n := by omega
      have h2 : t ≤ n + 1 := by omega
      have h3 : n + 1 - t = 0 := by omega
      simp [h1, h2, h3]
    · have h1 : t ≤ n := by omega
      have h2 : t ≤ n + 1 := by omega
      have h3 : n + 1 - t = (n - t) + 1 := by omega
      simp only [h1, h2, h3, if_true, true_and]
      rw [Nat.succ_div]
      split_ifs <;> omega

/-- the conjecture, for all n >= 1 and k >= 1 (all entries of the triangle and also the zeros to the
right of it), as an identity of integers -/
theorem conjecture (n k : ℕ) (hn : 1 ≤ n) (hk : 1 ≤ k) :
    (T n k : ℤ) = (total k n : ℤ) ^ 2 - (total k (n - 1) : ℤ) ^ 2 := by
  obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 := ⟨n - 1, by omega⟩
  have e : total k (m + 1) = total k m + cnt k (m + 1) := by
    unfold total; rw [Finset.sum_Icc_succ_top (by omega)]
  have h1 := total_eq k (m + 1) hk
  have h2 := cnt_eq k (m + 1) hk
  simp only [Nat.add_sub_cancel]
  unfold T
  by_cases h : k * (k + 1) / 2 ≤ m + 1 ∧ k ∣ m + 1 - k * (k + 1) / 2
  · rw [if_pos h] at h2 ⊢
    rw [if_pos h.1] at h1
    have h3 : total k m = (m + 1 - k * (k + 1) / 2) / k := by omega
    rw [h1, h3]
    push_cast
    ring
  · rw [if_neg h] at h2 ⊢
    rw [e, h2]
    push_cast
    ring

end A196020

#print axioms A196020.conjecture
