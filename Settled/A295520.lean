/-
OEIS A295520: a(n) is the least k >= 0 such that n XOR k is prime (where XOR denotes the bitwise XOR operator).
Conjecture (Rémy Sigrist, Nov 23 2017), verbatim from the entry:
  "Empirically, for any k > 1, a(2*k+1) = a(2*k)-1."
Result: PROVED
Idea of the proof: The numbers 2k and 2k+1 differ only in the last bit, so (2k+1) XOR j = 2k XOR (j with its last
  bit flipped). Hence the claim holds as soon as the smallest j with 2k XOR j prime is odd. An even j gives an even
  prime, so 2k XOR j = 2, and then j = 2k XOR 2 still has the leading bit 2^m of 2k (here k > 1 is used).
  By Bertrand's postulate there is a prime p between 2^m and 2^(m+1). It is odd and shares its leading bit with 2k,
  so j = 2k XOR p is smaller than 2^m. So the least j is always odd and the two values differ by exactly 1.
-/
import Mathlib

namespace A295520

theorem ex (n : ℕ) : ∃ k, (n ^^^ k).Prime := ⟨n ^^^ 2, by
  rw [← Nat.xor_assoc, Nat.xor_self, Nat.zero_xor]; exact Nat.prime_two⟩

/-- `a n` is the least `k ≥ 0` such that `n XOR k` is prime. -/
def a (n : ℕ) : ℕ := Nat.find (ex n)

-- agreement with the OEIS data
#guard (List.range 85).map a = [2,2,0,0,1,0,1,0,3,2,1,0,1,0,3,2,1,0,1,0,3,2,1,0,5,4,5,4,1,0,1,0,5,4,
  7,6,1,0,3,2,1,0,1,0,3,2,1,0,5,4,7,6,1,0,3,2,3,2,1,0,1,0,3,2,3,2,1,0,
  3,2,1,0,1,0,3,2,3,2,1,0,3,2,1,0,7]

theorem x00 (m i : ℕ) : (2 * m) ^^^ (2 * i) = 2 * (m ^^^ i) := by
  have := Nat.xor_bit false m false i; simpa [Nat.bit_val] using this
theorem x01 (m i : ℕ) : (2 * m) ^^^ (2 * i + 1) = 2 * (m ^^^ i) + 1 := by
  have := Nat.xor_bit false m true i; simpa [Nat.bit_val] using this
theorem x10 (m i : ℕ) : (2 * m + 1) ^^^ (2 * i) = 2 * (m ^^^ i) + 1 := by
  have := Nat.xor_bit true m false i; simpa [Nat.bit_val] using this
theorem x11 (m i : ℕ) : (2 * m + 1) ^^^ (2 * i + 1) = 2 * (m ^^^ i) := by
  have := Nat.xor_bit true m true i; simpa [Nat.bit_val] using this

theorem even_prime {x : ℕ} (h : (2 * x).Prime) : x = 1 := by
  have := (Nat.prime_dvd_prime_iff_eq Nat.prime_two h).mp (Dvd.intro _ rfl)
  omega

