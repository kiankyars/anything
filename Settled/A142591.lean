/-
OEIS A142591: Composite terms in A143578.
(A143578: A positive integer n is included if j+n/j divides k+n/k for every divisor k of n, where j is the
largest divisor of n that is <= sqrt(n).)
Conjecture (Mohamed Bouhamida, Aug 17 2009; comment edited by N. J. A. Sloane, Sep 01 2019), verbatim from the entry:
  "Conjecture: This consists exactly of the semiprimes p*q for which p + q divides p*q + 1."
Result: PROVED
Idea of the proof: Let n be a composite term, j its largest divisor <= sqrt(n), m = n/j and s = j + m.
Taking k = 1 shows that s divides n + 1. Taking a prime divisor r of n shows that s divides r*(r + n/r) = r^2 + n,
hence s divides r^2 - 1, so s < r^2 for every prime r dividing n. If j or m were not prime, it would be at least
the square of its smallest prime factor r, and then s > r^2, a contradiction. So j and m are primes and n = j*m.
Conversely, for n = p*q the only sums k + n/k are p*q + 1 and p + q, and p + q is the one for the middle divisors.
-/
import Mathlib

namespace A142591

/-- The largest divisor `j` of `n` with `j ≤ sqrt n`, that is, with `j * j ≤ n`. -/
def mid (n : ℕ) : ℕ := (n.divisors.filter (fun d => d * d ≤ n)).sup id

/-- Membership in A143578: `j + n/j` divides `k + n/k` for every divisor `k` of `n`. -/
def InA143578 (n : ℕ) : Prop := 0 < n ∧ ∀ k ∈ n.divisors, (mid n + n / mid n) ∣ (k + n / k)

instance : DecidablePred InA143578 := fun n => by unfold InA143578; infer_instance

/-- Membership in A142591: the composite terms of A143578. -/
def InA142591 (n : ℕ) : Prop := InA143578 n ∧ 1 < n ∧ ¬ n.Prime

instance : DecidablePred InA142591 := fun n => by unfold InA142591; infer_instance

-- agreement with the OEIS data of both entries
#guard (List.range 294).filter (fun n => decide (InA143578 n)) =
  [1,2,3,5,7,11,13,15,17,19,23,29,31,35,37,41,43,47,53,59,61,67,71,73,
  79,83,89,95,97,101,103,107,109,113,119,127,131,137,139,143,149,151,
  157,163,167,173,179,181,191,193,197,199,209,211,223,227,229,233,239,241,251,257,263,269,271,277,281,283,287,293]
#guard (List.range 1350).filter (fun n => decide (InA142591 n)) =
  [15,35,95,119,143,209,287,319,323,377,527,559,779,899,923,989,1007,1189,1199,1343,1349]

theorem mid_spec {n : ℕ} (hn : 0 < n) : mid n ∣ n ∧ mid n * mid n ≤ n ∧ 0 < mid n := by
  have hne : (n.divisors.filter (fun d => d * d ≤ n)).Nonempty :=
    ⟨1, by simp; omega⟩
  obtain ⟨d, hd, hds⟩ := Finset.exists_mem_eq_sup _ hne id
  have hd' : d ∣ n ∧ d * d ≤ n := by
    simp only [Finset.mem_filter, Nat.mem_divisors] at hd
    exact ⟨hd.1.1, hd.2⟩
  have : mid n = d := hds
  rw [this]
  exact ⟨hd'.1, hd'.2, Nat.pos_of_dvd_of_pos hd'.1 hn⟩

theorem le_mid {n d : ℕ} (hn : 0 < n) (hd : d ∣ n) (h : d * d ≤ n) : d ≤ mid n := by
  unfold mid
  exact Finset.le_sup (f := id) (by simp only [Finset.mem_filter, Nat.mem_divisors]; exact ⟨⟨hd, by omega⟩, h⟩)

