/-
OEIS A292273: For odd n: a(n) = 0, and for even n: a(n) = -mu(n), where mu is Moebius function (A008683).
Conjecture (Mats Granvik, Jul 06 2024), verbatim from the entry:
  "Conjecture: a(n) = Re(A008683(n)*(i^n))."
Result: PROVED
Idea of the proof: For odd n the power i^n is i or -i, so its real part is 0. If n is
twice an odd number, then i^n = -1 and the real part is -mu(n). If n is divisible by 4,
then n is not squarefree, so mu(n) = 0 and both sides vanish.
-/
import Mathlib

namespace A292273

/-- For odd n: a(n) = 0, and for even n: a(n) = -mu(n). -/
def a (n : ℕ) : ℤ := if n % 2 = 1 then 0 else - ArithmeticFunction.moebius n

-- agreement with the OEIS data (offset 1)
#guard (List.range 105).map (fun i => a (i + 1)) =
  [0,1,0,0,0,-1,0,0,0,-1,0,0,0,-1,0,0,0,0,0,0,0,-1,0,0,0,-1,0,0,0,1,0,0,
   0,-1,0,0,0,-1,0,0,0,1,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,0,-1,0,0,
   0,1,0,0,0,1,0,0,0,-1,0,0,0,1,0,0,0,-1,0,0,0,-1,0,0,0,0,0,0,0,-1,0,0,0,0,0,0,0,1,0,0,0]

/-- the conjecture: a(n) = Re(mu(n) * i^n) for every n >= 1 -/
theorem conjecture : ∀ n : ℕ, 1 ≤ n →
    (a n : ℝ) = ((ArithmeticFunction.moebius n : ℂ) * Complex.I ^ n).re := by
  intro n _
  obtain ⟨q, r, hr, rfl⟩ : ∃ q r, r < 4 ∧ n = 4 * q + r := ⟨n / 4, n % 4, by omega, by omega⟩
  have hpow : Complex.I ^ (4 * q + r) = Complex.I ^ r := by
    rw [pow_add, pow_mul, Complex.I_pow_four, one_pow, one_mul]
  rw [hpow]
  unfold a
  interval_cases r
  · -- 4 divides n, so mu(n) = 0
    have hns : ¬ Squarefree (4 * q + 0) := by
      intro h
      have := h 2 ⟨q, by ring⟩
      simp at this
    rw [ArithmeticFunction.moebius_eq_zero_of_not_squarefree hns]
    simp
  · have h : (4 * q + 1) % 2 = 1 := by omega
    rw [if_pos h]
    simp
  · have h : ¬ (4 * q + 2) % 2 = 1 := by omega
    rw [if_neg h, Complex.I_sq]
    simp
  · have h : (4 * q + 3) % 2 = 1 := by omega
    rw [if_pos h, Complex.I_pow_three]
    simp

end A292273

#print axioms A292273.conjecture
