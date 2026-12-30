/-
OEIS A221130: a(n) = 2^(2*n - 1) + n.
Conjecture (Jaroslav Krizek, Jan 02 2013), verbatim from the entry:
  "Conjecture: a(n) = the smallest numbers w such that numbers w, w+1, ..., w+k-1 for k=1..n are
   numbers of form h*2^m + m, where 1 <= h < 2^m, m = natural number (see A221129)."
Result: PROVED
Idea of the proof: Suppose N = h*2^m + m and N+1 = h'*2^m' + m' are both of the special form.
Then m < m': otherwise 2^m' divides (m+1) - m' > 0, so m is at least m' + 2^m' - 1 >= 2m', and
N >= 2^m + m is already too big for N+1 <= (2^m' - 1)*2^m' + m'.  Hence along a run
w, w+1, ..., w+n-1 of special numbers the exponents strictly increase, and the last one is at
least m0 + n - 1, where m0 is the exponent of w.  This gives w >= 2^(m0+n-1) + m0, while
w < 2^(2*m0) + m0; so m0 >= n and w >= 2^(2n-1) + n.  Conversely
2^(2n-1) + n + i = 2^(n-1-i) * 2^(n+i) + (n+i) for i = 0..n-1, so a(n) does start such a run.
-/
import Mathlib

namespace A221130

/-- the sequence, as in the name of the entry -/
def a (n : ℕ) : ℕ := 2 ^ (2 * n - 1) + n

#guard (List.range 12).map (fun i => a (i + 1)) =
  [3,10,35,132,517,2054,8199,32776,131081,524298,2097163,8388620]

/-- numbers of the form `h*2^m + m` with `1 ≤ h < 2^m`, `m` a natural number (A221129) -/
def Special (w : ℕ) : Prop := ∃ m h : ℕ, 1 ≤ m ∧ 1 ≤ h ∧ h < 2 ^ m ∧ w = h * 2 ^ m + m

/-- `Special` describes A221129: a bounded, decidable form, compared with the data of A221129 -/
def specialBool (w : ℕ) : Bool :=
  (List.range (w + 1)).any fun m => decide (1 ≤ m) && decide (m < 11) &&
    ((List.range (2 ^ m)).any fun h => decide (1 ≤ h) && decide (w = h * 2 ^ m + m))

#guard (List.range 102).filter specialBool =
  [3,6,10,11,14,19,20,27,35,36,37,43,51,52,59,68,69,70,84,100,101]

lemma step {m h m' h' N : ℕ} (h1 : 1 ≤ h) (h2' : h' < 2 ^ m')
    (e : N = h * 2 ^ m + m) (e' : N + 1 = h' * 2 ^ m' + m') : m < m' := by
  by_contra hc
  push Not at hc
  have hd : (2 ^ m' : ℤ) ∣ ((m : ℤ) + 1 - m') := by
    have hdvd : (2 ^ m' : ℤ) ∣ 2 ^ m := pow_dvd_pow 2 hc
    have : ((m : ℤ) + 1 - m') = h' * 2 ^ m' - h * 2 ^ m := by
      have e1 : (N : ℤ) = h * 2 ^ m + m := by exact_mod_cast e
      have e2 : (N : ℤ) + 1 = h' * 2 ^ m' + m' := by exact_mod_cast e'
      linarith
    rw [this]
    exact dvd_sub (Dvd.intro_left _ rfl) (hdvd.mul_left _)
  have hle : (2 ^ m' : ℤ) ≤ (m : ℤ) + 1 - m' := Int.le_of_dvd (by omega) hd
  have hle' : 2 ^ m' + m' ≤ m + 1 := by
    have : ((2 ^ m' + m' : ℕ) : ℤ) ≤ ((m + 1 : ℕ) : ℤ) := by push_cast; linarith
    exact_mod_cast this
  have hlt : m' < 2 ^ m' := Nat.lt_two_pow_self
  have hm : m' + m' ≤ m := by omega
  have hp : 2 ^ m' * 2 ^ m' ≤ 2 ^ m := by
    rw [← pow_add]; exact Nat.pow_le_pow_right (by norm_num) hm
  have hN : 2 ^ m + m ≤ N := by
    rw [e]; nlinarith [Nat.zero_le (2 ^ m)]
  have hN' : N + 1 ≤ 2 ^ m' * 2 ^ m' + m' := by
    rw [e']; nlinarith [Nat.zero_le (2 ^ m')]
  omega

lemma exps {w n m0 h0 : ℕ} (h01 : 1 ≤ h0) (e0 : w = h0 * 2 ^ m0 + m0)
    (hrun : ∀ i < n, Special (w + i)) :
    ∀ i < n, ∃ m h, m0 + i ≤ m ∧ 1 ≤ h ∧ h < 2 ^ m ∧ w + i = h * 2 ^ m + m := by
  intro i
  induction i with
  | zero =>
    intro hi
    obtain ⟨m, h, _, hh1, hh2, e⟩ := hrun 0 hi
    by_cases hm : m0 ≤ m
    · exact ⟨m, h, by omega, hh1, hh2, e⟩
    · exact ⟨m0, h0, by omega, h01, by
        -- h0 < 2^m0 is not needed from the caller: derive it from the other representation
        by_contra hc
        push Not at hc hm
        have h3 : 2 ^ m * 2 ^ m ≤ 2 ^ m0 * 2 ^ m0 :=
          Nat.mul_le_mul (Nat.pow_le_pow_right (by norm_num) hm.le)
            (Nat.pow_le_pow_right (by norm_num) hm.le)
        have h4 : w + 0 < 2 ^ m * 2 ^ m + m := by rw [e]; nlinarith [Nat.two_pow_pos m]
        have h5 : 2 ^ m0 * 2 ^ m0 ≤ h0 * 2 ^ m0 := Nat.mul_le_mul_right _ hc
        omega, by simpa using e0⟩
  | succ i ih =>
    intro hi
    obtain ⟨m, h, hm, hh1, hh2, e⟩ := ih (by omega)
    obtain ⟨m', h', _, hh1', hh2', e'⟩ := hrun (i + 1) hi
    have := step hh1 hh2' e (by rw [← e']; ring)
    exact ⟨m', h', by omega, hh1', hh2', e'⟩

/-- the conjecture: for every `n ≥ 1`, `a n` is the smallest `w` such that
`w, w+1, ..., w+n-1` are all of the form `h*2^m + m` with `1 ≤ h < 2^m` -/
theorem conjecture : ∀ n : ℕ, 1 ≤ n → IsLeast {w : ℕ | ∀ i < n, Special (w + i)} (a n) := by
  intro n hn
  constructor
  · intro i hi
    refine ⟨n + i, 2 ^ (n - 1 - i), by omega, Nat.one_le_two_pow, ?_, ?_⟩
    · exact Nat.pow_lt_pow_right (by norm_num) (by omega)
    · unfold a
      rw [← pow_add, show n - 1 - i + (n + i) = 2 * n - 1 by omega]
      ring
  · intro w hw
    have hw' : ∀ i < n, Special (w + i) := hw
    obtain ⟨m0, h0, _, h01, h02, e0⟩ := hw' 0 (by omega)
    obtain ⟨m, h, hm, hh1, hh2, e⟩ := exps h01 (by simpa using e0) hw' (n - 1) (by omega)
    have h1 : 2 ^ (m0 + (n - 1)) ≤ 2 ^ m := Nat.pow_le_pow_right (by norm_num) hm
    have h2 : 2 ^ m ≤ h * 2 ^ m := Nat.le_mul_of_pos_left _ (by omega)
    have h3 : w < 2 ^ m0 * 2 ^ m0 + m0 := by
      have : w = h0 * 2 ^ m0 + m0 := by simpa using e0
      rw [this]
      have := Nat.mul_lt_mul_of_pos_right h02 (Nat.two_pow_pos m0)
      omega
    have h4 : 2 ^ (m0 + (n - 1)) < 2 ^ (m0 + m0) := by
      rw [pow_add 2 m0 m0]; omega
    have h5 : m0 + (n - 1) < m0 + m0 := (Nat.pow_lt_pow_iff_right (by norm_num)).1 h4
    have h6 : 2 ^ (2 * n - 1) ≤ 2 ^ (m0 + (n - 1)) := Nat.pow_le_pow_right (by norm_num) (by omega)
    unfold a
    omega

end A221130

#print axioms A221130.conjecture
