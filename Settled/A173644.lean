/-
OEIS A173644: a(n) = smallest positive integer m such that n^2+7m is a square.
Conjecture (Zak Seidov, Dec 05 2010, author of the entry), verbatim from the entry:
  "Conjecture: a(n)= +2*a(n-7) -a(n-14)."
Result: PROVED
Idea of the proof: If n^2 + 7m = (n+e)^2 with e >= 1, then 7m = e(2n+e), so 7 divides e or 2n+e.
The smallest e >= 1 with this property is some d <= 7 that depends only on n modulo 7,
and it gives 7*a(n) = d(2n+d). Replacing n by n+7 and n+14 leaves d unchanged, so a(n), a(n+7),
a(n+14) are in arithmetic progression, which is exactly the claimed recurrence.
The entry starts at n = 1, so the recurrence is claimed for n >= 15.
-/
import Mathlib

namespace A173644

theorem exists_m (n : ℕ) : ∃ m, 0 < m ∧ IsSquare (n ^ 2 + 7 * m) :=
  ⟨2 * n + 7, by omega, ⟨n + 7, by ring⟩⟩

/-- `a n` is the smallest positive integer `m` such that `n^2 + 7m` is a square. -/
def a (n : ℕ) : ℕ := Nat.find (exists_m n)

-- agreement with the OEIS data (offset 1)
#guard (List.range 40).map (fun i => a (i + 1)) =
  [5,3,1,12,8,4,21,15,9,3,24,16,8,35,25,15,5,36,24,12,49,35,21,7,48,32,
   16,63,45,27,9,60,40,20,77,55,33,11,72,48]

/-- the smallest `e ≥ 1` with `7 ∣ e * (2n + e)` -/
def d (n : ℕ) : ℕ := if n % 7 = 0 then 7 else 7 - (2 * n) % 7

theorem d_pos (n : ℕ) : 0 < d n := by
  unfold d; split_ifs <;> omega

theorem d_dvd (n : ℕ) : 7 ∣ d n * (2 * n + d n) := by
  by_cases h : n % 7 = 0
  · have : d n = 7 := by simp [d, h]
    rw [this]; exact Dvd.intro _ rfl
  · have : 7 ∣ 2 * n + d n := by
      unfold d; rw [if_neg h]; omega
    exact Dvd.dvd.mul_left this _

theorem d_min (n e : ℕ) (he : 0 < e) (h : 7 ∣ e * (2 * n + e)) : d n ≤ e := by
  rcases (Nat.Prime.dvd_mul (by norm_num)).1 h with h | h
  · unfold d; split_ifs <;> omega
  · unfold d; split_ifs <;> omega

theorem seven_mul_a (n : ℕ) : 7 * a n = d n * (2 * n + d n) := by
  obtain ⟨m0, hm0⟩ := d_dvd n
  have hpos := d_pos n
  rw [hm0]
  congr 1
  apply le_antisymm
  · apply Nat.find_min'
    refine ⟨?_, ⟨n + d n, ?_⟩⟩
    · rcases Nat.eq_zero_or_pos m0 with h | h
      · subst h
        have : 0 < d n * (2 * n + d n) := by positivity
        omega
      · exact h
    · rw [← hm0]; ring
  · obtain ⟨h1, r, hr⟩ := Nat.find_spec (exists_m n)
    change 0 < a n at h1
    change n ^ 2 + 7 * a n = r * r at hr
    have hrn : n < r := by nlinarith
    obtain ⟨e, rfl⟩ := Nat.exists_eq_add_of_lt hrn
    have h7 : 7 * a n = (e + 1) * (2 * n + (e + 1)) := by nlinarith
    have hle := d_min n (e + 1) (by omega) ⟨a n, h7.symm⟩
    have : d n * (2 * n + d n) ≤ (e + 1) * (2 * n + (e + 1)) :=
      Nat.mul_le_mul hle (by omega)
    omega

theorem d_add_seven (n : ℕ) : d (n + 7) = d n := by
  unfold d
  have h1 : (n + 7) % 7 = n % 7 := by omega
  have h2 : (2 * (n + 7)) % 7 = (2 * n) % 7 := by omega
  rw [h1, h2]

/-- the conjecture: `a(n) = 2 a(n-7) - a(n-14)` (as integers) for all `n ≥ 15` -/
theorem conjecture : ∀ n : ℕ, 15 ≤ n → (a n : ℤ) = 2 * (a (n - 7) : ℤ) - (a (n - 14) : ℤ) := by
  intro n hn
  obtain ⟨m, rfl⟩ := Nat.exists_eq_add_of_le (show 14 ≤ n by omega)
  have e1 : 14 + m - 7 = m + 7 := by omega
  have e2 : 14 + m - 14 = m := by omega
  have e3 : 14 + m = m + 7 + 7 := by omega
  rw [e1, e2, e3]
  have h0 := seven_mul_a m
  have h1 := seven_mul_a (m + 7)
  have h2 := seven_mul_a (m + 7 + 7)
  rw [d_add_seven, d_add_seven] at h2
  rw [d_add_seven] at h1
  zify at h0 h1 h2
  linarith

end A173644

#print axioms A173644.conjecture
