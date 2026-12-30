/-
OEIS A343311: Numbers of the form x + y + z with distinct positive integers x,y,z such that (x+y+z) | x*y*z.
Conjecture (Robert Israel, Apr 12 2021), verbatim from the entry:
  "Conjecture: Consists of all composite numbers except 4, 8, 9, and 25."
Result: PROVED
Idea of the proof: If x + y + z is a prime p, then p divides one of x, y, z, which is impossible because
all three are positive and smaller than p; so every term is composite, and 4, 8, 9, 25 are excluded by trying
all triples. Conversely let n be composite, a its smallest prime factor and b = n/a, so a <= b.
If a < b take x = a, y = b, z = n - a - b; this z is positive and different from a and b unless n = 8.
If a = b, so n = a^2, take x = a, y = 2a, z = a^2 - 3a, which works for every prime a >= 7.
In each case n = a*b divides x*y*z.
-/
import Mathlib

namespace A343311

/-- The numbers listed by the sequence, exactly as in its name. -/
def S : Set ℕ := {n | ∃ x y z : ℕ, 0 < x ∧ 0 < y ∧ 0 < z ∧ x ≠ y ∧ y ≠ z ∧ x ≠ z ∧
  n = x + y + z ∧ (x + y + z) ∣ x * y * z}

/-- A computable version for the comparison with the OEIS data. -/
def test (n : ℕ) : Bool :=
  (List.range n).any fun x => (List.range n).any fun y =>
    decide (0 < x ∧ 0 < y ∧ x + y < n ∧ x ≠ y ∧ y ≠ n - x - y ∧ x ≠ n - x - y ∧
      n ∣ x * y * (n - x - y))

#guard (List.range 71).filter test = [6,10,12,14,15,16,18,20,21,22,24,26,27,28,30,32,33,34,35,36,38,39,40,
  42,44,45,46,48,49,50,51,52,54,55,56,57,58,60,62,63,64,65,66,68,69,70]

/-- the conjecture: the terms are exactly the composite numbers other than 4, 8, 9, 25. -/
theorem conjecture : S = {n | (1 < n ∧ ¬ n.Prime) ∧ n ≠ 4 ∧ n ≠ 8 ∧ n ≠ 9 ∧ n ≠ 25} := by
  ext n
  constructor
  · rintro ⟨x, y, z, hx, hy, hz, hxy, hyz, hxz, rfl, hd⟩
    have key : ∀ n ∈ [4, 8, 9, 25], ∀ x ∈ List.range n, ∀ y ∈ List.range n,
        ¬ (0 < x ∧ 0 < y ∧ x ≠ y ∧ y ≠ n - x - y ∧ x ≠ n - x - y ∧ 0 < n - x - y ∧
          n ∣ x * y * (n - x - y)) := by
      decide
    have hz' : z = (x + y + z) - x - y := by omega
    have no : ∀ n, (n = 4 ∨ n = 8 ∨ n = 9 ∨ n = 25) → x + y + z ≠ n := by
      intro n hn h
      refine key n (by simpa using hn) x (List.mem_range.2 (by omega)) y (List.mem_range.2 (by omega))
        ⟨hx, hy, hxy, by omega, by omega, by omega, ?_⟩
      rw [← h, ← hz']
      exact hd
    refine ⟨⟨by omega, ?_⟩, no 4 (by simp), no 8 (by simp), no 9 (by simp), no 25 (by simp)⟩
    intro hp
    rcases (Nat.Prime.dvd_mul hp).1 hd with h | h
    · rcases (Nat.Prime.dvd_mul hp).1 h with h | h
      · have := Nat.le_of_dvd hx h; omega
      · have := Nat.le_of_dvd hy h; omega
    · have := Nat.le_of_dvd hz h; omega
  · rintro ⟨⟨h1, hnp⟩, h4, h8, h9, h25⟩
    have hap : (n.minFac).Prime := Nat.minFac_prime (by omega)
    obtain ⟨b, hb⟩ := Nat.minFac_dvd n
    have hle : n.minFac ≤ b := by
      have h := Nat.minFac_sq_le_self (by omega : 0 < n) hnp
      have h2 : n.minFac * n.minFac ≤ n.minFac * b := by rw [← hb]; nlinarith
      exact Nat.le_of_mul_le_mul_left h2 hap.pos
    generalize n.minFac = a at hap hb hle
    subst hb
    have ha2 := hap.two_le
    rcases Nat.lt_or_ge a b with hlt | hge
    · -- the case a < b
      have hz : ∃ z, a * b = a + b + z ∧ 0 < z ∧ z ≠ a ∧ z ≠ b := by
        refine ⟨a * b - a - b, ?_, ?_, ?_, ?_⟩
        · have : a + b ≤ a * b := by nlinarith
          omega
        · have : a + b < a * b := by nlinarith
          omega
        · intro h
          have h' : a * b = a + b + a := by
            have : a + b ≤ a * b := by nlinarith
            omega
          rcases Nat.lt_or_ge a 3 with h3 | h3
          · have : a = 2 := by omega
            subst this
            omega
          · nlinarith
        · intro h
          have h' : a * b = a + b + b := by
            have : a + b ≤ a * b := by nlinarith
            omega
          rcases Nat.lt_or_ge a 3 with h3 | h3
          · have : a = 2 := by omega
            subst this
            omega
          · nlinarith
      obtain ⟨z, h, hz0, hza, hzb⟩ := hz
      exact ⟨a, b, z, by omega, by omega, hz0, by omega, fun h => hzb h.symm, fun h => hza h.symm, h,
        by rw [← h]; exact Dvd.intro z rfl⟩
    · -- the case a = b
      have hab : b = a := by omega
      subst hab
      have h7 : 7 ≤ b := by
        by_contra hcon
        have : b < 7 := by omega
        interval_cases b
        · omega
        · omega
        · exact absurd hap (by norm_num)
        · omega
        · exact absurd hap (by norm_num)
      obtain ⟨c, rfl⟩ := Nat.exists_eq_add_of_le h7
      refine ⟨7 + c, 2 * (7 + c), (7 + c) * (4 + c), by omega, by omega, by positivity, by omega, ?_, ?_, by ring, ?_⟩
      · intro h; nlinarith
      · intro h; nlinarith
      · have : 7 + c + 2 * (7 + c) + (7 + c) * (4 + c) = (7 + c) * (7 + c) := by ring
        rw [this]
        exact ⟨2 * ((7 + c) * (4 + c)), by ring⟩

end A343311

#print axioms A343311.conjecture
