import Mathlib

/-!
# A225577: Zhi-Wei Sun's conjecture on Mersenne primes is false

Entry A225577 of the OEIS: "Least integer m>1 such that 1^2,2^2,...,n^2 are pairwise
incongruent modulo 2^m-1."

Conjecture (Zhi-Wei Sun, May 10 2013): "a(n) is the least prime p such that 2^p-1 is a
Mersenne prime greater than 2n-1."

It fails at `n = 2^30`. The composite number `2^49 - 1 = 127 * 4432676798593` already separates
the squares, because its large prime factor exceeds `2n`, while the next Mersenne prime above
`2n - 1 = 2^31 - 1` is `2^61 - 1`.
-/

namespace A225577

/-- `1^2, 2^2, ..., n^2` are pairwise incongruent modulo `M`. -/
def Separates (n M : ℕ) : Prop :=
  ∀ x y : ℕ, 1 ≤ x → x < y → y ≤ n → ¬ x ^ 2 ≡ y ^ 2 [MOD M]

/-- `A225577(n)`: the least `m > 1` such that `2^m - 1` separates `1^2, ..., n^2`. -/
noncomputable def a (n : ℕ) : ℕ := sInf {m | 1 < m ∧ Separates n (2 ^ m - 1)}

/-- The printed conjecture: for every `n ≥ 1`, `a(n)` is the least prime `p` such that `2^p - 1`
is a (Mersenne) prime greater than `2n - 1`. -/
def Conjecture : Prop :=
  ∀ n ≥ 1, IsLeast {p : ℕ | p.Prime ∧ (2 ^ p - 1).Prime ∧ 2 * n - 1 < 2 ^ p - 1} (a n)

/-- Fast modular exponentiation with fuel, evaluated by the kernel. -/
def pm (m : ℕ) : ℕ → ℕ → ℕ → ℕ → ℕ
  | 0, _, _, acc => acc
  | f + 1, b, e, acc => pm m f (b * b % m) (e / 2) (if e % 2 = 1 then acc * b % m else acc)

