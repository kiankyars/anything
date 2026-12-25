/-
OEIS A058764: Smallest number x such that cototient(x) = 2^n.
Conjecture (M. F. Hasler, Nov 10 2016), verbatim from the entry:
  "a(n) = (if n>1 then 3 else 4)*2^(n-1) = A007283(n-1) for n>1. (Conjectured.)"
Result: PROVED
Idea of the proof: The cototient of x is x - phi(x). For n > 1 the number 3*2^(n-1) has phi = 2^(n-1), so its cototient
is 2^n. We show that every x with cototient 2^n satisfies 2x >= 3*2^n, by induction on n. If x is odd and larger than 1,
phi(x) is even, so the cototient is odd and n = 0. If x is divisible by 4, halving x halves phi, so x/2 has cototient
2^(n-1) and the induction hypothesis applies. If x = 2y with y odd, then phi(x) = phi(y) and 2y - phi(y) is a power of two
that is at least 4 (for y > 1), so phi(y) is 2 modulo 4. Hence y has only one prime factor p, y = p^k with p >= 3, and
phi(y) >= (2/3) y, which is exactly the inequality wanted.
-/
import Mathlib

namespace A058764

/-- The cototient `x - phi(x)` (OEIS A051953). -/
def cototient (x : ℕ) : ℕ := x - x.totient

/-- `a n` is the smallest number `x` such that `cototient x = 2^n`. -/
noncomputable def a (n : ℕ) : ℕ := sInf {x | cototient x = 2 ^ n}

-- agreement with the OEIS data: direct search with the definition, n = 0, ..., 8
#guard (List.range 9).map (fun n => ((List.range 400).find? (fun x => cototient x == 2 ^ n)).getD 0) =
  [2,4,6,12,24,48,96,192,384]

/-- An odd number `y > 1` with `phi(y)` not divisible by 4 satisfies `2y ≤ 3 phi(y)`. -/
lemma odd_case {y : ℕ} (hy : Odd y) (h1 : 1 < y) (h4 : ¬ 4 ∣ y.totient) : 2 * y ≤ 3 * y.totient := by
  have hp : y.minFac.Prime := Nat.minFac_prime (by omega)
  have hpd : y.minFac ∣ y := Nat.minFac_dvd y
  have hpo : Odd y.minFac := Odd.of_dvd_nat hy hpd
  have hp3 : 3 ≤ y.minFac := by
    have := hp.two_le
    rcases hpo with ⟨c, hc⟩
    omega
  obtain ⟨k, z, hz, hyz⟩ := Nat.exists_eq_pow_mul_and_not_dvd (n := y) (by omega) y.minFac hp.ne_one
  generalize hpp : y.minFac = p at *
  have hk : k ≠ 0 := by
    rintro rfl
    apply hz
    rw [hyz] at hpd
    simpa using hpd
  have hcop : Nat.Coprime (p ^ k) z := Nat.Coprime.pow_left _ ((Nat.Prime.coprime_iff_not_dvd hp).2 hz)
  have hzo : Odd z := Odd.of_dvd_nat hy ⟨p ^ k, by rw [hyz]; ring⟩
  have hpk : p ≤ p ^ k := Nat.le_self_pow hk p
  have hev1 : Even (p ^ k).totient := Nat.totient_even (by omega)
  have hz1 : z = 1 := by
    by_contra hne
    have hz3 : 2 < z := by
      rcases hzo with ⟨c, hc⟩
      omega
    have hev2 : Even z.totient := Nat.totient_even hz3
    apply h4
    rw [hyz, Nat.totient_mul hcop]
    obtain ⟨u, hu⟩ := hev1
    obtain ⟨v, hv⟩ := hev2
    exact ⟨u * v, by rw [hu, hv]; ring⟩
  subst hz1
  obtain ⟨j, rfl⟩ : ∃ j, k = j + 1 := ⟨k - 1, by omega⟩
  rw [hyz, mul_one, Nat.totient_prime_pow_succ hp, pow_succ]
  have : 2 * p ≤ 3 * (p - 1) := by omega
  calc 2 * (p ^ j * p) = p ^ j * (2 * p) := by ring
    _ ≤ p ^ j * (3 * (p - 1)) := Nat.mul_le_mul_left _ this
    _ = 3 * (p ^ j * (p - 1)) := by ring

