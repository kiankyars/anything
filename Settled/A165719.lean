/-
OEIS A165719: Integers of the form k*(k+9)/8.
Conjecture (Bill McEachen, May 06 2026), verbatim from the entry:
  "Conjecture: Valid k values are pairs of the form (8*m-1,8*m) for m=1,2,3.... If true, 17 is the
  only prime term."
  (It answers the question in the comments: "Only one term is a prime number (17). Are all others composite?")
Result: PROVED
Idea of the proof: k and k+9 have opposite parity, so 8 divides k(k+9) exactly when 8 divides k or 8 divides
  k+9, that is k = 8m or k = 8m-1. In the first case the term is m(8m+9), in the second case it is
  (8m-1)(m+1). The second product always has two factors larger than 1, the first one is a product of
  two factors larger than 1 unless m = 1, which gives 17.
-/
import Mathlib

namespace A165719

/-- `v` is a term of the sequence: an integer of the form `k*(k+9)/8` with `k = 1, 2, 3, ...`. -/
def IsTerm (v : ℕ) : Prop := ∃ k : ℕ, 1 ≤ k ∧ 8 ∣ k * (k + 9) ∧ v = k * (k + 9) / 8

-- agreement with the OEIS data (k = 1, ..., 176)
#guard ((List.range 200).filter (fun k => 1 ≤ k ∧ 8 ∣ k * (k + 9))).map (fun k => k * (k + 9) / 8)
  |>.take 47 |> (· = [14,17,45,50,92,99,155,164,234,245,329,342,440,455,567,584,710,729,
  869,890,1044,1067,1235,1260,1442,1469,1665,1694,1904,1935,2159,2192,
  2430,2465,2717,2754,3020,3059,3339,3380,3674,3717,4025,4070,4392,4439,4775])

theorem valid_k (k : ℕ) (hk : 1 ≤ k) :
    8 ∣ k * (k + 9) ↔ ∃ m : ℕ, 1 ≤ m ∧ (k = 8 * m - 1 ∨ k = 8 * m) := by
  constructor
  · intro h
    have h1 : k % 8 = 0 ∨ k % 8 = 7 := by
      have h2 : (k % 8) * ((k % 8 + 9) % 8) % 8 = 0 := by
        rw [Nat.dvd_iff_mod_eq_zero, Nat.mul_mod, Nat.add_mod] at h
        simpa [Nat.mul_mod, Nat.add_mod] using h
      have h3 : k % 8 < 8 := Nat.mod_lt _ (by norm_num)
      generalize k % 8 = r at *
      interval_cases r <;> simp_all
    rcases h1 with h1 | h1
    · exact ⟨k / 8, by omega, Or.inr (by omega)⟩
    · exact ⟨k / 8 + 1, by omega, Or.inl (by omega)⟩
  · rintro ⟨m, hm, h | h⟩
    · obtain ⟨t, rfl⟩ : ∃ t, m = t + 1 := ⟨m - 1, by omega⟩
      have : k + 9 = 8 * (t + 2) := by omega
      rw [this]; exact ⟨k * (t + 2), by ring⟩
    · rw [h]; exact ⟨m * (8 * m + 9), by ring⟩

/-- The conjecture: the valid `k` are exactly the numbers `8m-1` and `8m` with `m = 1, 2, 3, ...`,
and 17 is the only prime term. -/
theorem conjecture :
    (∀ k : ℕ, 1 ≤ k → (8 ∣ k * (k + 9) ↔ ∃ m : ℕ, 1 ≤ m ∧ (k = 8 * m - 1 ∨ k = 8 * m))) ∧
    (∀ v : ℕ, (IsTerm v ∧ v.Prime) ↔ v = 17) := by
  refine ⟨valid_k, fun v => ⟨?_, ?_⟩⟩
  · rintro ⟨⟨k, hk, hd, rfl⟩, hp⟩
    obtain ⟨m, hm, h | h⟩ := (valid_k k hk).1 hd
    · exfalso
      obtain ⟨t, rfl⟩ : ∃ t, m = t + 1 := ⟨m - 1, by omega⟩
      have h1 : k + 9 = 8 * (t + 2) := by omega
      have h2 : k * (k + 9) / 8 = k * (t + 2) := by
        rw [h1, show k * (8 * (t + 2)) = 8 * (k * (t + 2)) by ring, Nat.mul_div_cancel_left _ (by norm_num)]
      rw [h2] at hp
      exact Nat.not_prime_mul (by omega) (by omega) hp
    · have h2 : k * (k + 9) / 8 = m * (8 * m + 9) := by
        rw [h, show 8 * m * (8 * m + 9) = 8 * (m * (8 * m + 9)) by ring, Nat.mul_div_cancel_left _ (by norm_num)]
      rw [h2] at hp ⊢
      by_cases h1 : m = 1
      · subst h1; norm_num
      · exact absurd hp (Nat.not_prime_mul h1 (by omega))
  · rintro rfl
    exact ⟨⟨8, by norm_num, by norm_num, by norm_num⟩, by norm_num⟩

end A165719

#print axioms A165719.conjecture
