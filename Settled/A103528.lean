/-
OEIS A103528: a(n) = Sum_{k = 1..n-1 such that n == k (mod 2^k)} 2^(k-1).
Conjecture (Mikhail Kurkov, Jun 01 2022), verbatim from the entry:
  "Conjecture: a(n) = (b(n) - b(n-1) - 1)/2 for n > 1 where b(n) = Sum_{k=0..A000523(n)} c(n-k, k)
   and c(n, m) = n - (n mod 2^m) with a(1) = 0."
(A000523(n) is the integer part of the base-2 logarithm of n.)
Result: PROVED
Idea of the proof: c(x, k) is the largest multiple of 2^k that is at most x. Passing from x - 1 to x it stays the same,
except when 2^k divides x, and then it grows by 2^k. So b(n) - b(n-1) is the sum of all 2^k, 0 <= k <= log2(n),
for which 2^k divides n - k, that is, for which n == k (mod 2^k). The term k = 0 contributes 1 and the others are
twice the terms of a(n); indeed 2^k | n - k with 0 < k < n forces 2^k < n, so no k is lost. When n is a power of 2 the
sum b(n) has one summand more than b(n-1), but the corresponding value at n - 1 would be 0 and can be added.
-/
import Mathlib

namespace A103528

/-- the sequence, exactly as in its name -/
def a (n : ℕ) : ℕ := ∑ k ∈ (Finset.Icc 1 (n - 1)).filter (fun k => n ≡ k [MOD 2 ^ k]), 2 ^ (k - 1)

#guard (List.range 60).map (fun n => a (n + 1)) = [0,0,1,0,1,2,1,0,1,2,5,0,1,2,1,0,1,2,5,8,1,2,1,0,1,2,5,0,1,2,1,0,1,2,
  5,8,17,2,1,0,1,2,5,0,1,2,1,0,1,2,5,8,1,2,1,0,1,2,5,0]

/-- `c(n, m) = n - (n mod 2^m)` -/
def c (n m : ℕ) : ℕ := n - n % 2 ^ m

/-- `b(n) = Sum_{k = 0..floor(log2 n)} c(n-k, k)` -/
def b (n : ℕ) : ℕ := ∑ k ∈ Finset.range (Nat.log 2 n + 1), c (n - k) k

theorem c_eq (n m : ℕ) : c n m = 2 ^ m * (n / 2 ^ m) := by
  have := Nat.div_add_mod n (2 ^ m)
  unfold c; omega

theorem c_succ (y m : ℕ) : c (y + 1) m = c y m + if 2 ^ m ∣ y + 1 then 2 ^ m else 0 := by
  rw [c_eq, c_eq, Nat.succ_div]
  split_ifs <;> ring

theorem main (n : ℕ) (hn : 1 < n) : b n = b (n - 1) + 1 + 2 * a n := by
  have hL : Nat.log 2 n < n := Nat.log_lt_self 2 (by omega)
  -- step 1: compare term by term
  have h1 : b n = ∑ k ∈ Finset.range (Nat.log 2 n + 1),
      (c (n - 1 - k) k + if 2 ^ k ∣ n - k then 2 ^ k else 0) := by
    unfold b
    refine Finset.sum_congr rfl fun k hk => ?_
    have hk' := Finset.mem_range.1 hk
    obtain ⟨y, hy⟩ : ∃ y, n - k = y + 1 := ⟨n - k - 1, by omega⟩
    have hy' : n - 1 - k = y := by omega
    rw [hy, hy', c_succ]
  -- step 2: the possible extra term is zero
  have h2 : ∑ k ∈ Finset.range (Nat.log 2 n + 1), c (n - 1 - k) k = b (n - 1) := by
    unfold b
    symm
    refine Finset.sum_subset ?_ ?_
    · intro k hk
      have := Nat.log_mono_right (b := 2) (show n - 1 ≤ n by omega)
      rw [Finset.mem_range] at hk ⊢; omega
    · intro k _ hk
      have hk' : Nat.log 2 (n - 1) < k := by rw [Finset.mem_range] at hk; omega
      have hlt : n - 1 < 2 ^ k := Nat.lt_pow_of_log_lt (by norm_num) hk'
      unfold c
      rw [Nat.mod_eq_of_lt (by omega)]; omega
  -- step 3: the divisibility terms
  have h3 : a n = ∑ k ∈ Finset.range (Nat.log 2 n), if 2 ^ (k + 1) ∣ n - (k + 1) then 2 ^ k else 0 := by
    have himg : Finset.Icc 1 (n - 1) = (Finset.range (n - 1)).image (· + 1) := by
      ext x
      simp only [Finset.mem_Icc, Finset.mem_image, Finset.mem_range]
      constructor
      · intro h; exact ⟨x - 1, by omega, by omega⟩
      · rintro ⟨y, hy, rfl⟩; omega
    unfold a
    rw [Finset.sum_filter, himg, Finset.sum_image (by intro x _ y _ h; simpa using h)]
    have h4 : ∀ k ∈ Finset.range (n - 1), (if n ≡ k + 1 [MOD 2 ^ (k + 1)] then 2 ^ (k + 1 - 1) else 0) =
        if 2 ^ (k + 1) ∣ n - (k + 1) then 2 ^ k else 0 := by
      intro k hk
      have hk' := Finset.mem_range.1 hk
      have : n ≡ k + 1 [MOD 2 ^ (k + 1)] ↔ 2 ^ (k + 1) ∣ n - (k + 1) :=
        ⟨fun h => (Nat.modEq_iff_dvd' (by omega)).1 h.symm,
          fun h => ((Nat.modEq_iff_dvd' (by omega)).2 h).symm⟩
      simp only [this, Nat.add_sub_cancel]
    rw [Finset.sum_congr rfl h4]
    symm
    refine Finset.sum_subset ?_ ?_
    · intro k hk
      rw [Finset.mem_range] at hk ⊢; omega
    · intro k hk hk2
      rw [Finset.mem_range] at hk hk2
      have hlt : n < 2 ^ (k + 1) := Nat.lt_pow_of_log_lt (by norm_num) (by omega)
      have : ¬ 2 ^ (k + 1) ∣ n - (k + 1) := fun h => by
        have := Nat.le_of_dvd (by omega) h
        omega
      simp [this]
  rw [h1, Finset.sum_add_distrib, h2, Finset.sum_range_succ', h3, Finset.mul_sum]
  have h5 : ∀ k ∈ Finset.range (Nat.log 2 n), (if 2 ^ (k + 1) ∣ n - (k + 1) then 2 ^ (k + 1) else 0) =
      2 * if 2 ^ (k + 1) ∣ n - (k + 1) then 2 ^ k else 0 := by
    intro k _
    split_ifs <;> ring
  rw [Finset.sum_congr rfl h5]
  simp
  ring

/-- the conjecture (as an identity of rational numbers, so that neither the subtractions nor the
division by 2 are truncated) -/
theorem conjecture : a 1 = 0 ∧ ∀ n : ℕ, 1 < n → (a n : ℚ) = ((b n : ℚ) - b (n - 1) - 1) / 2 := by
  refine ⟨by decide, fun n hn => ?_⟩
  have h : (b n : ℚ) = b (n - 1) + 1 + 2 * a n := by exact_mod_cast main n hn
  rw [h]; ring

end A103528

#print axioms A103528.conjecture
