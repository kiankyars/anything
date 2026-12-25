/-
OEIS A340991: Triangle T(n,k) whose k-th column is the k-fold self-convolution of the primes;
triangle T(n,k), n>=0, 0<=k<=n, read by rows.
Conjecture (Mikhail Kurkov, Apr 05 2025), verbatim from the entry:
  "Conjecture: row polynomials are x*R(n,1) for n > 0 where
   R(n,k) = R(n-1,k+1) + x*R(n-1,1)*R(1,k) for n > 1, k > 0 with R(1,k) = prime(k) for k > 0.
   The same recursion seems to work for self-convolution of any other sequence."
Result: PROVED (for the primes and for an arbitrary sequence)
Idea of the proof: Unrolling the recursion n-1 times gives
R(n,k) = p(k+n-1) + x * Sum_{i=1..n-1} R(i,1) * p(k+n-1-i), in particular
R(n,1) = p(n) + x * Sum_{i=1..n-1} R(i,1) * p(n-i).  On the other side, splitting off one factor of
the k-fold convolution shows that the row polynomials W(n) satisfy W(0) = 1 and
W(n) = x * Sum_{j=0..n-1} p(n-j) * W(j).  If W(j) = x*R(j,1) for 1 <= j < n, then the last formula
becomes W(n) = x * (p(n) + x * Sum p(n-j) R(j,1)) = x*R(n,1), and induction finishes the proof.
-/
import Mathlib

open Finset

namespace A340991

section general
variable {A : Type*} [CommRing A]

/-- the generating function `∑_{j ≥ 1} p(j) x^j` -/
noncomputable def gf (p : ℕ → A) : PowerSeries A :=
  PowerSeries.mk fun j => if j = 0 then 0 else p j

/-- the triangle: column `k` is the `k`-fold self-convolution of `p(1), p(2), ...`,
`T(n,k) = [x^n] (∑_{j≥1} p(j) x^j)^k` -/
noncomputable def T (p : ℕ → A) (n k : ℕ) : A := PowerSeries.coeff n (gf p ^ k)

/-- the `n`-th row polynomial `∑_{k=0}^{n} T(n,k) x^k` -/
noncomputable def row (p : ℕ → A) (n : ℕ) : Polynomial A :=
  ∑ k ∈ range (n + 1), Polynomial.C (T p n k) * Polynomial.X ^ k

/-- `R' p n k` is `R(n+1,k)` of the conjecture -/
noncomputable def R' (p : ℕ → A) : ℕ → ℕ → Polynomial A
  | 0, k => Polynomial.C (p k)
  | n + 1, k => R' p n (k + 1) + Polynomial.X * R' p n 1 * Polynomial.C (p k)

/-- `R(n,k)` for `n ≥ 1` -/
noncomputable def R (p : ℕ → A) (n k : ℕ) : Polynomial A := R' p (n - 1) k

/-- the defining recursion of the conjecture -/
lemma R_one (p : ℕ → A) (k : ℕ) : R p 1 k = Polynomial.C (p k) := rfl
lemma R_rec (p : ℕ → A) (n k : ℕ) (hn : 1 < n) :
    R p n k = R p (n - 1) (k + 1) + Polynomial.X * R p (n - 1) 1 * R p 1 k := by
  obtain ⟨m, rfl⟩ := Nat.exists_eq_add_of_le hn
  simp only [R, show 1 + 1 + m - 1 = m + 1 by omega, show m + 1 - 1 = m by omega, R',
    show 1 - 1 = 0 from rfl]

lemma T_zero (p : ℕ → A) (n : ℕ) : T p n 0 = if n = 0 then 1 else 0 := by
  simp [T, PowerSeries.coeff_one]

lemma T_succ (p : ℕ → A) (n k : ℕ) :
    T p n (k + 1) = ∑ j ∈ range n, p (n - j) * T p j k := by
  unfold T
  rw [pow_succ, PowerSeries.coeff_mul,
    Finset.Nat.sum_antidiagonal_eq_sum_range_succ
      (fun i j => PowerSeries.coeff i (gf p ^ k) * PowerSeries.coeff j (gf p)) n,
    sum_range_succ]
  have h0 : PowerSeries.coeff (n - n) (gf p) = 0 := by simp [gf]
  rw [h0, mul_zero, add_zero]
  refine sum_congr rfl fun j hj => ?_
  rw [mem_range] at hj
  have : PowerSeries.coeff (n - j) (gf p) = p (n - j) := by
    simp only [gf, PowerSeries.coeff_mk]
    rw [ite_eq_right (by omega)]
  rw [this, mul_comm]

lemma T_eq_zero (p : ℕ → A) : ∀ k n, n < k → T p n k = 0 := by
  intro k
  induction k with
  | zero => intro n h; omega
  | succ k ih =>
    intro n h
    rw [T_succ]
    refine sum_eq_zero fun j hj => ?_
    rw [mem_range] at hj
    rw [ih j (by omega), mul_zero]