/-- The conjecture: the composite terms of A143578 are exactly the products `p * q` of two primes
such that `p + q` divides `p * q + 1`. -/
theorem conjecture (n : ℕ) :
    InA142591 n ↔ ∃ p q : ℕ, p.Prime ∧ q.Prime ∧ n = p * q ∧ (p + q) ∣ (p * q + 1) := by
  constructor
  · rintro ⟨⟨hn, hk⟩, h1, hnp⟩
    obtain ⟨hjn, hjj, hj0⟩ := mid_spec hn
    obtain ⟨m, hm⟩ := hjn
    have hdiv : n / mid n = m := Nat.div_eq_of_eq_mul_right hj0 hm
    rw [hdiv] at hk
    have hs1 : (mid n + m) ∣ (1 + n) := by
      have := hk 1 (by simp; omega)
      simpa using this
    have hr : ∀ r : ℕ, r.Prime → r ∣ n → mid n + m < r * r := by
      intro r hrp hrn
      have h2 := hk r (by simp only [Nat.mem_divisors]; exact ⟨hrn, by omega⟩)
      have h3 : (mid n + m) ∣ r * r + n := by
        have := Dvd.dvd.mul_left h2 r
        rwa [mul_add, Nat.mul_div_cancel' hrn] at this
      have h4 : (mid n + m) ∣ (r * r + n) - (1 + n) := Nat.dvd_sub h3 hs1
      have h2r := hrp.two_le
      have h5 : 4 ≤ r * r := Nat.mul_le_mul h2r h2r
      have h6 := Nat.le_of_dvd (by omega) h4
      omega
    have hmj : mid n ≤ m := by
      by_contra hcon
      push Not at hcon
      have : mid n * m < mid n * mid n := Nat.mul_lt_mul_of_pos_left hcon hj0
      omega
    have hj2 : 2 ≤ mid n := by
      have hp := Nat.minFac_prime (by omega : n ≠ 1)
      have h7 : n.minFac * n.minFac ≤ n := by
        have := Nat.minFac_sq_le_self hn hnp
        rwa [sq] at this
      exact hp.two_le.trans (le_mid hn (Nat.minFac_dvd n) h7)
    have hprime : ∀ d : ℕ, 2 ≤ d → d ∣ n → d ≤ mid n + m → d.Prime := by
      intro d hd2 hdn hds
      by_contra hdp
      have h8 := Nat.minFac_sq_le_self (by omega : 0 < d) hdp
      rw [sq] at h8
      have h9 := hr d.minFac (Nat.minFac_prime (by omega)) ((Nat.minFac_dvd d).trans hdn)
      omega
    refine ⟨mid n, m, hprime _ hj2 ⟨m, hm⟩ (by omega), hprime _ (by omega) ⟨mid n, by rw [mul_comm]; exact hm⟩ (by omega), hm, ?_⟩
    rw [← hm, add_comm n 1]
    exact hs1
  · rintro ⟨p, q, hp, hq, hn, hd⟩
    wlog hpq : p ≤ q generalizing p q
    · exact this q p hq hp (by rw [hn, mul_comm]) (by rwa [add_comm q p, mul_comm q p]) (by omega)
    have hp2 := hp.two_le
    have hq2 := hq.two_le
    have hnpos : 0 < n := by rw [hn]; positivity
    have hdivs : ∀ d, d ∣ n → d = 1 ∨ d = p ∨ d = q ∨ d = p * q := by
      intro d hdn
      rw [hn] at hdn
      obtain ⟨a, b, ha, hb, rfl⟩ := (Nat.dvd_mul).1 hdn
      rcases (Nat.dvd_prime hp).1 ha with rfl | rfl <;> rcases (Nat.dvd_prime hq).1 hb with rfl | rfl <;> simp
    have hpp : p * p ≤ n := by rw [hn]; exact Nat.mul_le_mul_left p hpq
    have hmid : mid n = p := by
      apply le_antisymm
      · obtain ⟨h1, h2, h3⟩ := mid_spec hnpos
        rcases hdivs _ h1 with h | h | h | h
        · omega
        · omega
        · rw [h] at h2 ⊢
          rw [hn] at h2
          exact Nat.le_of_mul_le_mul_right h2 (by omega)
        · rw [h] at h2
          rw [hn] at h2
          have h4 : p * q ≤ 1 := Nat.le_of_mul_le_mul_right (by simpa using h2) (by positivity : 0 < p * q)
          nlinarith
      · exact le_mid hnpos ⟨q, hn⟩ hpp
    have hquot : n / p = q := by rw [hn]; exact Nat.mul_div_cancel_left q hp.pos
    have hquot' : n / q = p := by rw [hn]; exact Nat.mul_div_cancel p hq.pos
    refine ⟨⟨hnpos, ?_⟩, by rw [hn]; nlinarith, ?_⟩
    · intro k hk
      rw [hmid, hquot]
      rcases hdivs k (Nat.dvd_of_mem_divisors hk) with h | h | h | h
      · rw [h, Nat.div_one, hn, add_comm 1]; exact hd
      · rw [h, hquot]
      · rw [h, hquot', add_comm q p]
      · rw [h, ← hn, Nat.div_self hnpos, hn]; exact hd
    · rw [hn]
      exact Nat.not_prime_mul (by omega) (by omega)

end A142591

#print axioms A142591.conjecture
