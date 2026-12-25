/-
OEIS A188570: a(n) = coefficient of the term that is independent of sqrt(2) and sqrt(3) in the expansion of (1 + sqrt(2) + sqrt(3))^n.
Conjecture (Clark Kimberling, Oct 23 2024), verbatim from the entry:
  "Conjecture: every prime divides a(n) for infinitely many n, and if K(p) = (k(1), k(2),...) is the
  maximal subsequence of indices n such that p divides a(n), then the difference sequence of K(p) is
  eventually periodic; indeed, K(p) is purely periodic for the first 6 primes, with respective period
  lengths 1,5,5,3,3,5 and these periods: ..."
Result: DISPROVED
  The first claim ("every prime divides a(n) for infinitely many n") is false: the prime 23 divides
  no term a(n) at all (so K(23) is empty).
Idea of the proof: write (1+sqrt 2+sqrt 3)^n = p + q sqrt 2 + r sqrt 3 + s sqrt 6 with integers p, q, r, s;
  these four integers are unique, and a(n) = p. Going from n to n+1 is a fixed linear map on (p,q,r,s).
  Modulo 23 both 2 = 5^2 and 3 = 7^2 are squares, so everything takes place in the field with 23 elements and
  the vector (p,q,r,s) repeats with period 22. Looking at the 22 vectors of one period one sees that
  p is never 0 modulo 23. Hence 23 divides none of the numbers a(n).
-/
import Mathlib

namespace A188570

/-- Multiplication of `p + q√2 + r√3 + s√6` by `1 + √2 + √3`, in coordinates `(p, q, r, s)`. -/
def step {R : Type} [CommRing R] (v : R × R × R × R) : R × R × R × R :=
  (v.1 + 2 * v.2.1 + 3 * v.2.2.1, v.1 + v.2.1 + 3 * v.2.2.2,
   v.1 + v.2.2.1 + 2 * v.2.2.2, v.2.1 + v.2.2.1 + v.2.2.2)

/-- Coordinates of `(1 + √2 + √3)^n` with respect to `1, √2, √3, √6`; see `expansion`. -/
def coeffs : ℕ → ℤ × ℤ × ℤ × ℤ
  | 0 => (1, 0, 0, 0)
  | n + 1 => step (coeffs n)

/-- `a n` is the coefficient of `1` in the expansion of `(1 + √2 + √3)^n`. -/
def a (n : ℕ) : ℤ := (coeffs n).1

-- agreement with the OEIS data
#guard (List.range 26).map a = [1,1,6,16,80,296,1296,5216,21952,90304,375936,1555456,6456320,
  26754560,110963712,460015616,1907494912,7908659200,32792076288,
  135963148288,563742310400,2337417887744,9691567030272,40183767891968,166612591968256,690819710058496]

/-- The vector `coeffs n` really is the expansion of `(1 + √2 + √3)^n`. -/
theorem expansion (n : ℕ) :
    ((1 : ℝ) + √2 + √3) ^ n =
      (coeffs n).1 + (coeffs n).2.1 * √2 + (coeffs n).2.2.1 * √3 + (coeffs n).2.2.2 * √6 := by
  have h6 : √6 = √2 * √3 := by
    rw [← Real.sqrt_mul (by norm_num)]; norm_num
  have h2 : √2 * √2 = 2 := Real.mul_self_sqrt (by norm_num)
  have h3 : √3 * √3 = 3 := Real.mul_self_sqrt (by norm_num)
  induction n with
  | zero => simp [coeffs]
  | succ n ih =>
    rw [pow_succ, ih, h6]
    simp only [coeffs, step]
    push_cast
    linear_combination ((coeffs n).2.1 + (coeffs n).2.2.2 * √3 : ℝ) * h2 +
      ((coeffs n).2.2.1 + (coeffs n).2.2.2 * √2 : ℝ) * h3

