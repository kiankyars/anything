/-
OEIS A219431: Logarithmic derivative of the g.f. of the overpartitions of n^2 (A219430).
Conjecture (in the comments of the entry by Paul D. Hanna, Nov 19 2012), verbatim from the entry:
  "Conjecture: a(2*n+1) == 2 (mod 4), a(2*n) == 0 (mod 4)."
Result: PROVED
Idea of the proof: An overpartition is a partition in which some of the distinct part sizes are marked, so a partition
with c distinct part sizes gives 2^c of them. Modulo 4 only the partitions with c = 1 count, and these correspond to the
divisors of the number. A square has an odd number of divisors, so the number g(n) of overpartitions of n^2 is
2 modulo 4 for n >= 1. The logarithmic derivative satisfies n*g(n) = a(n) + Sum_{0<k<n} a(k)*g(n-k). By induction all
a(k) are even, so every product in the sum is divisible by 4 and a(n) == n*g(n) == 2*n (mod 4).
-/
import Mathlib

open Finset

namespace A219431

/-- A015128: the number of overpartitions of `n`, i.e. of partitions of `n` together with a set of
distinct part sizes whose first occurrence is overlined. -/
def overpartitions (n : ℕ) : ℕ :=
  Fintype.card (Σ p : Nat.Partition n, {s // s ∈ p.parts.toFinset.powerset})

/-- A219430: the number of overpartitions of `n ^ 2`. -/
def g (n : ℕ) : ℕ := overpartitions (n ^ 2)

#guard (List.range 9).map overpartitions = [1, 2, 4, 8, 14, 24, 40, 64, 100]
#guard (List.range 4).map g = [1, 2, 14, 154]

/-- The generating function `Sum_{n ≥ 0} g(n) x^n`. -/
noncomputable def G : PowerSeries ℤ := PowerSeries.mk fun n => (g n : ℤ)

/-- The logarithmic derivative `G' / G`, a power series with integer coefficients since `G` starts with 1. -/
noncomputable def L : PowerSeries ℤ := PowerSeries.derivative G * PowerSeries.invOfUnit G 1

/-- The sequence (offset 1): `log G = Sum_{n ≥ 1} a(n) x^n / n`, i.e. `a(n)` is the coefficient of `x^(n-1)` in `G'/G`. -/
noncomputable def a (n : ℕ) : ℤ := PowerSeries.coeff (n - 1) L

theorem overpartitions_eq (n : ℕ) :
    overpartitions n = ∑ p : Nat.Partition n, 2 ^ p.parts.toFinset.card := by
  unfold overpartitions
  rw [Fintype.card_sigma]
  apply Finset.sum_congr rfl
  intro p _
  rw [Fintype.card_coe, Finset.card_powerset]

theorem g_zero : g 0 = 1 := by decide +kernel

/-- Partitions of `n` with just one distinct part size correspond to divisors of `n`. -/
theorem card_one (n : ℕ) (hn : 0 < n) :
    (univ.filter fun p : Nat.Partition n => p.parts.toFinset.card = 1).card = n.divisors.card := by
  symm
  refine Finset.card_bij
    (fun d hd => (⟨Multiset.replicate (n / d) d, ?_, ?_⟩ : Nat.Partition n)) ?_ ?_ ?_
  · intro i hi
    rw [Multiset.eq_of_mem_replicate hi]
    exact Nat.pos_of_mem_divisors hd
  · rw [Multiset.sum_replicate, smul_eq_mul]
    exact Nat.div_mul_cancel (Nat.dvd_of_mem_divisors hd)
  · intro d hd
    have h1 : n / d ≠ 0 :=
      (Nat.div_pos (Nat.divisor_le hd) (Nat.pos_of_mem_divisors hd)).ne'
    simp only [mem_filter, mem_univ, true_and]
    rw [Multiset.toFinset_replicate, ite_eq_right h1, card_singleton]
  · intro d hd e he h
    have h1 : n / d ≠ 0 :=
      (Nat.div_pos (Nat.divisor_le hd) (Nat.pos_of_mem_divisors hd)).ne'
    have h2 : Multiset.replicate (n / d) d = Multiset.replicate (n / e) e := congrArg Nat.Partition.parts h
    have h3 : d ∈ Multiset.replicate (n / e) e := by
      rw [← h2]; exact Multiset.mem_replicate.2 ⟨h1, rfl⟩
    exact Multiset.eq_of_mem_replicate h3
  · intro p hp
    simp only [mem_filter, mem_univ, true_and] at hp
    obtain ⟨d, hd⟩ := Finset.card_eq_one.1 hp
    have hall : ∀ b ∈ p.parts, b = d := by
      intro b hb
      have : b ∈ p.parts.toFinset := Multiset.mem_toFinset.2 hb
      rw [hd] at this
      exact Finset.mem_singleton.1 this
    have hdm : d ∈ p.parts := by
      have : d ∈ p.parts.toFinset := by rw [hd]; exact Finset.mem_singleton_self d
      exact Multiset.mem_toFinset.1 this
    have hd0 : 0 < d := p.parts_pos hdm
    have hrep : p.parts = Multiset.replicate (Multiset.card p.parts) d := Multiset.eq_replicate.2 ⟨rfl, hall⟩
    have hsum : Multiset.card p.parts * d = n := by
      have := p.parts_sum
      rw [hrep, Multiset.sum_replicate, smul_eq_mul] at this
      simpa using this
    have hdiv : d ∣ n := ⟨Multiset.card p.parts, by rw [mul_comm]; exact hsum.symm⟩
    refine ⟨d, Nat.mem_divisors.2 ⟨hdiv, by omega⟩, ?_⟩
    have hq : n / d = Multiset.card p.parts :=
      Nat.div_eq_of_eq_mul_left hd0 hsum.symm
    apply Nat.Partition.ext
    simp only
    rw [hq, ← hrep]

theorem odd_card_divisors_sq (n : ℕ) (hn : 0 < n) : Odd (n ^ 2).divisors.card := by
  rw [Nat.card_divisors (by positivity)]
  apply Finset.prod_induction _ Odd
  · intro x y hx hy; exact hx.mul hy
  · exact odd_one
  · intro p _
    rw [Nat.factorization_pow]
    simp

/-- The number of overpartitions of a positive square is 2 modulo 4. -/
theorem g_mod (n : ℕ) (hn : 0 < n) : g n % 4 = 2 := by
  have hn2 : 0 < n ^ 2 := by positivity
  unfold g
  rw [overpartitions_eq, ← Finset.sum_filter_add_sum_filter_not univ
    (fun p : Nat.Partition (n ^ 2) => p.parts.toFinset.card = 1)]
  have h1 : ∑ p ∈ univ.filter (fun p : Nat.Partition (n ^ 2) => p.parts.toFinset.card = 1),
      2 ^ p.parts.toFinset.card = 2 * (n ^ 2).divisors.card := by
    rw [← card_one _ hn2, Finset.sum_congr rfl (g := fun _ => 2)]
    · rw [Finset.sum_const, smul_eq_mul, mul_comm]
    · intro p hp
      rw [(Finset.mem_filter.1 hp).2, pow_one]
  have h2 : 4 ∣ ∑ p ∈ univ.filter (fun p : Nat.Partition (n ^ 2) => ¬ p.parts.toFinset.card = 1),
      2 ^ p.parts.toFinset.card := by
    apply Finset.dvd_sum
    intro p hp
    have h3 := (Finset.mem_filter.1 hp).2
    have h4 : p.parts.toFinset.card ≠ 0 := by
      intro h0
      rw [Finset.card_eq_zero, Multiset.toFinset_eq_empty] at h0
      have := p.parts_sum
      rw [h0] at this
      simp at this
      omega
    exact pow_dvd_pow 2 (by omega : 2 ≤ p.parts.toFinset.card)
  obtain ⟨c, hc⟩ := h2
  obtain ⟨d, hd⟩ := odd_card_divisors_sq n hn
  rw [h1, hc, hd]
  omega

theorem L_mul_G : L * G = PowerSeries.derivative G := by
  unfold L
  rw [mul_assoc, PowerSeries.invOfUnit_mul, mul_one]
  simp [G, g_zero]

/-- The recurrence `n * g(n) = Sum_{k=1..n} a(k) * g(n-k)` of a logarithmic derivative. -/
theorem rec (n : ℕ) :
    ((n : ℤ) + 1) * g (n + 1) = ∑ i ∈ range n, a (i + 1) * g (n - i) + a (n + 1) := by
  have h := congrArg (PowerSeries.coeff n) L_mul_G
  rw [PowerSeries.coeff_mul, Finset.Nat.sum_antidiagonal_eq_sum_range_succ
    (fun i j => PowerSeries.coeff i L * PowerSeries.coeff j G), Finset.sum_range_succ] at h
  have h2 : PowerSeries.coeff n (PowerSeries.derivative G) = ((n : ℤ) + 1) * g (n + 1) := by
    have := PowerSeries.coeff_derivative G n
    rw [show PowerSeries.coeff n (PowerSeries.derivative G) = PowerSeries.coeff (n + 1) G * (n + 1) from this]
    simp [G, mul_comm]
  rw [h2] at h
  rw [← h]
  simp [a, G, g_zero]

/-- `a(n) ≡ 2 n (mod 4)` for all `n ≥ 1`. -/
theorem a_mod (n : ℕ) : (4 : ℤ) ∣ a (n + 1) - 2 * (n + 1) := by
  induction n using Nat.strong_induction_on with
  | _ n ih =>
    have h := rec n
    have h1 : (4 : ℤ) ∣ ∑ i ∈ range n, a (i + 1) * g (n - i) := by
      apply Finset.dvd_sum
      intro i hi
      have hi' := Finset.mem_range.1 hi
      obtain ⟨c, hc⟩ := ih i hi'
      have hg := g_mod (n - i) (by omega)
      have h2 : (2 : ℤ) ∣ a (i + 1) := ⟨2 * c + (i + 1), by linarith⟩
      have h3 : (2 : ℤ) ∣ g (n - i) := by
        have : 2 ∣ g (n - i) := by omega
        exact_mod_cast this
      exact mul_dvd_mul h2 h3
    obtain ⟨c, hc⟩ := h1
    have hg := g_mod (n + 1) (by omega)
    obtain ⟨d, hd⟩ : ∃ d, g (n + 1) = 4 * d + 2 := ⟨g (n + 1) / 4, by omega⟩
    rw [hc, hd] at h
    refine ⟨((n : ℤ) + 1) * d - c, ?_⟩
    push_cast at h
    linarith

-- the first terms, from the definition
example : a 1 = 2 := by
  have h := rec 0
  have h1 : g 1 = 2 := by decide +kernel
  simp [h1] at h
  simpa using h.symm

/-- The conjecture: odd-indexed terms are 2 modulo 4, even-indexed terms (index at least 2) are 0 modulo 4. -/
theorem conjecture (n : ℕ) :
    a (2 * n + 1) ≡ 2 [ZMOD 4] ∧ (0 < n → a (2 * n) ≡ 0 [ZMOD 4]) := by
  constructor
  · have h := a_mod (2 * n)
    push_cast at h
    rw [Int.ModEq]
    omega
  · intro hn
    have h := a_mod (2 * n - 1)
    rw [show 2 * n - 1 + 1 = 2 * n by omega] at h
    rw [Int.ModEq]
    omega

end A219431

#print axioms A219431.conjecture
