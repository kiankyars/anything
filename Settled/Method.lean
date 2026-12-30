/-
Why a finite check proves a guessed recurrence for all n.

A sequence that counts arrays with a local rule has the form a(n) = u · M^(n-n0) · f with a finite
integer matrix M (rows and columns are the states of the counting automaton). The program in `bulk/`
computes with exact integers; the three theorems below say why its finitely many checks are enough.
-/
import Mathlib

namespace Method

open Matrix Polynomial

variable {ι : Type*} [Fintype ι] [DecidableEq ι]

/-- **Test (i).** Let D = M^r f - c₀ M^(r-1) f - ... - c_(r-1) f be the defect vector. If M^s D = 0, the
recurrence a(n) = c₀ a(n-1) + ... + c_(r-1) a(n-r) holds for all n ≥ n0 + r + s. -/
theorem recurrence_of_defect_zero (M : Matrix ι ι ℤ) (u f : ι → ℤ) (a : ℕ → ℤ) (n0 r s : ℕ)
    (ha : ∀ n, n0 ≤ n → a n = u ⬝ᵥ (M ^ (n - n0) *ᵥ f)) (c : ℕ → ℤ)
    (hD : M ^ s *ᵥ (M ^ r *ᵥ f - ∑ i ∈ Finset.range r, c i • (M ^ (r - 1 - i) *ᵥ f)) = 0) :
    ∀ n, n0 + r + s ≤ n → a n = ∑ i ∈ Finset.range r, c i * a (n - 1 - i) := by
  intro n hn
  obtain ⟨t, rfl⟩ : ∃ t, n = n0 + r + s + t := ⟨n - (n0 + r + s), by omega⟩
  have key : M ^ (t + s) *ᵥ (M ^ r *ᵥ f - ∑ i ∈ Finset.range r, c i • (M ^ (r - 1 - i) *ᵥ f)) = 0 := by
    rw [pow_add, ← mulVec_mulVec, hD, mulVec_zero]
  rw [mulVec_sub, sub_eq_zero, mulVec_mulVec, ← pow_add, mulVec_sum] at key
  rw [ha _ (by omega), show n0 + r + s + t - n0 = t + s + r by omega, key, dotProduct_sum]
  refine Finset.sum_congr rfl fun i hi => ?_
  have hi' := Finset.mem_range.mp hi
  rw [mulVec_smul, dotProduct_smul, mulVec_mulVec, ← pow_add, ha _ (by omega), smul_eq_mul,
    show n0 + r + s + t - 1 - i - n0 = t + s + (r - 1 - i) by omega]

/-- **Test (ii).** If u · M^t · w vanishes for as many consecutive t as M has rows, it vanishes for all
later t (Cayley-Hamilton). With w = D this turns finitely many correct terms into a proof for all n. -/
theorem zero_of_consecutive_zeros (M : Matrix ι ι ℤ) (u w : ι → ℤ) (t0 : ℕ)
    (h : ∀ i, i < Fintype.card ι → u ⬝ᵥ (M ^ (t0 + i) *ᵥ w) = 0) :
    ∀ t, t0 ≤ t → u ⬝ᵥ (M ^ t *ᵥ w) = 0 := by
  have CH : ∀ k, u ⬝ᵥ (M ^ (k + Fintype.card ι) *ᵥ w)
      = -∑ i ∈ Finset.range (Fintype.card ι), M.charpoly.coeff i * (u ⬝ᵥ (M ^ (k + i) *ᵥ w)) := by
    intro k
    have h0 : ∑ i ∈ Finset.range (Fintype.card ι + 1), M.charpoly.coeff i • M ^ i = 0 := by
      have := M.aeval_self_charpoly
      rwa [aeval_eq_sum_range, charpoly_natDegree_eq_dim] at this
    have hlead : M.charpoly.coeff (Fintype.card ι) = 1 := by
      have := M.charpoly_monic.coeff_natDegree
      rwa [charpoly_natDegree_eq_dim] at this
    rw [Finset.sum_range_succ, hlead, one_smul, add_comm, add_eq_zero_iff_eq_neg] at h0
    rw [pow_add, h0, mul_neg, Finset.mul_sum, neg_mulVec, dotProduct_neg, sum_mulVec, dotProduct_sum]
    congr 1
    refine Finset.sum_congr rfl fun i _ => ?_
    rw [mul_smul_comm, ← pow_add, smul_mulVec, dotProduct_smul, smul_eq_mul]
  intro t ht
  obtain ⟨j, rfl⟩ := Nat.exists_eq_add_of_le ht
  induction j using Nat.strong_induction_on with
  | _ j ih =>
    by_cases hj : j < Fintype.card ι
    · exact h j hj
    · have hj := not_lt.mp hj
      obtain ⟨m, rfl⟩ := Nat.exists_eq_add_of_le' hj
      rw [← add_assoc, CH, neg_eq_zero]
      refine Finset.sum_eq_zero fun i hi => ?_
      have hi' := Finset.mem_range.mp hi
      rw [add_assoc, ih (m + i) (by omega) (by omega), mul_zero]

/-- **Merging states.** If p : ι → κ sends states to classes so that f is constant on classes and every
state of a class has the same total weight into every class, the smaller automaton counts the same. -/
theorem lump {κ : Type*} [Fintype κ] [DecidableEq κ] (M : Matrix ι ι ℤ) (N : Matrix κ κ ℤ)
    (u f : ι → ℤ) (g : κ → ℤ) (p : ι → κ) (hf : ∀ x, f x = g (p x))
    (hM : ∀ x b, ∑ y ∈ Finset.univ.filter (fun y => p y = b), M x y = N (p x) b) (t : ℕ) :
    u ⬝ᵥ (M ^ t *ᵥ f) = (fun b => ∑ x ∈ Finset.univ.filter (fun x => p x = b), u x) ⬝ᵥ (N ^ t *ᵥ g) := by
  have step : ∀ t x, (M ^ t *ᵥ f) x = (N ^ t *ᵥ g) (p x) := by
    intro t
    induction t with
    | zero => intro x; simp [hf]
    | succ t ih =>
      intro x
      rw [pow_succ', pow_succ', ← mulVec_mulVec, ← mulVec_mulVec]
      simp only [mulVec, dotProduct] at ih ⊢
      simp_rw [ih, ← hM, Finset.sum_mul]
      rw [← Finset.sum_fiberwise Finset.univ p]
      refine Finset.sum_congr rfl fun b _ => Finset.sum_congr rfl fun y hy => ?_
      rw [(Finset.mem_filter.mp hy).2]
  simp only [dotProduct]
  simp_rw [step, Finset.sum_mul]
  rw [← Finset.sum_fiberwise Finset.univ p]
  refine Finset.sum_congr rfl fun b _ => Finset.sum_congr rfl fun y hy => ?_
  rw [(Finset.mem_filter.mp hy).2]

end Method

#print axioms Method.recurrence_of_defect_zero
#print axioms Method.zero_of_consecutive_zeros
#print axioms Method.lump