lemma sq3 (x y : ℤ) (h : x ^ 2 = 3 * y ^ 2) : x = 0 ∧ y = 0 := by
  by_cases hy : y = 0
  · subst hy; simpa using h
  · exfalso
    have hirr : Irrational (√3) := by
      simpa using Nat.Prime.irrational_sqrt (show Nat.Prime 3 by norm_num)
    have : (√3 : ℝ) = |(x : ℝ) / y| := by
      rw [← Real.sqrt_sq_eq_abs]
      congr 1
      have hy' : (y : ℝ) ≠ 0 := by exact_mod_cast hy
      rw [div_pow, eq_div_iff (by positivity)]
      exact_mod_cast h.symm
    apply hirr
    refine ⟨|(x : ℚ) / y|, ?_⟩
    rw [this]; push_cast; rfl

lemma sq6 (x y : ℤ) (h : x ^ 2 = 6 * y ^ 2) : x = 0 ∧ y = 0 := by
  by_cases hy : y = 0
  · subst hy; simpa using h
  · exfalso
    have h2 : (2 : ℤ) ∣ x := by
      have : (2 : ℤ) ∣ x ^ 2 := ⟨3 * y ^ 2, by rw [h]; ring⟩
      exact Int.prime_two.dvd_of_dvd_pow this
    obtain ⟨z, rfl⟩ := h2
    -- 2 z^2 = 3 y^2
    have h' : (2 * z ^ 2 : ℤ) = 3 * y ^ 2 := by nlinarith
    have hirr : Irrational (√6) := by
      have : ¬ IsSquare (6 : ℕ) := by
        rintro ⟨r, hr⟩
        have : r ≤ 2 := by nlinarith
        interval_cases r <;> omega
      simpa using (irrational_sqrt_natCast_iff (n := 6)).2 this
    have : (√6 : ℝ) = |((2 * z : ℤ) : ℝ) / y| := by
      rw [← Real.sqrt_sq_eq_abs]
      congr 1
      have hy' : (y : ℝ) ≠ 0 := by exact_mod_cast hy
      rw [div_pow, eq_div_iff (by positivity)]
      exact_mod_cast h.symm
    apply hirr
    refine ⟨|((2 * z : ℤ) : ℚ) / y|, ?_⟩
    rw [this]; push_cast; rfl

/-- `1, √2, √3, √6` are linearly independent over the integers. -/
theorem independent (p q r s : ℤ) (h : (p : ℝ) + q * √2 + r * √3 + s * √6 = 0) :
    p = 0 ∧ q = 0 ∧ r = 0 ∧ s = 0 := by
  have h6 : √6 = √2 * √3 := by
    rw [← Real.sqrt_mul (by norm_num)]; norm_num
  have h2 : √2 * √2 = 2 := Real.mul_self_sqrt (by norm_num)
  have h3 : √3 * √3 = 3 := Real.mul_self_sqrt (by norm_num)
  rw [h6] at h
  have key : ((p ^ 2 + 2 * q ^ 2 - 3 * r ^ 2 - 6 * s ^ 2 : ℤ) : ℝ) + ((2 * p * q - 6 * r * s : ℤ) : ℝ) * √2 = 0 := by
    push_cast
    have e : (p : ℝ) + q * √2 = -(√3 * (r + s * √2)) := by linear_combination h
    have e2 : ((p : ℝ) + q * √2) ^ 2 = 3 * (r + s * √2) ^ 2 := by
      rw [e]; linear_combination ((r : ℝ) + s * √2) ^ 2 * h3
    linear_combination e2 - (q ^ 2 - 3 * s ^ 2 : ℝ) * h2
  have hirr : Irrational (√2) := irrational_sqrt_two
  have hB : (2 * p * q - 6 * r * s : ℤ) = 0 := by
    by_contra hne
    apply hirr
    refine ⟨-((p ^ 2 + 2 * q ^ 2 - 3 * r ^ 2 - 6 * s ^ 2 : ℤ) : ℚ) / ((2 * p * q - 6 * r * s : ℤ) : ℚ), ?_⟩
    have hne' : ((2 * p * q - 6 * r * s : ℤ) : ℝ) ≠ 0 := by exact_mod_cast hne
    rw [Rat.cast_div, div_eq_iff (by exact_mod_cast hne)]
    push_cast at key ⊢
    linear_combination -key
  have hA : (p ^ 2 + 2 * q ^ 2 - 3 * r ^ 2 - 6 * s ^ 2 : ℤ) = 0 := by
    rw [hB] at key
    simp only [Int.cast_zero, zero_mul, add_zero] at key
    exact_mod_cast key
  have hprod : (p ^ 2 - 2 * q ^ 2 - 3 * (r ^ 2 - 2 * s ^ 2)) * (p ^ 2 - 2 * q ^ 2 + 3 * (r ^ 2 - 2 * s ^ 2)) = 0 := by
    linear_combination (p ^ 2 + 2 * q ^ 2 + 3 * r ^ 2 + 6 * s ^ 2) * hA - 2 * (2 * p * q + 6 * r * s) * hB
  rcases mul_eq_zero.1 hprod with h1 | h1
  · obtain ⟨hp, hr⟩ := sq3 p r (by linarith)
    subst hp hr
    obtain ⟨hq, hs⟩ := sq3 q s (by linarith)
    exact ⟨rfl, hq, rfl, hs⟩
  · obtain ⟨hp, hs⟩ := sq6 p s (by linarith)
    subst hp hs
    obtain ⟨hq, hr⟩ := sq6 (2 * q) r (by linarith)
    exact ⟨rfl, by omega, hr, rfl⟩

