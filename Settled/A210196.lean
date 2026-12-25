/-
OEIS A210196: Triangle of coefficients of polynomials v(n,x) jointly generated with A210195;
see the Formula section.
  [Formula section: u(n,x) = u(n-1,x) + v(n-1,x) + 1, v(n,x) = 2*x*u(n-1,x) + 2*x*v(n-1,x) + 1,
   where u(1,x)=1, v(1,x)=1.]
Conjecture (Knud Werner, Jan 10 2022), verbatim from the entry:
  "Conjecture: T(n,0) = 1 and T(n,k) = 2^(k+1)*binomial(n-1,k) if k>0."
Result: PROVED
Idea of the proof: Let s = u + v.  The recurrence gives s(n) = (1+2x)*s(n-1) + 2, and by
induction x*s(n) = (1+2x)^n - 1.  Therefore v(n) = 2x*s(n-1) + 1 = 2*(1+2x)^(n-1) - 1.
Expanding by the binomial theorem, the coefficient of x^k is 2*2^k*binomial(n-1,k) for k > 0,
and the constant term is 2 - 1 = 1.
-/
import Mathlib

open Polynomial

namespace A210196

/-- the pair `(u(n+1,x), v(n+1,x))` of polynomials of the Formula section -/
noncomputable def uv : ℕ → ℤ[X] × ℤ[X]
  | 0 => (1, 1)
  | n + 1 => ((uv n).1 + (uv n).2 + 1, 2 * X * (uv n).1 + 2 * X * (uv n).2 + 1)

/-- `u(n,x)` for `n ≥ 1` -/
noncomputable def u (n : ℕ) : ℤ[X] := (uv (n - 1)).1

/-- `v(n,x)` for `n ≥ 1` -/
noncomputable def v (n : ℕ) : ℤ[X] := (uv (n - 1)).2

/-- the triangle: `T(n,k)` is the coefficient of `x^k` in `v(n,x)` -/
noncomputable def T (n k : ℕ) : ℤ := (v n).coeff k

-- the defining recurrence of the entry
example : u 1 = 1 := rfl
example : v 1 = 1 := rfl
lemma u_rec (n : ℕ) (hn : 2 ≤ n) : u n = u (n - 1) + v (n - 1) + 1 := by
  obtain ⟨m, rfl⟩ := Nat.exists_eq_add_of_le hn
  simp only [u, v, show 2 + m - 1 = m + 1 by omega, show m + 1 - 1 = m by omega, uv]
lemma v_rec (n : ℕ) (hn : 2 ≤ n) :
    v n = 2 * X * u (n - 1) + 2 * X * v (n - 1) + 1 := by
  obtain ⟨m, rfl⟩ := Nat.exists_eq_add_of_le hn
  simp only [u, v, show 2 + m - 1 = m + 1 by omega, show m + 1 - 1 = m by omega, uv]

-- agreement with the data: rows 1..5 of the triangle
example : v 1 = 1 := rfl
example : v 2 = 1 + 4 * X := by simp only [v, uv]; ring
example : v 3 = 1 + 8 * X + 8 * X ^ 2 := by simp only [v, uv]; ring
example : v 4 = 1 + 12 * X + 24 * X ^ 2 + 16 * X ^ 3 := by simp only [v, uv]; ring
example : v 5 = 1 + 16 * X + 48 * X ^ 2 + 64 * X ^ 3 + 32 * X ^ 4 := by simp only [v, uv]; ring

lemma sum_eq (n : ℕ) : X * ((uv n).1 + (uv n).2) = (1 + 2 * X : ℤ[X]) ^ (n + 1) - 1 := by
  induction n with
  | zero => simp only [uv]; ring
  | succ n ih =>
    have : X * ((uv (n + 1)).1 + (uv (n + 1)).2)
        = (1 + 2 * X) * (X * ((uv n).1 + (uv n).2)) + 2 * X := by
      simp only [uv]; ring
    rw [this, ih]; ring

lemma v_closed (n : ℕ) : (uv n).2 = 2 * (1 + 2 * X : ℤ[X]) ^ n - 1 := by
  cases n with
  | zero => simp only [uv]; ring
  | succ n =>
    have : (uv (n + 1)).2 = 2 * (X * ((uv n).1 + (uv n).2)) + 1 := by simp only [uv]; ring
    rw [this, sum_eq]; ring

lemma coeff_pow (m : ℕ) : ∀ k, ((1 + 2 * X : ℤ[X]) ^ m).coeff k = 2 ^ k * (m.choose k : ℤ) := by
  induction m with
  | zero =>
    intro k
    cases k with
    | zero => simp
    | succ k => simp [coeff_one]
  | succ m ih =>
    intro k
    have e : (1 + 2 * X : ℤ[X]) ^ (m + 1)
        = (1 + 2 * X : ℤ[X]) ^ m + C 2 * ((1 + 2 * X : ℤ[X]) ^ m * X) := by
      rw [show (C 2 : ℤ[X]) = 2 from rfl]; ring
    rw [e, coeff_add, coeff_C_mul]
    cases k with
    | zero => rw [ih 0]; simp
    | succ k =>
      rw [coeff_mul_X, ih, ih, Nat.choose_succ_succ]
      push_cast; ring

/-- the conjecture (for all rows `n ≥ 1`; for `k ≥ n` both sides are 0) -/
theorem conjecture : ∀ n : ℕ, 1 ≤ n →
    T n 0 = 1 ∧ ∀ k : ℕ, 0 < k → T n k = 2 ^ (k + 1) * ((n - 1).choose k : ℤ) := by
  intro n _
  have key : ∀ k, T n k = 2 * (2 ^ k * ((n - 1).choose k : ℤ)) - (1 : ℤ[X]).coeff k := by
    intro k
    unfold T v
    rw [v_closed, coeff_sub, show (2 : ℤ[X]) * (1 + 2 * X) ^ (n - 1)
      = C 2 * (1 + 2 * X) ^ (n - 1) from rfl, coeff_C_mul, coeff_pow]
  constructor
  · rw [key 0]; simp
  · intro k hk
    rw [key k, coeff_one, ite_eq_right (by omega)]
    ring

end A210196

#print axioms A210196.conjecture