theorem pm_spec (m : ℕ) : ∀ f b e acc : ℕ, e < 2 ^ f → pm m f b e acc ≡ acc * b ^ e [MOD m] := by
  intro f
  induction f with
  | zero =>
    intro b e acc h
    have he : e = 0 := by simpa using h
    subst he
    simpa [pm] using Nat.ModEq.refl acc
  | succ f ih =>
    intro b e acc h
    have he : e / 2 < 2 ^ f := by rw [pow_succ] at h; omega
    have h2 : b ^ e = (b * b) ^ (e / 2) * b ^ (e % 2) := by
      rw [← pow_two, ← pow_mul, ← pow_add, Nat.div_add_mod]
    have h1 : (b * b % m) ^ (e / 2) ≡ (b * b) ^ (e / 2) [MOD m] := (Nat.mod_modEq _ _).pow _
    show pm m f (b * b % m) (e / 2) (if e % 2 = 1 then acc * b % m else acc) ≡ acc * b ^ e [MOD m]
    refine (ih _ _ _ he).trans ?_
    split_ifs with h3
    · have h4 := (Nat.mod_modEq (acc * b) m).mul h1
      have h5 : acc * b ^ e = acc * b * (b * b) ^ (e / 2) := by rw [h2, h3]; ring
      rw [h5]; exact h4
    · have h3' : e % 2 = 0 := by omega
      have h5 : acc * b ^ e = acc * (b * b) ^ (e / 2) := by rw [h2, h3']; ring
      rw [h5]; exact (Nat.ModEq.refl acc).mul h1

theorem ne_one_of_pm {k : ℕ} (hk : k < 2 ^ 43)
    (h : pm 4432676798593 43 5 k 1 % 4432676798593 ≠ 1) :
    (5 : ZMod 4432676798593) ^ k ≠ 1 := by
  intro h1
  have h2 : ((5 ^ k : ℕ) : ZMod 4432676798593) = ((1 : ℕ) : ZMod 4432676798593) := by
    push_cast; exact h1
  have h3 : 5 ^ k ≡ 1 [MOD 4432676798593] := (ZMod.natCast_eq_natCast_iff _ _ _).1 h2
  have h4 := (pm_spec 4432676798593 43 5 k 1 hk).trans (by simpa using h3)
  exact h (by simpa [Nat.ModEq] using h4)

theorem eq_one_of_pm {k : ℕ} (hk : k < 2 ^ 43)
    (h : pm 4432676798593 43 5 k 1 % 4432676798593 = 1) :
    (5 : ZMod 4432676798593) ^ k = 1 := by
  have h2 : pm 4432676798593 43 5 k 1 % 4432676798593 = (1 * 5 ^ k) % 4432676798593 :=
    pm_spec 4432676798593 43 5 k 1 hk
  rw [one_mul, h] at h2
  have h3 : 5 ^ k ≡ 1 [MOD 4432676798593] := by
    unfold Nat.ModEq; rw [← h2]
  have h4 := (ZMod.natCast_eq_natCast_iff _ _ _).2 h3
  push_cast at h4
  exact h4

theorem prime_Q : Nat.Prime 4432676798593 := by
  apply lucas_primality 4432676798593 (5 : ZMod 4432676798593)
  · exact eq_one_of_pm (by norm_num) (by decide +kernel)
  · intro q hq hd
    have hf : (4432676798593 - 1 : ℕ) = 2 ^ 7 * (3 ^ 2 * (7 ^ 2 * (43 * (337 * 5419)))) := by norm_num
    rw [hf] at hd
    have hcases : q = 2 ∨ q = 3 ∨ q = 7 ∨ q = 43 ∨ q = 337 ∨ q = 5419 := by
      rcases (hq.dvd_mul).1 hd with h | hd
      · exact Or.inl ((Nat.prime_dvd_prime_iff_eq hq (by norm_num)).1 (hq.dvd_of_dvd_pow h))
      rcases (hq.dvd_mul).1 hd with h | hd
      · exact Or.inr (Or.inl ((Nat.prime_dvd_prime_iff_eq hq (by norm_num)).1 (hq.dvd_of_dvd_pow h)))
      rcases (hq.dvd_mul).1 hd with h | hd
      · exact Or.inr (Or.inr (Or.inl ((Nat.prime_dvd_prime_iff_eq hq (by norm_num)).1 (hq.dvd_of_dvd_pow h))))
      rcases (hq.dvd_mul).1 hd with h | hd
      · exact Or.inr (Or.inr (Or.inr (Or.inl ((Nat.prime_dvd_prime_iff_eq hq (by norm_num)).1 h))))
      rcases (hq.dvd_mul).1 hd with h | h
      · exact Or.inr (Or.inr (Or.inr (Or.inr (Or.inl ((Nat.prime_dvd_prime_iff_eq hq (by norm_num)).1 h)))))
      · exact Or.inr (Or.inr (Or.inr (Or.inr (Or.inr ((Nat.prime_dvd_prime_iff_eq hq (by norm_num)).1 h)))))
    rcases hcases with rfl | rfl | rfl | rfl | rfl | rfl <;>
      exact ne_one_of_pm (by norm_num) (by decide +kernel)

/-- The composite number `2^49 - 1` separates the first `2^30` squares. -/
theorem separates : Separates (2 ^ 30) (2 ^ 49 - 1) := by
  intro x y hx hxy hy hmod
  have hle : x ^ 2 ≤ y ^ 2 := Nat.pow_le_pow_left hxy.le 2
  have hd : 2 ^ 49 - 1 ∣ y ^ 2 - x ^ 2 := (Nat.modEq_iff_dvd' hle).1 hmod
  have hQ : 4432676798593 ∣ y ^ 2 - x ^ 2 := dvd_trans ⟨127, by norm_num⟩ hd
  rw [Nat.sq_sub_sq] at hQ
  norm_num at hy
  rcases (Nat.Prime.dvd_mul prime_Q).1 hQ with h | h
  · have := Nat.le_of_dvd (by omega) h
    omega
  · have := Nat.le_of_dvd (by omega) h
    omega

theorem not_prime_2_49 : ¬ Nat.Prime (2 ^ 49 - 1) :=
  Nat.not_prime_of_dvd_of_lt (m := 127) (by norm_num) (by norm_num) (by norm_num)

theorem conjecture_false : ¬ Conjecture := by
  intro h
  obtain ⟨h1, h2, h3⟩ := (h (2 ^ 30) (by norm_num)).1
  have hle : a (2 ^ 30) ≤ 49 := Nat.sInf_le ⟨by norm_num, separates⟩
  generalize a (2 ^ 30) = m at h1 h2 h3 hle
  have hm : 31 < m := by
    by_contra hc
    have h4 : 2 ^ m ≤ 2 ^ 31 := Nat.pow_le_pow_right (by norm_num) (by omega)
    norm_num at h3 h4
    omega
  have c37 : ¬ Nat.Prime (2 ^ 37 - 1) :=
    Nat.not_prime_of_dvd_of_lt (m := 223) (by norm_num) (by norm_num) (by norm_num)
  have c41 : ¬ Nat.Prime (2 ^ 41 - 1) :=
    Nat.not_prime_of_dvd_of_lt (m := 13367) (by norm_num) (by norm_num) (by norm_num)
  have c43 : ¬ Nat.Prime (2 ^ 43 - 1) :=
    Nat.not_prime_of_dvd_of_lt (m := 431) (by norm_num) (by norm_num) (by norm_num)
  have c47 : ¬ Nat.Prime (2 ^ 47 - 1) :=
    Nat.not_prime_of_dvd_of_lt (m := 2351) (by norm_num) (by norm_num) (by norm_num)
  have hc : m = 37 ∨ m = 41 ∨ m = 43 ∨ m = 47 := by
    revert h1
    clear h2 h3
    interval_cases m <;> norm_num
  rcases hc with rfl | rfl | rfl | rfl
  · exact c37 h2
  · exact c41 h2
  · exact c43 h2
  · exact c47 h2

end A225577

#print axioms A225577.conjecture_false
