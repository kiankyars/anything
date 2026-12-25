/-
OEIS A302706: a(n) is the maximum remainder of x^2 + y^2 divided by x + y with 0 < x <= y <= n.
Conjecture (Andres Cicuttin, Oct 18 2018), verbatim from the entry:
  "Conjecture: lim_{n->inf} a(n)/(2n) = 1, with both variables x and y taking values
   asymptotically close to n."
Result: PROVED
Idea of the proof: A remainder modulo x + y is smaller than x + y <= 2n, so a(n) < 2n.  For a lower
bound let r be the integer part of sqrt(n), put e = r - 1, y = n and x = n - 2e.  Then x + y = 2m
with m = n - e, and x^2 + y^2 = 2m^2 + 2e^2 = m*(2m) + 2e^2, where e^2 < m; so the remainder is
2e^2 = 2(r-1)^2 >= 2n - 8 sqrt(n).  Hence a(n)/(2n) tends to 1.  If a pair (x, y) attains the
maximum, then x + y > a(n) >= 2n - 8 sqrt(n) and x <= y <= n, so both x/n and y/n tend to 1.
-/
import Mathlib

open Filter Topology

namespace A302706

/-- `a n` is the maximum of `(x^2 + y^2) mod (x + y)` over `0 < x ≤ y ≤ n` -/
def a (n : ℕ) : ℕ :=
  (Finset.Icc 1 n).sup fun y => (Finset.Icc 1 y).sup fun x => (x ^ 2 + y ^ 2) % (x + y)

#guard (List.range 30).map (fun i => a (i + 1)) =
  [0,2,3,4,5,6,10,11,12,13,14,16,18,18,18,26,27,28,29,30,32,32,33,34,35,40,40,40,50,51]

lemma le_a {n x y : ℕ} (hx : 1 ≤ x) (hxy : x ≤ y) (hy : y ≤ n) :
    (x ^ 2 + y ^ 2) % (x + y) ≤ a n := by
  have h1 : (x ^ 2 + y ^ 2) % (x + y)
      ≤ (Finset.Icc 1 y).sup fun x => (x ^ 2 + y ^ 2) % (x + y) :=
    Finset.le_sup (f := fun x => (x ^ 2 + y ^ 2) % (x + y)) (Finset.mem_Icc.2 ⟨hx, hxy⟩)
  exact h1.trans (Finset.le_sup
    (f := fun y => (Finset.Icc 1 y).sup fun x => (x ^ 2 + y ^ 2) % (x + y))
    (Finset.mem_Icc.2 ⟨hx.trans hxy, hy⟩))

lemma a_le (n : ℕ) : a n ≤ 2 * n := by
  unfold a
  refine Finset.sup_le fun y hy => Finset.sup_le fun x hx => ?_
  rw [Finset.mem_Icc] at hx hy
  have := Nat.mod_lt (x ^ 2 + y ^ 2) (show 0 < x + y by omega)
  omega

/-- the maximum is attained (for `n ≥ 1`), so `a n` really is "the maximum remainder" -/
lemma a_attained (n : ℕ) (hn : 1 ≤ n) :
    ∃ x y : ℕ, 1 ≤ x ∧ x ≤ y ∧ y ≤ n ∧ (x ^ 2 + y ^ 2) % (x + y) = a n := by
  obtain ⟨y, hy, ey⟩ := Finset.exists_mem_eq_sup (Finset.Icc 1 n) ⟨1, by simp [hn]⟩
    (fun y => (Finset.Icc 1 y).sup fun x => (x ^ 2 + y ^ 2) % (x + y))
  rw [Finset.mem_Icc] at hy
  obtain ⟨x, hx, ex⟩ := Finset.exists_mem_eq_sup (Finset.Icc 1 y) ⟨1, by simp [hy.1]⟩
    (fun x => (x ^ 2 + y ^ 2) % (x + y))
  rw [Finset.mem_Icc] at hx
  exact ⟨x, y, hx.1, hx.2, hy.2, by unfold a; rw [ey]; exact ex.symm⟩

lemma lower (n : ℕ) (hn : 1 ≤ n) : 2 * n ≤ a n + 8 * Nat.sqrt n := by
  have h1 : Nat.sqrt n * Nat.sqrt n ≤ n := Nat.sqrt_le n
  have h2 : n < (Nat.sqrt n + 1) * (Nat.sqrt n + 1) := Nat.lt_succ_sqrt n
  have h3 : 1 ≤ Nat.sqrt n := Nat.le_sqrt.2 (by omega)
  obtain ⟨e, he⟩ := Nat.exists_eq_add_of_le' h3
  rw [he] at h1 h2 ⊢
  have h4 : e * e + 2 * e + 1 ≤ n := by nlinarith
  obtain ⟨m, rfl⟩ : ∃ m, n = m + e := ⟨n - e, by omega⟩
  have h5 : e * e + e + 1 ≤ m := by omega
  obtain ⟨x, rfl⟩ : ∃ x, m = x + e := ⟨m - e, by omega⟩
  have hx : 1 ≤ x := by nlinarith
  have key := le_a (n := x + e + e) hx (show x ≤ x + e + e by omega) le_rfl
  have e1 : x ^ 2 + (x + e + e) ^ 2 = 2 * (e * e) + (x + (x + e + e)) * (x + e) := by ring
  rw [e1, Nat.add_mul_mod_self_left, Nat.mod_eq_of_lt (by nlinarith)] at key
  nlinarith