lemma row_eq (p : ℕ → A) (n N : ℕ) (h : n < N) :
    row p n = ∑ k ∈ range N, Polynomial.C (T p n k) * Polynomial.X ^ k := by
  unfold row
  refine sum_subset (range_subset_range.2 (by omega)) fun k _ hk => ?_
  rw [mem_range] at hk
  rw [T_eq_zero p k n (by omega)]
  simp

lemma row_zero (p : ℕ → A) : row p 0 = 1 := by simp [row, T_zero]

lemma row_succ (p : ℕ → A) (n : ℕ) :
    row p (n + 1) = Polynomial.X * ∑ j ∈ range (n + 1),
      Polynomial.C (p (n + 1 - j)) * row p j := by
  rw [row, sum_range_succ', T_zero]
  simp only [Nat.add_eq_zero_iff, one_ne_zero, and_false, if_false, map_zero, zero_mul, add_zero]
  have h : ∀ j ∈ range (n + 1), Polynomial.C (p (n + 1 - j)) * row p j
      = ∑ k ∈ range (n + 1),
        Polynomial.C (p (n + 1 - j)) * (Polynomial.C (T p j k) * Polynomial.X ^ k) := by
    intro j hj
    rw [mem_range] at hj
    rw [row_eq p j (n + 1) hj, mul_sum]
  rw [sum_congr rfl h, sum_comm, mul_sum]
  refine sum_congr rfl fun k _ => ?_
  rw [T_succ, map_sum, sum_mul, mul_sum]
  refine sum_congr rfl fun j _ => ?_
  rw [map_mul]
  ring

lemma R'_closed (p : ℕ → A) (n : ℕ) : ∀ k,
    R' p n k = Polynomial.C (p (k + n)) + Polynomial.X *
      ∑ i ∈ range n, Polynomial.C (p (k + n - 1 - i)) * R' p i 1 := by
  induction n with
  | zero => intro k; simp [R']
  | succ n ih =>
    intro k
    have e : R' p (n + 1) k = R' p n (k + 1) + Polynomial.X * R' p n 1 * Polynomial.C (p k) := rfl
    rw [e, ih (k + 1), sum_range_succ, show k + 1 + n = k + (n + 1) by omega,
      show k + (n + 1) - 1 - n = k by omega]
    ring

lemma main (p : ℕ → A) (n : ℕ) : row p (n + 1) = Polynomial.X * R' p n 1 := by
  induction n using Nat.strong_induction_on with
  | _ n ih =>
    rw [row_succ, sum_range_succ', row_zero, R'_closed p n 1]
    congr 1
    rw [mul_one, add_comm, show n + 1 - 0 = 1 + n by omega, mul_sum]
    congr 1
    refine sum_congr rfl fun i hi => ?_
    rw [mem_range] at hi
    rw [ih i hi, show n + 1 - (i + 1) = 1 + n - 1 - i by omega]
    ring

end general

/-- `prime(k)`, the `k`-th prime for `k ≥ 1` -/
noncomputable def prime (k : ℕ) : ℤ := (Nat.nth Nat.Prime (k - 1) : ℤ)

/-- a computable copy of the triangle, only used to compare with the data -/
def Tc (p : ℕ → ℤ) (n : ℕ) : ℕ → ℤ
  | 0 => if n = 0 then 1 else 0
  | k + 1 => ∑ j ∈ (range n).attach, p (n - j.1) * Tc p j.1 k
termination_by k => k

lemma T_eq_Tc (p : ℕ → ℤ) : ∀ k n, T p n k = Tc p n k := by
  intro k
  induction k with
  | zero => intro n; rw [T_zero, Tc]
  | succ k ih =>
    intro n
    rw [T_succ, Tc, ← sum_attach]
    exact sum_congr rfl fun j _ => by rw [ih]

-- agreement with the triangle in the entry (rows 0..7), using the first primes 2,3,5,7,11,13,17
#guard (List.range 8).map (fun n => (List.range (n + 1)).map
    (Tc (fun k => [0,2,3,5,7,11,13,17].getD k 0) n)) =
  [[1],[0,2],[0,3,4],[0,5,12,8],[0,7,29,36,16],[0,11,58,114,96,32],
   [0,13,111,291,376,240,64],[0,17,188,669,1160,1120,576,128]]

/-- the conjecture, for the primes and for any other sequence (with values in a commutative ring) -/
theorem conjecture :
    (∀ n : ℕ, 0 < n → row prime n = Polynomial.X * R prime n 1) ∧
    (∀ (A : Type) [CommRing A] (p : ℕ → A) (n : ℕ), 0 < n →
      row p n = Polynomial.X * R p n 1) := by
  have h : ∀ (A : Type) [CommRing A] (p : ℕ → A) (n : ℕ), 0 < n →
      row p n = Polynomial.X * R p n 1 := by
    intro A _ p n hn
    obtain ⟨m, rfl⟩ := Nat.exists_eq_add_of_le' hn
    exact main p m
  exact ⟨fun n hn => h ℤ prime n hn, h⟩

end A340991

#print axioms A340991.conjecture
