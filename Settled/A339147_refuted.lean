/-
A339147: a(1) = 1; a(n) = max (A000005(n-1), A000005(a(n-1))), for n > 1.
(A000005 = number of divisors.)

Conjecture (verbatim, Ctibor O. Zizka, Nov 25 2020):
  "Empirically a(n) > A000005(n-1) for (n-1) = p, p >= 19 and for (n-1) = q^2, q >= 5; p, q primes."

Result: DISPROVED (first part, primes p >= 19).
Counterexample: p = 1367 is prime and a(1368) = 2 = A000005(1367), so a(1368) is not greater
than A000005(1367). (It is the smallest prime p >= 19 for which the statement fails.)
-/
import Mathlib

namespace A339147

/-- number of divisors -/
def d (n : ℕ) : ℕ := (Nat.divisors n).card

/-- `a n` for `n ≥ 1`; the value at 0 is a dummy. -/
def a : ℕ → ℕ
  | 0 => 0
  | 1 => 1
  | n + 2 => max (d (n + 1)) (d (a (n + 1)))

-- comparison with the data of the entry
#guard ((List.range 81).drop 1).map a =
  [1,1,2,2,3,2,4,3,4,3,4,3,6,4,4,4,5,2,6,4,6,4,4,3,8,4,4,4,6,4,8,4,6,4,
   4,4,9,3,4,4,8,4,8,4,6,6,4,3,10,4,6,4,6,4,8,4,8,4,4,3,12,6,4,6,7,4,8,
   4,6,4,8,4,12,6,4,6,6,4,8,4]

lemma a_succ (n : ℕ) (hn : 1 ≤ n) : a (n + 1) = max (d n) (d (a n)) := by
  obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 := ⟨n - 1, by omega⟩
  rfl

/-- all divisors of `m` except `m` itself are at most `m / 2` -/
lemma d_half (m : ℕ) : d m ≤ m / 2 + 1 := by
  unfold d
  have hsub : Nat.divisors m ⊆ insert m (Finset.Icc 1 (m / 2)) := by
    intro x hx
    have h1 := Nat.dvd_of_mem_divisors hx
    have h2 : m ≠ 0 := (Nat.mem_divisors.1 hx).2
    have h3 : 0 < x := Nat.pos_of_mem_divisors hx
    by_cases hne : x = m
    · subst hne; exact Finset.mem_insert_self _ _
    · obtain ⟨k, hk⟩ := h1
      have hk2 : 2 ≤ k := by
        by_contra hlt
        have h01 : k = 0 ∨ k = 1 := by omega
        rcases h01 with rfl | rfl
        · exact h2 (by simpa using hk)
        · exact hne (by simpa using hk.symm)
      refine Finset.mem_insert_of_mem (Finset.mem_Icc.2 ⟨h3, ?_⟩)
      rw [Nat.le_div_iff_mul_le (by norm_num), hk]
      exact Nat.mul_le_mul_left x hk2
  calc (Nat.divisors m).card ≤ (insert m (Finset.Icc 1 (m / 2))).card := Finset.card_le_card hsub
    _ ≤ (Finset.Icc 1 (m / 2)).card + 1 := Finset.card_insert_le _ _
    _ = m / 2 + 1 := by simp

lemma a_le (n : ℕ) (hn : 1 ≤ n) : a n ≤ n := by
  induction n, hn using Nat.le_induction with
  | base => decide
  | succ n hn ih =>
    rw [a_succ n hn]
    have h1 := d_half n
    have h2 := d_half (a n)
    exact max_le (by omega) (by omega)

lemma step (n B C : ℕ) (hn : 1 ≤ n) (h : a n ≤ B) (hd : d n ≤ C) (hC : B / 2 + 1 ≤ C) : a (n + 1) ≤ C := by
  rw [a_succ n hn]
  have h2 := d_half (a n)
  exact max_le hd (by omega)

set_option maxRecDepth 100000 in
/-- a(1363) is at most 24, whatever happened before a(1355) -/
lemma a_1363 : a 1363 ≤ 24 := by
  have h0 : a 1355 ≤ 1355 := a_le _ (by norm_num)
  have h1 : a 1356 ≤ 678 := step 1355 _ _ (by norm_num) h0 (by decide +kernel) (by norm_num)
  have h2 : a 1357 ≤ 340 := step 1356 _ _ (by norm_num) h1 (by decide +kernel) (by norm_num)
  have h3 : a 1358 ≤ 171 := step 1357 _ _ (by norm_num) h2 (by decide +kernel) (by norm_num)
  have h4 : a 1359 ≤ 86 := step 1358 _ _ (by norm_num) h3 (by decide +kernel) (by norm_num)
  have h5 : a 1360 ≤ 44 := step 1359 _ _ (by norm_num) h4 (by decide +kernel) (by norm_num)
  have h6 : a 1361 ≤ 24 := step 1360 _ _ (by norm_num) h5 (by decide +kernel) (by norm_num)
  have h7 : a 1362 ≤ 24 := step 1361 _ _ (by norm_num) h6 (by decide +kernel) (by norm_num)
  exact step 1362 _ _ (by norm_num) h7 (by decide +kernel) (by norm_num)

set_option maxRecDepth 100000 in
theorem a_1368 : a 1368 = 2 := by
  -- d(m) <= 8 for m <= 24, so a(1364) <= 8, a(1365) = 12, a(1366) = 16, a(1367) = 5, a(1368) = 2
  have h24 : ∀ m ≤ 24, d m ≤ 8 := by decide +kernel
  have h8 : ∀ m ≤ 8, d m ≤ 4 := by decide +kernel
  have e1 : a 1364 ≤ 8 := by
    rw [a_succ 1363 (by norm_num)]
    exact max_le (by decide +kernel) (h24 _ a_1363)
  have e2 : a 1365 = 12 := by
    rw [a_succ 1364 (by norm_num), show d 1364 = 12 by decide +kernel]
    have := h8 _ e1
    omega
  have e3 : a 1366 = 16 := by
    rw [a_succ 1365 (by norm_num), e2]; decide +kernel
  have e4 : a 1367 = 5 := by
    rw [a_succ 1366 (by norm_num), e3]; decide +kernel
  rw [a_succ 1367 (by norm_num), e4]; decide +kernel

theorem d_1367 : d 1367 = 2 := by
  decide +kernel

/-- The observation "a(p+1) > d(p) for all primes p >= 19" is false. -/
theorem A339147_conjecture_false :
    ¬ ∀ p : ℕ, p.Prime → 19 ≤ p → a (p + 1) > d p := by
  intro h
  have h1 := h 1367 (by norm_num) (by norm_num)
  rw [show 1367 + 1 = 1368 by norm_num, a_1368, d_1367] at h1
  exact lt_irrefl _ h1

end A339147

#print axioms A339147.A339147_conjecture_false
