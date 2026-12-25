/-
OEIS A141419: Triangle read by rows: T(n, k) = A000217(n) - A000217(n - k) with 1 <= k <= n.
Conjecture (L. Edson Jeffery, Jan 30 2018), verbatim from the entry:
  "Conjecture: 2*n + 1 is composite if and only if gcd(t(n,m),m) != 1, for some m."
Result: DISPROVED   (for the statement as printed; the smallest counterexample is n = 3)
Idea of the proof: For n = 3 the row of the triangle is 3, 5, 6, and gcd(t(3,3), 3) = gcd(6, 3) = 3, although 2*3+1 = 7 is
prime. In fact t(n,3) = 3(n-1) is always divisible by 3, so the condition on the right holds for every n >= 3 and says
nothing about 2n+1. Probably the second argument of the gcd was meant to be 2n+1: the statement "2n+1 is composite if and
only if gcd(t(n,m), 2n+1) != 1 for some m" is true, and it is proved below as well (from 2 t(n,m) = m(2n+1-m)).
-/
import Mathlib

namespace A141419

/-- Triangular numbers, A000217. -/
def tri (n : ℕ) : ℕ := n * (n + 1) / 2

/-- The triangle `T(n, k) = A000217(n) - A000217(n - k)`, `1 ≤ k ≤ n`. -/
def t (n k : ℕ) : ℕ := tri n - tri (n - k)

-- agreement with the OEIS data (rows 1 to 10)
#guard (List.range 10).flatMap (fun i => (List.range (i + 1)).map (fun j => t (i + 1) (j + 1))) =
  [1,2,3,3,5,6,4,7,9,10,5,9,12,14,15,6,11,15,18,20,21,7,13,18,22,25,27,
   28,8,15,21,26,30,33,35,36,9,17,24,30,35,39,42,44,45,10,19,27,34,40,
   45,49,52,54,55]

/-- `N` is composite. -/
def Composite (N : ℕ) : Prop := 1 < N ∧ ¬ N.Prime

/-- The conjecture as printed is false. -/
theorem conjecture : ¬ ∀ n : ℕ, 1 ≤ n →
    (Composite (2 * n + 1) ↔ ∃ m, 1 ≤ m ∧ m ≤ n ∧ Nat.gcd (t n m) m ≠ 1) := by
  intro h
  have h3 := (h 3 (by norm_num)).2 ⟨3, by norm_num, by norm_num, by decide⟩
  exact h3.2 (by norm_num)

lemma two_mul_tri (n : ℕ) : 2 * tri n = n * (n + 1) :=
  Nat.mul_div_cancel' (Nat.even_mul_succ_self n).two_dvd

/-- `2 t(n,m) = m (2n+1-m)`, written without subtraction: `n = m + d`. -/
lemma two_mul_t (m d : ℕ) : 2 * t (m + d) m = m * (m + 2 * d + 1) := by
  unfold t
  have h1 := two_mul_tri (m + d)
  have h2 := two_mul_tri d
  rw [Nat.add_sub_cancel_left, Nat.mul_sub, h1, h2]
  have : (m + d) * (m + d + 1) = m * (m + 2 * d + 1) + d * (d + 1) := by ring
  omega

/-- The right-hand side of the printed conjecture holds for every `n ≥ 3`, with `m = 3`. -/
theorem always_holds : ∀ n : ℕ, 3 ≤ n → Nat.gcd (t n 3) 3 = 3 := by
  intro n hn
  obtain ⟨d, rfl⟩ := Nat.exists_eq_add_of_le hn
  have h := two_mul_t 3 d
  exact Nat.gcd_eq_right ⟨d + 2, by omega⟩

/-- The presumably intended statement, with `gcd(t(n,m), 2n+1)`, is true. -/
theorem corrected : ∀ n : ℕ, 1 ≤ n →
    (Composite (2 * n + 1) ↔ ∃ m, 1 ≤ m ∧ m ≤ n ∧ Nat.gcd (t n m) (2 * n + 1) ≠ 1) := by
  intro n hn
  constructor
  · rintro ⟨h1, h2⟩
    have hp : (2 * n + 1).minFac.Prime := Nat.minFac_prime (by omega)
    have hd := Nat.minFac_dvd (2 * n + 1)
    have hsq := Nat.minFac_sq_le_self (by omega) h2
    generalize (2 * n + 1).minFac = p at *
    have hp3 : 3 ≤ p := by
      have := hp.two_le
      rcases hp.eq_two_or_odd with h | h
      · subst h; omega
      · omega
    have hpn : p ≤ n := by nlinarith
    refine ⟨p, by omega, hpn, ?_⟩
    obtain ⟨d, rfl⟩ := Nat.exists_eq_add_of_le hpn
    have h := two_mul_t p d
    have hdd : p ∣ p + 2 * d + 1 := by
      have : 2 * (p + d) + 1 = p + (p + 2 * d + 1) := by ring
      rw [this] at hd
      exact (Nat.dvd_add_right dvd_rfl).1 hd
    have ht : p ∣ t (p + d) p := by
      have h3 : p ∣ 2 * t (p + d) p := ⟨_, h⟩
      exact (Nat.Coprime.dvd_mul_left ((Nat.coprime_primes hp Nat.prime_two).2 (by omega))).1 h3
    intro hg
    have := Nat.dvd_gcd ht hd
    rw [hg] at this
    exact hp.one_lt.ne' (Nat.dvd_one.1 this)
  · rintro ⟨m, hm1, hmn, hg⟩
    refine ⟨by omega, fun hprime => hg ?_⟩
    obtain ⟨d, rfl⟩ := Nat.exists_eq_add_of_le hmn
    have h := two_mul_t m d
    rw [← Nat.coprime_iff_gcd_eq_one, Nat.coprime_comm, Nat.Prime.coprime_iff_not_dvd hprime]
    intro hdt
    have h3 : 2 * (m + d) + 1 ∣ m * (m + 2 * d + 1) := h ▸ Dvd.dvd.mul_left hdt 2
    rcases (Nat.Prime.dvd_mul hprime).1 h3 with h4 | h4
    · have := Nat.le_of_dvd (by omega) h4
      omega
    · have := Nat.le_of_dvd (by omega) h4
      omega

end A141419

#print axioms A141419.conjecture
#print axioms A141419.corrected
