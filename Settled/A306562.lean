/-
OEIS A306562: a(n) = 1 + 2 - 3 - 4 + 5 + 6 + 7 - 8 - 9 - 10 - 11 + 12 + 13 + 14 + 15 + ... + (+-1)*n,
where, after the 1st summand there is one plus, two minuses, three plusses, etc.
Conjecture (Jean-François Alcover, Jun 01 2019), verbatim from the entry:
  "F(n) = ((-1)^(n+1)(2n+1)(2n^2+2n+5)+21)/16 gives local extrema 3, -4, 14, -24, 46, -71, 111,
   -157, ... (conjectured)."
Result: PROVED
Idea of the proof: The sign of the summands changes exactly after the 1st, 3rd, 6th, 10th, ...
summand (triangular numbers) following the initial 1, so these are exactly the places where the
sequence turns around, that is, its local extrema. The j-th block has j summands of equal sign whose
sum is j(j^2+3)/2, and adding these sums with alternating signs gives F(j) by induction on j.
-/
import Mathlib

namespace A306562

/-- The number of the block of equal signs that contains the k-th summand after the initial 1
(block 1 has one summand, block 2 has two, block 3 has three, ...): the least j with
k ≤ 1 + 2 + ... + j = j(j+1)/2. -/
def block (k : ℕ) : ℕ :=
  Nat.find (⟨2 * k, by nlinarith⟩ : ∃ j, 2 * k ≤ j * (j + 1))

/-- The k-th summand after the initial 1 is k+1, with a plus sign in blocks 1, 3, 5, ... and a
minus sign in blocks 2, 4, 6, ...; a(n) is 1 plus the first n of these (the entry has offset 0). -/
def a (n : ℕ) : ℤ := 1 + ∑ k ∈ Finset.Icc 1 n, (-1) ^ (block k + 1) * ((k : ℤ) + 1)

-- agreement with the OEIS data
#guard (List.range 30).map a = [1, 3, 0, -4, 1, 7, 14, 6, -3, -13, -24, -12, 1, 15, 30, 46, 29, 11,
  -8, -28, -49, -71, -48, -24, 1, 27, 54, 82, 111, 81]

/-- a has a local extremum at the (interior) place N: a(N) is larger than both neighbours or
smaller than both neighbours. -/
def IsLocalExtremum (N : ℕ) : Prop :=
  1 ≤ N ∧ ((a (N - 1) < a N ∧ a (N + 1) < a N) ∨ (a N < a (N - 1) ∧ a N < a (N + 1)))

/-- the formula of the conjecture -/
def F (n : ℕ) : ℚ := ((-1) ^ (n + 1) * (2 * n + 1) * (2 * n ^ 2 + 2 * n + 5) + 21) / 16

#guard (List.range 8).map (fun n => F (n + 1)) = [3, -4, 14, -24, 46, -71, 111, -157]

lemma block_eq (k j : ℕ) (h1 : 2 * k ≤ j * (j + 1)) (h2 : ∀ m < j, m * (m + 1) < 2 * k) :
    block k = j := by
  unfold block
  rw [Nat.find_eq_iff]
  exact ⟨h1, fun m hm => by have := h2 m hm; omega⟩

lemma block_spec (k : ℕ) : 2 * k ≤ block k * (block k + 1) :=
  Nat.find_spec (⟨2 * k, by nlinarith⟩ : ∃ j, 2 * k ≤ j * (j + 1))

lemma block_min (k m : ℕ) (h : m < block k) : m * (m + 1) < 2 * k := by
  have := Nat.find_min (⟨2 * k, by nlinarith⟩ : ∃ j, 2 * k ≤ j * (j + 1)) h
  omega

lemma tri_mono {m n : ℕ} (h : m ≤ n) : m * (m + 1) ≤ n * (n + 1) :=
  Nat.mul_le_mul h (by omega)

/-- all summands with j(j+1)/2 < k ≤ (j+1)(j+2)/2 are in block j+1 -/
lemma block_in (k j : ℕ) (h1 : j * (j + 1) < 2 * k) (h2 : 2 * k ≤ (j + 1) * (j + 2)) :
    block k = j + 1 :=
  block_eq k (j + 1) h2 (fun m hm => lt_of_le_of_lt (tri_mono (by omega)) h1)

lemma a_succ (n : ℕ) : a (n + 1) = a n + (-1) ^ (block (n + 1) + 1) * ((n : ℤ) + 2) := by
  unfold a
  rw [Finset.sum_Icc_succ_top (by omega)]
  push_cast; ring

lemma tri_even (j : ℕ) : 2 * (j * (j + 1) / 2) = j * (j + 1) :=
  Nat.mul_div_cancel' (Nat.even_mul_succ_self j).two_dvd

/-- walking i steps into block j+1 -/
lemma walk (j i : ℕ) (hi : i ≤ j + 1) :
    2 * a (j * (j + 1) / 2 + i) =
      2 * a (j * (j + 1) / 2) + (-1) ^ (j + 2) * ((i : ℤ) * (j * (j + 1) + i + 3)) := by
  induction i with
  | zero => simp
  | succ i ih =>
    have ht := tri_even j
    have hb : block (j * (j + 1) / 2 + i + 1) = j + 1 := by
      apply block_in
      · omega
      · have : (j + 1) * (j + 2) = j * (j + 1) + 2 * (j + 1) := by ring
        omega
    have := ih (by omega)
    rw [← Nat.add_assoc, a_succ, hb, mul_add, this]
    have hz : (2 : ℤ) * ((j * (j + 1) / 2 : ℕ) : ℤ) = j * (j + 1) := by exact_mod_cast ht
    push_cast at hz ⊢
    rw [show j + 1 + 1 = j + 2 by ring]
    linear_combination (-1) ^ (j + 2) * hz