lemma tendsto_aux : Tendsto (fun n : ℕ => (1 : ℝ) - 8 / Real.sqrt n) atTop (𝓝 1) := by
  have h : Tendsto (fun n : ℕ => (8 : ℝ) / Real.sqrt n) atTop (𝓝 0) :=
    Tendsto.div_atTop tendsto_const_nhds
      (Real.tendsto_sqrt_atTop.comp tendsto_natCast_atTop_atTop)
  simpa using tendsto_const_nhds.sub h

lemma lower_real (n : ℕ) (hn : 1 ≤ n) : 2 * (n : ℝ) ≤ a n + 8 * Real.sqrt n := by
  have h1 : (2 * n : ℝ) ≤ a n + 8 * (Nat.sqrt n : ℝ) := by exact_mod_cast lower n hn
  have h2 : (Nat.sqrt n : ℝ) ≤ Real.sqrt n := Real.nat_sqrt_le_real_sqrt
  linarith

lemma ratio_bound {n : ℕ} (hn : 1 ≤ n) {t : ℝ} (ht : (n : ℝ) - 8 * Real.sqrt n ≤ t) :
    1 - 8 / Real.sqrt n ≤ t / n := by
  have hn0 : (0 : ℝ) < n := by exact_mod_cast hn
  have hs : 0 < Real.sqrt n := Real.sqrt_pos.2 hn0
  have hss : Real.sqrt n * Real.sqrt n = n := Real.mul_self_sqrt hn0.le
  rw [le_div_iff₀ hn0]
  have : (1 - 8 / Real.sqrt n) * (n : ℝ) = n - 8 * Real.sqrt n := by
    have h8 : 8 / Real.sqrt n * (n : ℝ) = 8 * Real.sqrt n := by
      rw [div_mul_eq_mul_div, div_eq_iff hs.ne']
      nlinarith
    rw [sub_mul, one_mul, h8]
  rw [this]; exact ht

/-- the conjecture: `a(n)/(2n) → 1`, and for every choice of pairs `(x(n), y(n))` attaining the
maximum, both `x(n)/n → 1` and `y(n)/n → 1` -/
theorem conjecture :
    Tendsto (fun n : ℕ => (a n : ℝ) / (2 * n)) atTop (𝓝 1) ∧
    ∀ x y : ℕ → ℕ,
      (∀ n, 1 ≤ n → 1 ≤ x n ∧ x n ≤ y n ∧ y n ≤ n ∧
        ((x n) ^ 2 + (y n) ^ 2) % (x n + y n) = a n) →
      Tendsto (fun n : ℕ => (x n : ℝ) / n) atTop (𝓝 1) ∧
      Tendsto (fun n : ℕ => (y n : ℝ) / n) atTop (𝓝 1) := by
  constructor
  · refine tendsto_of_tendsto_of_tendsto_of_le_of_le' tendsto_aux tendsto_const_nhds ?_ ?_
    · filter_upwards [eventually_ge_atTop 1] with n hn
      have h := lower_real n hn
      have hs : 0 ≤ Real.sqrt n := Real.sqrt_nonneg _
      have := ratio_bound hn (t := (a n : ℝ) / 2) (by linarith)
      rwa [div_div] at this
    · filter_upwards [eventually_ge_atTop 1] with n hn
      have hn0 : (0 : ℝ) < n := by exact_mod_cast hn
      rw [div_le_one (by positivity)]
      exact_mod_cast a_le n
  · intro x y h
    have hx : ∀ n : ℕ, 1 ≤ n → (n : ℝ) - 8 * Real.sqrt n ≤ x n := by
      intro n hn
      obtain ⟨h1, h2, h3, h4⟩ := h n hn
      have h5 : a n < x n + y n := by rw [← h4]; exact Nat.mod_lt _ (by omega)
      have h6 : (a n : ℝ) < x n + y n := by exact_mod_cast h5
      have h7 : (y n : ℝ) ≤ n := by exact_mod_cast h3
      have := lower_real n hn
      linarith
    constructor
    · refine tendsto_of_tendsto_of_tendsto_of_le_of_le' tendsto_aux tendsto_const_nhds ?_ ?_
      · filter_upwards [eventually_ge_atTop 1] with n hn
        exact ratio_bound hn (hx n hn)
      · filter_upwards [eventually_ge_atTop 1] with n hn
        have hn0 : (0 : ℝ) < n := by exact_mod_cast hn
        rw [div_le_one hn0]
        obtain ⟨h1, h2, h3, h4⟩ := h n hn
        exact_mod_cast h2.trans h3
    · refine tendsto_of_tendsto_of_tendsto_of_le_of_le' tendsto_aux tendsto_const_nhds ?_ ?_
      · filter_upwards [eventually_ge_atTop 1] with n hn
        obtain ⟨h1, h2, h3, h4⟩ := h n hn
        have h2' : (x n : ℝ) ≤ y n := by exact_mod_cast h2
        exact ratio_bound hn ((hx n hn).trans h2')
      · filter_upwards [eventually_ge_atTop 1] with n hn
        have hn0 : (0 : ℝ) < n := by exact_mod_cast hn
        rw [div_le_one hn0]
        exact_mod_cast (h n hn).2.2.1

end A302706

#print axioms A302706.conjecture
