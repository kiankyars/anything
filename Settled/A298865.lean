/-
OEIS A298865: The primes p and products 4*p in increasing order.
Conjecture (Clark Kimberling, Feb 13 2018), verbatim from the entry:
  "Conjecture: except for the first term, these are the nonsquares n for which there is a unique pair (x,y)
   such that x^2 - y^2 = n and x > y >= 0; see A257408."
Result: PROVED
Idea of the proof: x^2 - y^2 = (x - y)(x + y) is a product of two factors of the same parity.
An odd nonsquare n has one solution for every way of writing n = r*s with r < s, and r = 1 is always possible;
so the solution is unique exactly when n is an odd prime. For even n both factors must be even, so n = 4m,
and the solutions correspond to the ways of writing m = r*s with r < s; now uniqueness means that m is prime.
Numbers of the form 4m+2, in particular the first term 2, have no solution at all.
-/
import Mathlib

namespace A298865

/-- The numbers listed by the sequence: the primes `p` and the products `4*p`. -/
def S : Set ℕ := {n | n.Prime ∨ ∃ p : ℕ, p.Prime ∧ n = 4 * p}

/-- Computable test, for the comparison with the OEIS data. -/
def test (n : ℕ) : Bool := (2 ≤ n && (List.range n).all fun d => d < 2 || n % d != 0) ||
  (n % 4 == 0 && (2 ≤ n / 4 && (List.range (n / 4)).all fun d => d < 2 || (n / 4) % d != 0))

#guard (List.range 80).filter test = [2,3,5,7,8,11,12,13,17,19,20,23,28,29,31,37,41,43,44,47,52,53,59,61,
  67,68,71,73,76,79]

/-- The first term of the sequence is 2. -/
theorem first_term : IsLeast S 2 := by
  refine ⟨Or.inl Nat.prime_two, ?_⟩
  rintro n (h | ⟨p, hp, rfl⟩)
  · exact h.two_le
  · have := hp.two_le; omega