lemma value (j : ℕ) : (a (j * (j + 1) / 2) : ℚ) = F j := by
  induction j with
  | zero => norm_num [a, F]
  | succ j ih =>
    have h := walk j (j + 1) le_rfl
    have e : (j + 1) * (j + 1 + 1) / 2 = j * (j + 1) / 2 + (j + 1) := by
      have h1 := tri_even j
      have h2 := tri_even (j + 1)
      have : (j + 1) * (j + 1 + 1) = j * (j + 1) + 2 * (j + 1) := by ring
      omega
    rw [e]
    have h' : (2 : ℚ) * (a (j * (j + 1) / 2 + (j + 1)) : ℚ) =
      2 * (a (j * (j + 1) / 2) : ℚ) + (-1) ^ (j + 2) * (((j + 1 : ℕ) : ℚ) *
        (j * (j + 1) + ((j + 1 : ℕ) : ℚ) + 3)) := by exact_mod_cast h
    rw [ih] at h'
    unfold F at h' ⊢
    push_cast at h' ⊢
    have : (a (j * (j + 1) / 2 + (j + 1)) : ℚ) = _ := eq_div_of_mul_eq two_ne_zero
      ((mul_comm _ _).trans h')
    rw [this]
    ring

lemma extremum_iff (N : ℕ) (hN : 1 ≤ N) : IsLocalExtremum N ↔ block (N + 1) ≠ block N := by
  obtain ⟨M, rfl⟩ : ∃ M, N = M + 1 := ⟨N - 1, by omega⟩
  have h1 := a_succ M
  have h2 := a_succ (M + 1)
  have hstep : block (M + 1 + 1) = block (M + 1) ∨ block (M + 1 + 1) = block (M + 1) + 1 := by
    have s := block_spec (M + 1)
    by_cases h : 2 * (M + 1 + 1) ≤ block (M + 1) * (block (M + 1) + 1)
    · left
      exact block_eq _ _ h (fun m hm => by have := block_min _ _ hm; omega)
    · right
      apply block_in _ _ (by omega)
      have hb : 1 ≤ block (M + 1) := by
        by_contra hc
        have : block (M + 1) = 0 := by omega
        rw [this] at s; omega
      have : (block (M + 1) + 1) * (block (M + 1) + 2) =
        block (M + 1) * (block (M + 1) + 1) + 2 * (block (M + 1) + 1) := by ring
      omega
  have hp : (-1 : ℤ) ^ (block (M + 1) + 1) = 1 ∨ (-1 : ℤ) ^ (block (M + 1) + 1) = -1 :=
    neg_one_pow_eq_or ℤ _
  unfold IsLocalExtremum
  rw [Nat.add_sub_cancel]
  push_cast at h2
  rcases hstep with hs | hs
  · rw [hs] at h2 ⊢
    constructor
    · rintro ⟨-, h⟩
      rcases hp with hp | hp <;> rw [hp] at h1 h2 <;> omega
    · intro h; exact absurd rfl h
  · rw [hs] at h2 ⊢
    rw [pow_succ] at h2
    constructor
    · intro _; omega
    · intro _
      refine ⟨by omega, ?_⟩
      rcases hp with hp | hp <;> rw [hp] at h1 h2 <;> omega

/-- the conjecture: the local extrema of the sequence are exactly at the places j(j+1)/2 with
j = 1, 2, 3, ..., and the j-th of them has the value F(j) -/
theorem conjecture :
    (∀ N : ℕ, IsLocalExtremum N ↔ ∃ j ≥ 1, N = j * (j + 1) / 2) ∧
    (∀ j ≥ 1, (a (j * (j + 1) / 2) : ℚ) = F j) := by
  refine ⟨fun N => ?_, fun j _ => value j⟩
  constructor
  · intro h
    have hN := h.1
    rw [extremum_iff N hN] at h
    refine ⟨block N, ?_, ?_⟩
    · by_contra hc
      have s := block_spec N
      have : block N = 0 := by omega
      rw [this] at s; omega
    · have s := block_spec N
      have t := tri_even (block N)
      by_contra hne
      apply h
      exact block_eq _ _ (by omega) (fun m hm => by have := block_min _ _ hm; omega)
  · rintro ⟨j, hj, rfl⟩
    have t := tri_even j
    have hN : 1 ≤ j * (j + 1) / 2 := by
      have : 1 * (1 + 1) ≤ j * (j + 1) := tri_mono hj
      omega
    rw [extremum_iff _ hN]
    have b2 : block (j * (j + 1) / 2 + 1) = j + 1 := by
      apply block_in
      · omega
      · have : (j + 1) * (j + 2) = j * (j + 1) + 2 * (j + 1) := by ring
        omega
    have b1 : block (j * (j + 1) / 2) = j := by
      obtain ⟨i, rfl⟩ : ∃ i, j = i + 1 := ⟨j - 1, by omega⟩
      apply block_in
      · have : (i + 1) * (i + 1 + 1) = i * (i + 1) + 2 * (i + 1) := by ring
        omega
      · have : (i + 1) * (i + 1 + 1) = (i + 1) * (i + 2) := by ring
        omega
    rw [b1, b2]; omega

end A306562

#print axioms A306562.conjecture
