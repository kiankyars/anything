/-
OEIS A364919: a(0) = 1; a(n) is the smallest number m not already in the sequence such that rad(m) divides A019565(n).
  (A019565(n) is the product of the primes prime(i+1) over the positions i of the 1-bits of n; rad(m) is the product of
  the distinct primes dividing m.)
Conjecture (Michael De Vlieger, Aug 30 2023), verbatim from the entry:
  "Conjecture: permutation of natural numbers."
Result: PROVED
Idea of the proof: By construction no value is repeated. Suppose some m >= 1 never appears. For n = 2^K - 1 the number
  A019565(n) is the product of the first K primes, so for all large K it is divisible by rad(m), and m is a
  candidate for a(n). Since m is never used and a(n) is the smallest candidate, a(n) < m for all these
  infinitely many n. But there are only finitely many numbers below m and no value is repeated, a contradiction.
-/
import Mathlib

namespace A364919

/-- The smallest prime greater than `q`. -/
def nextPrime (q : ℕ) : ℕ := Nat.find (Nat.exists_infinite_primes (q + 1))

/-- The primes in increasing order: `prm 0 = 2, prm 1 = 3, prm 2 = 5, ...`. -/
def prm : ℕ → ℕ
  | 0 => 2
  | i + 1 => nextPrime (prm i)

/-- A019565: the product of the primes `prm i` over the positions `i` of the 1-bits of `n`. -/
def A019565 (n : ℕ) : ℕ := ∏ i ∈ (Finset.range n).filter (fun i => n.testBit i = true), prm i

/-- `rad m`: the product of the distinct primes dividing `m`. -/
def rad (m : ℕ) : ℕ := ∏ p ∈ m.primeFactors, p

#guard (List.range 16).map A019565 = [1, 2, 3, 6, 5, 10, 15, 30, 7, 14, 21, 42, 35, 70, 105, 210]

theorem prm_prime (i : ℕ) : (prm i).Prime := by
  cases i with
  | zero => exact Nat.prime_two
  | succ i => exact (Nat.find_spec (Nat.exists_infinite_primes (prm i + 1))).2

theorem lt_prm (i : ℕ) : i < prm i := by
  induction i with
  | zero => decide
  | succ i ih =>
    have : prm i + 1 ≤ prm (i + 1) := (Nat.find_spec (Nat.exists_infinite_primes (prm i + 1))).1
    omega

theorem prm_surj {p : ℕ} (hp : p.Prime) : ∀ i, p < prm i → ∃ j < i, prm j = p := by
  intro i
  induction i with
  | zero => intro h; have := hp.two_le; simp [prm] at h; omega
  | succ i ih =>
    intro h
    rcases Nat.lt_trichotomy p (prm i) with h1 | h1 | h1
    · obtain ⟨j, hj, hj'⟩ := ih h1
      exact ⟨j, by omega, hj'⟩
    · exact ⟨i, by omega, h1.symm⟩
    · have : prm (i + 1) ≤ p := Nat.find_min' (Nat.exists_infinite_primes (prm i + 1)) ⟨h1, hp⟩
      omega

/-- For `n ≥ 1` there is always an unused candidate, so the greedy rule never gets stuck. -/
theorem ex (n : ℕ) (used : Finset ℕ) :
    ∃ m, 0 < m ∧ m ∉ used ∧ rad m ∣ A019565 (n + 1) := by
  obtain ⟨i, hi⟩ : ∃ i, (n + 1).testBit i = true := Nat.exists_testBit_of_ne_zero (Nat.succ_ne_zero n)
  have hp := prm_prime i
  refine ⟨prm i ^ (used.sup id + 1), pow_pos hp.pos _, ?_, ?_⟩
  · intro h
    have h1 : prm i ^ (used.sup id + 1) ≤ used.sup id := Finset.le_sup (f := id) h
    have h2 : used.sup id + 1 < prm i ^ (used.sup id + 1) := Nat.lt_pow_self hp.one_lt
    omega
  · rw [rad, Nat.primeFactors_prime_pow (Nat.succ_ne_zero _) hp, Finset.prod_singleton]
    apply Finset.dvd_prod_of_mem
    rw [Finset.mem_filter, Finset.mem_range]
    refine ⟨?_, hi⟩
    have := Nat.ge_two_pow_of_testBit hi
    have h3 : i < 2 ^ i := Nat.lt_two_pow_self
    omega

/-- The greedy choice at index `n+1`: the smallest `m ≥ 1` outside the set `s` of values used so far
such that `rad m ∣ A019565 (n+1)`. -/
def step (n : ℕ) (s : Finset ℕ) : ℕ := Nat.find (ex n s)

/-- The set of the values `a(0), ..., a(n)` (see `used_eq`). -/
def used : ℕ → Finset ℕ
  | 0 => {1}
  | n + 1 => let s := used n; insert (step n s) s