/-- the conjecture: apart from the first term 2, the terms are the nonsquares `n` with exactly one
pair `x > y ≥ 0` such that `x^2 - y^2 = n` (written without subtraction as `x^2 = y^2 + n`). -/
theorem conjecture : S \ {2} =
    {n | ¬ IsSquare n ∧ ∃! q : ℕ × ℕ, q.2 < q.1 ∧ q.1 ^ 2 = q.2 ^ 2 + n} := by
  ext n
  constructor
  · rintro ⟨hS | ⟨p, hp, rfl⟩, h2⟩
    · -- odd prime
      have hne : n ≠ 2 := h2
      have hodd : n % 2 = 1 := hS.eq_two_or_odd.resolve_left hne
      refine ⟨fun h => ?_, ?_⟩
      · obtain ⟨r, hr⟩ := h
        exact Nat.not_prime_mul (a := r) (b := r)
          (fun h1 => by subst h1; exact hS.ne_one (by simpa using hr))
          (fun h1 => by subst h1; exact hS.ne_one (by simpa using hr)) (hr ▸ hS)
      · obtain ⟨k, hk⟩ : ∃ k, n = 2 * k + 1 := ⟨n / 2, by omega⟩
        refine ⟨(k + 1, k), ⟨by simp, by subst hk; simp; ring⟩, ?_⟩
        rintro ⟨x, y⟩ ⟨hlt, he⟩
        simp only at hlt he
        obtain ⟨d, rfl⟩ := Nat.exists_eq_add_of_lt hlt
        have hf : n = (d + 1) * (2 * y + d + 1) := by nlinarith
        rcases (Nat.dvd_prime hS).1 (Dvd.intro _ hf.symm) with h1 | h1
        · have hd : d = 0 := by omega
          subst hd
          have : n = 2 * y + 1 := by rw [hf]; ring
          simp only [Prod.mk.injEq]; omega
        · have hpos := hS.pos
          have h3 : n * (2 * y + d + 1) = n * 1 := by rw [mul_one]; conv_rhs => rw [hf, h1]
          have h4 := Nat.eq_of_mul_eq_mul_left hpos h3
          have : d = 0 := by omega
          exfalso; exact hS.ne_one (by omega)
    · -- four times a prime
      refine ⟨fun h => ?_, ?_⟩
      · obtain ⟨r, hr⟩ := h
        have hr2 : 2 ∣ r := by
          have : 2 ∣ r * r := ⟨2 * p, by rw [← hr]; ring⟩
          rcases (Nat.Prime.dvd_mul Nat.prime_two).1 this with h | h <;> exact h
        obtain ⟨s, rfl⟩ := hr2
        have hps : p = s * s := by nlinarith
        exact Nat.not_prime_mul (a := s) (b := s)
          (fun h1 => by subst h1; exact hp.ne_one (by simpa using hps))
          (fun h1 => by subst h1; exact hp.ne_one (by simpa using hps)) (hps ▸ hp)
      · obtain ⟨k, rfl⟩ : ∃ k, p = k + 1 := ⟨p - 1, by have := hp.pos; omega⟩
        refine ⟨(k + 2, k), ⟨by simp, by simp; ring⟩, ?_⟩
        rintro ⟨x, y⟩ ⟨hlt, he⟩
        simp only at hlt he
        obtain ⟨d, rfl⟩ := Nat.exists_eq_add_of_lt hlt
        have hf : (d + 1) * (2 * y + d + 1) = 4 * (k + 1) := by nlinarith
        have hdodd : d % 2 = 1 := by
          rcases Nat.mod_two_eq_zero_or_one d with h | h
          · exfalso
            have : ((d + 1) * (2 * y + d + 1)) % 2 = 1 := by
              rw [Nat.mul_mod]
              have a1 : (d + 1) % 2 = 1 := by omega
              have a2 : (2 * y + d + 1) % 2 = 1 := by omega
              rw [a1, a2]
            omega
          · exact h
        obtain ⟨e, rfl⟩ : ∃ e, d = 2 * e + 1 := ⟨d / 2, by omega⟩
        have hf2 : k + 1 = (e + 1) * (y + e + 1) := by nlinarith
        rcases (Nat.dvd_prime hp).1 (Dvd.intro _ hf2.symm) with h1 | h1
        · have hd : e = 0 := by omega
          subst hd
          simp only [Prod.mk.injEq]; omega
        · have hpos := hp.pos
          have h3 : (k + 1) * (y + e + 1) = (k + 1) * 1 := by
            rw [mul_one]; conv_rhs => rw [hf2, h1]
          have h4 := Nat.eq_of_mul_eq_mul_left hpos h3
          exfalso; exact hp.ne_one (by omega)
  · rintro ⟨hsq, ⟨x, y⟩, ⟨hlt, he⟩, huniq⟩
    simp only at hlt he
    simp only [Prod.forall, Prod.mk.injEq] at huniq
    have hn0 : n ≠ 0 := fun h => hsq (h ▸ ⟨0, rfl⟩)
    have hn1 : n ≠ 1 := fun h => hsq (h ▸ ⟨1, rfl⟩)
    -- a factorisation `m = r * s` with `1 < r < s` is impossible
    have prime_of : ∀ m : ℕ, 2 ≤ m → ¬ IsSquare m →
        (∀ r s : ℕ, 1 < r → r < s → m = r * s → False) → m.Prime := by
      intro m hm hs hfac
      by_contra hnp
      obtain ⟨r, hr1, hr2, hr3⟩ := Nat.exists_dvd_of_not_prime2 hm hnp
      obtain ⟨s, hs'⟩ := hr1
      rcases lt_trichotomy r s with h | h | h
      · exact hfac r s (by omega) h hs'
      · exact hs ⟨r, by rw [hs', h]⟩
      · refine hfac s r ?_ h (by rw [hs', mul_comm])
        rcases Nat.lt_or_ge 1 s with h1 | h1
        · exact h1
        · exfalso
          interval_cases s <;> omega
    obtain ⟨d, rfl⟩ := Nat.exists_eq_add_of_lt hlt
    have hf : n = (d + 1) * (2 * y + d + 1) := by nlinarith
    rcases Nat.mod_two_eq_zero_or_one n with hpar | hpar
    · -- n even, hence divisible by 4
      have hdodd : d % 2 = 1 := by
        rcases Nat.mod_two_eq_zero_or_one d with h | h
        · exfalso
          have : ((d + 1) * (2 * y + d + 1)) % 2 = 1 := by
            rw [Nat.mul_mod]
            have a1 : (d + 1) % 2 = 1 := by omega
            have a2 : (2 * y + d + 1) % 2 = 1 := by omega
            rw [a1, a2]
          omega
        · exact h
      obtain ⟨e, rfl⟩ : ∃ e, d = 2 * e + 1 := ⟨d / 2, by omega⟩
      obtain ⟨m, hm⟩ : ∃ m, n = 4 * m := ⟨(e + 1) * (y + e + 1), by rw [hf]; ring⟩
      have hmsq : ¬ IsSquare m := by
        rintro ⟨r, hr⟩
        exact hsq ⟨2 * r, by rw [hm, hr]; ring⟩
      have hm2 : 2 ≤ m := by
        rcases Nat.lt_or_ge m 2 with h | h
        · exfalso
          interval_cases m
          · omega
          · exact hmsq ⟨1, rfl⟩
        · exact h
      refine ⟨Or.inr ⟨m, prime_of m hm2 hmsq ?_, hm⟩, ?_⟩
      · intro r s hr hrs hmrs
        obtain ⟨t, rfl⟩ := Nat.exists_eq_add_of_lt hrs
        obtain ⟨k, rfl⟩ : ∃ k, m = k + 1 := ⟨m - 1, by omega⟩
        have u1 := huniq (k + 2) k ⟨by omega, by rw [hm]; ring⟩
        have u2 := huniq (2 * r + t + 1) (t + 1) ⟨by omega, by rw [hm, hmrs]; ring⟩
        omega
      · intro h; rw [Set.mem_singleton_iff] at h; omega
    · refine ⟨Or.inl (prime_of n (by omega) hsq ?_), ?_⟩
      · intro r s hr hrs hnrs
        have hrodd : r % 2 = 1 := by
          rcases Nat.mod_two_eq_zero_or_one r with h | h
          · exfalso; rw [hnrs, Nat.mul_mod, h] at hpar; simp at hpar
          · exact h
        have hsodd : s % 2 = 1 := by
          rcases Nat.mod_two_eq_zero_or_one s with h | h
          · exfalso; rw [hnrs, Nat.mul_mod, h] at hpar; simp at hpar
          · exact h
        obtain ⟨u, rfl⟩ : ∃ u, r = 2 * u + 1 := ⟨r / 2, by omega⟩
        obtain ⟨v, rfl⟩ : ∃ v, s = 2 * u + 1 + 2 * v := ⟨(s - (2 * u + 1)) / 2, by omega⟩
        obtain ⟨k, hk⟩ : ∃ k, n = 2 * k + 1 := ⟨n / 2, by omega⟩
        have u1 := huniq (k + 1) k ⟨by omega, by rw [hk]; ring⟩
        have u2 := huniq (2 * u + 1 + v) v ⟨by omega, by rw [hnrs]; ring⟩
        omega
      · intro h; rw [Set.mem_singleton_iff] at h; omega

end A298865

#print axioms A298865.conjecture
