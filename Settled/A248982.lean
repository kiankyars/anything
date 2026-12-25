/-
OEIS A248982: Sequence of distinct least positive numbers such that the average of the first n terms is a Fibonacci number.
Conjecture (Derek Orr, Oct 18 2014; author of the entry), verbatim from the entry:
  "Conjecture: For n > 4, a(2*n+1) = A000045(n+3)."
Result: PROVED
Idea of the proof: Put F for the Fibonacci numbers. By induction, after 2n terms (n >= 5) the sum of the terms is
2n*F(n+3). For the next term the average F(n+2) or smaller would need a term that is not positive, so the smallest candidate
keeps the average at F(n+3), and this makes the term itself equal to F(n+3). The term after that cannot keep the average,
because F(n+3) has just been used, so the average moves up to F(n+4), which costs the large term
c(n) = (2n+3)F(n+2) + F(n+1). What has to be checked is that F(n+3) was never used before. The only danger is that some
earlier c(i) is a Fibonacci number, and the addition formula for F together with gcd(F(s), F(s+1)) = 1 rules this out.
-/
import Mathlib

namespace A248982

open Nat (fib)

/-- The next term after the list `l`: the least positive number not used in `l` which makes the average of all terms a
Fibonacci number (the average of `l.length + 1` numbers is `fib m` iff their sum is `(l.length + 1) * fib m`). -/
noncomputable def next (l : List ℕ) : ℕ :=
  sInf {k | 0 < k ∧ k ∉ l ∧ ∃ m, l.sum + k = (l.length + 1) * fib m}

/-- The list of the first `n` terms. -/
noncomputable def terms : ℕ → List ℕ
  | 0 => []
  | n + 1 => terms n ++ [next (terms n)]

/-- `a n` is the `n`-th term (`n ≥ 1`). -/
noncomputable def a (n : ℕ) : ℕ := next (terms (n - 1))

-- agreement with the OEIS data: a direct greedy search with the definition gives the 21 first terms of the entry
#guard ((fun l : List ℕ => l ++ [((List.range 5000).find? (fun k => 0 < k && !l.contains k &&
      (List.range 25).any (fun m => l.sum + k == (l.length + 1) * fib m))).getD 0])^[21] []) =
  [1,3,2,6,13,5,26,8,53,93,21,177,34,328,55,599,89,1079,144,1924,233]