/-- The sequence: `a 0 = 1`, and `a (n+1)` is the smallest positive `m` not among `a 0, ..., a n` such that
`rad m ∣ A019565 (n+1)`. -/
def a : ℕ → ℕ
  | 0 => 1
  | n + 1 => step n (used n)

-- agreement with the OEIS data
#guard (List.range 32).map a =
  [1,2,3,4,5,8,9,6,7,14,21,12,25,10,15,16,11,22,27,18,55,20,33,24,49,28,63,32,35,40,45,30]

/-- `used n` really is `{a 0, ..., a n}`. -/
theorem used_eq (n : ℕ) : used n = (Finset.range (n + 1)).image a := by
  induction n with
  | zero => simp [used, a]
  | succ n ih => rw [Finset.range_add_one, Finset.image_insert, ← ih]; rfl

theorem a_spec (n : ℕ) : 0 < a (n + 1) ∧ a (n + 1) ∉ used n ∧ rad (a (n + 1)) ∣ A019565 (n + 1) :=
  Nat.find_spec (ex n (used n))

theorem a_pos (n : ℕ) : 0 < a n := by
  cases n with
  | zero => decide
  | succ n => exact (a_spec n).1

theorem a_ne {i j : ℕ} (h : i < j) : a i ≠ a j := by
  obtain ⟨j, rfl⟩ : ∃ t, j = t + 1 := ⟨j - 1, by omega⟩
  intro he
  apply (a_spec j).2.1
  rw [used_eq, ← he]
  exact Finset.mem_image_of_mem a (Finset.mem_range.mpr h)

theorem a_inj : Function.Injective a := by
  intro i j h
  rcases Nat.lt_trichotomy i j with h1 | h1 | h1
  · exact absurd h (a_ne h1)
  · exact h1
  · exact absurd h.symm (a_ne h1)

theorem rad_dvd (m K : ℕ) (hm : 0 < m) (hK : m < K) : rad m ∣ A019565 (2 ^ K - 1) := by
  apply Finset.prod_primes_dvd
  · intro p hp; exact (Nat.prime_of_mem_primeFactors hp).prime
  · intro p hp
    have hpp := Nat.prime_of_mem_primeFactors hp
    have hle : p ≤ m := Nat.le_of_dvd hm (Nat.dvd_of_mem_primeFactors hp)
    obtain ⟨j, hj, hj'⟩ := prm_surj hpp p (lt_prm p)
    rw [← hj']
    apply Finset.dvd_prod_of_mem
    rw [Finset.mem_filter, Finset.mem_range, Nat.testBit_two_pow_sub_one]
    have h3 : K < 2 ^ K := Nat.lt_two_pow_self
    exact ⟨by omega, by simp; omega⟩

theorem a_surj (m : ℕ) (hm : 0 < m) : ∃ n, a n = m := by
  by_contra hcon
  push Not at hcon
  have key : ∀ t, a (2 ^ (m + 1 + t) - 1) ≤ m := by
    intro t
    have h3 : m + 1 + t < 2 ^ (m + 1 + t) := Nat.lt_two_pow_self
    obtain ⟨n, hn⟩ : ∃ n, 2 ^ (m + 1 + t) - 1 = n + 1 := ⟨2 ^ (m + 1 + t) - 2, by omega⟩
    have hr := rad_dvd m (m + 1 + t) hm (by omega)
    rw [hn] at hr ⊢
    refine Nat.find_min' (ex n (used n)) ⟨hm, ?_, hr⟩
    rw [used_eq, Finset.mem_image]
    rintro ⟨i, -, hi⟩
    exact hcon i hi
  have hinj : Function.Injective (fun t => a (2 ^ (m + 1 + t) - 1)) := by
    intro s t h
    have h1 := a_inj h
    have p1 : 0 < 2 ^ (m + 1 + s) := by positivity
    have p2 : 0 < 2 ^ (m + 1 + t) := by positivity
    have h2 : 2 ^ (m + 1 + s) = 2 ^ (m + 1 + t) := by omega
    have := Nat.pow_right_injective (le_refl 2) h2
    omega
  exact Set.infinite_of_injective_forall_mem hinj (s := Set.Iic m) key (Set.finite_Iic m)

/-- The conjecture: the sequence is a permutation of the natural numbers `1, 2, 3, ...`: every value is positive,
no value is repeated, and every positive number occurs. -/
theorem conjecture : Set.BijOn a Set.univ {m | 0 < m} :=
  ⟨fun n _ => a_pos n, a_inj.injOn, fun m hm => (a_surj m hm).imp fun _ h => ⟨trivial, h⟩⟩

end A364919

#print axioms A364919.conjecture