/-- There is an index `i`, smaller than `k XOR 1`, with `2 (k XOR i) + 1` prime. -/
theorem key (k : ℕ) (hk : 1 < k) : ∃ i, i < k ^^^ 1 ∧ (2 * (k ^^^ i) + 1).Prime := by
  set m := Nat.log 2 k with hm
  have h1 : 2 ^ m ≤ k := Nat.pow_log_le_self 2 (by omega)
  have h2 : k < 2 ^ (m + 1) := Nat.lt_pow_succ_log_self (by norm_num) k
  have hm1 : 1 ≤ m := by
    rcases Nat.eq_zero_or_pos m with h | h
    · rw [h] at h2; omega
    · exact h
  obtain ⟨p, hp, hp1, hp2⟩ := Nat.exists_prime_lt_and_le_two_mul (2 ^ (m + 1)) (by positivity)
  have hpow : 2 ^ (m + 1) = 2 * 2 ^ m := by ring
  have hm2 : 2 ≤ 2 ^ m := by
    calc 2 = 2 ^ 1 := by norm_num
      _ ≤ 2 ^ m := Nat.pow_le_pow_right (by norm_num) hm1
  have hodd : p % 2 = 1 := by
    rcases hp.eq_two_or_odd with h | h
    · omega
    · exact h
  obtain ⟨u, hu⟩ : ∃ u, p = 2 * u + 1 := ⟨p / 2, by omega⟩
  have hu1 : 2 ^ m ≤ u := by omega
  have hu2 : u < 2 ^ (m + 1) := by omega
  have tk : k.testBit m = true := Nat.testBit_of_two_pow_le_and_two_pow_add_one_gt h1 h2
  have tu : u.testBit m = true := Nat.testBit_of_two_pow_le_and_two_pow_add_one_gt hu1 hu2
  refine ⟨k ^^^ u, ?_, ?_⟩
  · have hlt : k ^^^ u < 2 ^ m := by
      apply Nat.lt_pow_two_of_testBit
      intro i hi
      rcases Nat.eq_or_lt_of_le hi with h | h
      · subst h; rw [Nat.testBit_xor, tk, tu]; rfl
      · have hp' : 2 ^ (m + 1) ≤ 2 ^ i := Nat.pow_le_pow_right (by norm_num) h
        rw [Nat.testBit_xor, Nat.testBit_lt_two_pow (by omega), Nat.testBit_lt_two_pow (by omega)]; rfl
    have hge : 2 ^ m ≤ k ^^^ 1 := by
      apply Nat.ge_two_pow_of_testBit
      rw [Nat.testBit_xor, tk, Nat.testBit_lt_two_pow (show 1 < 2 ^ m by omega)]; rfl
    omega
  · rw [← Nat.xor_assoc, Nat.xor_self, Nat.zero_xor, ← hu]; exact hp

/-- The conjecture: `a(2k+1) = a(2k) - 1` for every `k > 1` (stated in `ℤ`). -/
theorem conjecture (k : ℕ) (hk : 1 < k) : (a (2 * k + 1) : ℤ) = (a (2 * k) : ℤ) - 1 := by
  have hex : ∃ i, (2 * (k ^^^ i) + 1).Prime := (key k hk).imp fun _ h => h.2
  obtain ⟨i, hi, hpi⟩ := key k hk
  have hle : Nat.find hex ≤ i := Nat.find_min' hex hpi
  have hspec := Nat.find_spec hex
  have hmin : ∀ j, j < Nat.find hex → ¬ (2 * (k ^^^ j) + 1).Prime := fun j hj => Nat.find_min hex hj
  set i0 := Nat.find hex
  have hev : ∀ j, (2 * (k ^^^ j)).Prime → i0 < j := by
    intro j hj
    have h1 := even_prime hj
    have h2 : j = k ^^^ 1 := by rw [← h1, ← Nat.xor_assoc, Nat.xor_self, Nat.zero_xor]
    omega
  have e0 : a (2 * k) = 2 * i0 + 1 := by
    rw [a, Nat.find_eq_iff]
    refine ⟨by rw [x01]; exact hspec, ?_⟩
    intro j hj hjp
    rcases Nat.even_or_odd' j with ⟨t, ht | ht⟩
    · rw [ht, x00] at hjp; have := hev t hjp; omega
    · rw [ht, x01] at hjp; exact hmin t (by omega) hjp
  have e1 : a (2 * k + 1) = 2 * i0 := by
    rw [a, Nat.find_eq_iff]
    refine ⟨by rw [x10]; exact hspec, ?_⟩
    intro j hj hjp
    rcases Nat.even_or_odd' j with ⟨t, ht | ht⟩
    · rw [ht, x10] at hjp; exact hmin t (by omega) hjp
    · rw [ht, x11] at hjp; have := hev t hjp; omega
  rw [e0, e1]; push_cast; ring

end A295520

#print axioms A295520.conjecture
