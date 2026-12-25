/-
OEIS A352425: Irregular triangle read by rows in which row n lists the partitions of n into an odd number of consecutive parts.
Conjecture (Omar E. Pol, Mar 15 2022), verbatim from the entry:
  "Conjecture: the total number of parts in all partitions of n into an odd number of consecutive parts equals the sum of odd divisors of n that are <= A003056(n). In other words: row n has A341309(n) terms."
Result: PROVED
Idea of the proof: The 2j+1 consecutive parts s, ..., s+2j have the sum (2j+1)*(s+j), their number
times their middle part. So n has such a partition exactly when 2j+1 divides n and the quotient
is at least j+1, and then s is determined. The condition on the quotient says that
(2j+1)*(j+1) <= n, i.e. that the triangular number of 2j+1 is at most n, i.e. 2j+1 <= A003056(n).
Each odd divisor d <= A003056(n) thus contributes exactly one partition, with d parts.
-/
import Mathlib

namespace A352425

/-- The partition into the `m` consecutive parts `s+m-1, ..., s+1, s` (largest part first). -/
def block (s m : ℕ) : List ℕ := (List.range' s m).reverse

/-- Row `n` of A352425: all partitions of `n` into an odd number `m` of consecutive parts, written
one after the other. (`s ≥ 1` is the smallest part; `s, m ≤ n` holds automatically.) -/
def row (n : ℕ) : List ℕ :=
  (List.range (n + 1)).flatMap fun m =>
    if m % 2 = 1 then
      (List.range (n + 1)).flatMap fun s =>
        if 1 ≤ s ∧ (block s m).sum = n then block s m else []
    else []

/-- A003056: `n` appears `n+1` times, i.e. the largest `k` with `k*(k+1)/2 ≤ n`. -/
def A003056 (n : ℕ) : ℕ := Nat.findGreatest (fun k => k * (k + 1) / 2 ≤ n) n

/-- A341309: the sum of the odd divisors of `n` that are `≤ A003056(n)`. -/
def A341309 (n : ℕ) : ℕ := ∑ d ∈ n.divisors.filter (fun d => d % 2 = 1 ∧ d ≤ A003056 n), d

-- agreement with the OEIS data (rows 1 to 28 of the triangle)
#guard (List.range 29).flatMap row =
  [1,2,3,4,5,6,3,2,1,7,8,9,4,3,2,10,11,12,5,4,3,13,14,15,6,5,4,5,4,3,2,
   1,16,17,18,7,6,5,19,20,6,5,4,3,2,21,8,7,6,22,23,24,9,8,7,25,7,6,5,4,
   3,26,27,10,9,8,28,7,6,5,4,3,2,1]
#guard (List.range 16).map A003056 = [0,1,1,2,2,2,3,3,3,3,4,4,4,4,4,5]

lemma block_length (s m : ℕ) : (block s m).length = m := by simp [block]

lemma range'_sum (s j : ℕ) : 2 * (List.range' s j).sum + j = 2 * (j * s) + j * j := by
  induction j generalizing s with
  | zero => simp
  | succ j ih =>
    rw [List.range'_succ, List.sum_cons]
    have := ih (s + 1)
    nlinarith

lemma block_sum (s j : ℕ) : (block s (2 * j + 1)).sum = (2 * j + 1) * (s + j) := by
  have h := range'_sum s (2 * j + 1)
  unfold block
  rw [List.sum_reverse]
  nlinarith

lemma le_A003056 (m n : ℕ) (hm : m ≤ n) : m ≤ A003056 n ↔ m * (m + 1) / 2 ≤ n := by
  unfold A003056
  constructor
  · intro h
    have h0 : Nat.findGreatest (fun k => k * (k + 1) / 2 ≤ n) n *
        (Nat.findGreatest (fun k => k * (k + 1) / 2 ≤ n) n + 1) / 2 ≤ n :=
      Nat.findGreatest_spec (P := fun k => k * (k + 1) / 2 ≤ n) (Nat.zero_le n) (by simp)
    refine le_trans ?_ h0
    apply Nat.div_le_div_right
    exact Nat.mul_le_mul h (by omega)
  · intro h
    exact Nat.le_findGreatest hm h

lemma list_sum_range (f : ℕ → ℕ) (n : ℕ) :
    ((List.range n).map f).sum = ∑ i ∈ Finset.range n, f i := by
  induction n with
  | zero => simp
  | succ n ih => rw [List.range_succ, List.map_append, List.sum_append, ih,
      Finset.sum_range_succ]; simp

lemma inner (n j : ℕ) (hn : 0 < n) :
    ∑ s ∈ Finset.range (n + 1),
      (if 1 ≤ s ∧ (block s (2 * j + 1)).sum = n then (2 * j + 1) else 0) =
    if 2 * j + 1 ∣ n ∧ 2 * j + 1 ≤ A003056 n then 2 * j + 1 else 0 := by
  simp only [block_sum]
  by_cases h : 2 * j + 1 ∣ n ∧ 2 * j + 1 ≤ A003056 n
  · rw [ite_eq_left h]
    obtain ⟨⟨c, hc⟩, h2⟩ := h
    have hc0 : 0 < c := by
      rcases Nat.eq_zero_or_pos c with h | h
      · subst h; omega
      · exact h
    have hle : 2 * j + 1 ≤ n := by rw [hc]; exact Nat.le_mul_of_pos_right _ hc0
    rw [le_A003056 _ _ hle] at h2
    have h3 : (2 * j + 1) * (2 * j + 1 + 1) / 2 = (2 * j + 1) * (j + 1) := by
      have : (2 * j + 1) * (2 * j + 1 + 1) = 2 * ((2 * j + 1) * (j + 1)) := by ring
      omega
    rw [h3, hc] at h2
    have h4 : j + 1 ≤ c := Nat.le_of_mul_le_mul_left h2 (by omega)
    have hcn : c ≤ n := by rw [hc]; exact Nat.le_mul_of_pos_left _ (by omega)
    rw [Finset.sum_eq_single (c - j)]
    · rw [ite_eq_left]
      refine ⟨by omega, ?_⟩
      rw [Nat.sub_add_cancel (by omega)]
      exact hc.symm
    · intro s _ hs
      rw [ite_eq_right]
      rintro ⟨_, h6⟩
      apply hs
      have : s + j = c := Nat.eq_of_mul_eq_mul_left (by omega : 0 < 2 * j + 1) (h6.trans hc)
      omega
    · intro h5
      exact absurd (Finset.mem_range.mpr (by omega)) h5
  · rw [ite_eq_right h]
    apply Finset.sum_eq_zero
    intro s _
    rw [ite_eq_right]
    rintro ⟨h1, h2⟩
    apply h
    have hdvd : 2 * j + 1 ∣ n := Dvd.intro _ h2
    refine ⟨hdvd, ?_⟩
    rw [le_A003056 _ _ (Nat.le_of_dvd hn hdvd)]
    have h3 : (2 * j + 1) * (2 * j + 1 + 1) / 2 = (2 * j + 1) * (j + 1) := by
      have : (2 * j + 1) * (2 * j + 1 + 1) = 2 * ((2 * j + 1) * (j + 1)) := by ring
      omega
    rw [h3, ← h2]
    exact Nat.mul_le_mul_left _ (by omega)

/-- the conjecture: for every `n ≥ 1` row `n` has `A341309(n)` terms, i.e. the total number of
parts in all partitions of `n` into an odd number of consecutive parts equals the sum of the odd
divisors of `n` that are `≤ A003056(n)` -/
theorem conjecture (n : ℕ) (hn : 1 ≤ n) : (row n).length = A341309 n := by
  unfold row A341309
  rw [List.length_flatMap, list_sum_range]
  have h1 : ∀ m ∈ Finset.range (n + 1),
      (if m % 2 = 1 then
        (List.range (n + 1)).flatMap fun s =>
          if 1 ≤ s ∧ (block s m).sum = n then block s m else []
      else []).length =
      if (m % 2 = 1 ∧ m ∣ n ∧ m ≤ A003056 n) then m else 0 := by
    intro m _
    by_cases hm : m % 2 = 1
    · obtain ⟨j, rfl⟩ : ∃ j, m = 2 * j + 1 := ⟨m / 2, by omega⟩
      rw [ite_eq_left hm, List.length_flatMap, list_sum_range]
      simp only [hm, true_and]
      rw [← inner n j hn]
      apply Finset.sum_congr rfl
      intro s _
      split_ifs <;> simp [block_length]
    · simp [hm]
  rw [Finset.sum_congr rfl h1, ← Finset.sum_filter]
  apply Finset.sum_congr _ (fun _ _ => rfl)
  ext d
  simp only [Finset.mem_filter, Finset.mem_range, Nat.mem_divisors]
  constructor
  · rintro ⟨_, h1, h2, h3⟩; exact ⟨⟨h2, by omega⟩, h1, h3⟩
  · rintro ⟨⟨h2, _⟩, h1, h3⟩
    exact ⟨Nat.lt_succ_of_le (Nat.le_of_dvd hn h2), h1, h2, h3⟩

end A352425

#print axioms A352425.conjecture