/-- The key lower bound: cototient `2^n` forces `2x ≥ 3 * 2^n`. -/
lemma lower : ∀ n x : ℕ, cototient x = 2 ^ n → 3 * 2 ^ n ≤ 2 * x := by
  intro n
  induction n with
  | zero =>
    intro x hx
    unfold cototient at hx
    have h0 : x ≠ 0 := by rintro rfl; simp at hx
    have h1 : x ≠ 1 := by rintro rfl; simp at hx
    simp
    omega
  | succ n ih =>
    intro x hx
    have hpos : 0 < 2 ^ n := by positivity
    have hx' := hx
    unfold cototient at hx
    have h0 : x ≠ 0 := by rintro rfl; simp at hx; omega
    have h1 : x ≠ 1 := by
      rintro rfl
      have hq : 0 < 2 ^ (n + 1) := by positivity
      simp at hx
      omega
    have hle : x.totient ≤ x := Nat.totient_le x
    rw [pow_succ] at hx ⊢
    rcases Nat.even_or_odd x with he | ho
    · obtain ⟨y, hy⟩ := he
      have hy2 : x = 2 * y := by omega
      rcases Nat.even_or_odd y with hey | hoy
      · have ht : x.totient = 2 * y.totient := by rw [hy2, Nat.totient_two_mul_of_even hey]
        have hc : cototient y = 2 ^ n := by
          unfold cototient
          omega
        have := ih y hc
        omega
      · have ht : x.totient = y.totient := by rw [hy2, Nat.totient_two_mul_of_odd hoy]
        rcases Nat.lt_or_ge 1 y with hy1 | hy1
        · have hyle : y.totient ≤ y := Nat.totient_le y
          have h4 : ¬ 4 ∣ y.totient := by
            intro h4
            have hn : n ≠ 0 := by
              rintro rfl
              simp at hx
              obtain ⟨c, hc⟩ := hoy
              omega
            obtain ⟨m, rfl⟩ := Nat.exists_eq_succ_of_ne_zero hn
            rw [Nat.succ_eq_add_one, pow_succ] at hx
            obtain ⟨c, hc⟩ := hoy
            omega
          have := odd_case hoy hy1 h4
          omega
        · obtain ⟨c, hc⟩ := hoy
          have hy3 : y = 1 := by omega
          rw [ht, hy2, hy3, Nat.totient_one] at hx
          omega
    · exfalso
      have h3 : 2 < x := by
        rcases ho with ⟨c, hc⟩
        omega
      obtain ⟨u, hu⟩ := Nat.totient_even h3
      obtain ⟨c, hc⟩ := ho
      omega

/-- `3 * 2^(m+1)` has cototient `2^(m+2)`. -/
lemma attained (m : ℕ) : cototient (3 * 2 ^ (m + 1)) = 2 ^ (m + 2) := by
  unfold cototient
  have h : (3 * 2 ^ (m + 1)).totient = 2 ^ (m + 1) := by
    rw [Nat.totient_mul (Nat.Coprime.pow_right _ (by norm_num)), Nat.totient_prime Nat.prime_three,
      Nat.totient_prime_pow_succ Nat.prime_two]
    ring
  rw [h, pow_succ 2 (m + 1)]
  omega

/-- The smallest solution for `n > 1`. -/
theorem isLeast (m : ℕ) : IsLeast {x | cototient x = 2 ^ (m + 2)} (3 * 2 ^ (m + 1)) := by
  refine ⟨attained m, fun x hx => ?_⟩
  have := lower (m + 2) x hx
  rw [pow_succ 2 (m + 1)] at this
  omega

theorem a_zero : a 0 = 2 := by
  have h : IsLeast {x | cototient x = 2 ^ 0} 2 := by
    refine ⟨by simp [cototient], fun x hx => ?_⟩
    have := lower 0 x hx
    omega
  exact h.csInf_eq

theorem a_one : a 1 = 4 := by
  have h : IsLeast {x | cototient x = 2 ^ 1} 4 := by
    refine ⟨by decide, fun x hx => ?_⟩
    have h1 := lower 1 x hx
    by_contra h2
    have h3 : x = 3 := by omega
    subst h3
    revert hx
    decide
  exact h.csInf_eq

/-- The conjecture for all `n ≥ 0`, written over the rationals because of the factor `2^(n-1)` at `n = 0`. -/
theorem conjecture : ∀ n : ℕ, (a n : ℚ) = (if n > 1 then 3 else 4) * 2 ^ ((n : ℤ) - 1) := by
  intro n
  match n with
  | 0 => rw [a_zero]; norm_num
  | 1 => rw [a_one]; norm_num
  | m + 2 =>
    have h : a (m + 2) = 3 * 2 ^ (m + 1) := (isLeast m).csInf_eq
    rw [h, if_pos (by omega)]
    have : ((m + 2 : ℕ) : ℤ) - 1 = ((m + 1 : ℕ) : ℤ) := by push_cast; ring
    rw [this, zpow_natCast]
    push_cast
    ring

/-- The same in natural numbers: `a n = 3 * 2^(n-1)`, which is `A007283(n-1)`, for `n > 1`. -/
theorem conjecture_nat : ∀ n : ℕ, 1 < n → a n = 3 * 2 ^ (n - 1) := by
  intro n hn
  obtain ⟨m, rfl⟩ : ∃ m, n = m + 2 := ⟨n - 2, by omega⟩
  exact (isLeast m).csInf_eq

end A058764

#print axioms A058764.conjecture