/-- Hence `a n` is *the* rational coefficient in the expansion of `(1 + √2 + √3)^n`. -/
theorem a_unique (n : ℕ) (p q r s : ℤ)
    (h : ((1 : ℝ) + √2 + √3) ^ n = p + q * √2 + r * √3 + s * √6) : p = a n := by
  rw [expansion n] at h
  have := (independent (p - (coeffs n).1) (q - (coeffs n).2.1) (r - (coeffs n).2.2.1)
    (s - (coeffs n).2.2.2) (by push_cast; linear_combination -h)).1
  unfold a; omega

/-- reduction of a vector modulo 23 -/
def red (v : ℤ × ℤ × ℤ × ℤ) : ZMod 23 × ZMod 23 × ZMod 23 × ZMod 23 :=
  (v.1, v.2.1, v.2.2.1, v.2.2.2)

lemma red_step (v : ℤ × ℤ × ℤ × ℤ) : red (step v) = step (red v) := by
  simp [red, step]

lemma red_coeffs (n : ℕ) : red (coeffs n) = step^[n] ((1, 0, 0, 0) : ZMod 23 × ZMod 23 × ZMod 23 × ZMod 23) := by
  induction n with
  | zero => simp [red, coeffs]
  | succ n ih => rw [coeffs, red_step, ih, Function.iterate_succ_apply']

lemma period : Function.IsPeriodicPt step 22 ((1, 0, 0, 0) : ZMod 23 × ZMod 23 × ZMod 23 × ZMod 23) := by
  show step^[22] _ = _
  decide

/-- The prime 23 divides no term of the sequence. -/
theorem never_23 (n : ℕ) : ¬ (23 : ℤ) ∣ a n := by
  intro h
  have h0 : (red (coeffs n)).1 = 0 := by
    show ((coeffs n).1 : ZMod 23) = 0
    exact (ZMod.intCast_zmod_eq_zero_iff_dvd _ 23).2 (by exact_mod_cast h)
  rw [red_coeffs, ← period.iterate_mod_apply n] at h0
  have hlt : n % 22 < 22 := Nat.mod_lt _ (by norm_num)
  have all : ∀ m < 22, (step^[m] ((1, 0, 0, 0) : ZMod 23 × ZMod 23 × ZMod 23 × ZMod 23)).1 ≠ 0 := by
    decide
  exact all _ hlt h0

/-- The conjecture "every prime divides a(n) for infinitely many n" is false. -/
theorem conjecture : ¬ (∀ p : ℕ, p.Prime → {n : ℕ | (p : ℤ) ∣ a n}.Infinite) := by
  intro h
  obtain ⟨n, hn⟩ := (h 23 (by norm_num)).nonempty
  exact never_23 n (by exact_mod_cast hn)

end A188570

#print axioms A188570.conjecture