/-- How to recognise the next term. -/
lemma next_eq (l : List ℕ) (M c : ℕ) (h0 : 0 < c) (hc : c ∉ l) (hs : l.sum + c = (l.length + 1) * fib M)
    (hlow : ∀ m < M, (l.length + 1) * fib m ≤ l.sum ∨ ∃ k ∈ l, l.sum + k = (l.length + 1) * fib m) :
    next l = c := by
  have h : IsLeast {k | 0 < k ∧ k ∉ l ∧ ∃ m, l.sum + k = (l.length + 1) * fib m} c := by
    refine ⟨⟨h0, hc, M, hs⟩, ?_⟩
    rintro k ⟨hk, hkl, m, hm⟩
    rcases Nat.lt_or_ge m M with h | h
    · rcases hlow m h with h1 | ⟨k', hk', h1⟩
      · omega
      · have : k = k' := by omega
        exact absurd (this ▸ hk') hkl
    · have h1 : (l.length + 1) * fib M ≤ (l.length + 1) * fib m := Nat.mul_le_mul_left _ (Nat.fib_mono h)
      omega
  exact h.csInf_eq

/-- The first ten terms. -/
lemma terms_ten : terms 10 = [1,3,2,6,13,5,26,8,53,93] := by
  have t1 : terms 1 = [1] := by
    change [] ++ [next []] = _
    rw [next_eq [] 1 1 (by decide) (by decide) (by decide) (by decide)] <;> rfl
  have t2 : terms 2 = [1,3] := by
    change terms 1 ++ [next (terms 1)] = _
    rw [t1, next_eq _ 3 3 (by decide) (by decide) (by decide) (by decide)] <;> rfl
  have t3 : terms 3 = [1,3,2] := by
    change terms 2 ++ [next (terms 2)] = _
    rw [t2, next_eq _ 3 2 (by decide) (by decide) (by decide) (by decide)] <;> rfl
  have t4 : terms 4 = [1,3,2,6] := by
    change terms 3 ++ [next (terms 3)] = _
    rw [t3, next_eq _ 4 6 (by decide) (by decide) (by decide) (by decide)] <;> rfl
  have t5 : terms 5 = [1,3,2,6,13] := by
    change terms 4 ++ [next (terms 4)] = _
    rw [t4, next_eq _ 5 13 (by decide) (by decide) (by decide) (by decide)] <;> rfl
  have t6 : terms 6 = [1,3,2,6,13,5] := by
    change terms 5 ++ [next (terms 5)] = _
    rw [t5, next_eq _ 5 5 (by decide) (by decide) (by decide) (by decide)] <;> rfl
  have t7 : terms 7 = [1,3,2,6,13,5,26] := by
    change terms 6 ++ [next (terms 6)] = _
    rw [t6, next_eq _ 6 26 (by decide) (by decide) (by decide) (by decide)] <;> rfl
  have t8 : terms 8 = [1,3,2,6,13,5,26,8] := by
    change terms 7 ++ [next (terms 7)] = _
    rw [t7, next_eq _ 6 8 (by decide) (by decide) (by decide) (by decide)] <;> rfl
  have t9 : terms 9 = [1,3,2,6,13,5,26,8,53] := by
    change terms 8 ++ [next (terms 8)] = _
    rw [t8, next_eq _ 7 53 (by decide) (by decide) (by decide) (by decide)] <;> rfl
  change terms 9 ++ [next (terms 9)] = _
  rw [t9, next_eq _ 8 93 (by decide) (by decide) (by decide) (by decide)] <;> rfl

/-- The large terms: `c j` is the term with index `2j+2`. -/
def c (j : ℕ) : ℕ := (2 * j + 3) * fib (j + 2) + fib (j + 1)

lemma fib_gt (s : ℕ) (hs : 6 ≤ s) : 2 * s < fib (s + 1) := by
  induction s, hs using Nat.le_induction with
  | base => decide
  | succ s hs ih =>
    have h1 : fib (s + 1 + 1) = fib s + fib (s + 1) := Nat.fib_add_two
    have h2 : fib 6 ≤ fib s := Nat.fib_mono hs
    have h3 : fib 6 = 8 := by decide
    omega

/-- The large terms are not Fibonacci numbers. -/
lemma c_ne_fib (j : ℕ) (hj : 5 ≤ j) (m : ℕ) : c j ≠ fib m := by
  intro h
  unfold c at h
  have p1 : 0 < fib (j + 1) := Nat.fib_pos.2 (by omega)
  have p2 : 0 < fib (j + 2) := Nat.fib_pos.2 (by omega)
  have hrec : fib (j + 3) = fib (j + 1) + fib (j + 2) := Nat.fib_add_two
  have hm : j + 3 < m := by
    by_contra hle
    have h1 : fib m ≤ fib (j + 3) := Nat.fib_mono (by omega)
    nlinarith
  obtain ⟨t, rfl⟩ : ∃ t, m = (j + 1) + t + 1 := ⟨m - (j + 2), by omega⟩
  have ht : 2 ≤ t := by omega
  rw [Nat.fib_add (j + 1) t] at h
  have h' : fib (j + 1 + 1) = fib (j + 2) := rfl
  rw [h'] at h
  -- `F(s) F(t) + F(s+1) F(t+1) = (2s+1) F(s+1) + F(s)` with `s = j+1`
  have hbound : fib (t + 1) ≤ 2 * j + 3 := by
    by_contra hgt
    have h1 : (2 * j + 4) * fib (j + 2) ≤ fib (j + 2) * fib (t + 1) := by
      rw [mul_comm]; exact Nat.mul_le_mul_left _ (by omega)
    have h2 : fib (j + 1) ≤ fib (j + 2) := Nat.fib_mono (by omega)
    have h3 : 0 < fib (j + 1) * fib t := Nat.mul_pos p1 (Nat.fib_pos.2 (by omega))
    nlinarith
  have ht1 : 1 ≤ fib t := Nat.fib_pos.2 (by omega)
  obtain ⟨u, hu⟩ : ∃ u, fib t = u + 1 := ⟨fib t - 1, by omega⟩
  obtain ⟨v, hv⟩ : ∃ v, 2 * j + 3 = fib (t + 1) + v := ⟨2 * j + 3 - fib (t + 1), by omega⟩
  have heq : fib (j + 1) * u = fib (j + 2) * v := by
    rw [hu, hv] at h
    nlinarith
  have hdvd : fib (j + 2) ∣ u := by
    have hcop : Nat.Coprime (fib (j + 2)) (fib (j + 1)) := (Nat.fib_coprime_fib_succ (j + 1)).symm
    exact hcop.dvd_of_dvd_mul_left ⟨v, heq⟩
  rcases Nat.eq_zero_or_pos u with h0 | h0
  · -- `F(t) = 1`, so `t = 2`
    have ht2 : t = 2 := by
      by_contra hne
      have h1 : fib 3 ≤ fib t := Nat.fib_mono (by omega)
      have h2 : fib 3 = 2 := by decide
      omega
    subst ht2
    rw [h0, mul_zero] at heq
    have hv0 : v = 0 := by
      rcases Nat.eq_zero_or_pos v with h1 | h1
      · exact h1
      · have := Nat.mul_pos p2 h1
        omega
    have h3 : fib (2 + 1) = 2 := by decide
    omega
  · have h1 := Nat.le_of_dvd h0 hdvd
    have h2 := fib_gt (j + 1) (by omega)
    have h2' : 2 * (j + 1) < fib (j + 2) := h2
    have h3 : fib t ≤ fib (t + 1) := Nat.fib_mono (by omega)
    omega

/-- What is known after `2j` terms. -/
structure Inv (j : ℕ) (l : List ℕ) : Prop where
  len : l.length = 2 * j
  sum : l.sum = 2 * j * fib (j + 3)
  lt : ∀ x ∈ l, x < c j
  nf : ∀ x ∈ l, ∀ m, j + 3 ≤ m → x ≠ fib m

lemma stepA {j : ℕ} {l : List ℕ} (hj : 5 ≤ j) (h : Inv j l) : next l = fib (j + 3) := by
  have hrec : fib (j + 3) = fib (j + 1) + fib (j + 2) := Nat.fib_add_two
  have hrec2 : fib (j + 2) = fib j + fib (j + 1) := Nat.fib_add_two
  have hm0 : fib j ≤ fib (j + 1) := Nat.fib_mono (by omega)
  refine next_eq l (j + 3) _ (Nat.fib_pos.2 (by omega)) (fun hmem => h.nf _ hmem (j + 3) le_rfl rfl) ?_ ?_
  · rw [h.sum, h.len]; ring
  · intro m hm
    left
    have h1 : fib m ≤ fib (j + 2) := Nat.fib_mono (by omega)
    rw [h.sum, h.len, hrec]
    calc (2 * j + 1) * fib m ≤ (2 * j + 1) * fib (j + 2) := Nat.mul_le_mul_left _ h1
      _ = 2 * j * fib (j + 2) + fib (j + 2) := by ring
      _ ≤ 2 * j * fib (j + 2) + 2 * j * fib (j + 1) := by
        have : 2 * fib (j + 1) ≤ 2 * j * fib (j + 1) := Nat.mul_le_mul_right _ (by omega)
        omega
      _ = 2 * j * (fib (j + 1) + fib (j + 2)) := by ring

lemma sum_eq (j : ℕ) : (2 * j + 1) * fib (j + 3) + c j = (2 * j + 2) * fib (j + 4) := by
  have hrec : fib (j + 3) = fib (j + 1) + fib (j + 2) := Nat.fib_add_two
  have hrec4 : fib (j + 4) = fib (j + 2) + fib (j + 3) := Nat.fib_add_two
  unfold c
  rw [hrec4, hrec]
  ring

lemma fib_lt_c (j : ℕ) : fib (j + 3) < c j := by
  have hrec : fib (j + 3) = fib (j + 1) + fib (j + 2) := Nat.fib_add_two
  have p2 : 0 < fib (j + 2) := Nat.fib_pos.2 (by omega)
  unfold c
  nlinarith

lemma stepB {j : ℕ} {l : List ℕ} (hj : 5 ≤ j) (h : Inv j l) : next (l ++ [fib (j + 3)]) = c j := by
  have hrec : fib (j + 3) = fib (j + 1) + fib (j + 2) := Nat.fib_add_two
  have hrec2 : fib (j + 2) = fib j + fib (j + 1) := Nat.fib_add_two
  have hm0 : fib j ≤ fib (j + 1) := Nat.fib_mono (by omega)
  have hlen : (l ++ [fib (j + 3)]).length = 2 * j + 1 := by simp [h.len]
  have hsum : (l ++ [fib (j + 3)]).sum = (2 * j + 1) * fib (j + 3) := by
    simp only [List.sum_append, List.sum_cons, List.sum_nil, h.sum]; ring
  refine next_eq _ (j + 4) _ (by have := fib_lt_c j; omega) ?_ ?_ ?_
  · intro hmem
    rcases List.mem_append.1 hmem with h1 | h1
    · exact lt_irrefl _ (h.lt _ h1)
    · have h2 : c j = fib (j + 3) := by simpa using h1
      have := fib_lt_c j
      omega
  · rw [hlen, hsum]; exact sum_eq j
  · intro m hm
    rw [hlen, hsum]
    rcases Nat.lt_or_ge m (j + 3) with h1 | h1
    · left
      have h2 : fib m ≤ fib (j + 2) := Nat.fib_mono (by omega)
      rw [hrec]
      calc (2 * j + 1 + 1) * fib m ≤ (2 * j + 1 + 1) * fib (j + 2) := Nat.mul_le_mul_left _ h2
        _ = (2 * j + 1) * fib (j + 2) + fib (j + 2) := by ring
        _ ≤ (2 * j + 1) * fib (j + 2) + (2 * j + 1) * fib (j + 1) := by
          have : 2 * fib (j + 1) ≤ (2 * j + 1) * fib (j + 1) := Nat.mul_le_mul_right _ (by omega)
          omega
        _ = (2 * j + 1) * (fib (j + 1) + fib (j + 2)) := by ring
    · right
      have h2 : m = j + 3 := by omega
      subst h2
      exact ⟨fib (j + 3), by simp, by ring⟩

lemma inv_step {j : ℕ} {l : List ℕ} (hj : 5 ≤ j) (h : Inv j l) :
    Inv (j + 1) ((l ++ [fib (j + 3)]) ++ [c j]) := by
  have hrec : fib (j + 3) = fib (j + 1) + fib (j + 2) := Nat.fib_add_two
  have p1 : 0 < fib (j + 1) := Nat.fib_pos.2 (by omega)
  have p2 : 0 < fib (j + 2) := Nat.fib_pos.2 (by omega)
  have hcc : c j < c (j + 1) := by
    change (2 * j + 3) * fib (j + 2) + fib (j + 1) < (2 * (j + 1) + 3) * fib (j + 3) + fib (j + 2)
    rw [hrec]
    nlinarith
  refine ⟨?_, ?_, ?_, ?_⟩
  · rw [List.length_append, List.length_append, h.len]
    simp only [List.length_cons, List.length_nil]
    omega
  · have := sum_eq j
    simp only [List.sum_append, List.sum_cons, List.sum_nil, h.sum]
    change _ = 2 * (j + 1) * fib (j + 4)
    linarith
  · intro x hx
    have h3 := fib_lt_c j
    simp only [List.mem_append, List.mem_singleton] at hx
    rcases hx with (hx | hx) | hx
    · exact (h.lt x hx).trans hcc
    · omega
    · omega
  · intro x hx m hm
    simp only [List.mem_append, List.mem_singleton] at hx
    rcases hx with (hx | hx) | hx
    · exact h.nf x hx m (by omega)
    · subst hx
      have h4 : fib (j + 3) < fib (j + 4) := Nat.fib_lt_fib_succ (by omega)
      have h5 : fib (j + 4) ≤ fib m := Nat.fib_mono (by omega)
      omega
    · subst hx
      exact c_ne_fib j hj m

lemma inv_base : Inv 5 (terms 10) := by
  rw [terms_ten]
  refine ⟨by decide, by decide, by decide, ?_⟩
  intro x hx m hm
  have hx93 : x ≤ 93 := by
    simp only [List.mem_cons, List.not_mem_nil, or_false] at hx
    omega
  rcases Nat.lt_or_ge m 12 with h | h
  · interval_cases m <;> (rintro rfl; revert hx; decide)
  · have h1 : fib 12 ≤ fib m := Nat.fib_mono h
    have h2 : fib 12 = 144 := by decide
    omega

lemma inv_all (j : ℕ) (hj : 5 ≤ j) : Inv j (terms (2 * j)) := by
  induction j, hj using Nat.le_induction with
  | base => exact inv_base
  | succ j hj ih =>
    have h1 : terms (2 * j + 1) = terms (2 * j) ++ [fib (j + 3)] := by
      change terms (2 * j) ++ [next (terms (2 * j))] = _
      rw [stepA hj ih]
    have h2 : terms (2 * j + 1 + 1) = (terms (2 * j) ++ [fib (j + 3)]) ++ [c j] := by
      change terms (2 * j + 1) ++ [next (terms (2 * j + 1))] = _
      rw [h1, stepB hj ih]
    rw [show 2 * (j + 1) = 2 * j + 1 + 1 by ring, h2]
    exact inv_step hj ih

/-- The conjecture: for `n > 4`, `a(2n+1)` is the Fibonacci number with index `n+3`. -/
theorem conjecture : ∀ n : ℕ, n > 4 → a (2 * n + 1) = Nat.fib (n + 3) := by
  intro n hn
  unfold a
  rw [Nat.add_sub_cancel]
  exact stepA hn (inv_all n hn)

end A248982

#print axioms A248982.conjecture
