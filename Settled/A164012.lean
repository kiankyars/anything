/-
OEIS A164012: Zero together with row 12 of the array in A163280.
(A163280: Square array where column k lists the numbers j whose largest divisor <= sqrt(j) is k.)
Conjecture (R. J. Mathar, Jul 31 2010), verbatim from the entry:
  "Conjecture: a(n) = A119412(n), n > 36."      (A119412(n) = n*(n+11).)
Result: PROVED
Idea of the proof: A number j in column n is a multiple n*m of n with m >= n. So the candidates are n*n, n*(n+1), n*(n+2), ...
and the claim is that none of the first twelve is lost. If n*(n+i) had a larger divisor d = n+a not exceeding its square root,
the complementary divisor would be n+b with b >= a >= 1, and (n+a)(n+b) = n(n+i) gives a*b = n*(i-a-b).
So a+b <= i-1 <= 10, hence a*b <= 25, while the right side is at least n > 36: impossible.
Therefore the 12th number of column n is n*(n+11). (The argument works for all n > 25.)
-/
import Mathlib

namespace A164012

/-- The largest divisor `d` of `j` with `d ≤ sqrt j`, i.e. `d*d ≤ j` (A033676). -/
def rootDiv (j : ℕ) : ℕ := Nat.findGreatest (fun d => d ∣ j ∧ d * d ≤ j) j

#guard ((List.range 20).map fun j => rootDiv (j + 1)) = [1,1,1,2,1,2,1,2,3,2,1,3,1,2,3,4,1,3,1,4]

/-- `j` is listed in column `k` of A163280. -/
def InColumn (k j : ℕ) : Prop := 0 < j ∧ rootDiv j = k

instance (k : ℕ) : DecidablePred (InColumn k) := fun _ => inferInstanceAs (Decidable (_ ∧ _))

/-- The array A163280: the `r`-th number (`r ≥ 1`) in column `k`, in increasing order. -/
noncomputable def T (r k : ℕ) : ℕ := Nat.nth (InColumn k) (r - 1)

/-- the sequence: zero together with row 12 of A163280 -/
noncomputable def a (n : ℕ) : ℕ := if n = 0 then 0 else T 12 n

/-- How to verify a value of the sequence by a finite computation. -/
theorem a_eq_of_count (n v : ℕ) (hn : n ≠ 0) (h1 : InColumn n v) (h2 : Nat.count (InColumn n) v = 11) :
    a n = v := by
  have h : a n = Nat.nth (InColumn n) 11 := by simp [a, T, hn]
  rw [h, ← h2, Nat.nth_count h1]

-- agreement with the OEIS data (through `a_eq_of_count`): a(1) = 31, a(2) = 62, ...
#guard [(1,31),(2,62),(3,87),(4,124),(5,115),(6,186),(7,147),(8,232),(9,207),(10,250),(11,242),(12,372),
  (13,312),(14,364),(15,405),(16,464),(17,476)].all
  fun q => decide (InColumn q.1 q.2) && decide (Nat.count (InColumn q.1) q.2 = 11)

theorem no_larger (n i d : ℕ) (hn : 36 < n) (hi : i ≤ 11) (hd : n < d) (hdvd : d ∣ n * (n + i))
    (hle : d * d ≤ n * (n + i)) : False := by
  obtain ⟨e, he⟩ := hdvd
  have hde : d ≤ e := by
    rw [he] at hle
    exact Nat.le_of_mul_le_mul_left hle (by omega)
  obtain ⟨x, rfl⟩ := Nat.exists_eq_add_of_lt hd
  obtain ⟨y, rfl⟩ := Nat.exists_eq_add_of_lt (lt_of_lt_of_le hd hde)
  have h1 : n * i = n * (x + y + 2) + (x + 1) * (y + 1) := by nlinarith
  have h2 : x + y + 2 < i := by
    by_contra hcon
    have : n * i ≤ n * (x + y + 2) := Nat.mul_le_mul_left n (by omega)
    have : 0 < (x + 1) * (y + 1) := by positivity
    omega
  obtain ⟨t, rfl⟩ := Nat.exists_eq_add_of_lt h2
  have h3 : n * (t + 1) = (x + 1) * (y + 1) := by nlinarith
  have h4 : (x + 1) * (y + 1) ≤ 25 := by
    have hxy : x + y ≤ 8 := by omega
    have : x ≤ 8 := by omega
    interval_cases x <;> omega
  have h5 : n ≤ n * (t + 1) := Nat.le_mul_of_pos_right n (by omega)
  omega

theorem inColumn (n i : ℕ) (hn : 36 < n) (hi : i ≤ 11) : InColumn n (n * (n + i)) := by
  refine ⟨by positivity, ?_⟩
  unfold rootDiv
  rw [Nat.findGreatest_eq_iff]
  refine ⟨Nat.le_mul_of_pos_right n (by omega), fun _ => ⟨Dvd.intro _ rfl, Nat.mul_le_mul_left n (by omega)⟩, ?_⟩
  rintro d hd _ ⟨h1, h2⟩
  exact no_larger n i d hn hi hd h1 h2

theorem of_inColumn (n j : ℕ) (hn : n ≠ 0) (h : InColumn n j) : n ∣ j ∧ n * n ≤ j := by
  obtain ⟨_, h2⟩ := h
  exact Nat.findGreatest_of_ne_zero (P := fun d => d ∣ j ∧ d * d ≤ j) h2 hn

/-- the conjecture: `a(n) = A119412(n) = n*(n+11)` for `n > 36` -/
theorem conjecture : ∀ n : ℕ, 36 < n → a n = n * (n + 11) := by
  intro n hn
  refine a_eq_of_count n _ (by omega) (inColumn n 11 hn le_rfl) ?_
  rw [Nat.count_eq_card_filter_range]
  have : (Finset.range (n * (n + 11))).filter (InColumn n) = (Finset.range 11).image fun i => n * (n + i) := by
    ext j
    simp only [Finset.mem_filter, Finset.mem_range, Finset.mem_image]
    constructor
    · rintro ⟨hj, hc⟩
      obtain ⟨⟨m, rfl⟩, h2⟩ := of_inColumn n j (by omega) hc
      have h3 : n ≤ m := Nat.le_of_mul_le_mul_left h2 (by omega)
      have h4 : m < n + 11 := Nat.lt_of_mul_lt_mul_left hj
      exact ⟨m - n, by omega, by rw [Nat.add_sub_cancel' h3]⟩
    · rintro ⟨i, hi, rfl⟩
      exact ⟨Nat.mul_lt_mul_of_pos_left (by omega) (by omega), inColumn n i hn (by omega)⟩
  rw [this, Finset.card_image_of_injective, Finset.card_range]
  intro x y hxy
  have := Nat.eq_of_mul_eq_mul_left (show 0 < n by omega) hxy
  omega

end A164012

#print axioms A164012.conjecture
