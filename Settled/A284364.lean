/-
OEIS A284364: Fixed point of the morphism 0->1, 1->101010.
Conjecture (Amiram Eldar, Apr 13 2025), verbatim from the entry:
  "Conjecture: The asymptotic mean of this sequence is lim_{m->oo} (1/m) * Sum_{k=1..m} a(k) = (sqrt(21) + 1)/10 = 0.558257... ."
Result: PROVED
Idea of the proof: Put theta = (sqrt(21)+1)/10, a root of 5x^2 = x + 1, and give each letter x the weight x - theta. Because
of the quadratic equation, applying the morphism to a word multiplies its total weight by the constant -(1-theta)/theta,
which is about -0.79 and so smaller than 1 in absolute value. The first m letters of the fixed point are the image of a
shorter initial segment, followed by at most 6 further letters. By induction the total weight of every initial segment is
at most 40 in absolute value. So the sum of the first m letters differs from theta*m by at most 40, and dividing by m gives
the limit theta.
-/
import Mathlib

namespace A284364

open Filter Topology

/-- The morphism `0 -> 1`, `1 -> 101010` on single letters. -/
def morph : ℕ → List ℕ
  | 0 => [1]
  | _ => [1, 0, 1, 0, 1, 0]

/-- The iterates of the morphism, starting with the word `1`. -/
def w : ℕ → List ℕ
  | 0 => [1]
  | n + 1 => (w n).flatMap morph

/-- The fixed point: its `k`-th letter (`k ≥ 1`) is the `k`-th letter of the `k`-th iterate. (Each iterate is an initial
segment of the next one, see `w_prefix`, so later iterates give the same letter, see `a_eq`.) -/
def a (k : ℕ) : ℕ := (w k).getD (k - 1) 0

-- agreement with the OEIS data
#guard (w 4).take 86 =
  [1,0,1,0,1,0,1,1,0,1,0,1,0,1,1,0,1,0,1,0,1,1,0,1,0,1,0,1,0,1,0,1,0,1,
   1,0,1,0,1,0,1,1,0,1,0,1,0,1,1,0,1,0,1,0,1,0,1,0,1,0,1,1,0,1,0,1,0,1,
   1,0,1,0,1,0,1,1,0,1,0,1,0,1,0,1,0,1]
#guard (List.range 9).map (fun i => a (i + 1)) = [1,0,1,0,1,0,1,1,0]

lemma w_prefix_succ (n : ℕ) : ∃ s, w (n + 1) = w n ++ s := by
  induction n with
  | zero => exact ⟨[0, 1, 0, 1, 0], rfl⟩
  | succ n ih =>
    obtain ⟨s, hs⟩ := ih
    refine ⟨s.flatMap morph, ?_⟩
    change (w (n + 1)).flatMap morph = (w n).flatMap morph ++ s.flatMap morph
    rw [hs, List.flatMap_append]

lemma w_prefix {m n : ℕ} (h : m ≤ n) : ∃ s, w n = w m ++ s := by
  induction n, h using Nat.le_induction with
  | base => exact ⟨[], by simp⟩
  | succ n _ ih =>
    obtain ⟨s, hs⟩ := ih
    obtain ⟨u, hu⟩ := w_prefix_succ n
    exact ⟨s ++ u, by rw [hu, hs, List.append_assoc]⟩

lemma len_le (L : List ℕ) : L.length ≤ (L.flatMap morph).length := by
  induction L with
  | nil => simp
  | cons x L ih =>
    rw [List.flatMap_cons, List.length_append, List.length_cons]
    have : 1 ≤ (morph x).length := by unfold morph; split <;> simp
    omega

lemma w_len (n : ℕ) : n + 1 ≤ (w n).length := by
  induction n with
  | zero => simp [w]
  | succ n ih =>
    obtain ⟨s, hs⟩ := w_prefix (Nat.zero_le n)
    have h0 : w 0 = [1] := rfl
    rw [h0] at hs
    have h1 : w (n + 1) = morph 1 ++ s.flatMap morph := by
      change (w n).flatMap morph = _
      rw [hs]; simp
    have h2 := len_le s
    have h3 : (morph 1).length = 6 := rfl
    rw [hs, List.length_append] at ih
    rw [h1, List.length_append, h3]
    simp at ih
    omega

/-- Later iterates give the same letters. -/
lemma a_eq {k N : ℕ} (h : k + 1 ≤ N) : a (k + 1) = (w N).getD k 0 := by
  obtain ⟨s, hs⟩ := w_prefix h
  have := w_len (k + 1)
  unfold a
  rw [hs, List.getD_append _ _ _ _ (by omega), Nat.add_sub_cancel]

/-- The word is a fixed point of the morphism in the sense that the image of each iterate is again an iterate. -/
lemma morph_w (n : ℕ) : (w n).flatMap morph = w (n + 1) := rfl

noncomputable def θ : ℝ := (√21 + 1) / 10

lemma θ_quad : 5 * θ ^ 2 = θ + 1 := by
  have h : √21 ^ 2 = 21 := Real.sq_sqrt (by norm_num)
  unfold θ
  linear_combination h / 20

lemma θ_low : 0.55 < θ := by
  have h : 4.5 < √21 := Real.lt_sqrt_of_sq_lt (by norm_num)
  unfold θ
  linarith

lemma θ_high : θ < 0.56 := by
  have h : √21 < 4.6 := by
    rw [Real.sqrt_lt' (by norm_num)]
    norm_num
  unfold θ
  linarith

/-- The total weight of a word, where the letter `x` has weight `x - θ`. -/
noncomputable def D (L : List ℕ) : ℝ := (L.map (fun x => (x : ℝ) - θ)).sum

lemma D_nil : D [] = 0 := by simp [D]
lemma D_cons (x : ℕ) (L : List ℕ) : D (x :: L) = (x - θ) + D L := by simp [D]
lemma D_append (L M : List ℕ) : D (L ++ M) = D L + D M := by simp [D]

/-- The morphism multiplies the weight by `-(1-θ)/θ`. -/
lemma D_morph (L : List ℕ) (hL : ∀ x ∈ L, x ≤ 1) : θ * D (L.flatMap morph) = -(1 - θ) * D L := by
  induction L with
  | nil => simp [D_nil]
  | cons x L ih =>
    have h1 := ih (fun y hy => hL y (List.mem_cons_of_mem _ hy))
    have hx := hL x List.mem_cons_self
    rw [List.flatMap_cons, D_append, D_cons, mul_add, h1]
    have hq := θ_quad
    interval_cases x
    · have : D (morph 0) = 1 - θ := by simp [morph, D]
      rw [this]; push_cast; ring
    · have : D (morph 1) = 3 - 6 * θ := by simp [morph, D]; ring
      rw [this]; push_cast; linear_combination -hq

lemma D_bound (L : List ℕ) (hL : ∀ x ∈ L, x ≤ 1) : |D L| ≤ L.length := by
  induction L with
  | nil => simp [D_nil]
  | cons x L ih =>
    have h1 := ih (fun y hy => hL y (List.mem_cons_of_mem _ hy))
    have hx := hL x List.mem_cons_self
    have h2 : |(x : ℝ) - θ| ≤ 1 := by
      have := θ_low
      have := θ_high
      rw [abs_le]
      interval_cases x <;> constructor <;> push_cast <;> linarith
    rw [D_cons, List.length_cons]
    push_cast
    exact (abs_add_le _ _).trans (by linarith)

lemma morph_letters (x : ℕ) : ∀ y ∈ morph x, y ≤ 1 := by
  unfold morph
  split <;> simp

lemma morph_len (x : ℕ) : (morph x).length ≤ 6 := by
  unfold morph
  split <;> simp

lemma w_letters (n : ℕ) : ∀ x ∈ w n, x ≤ 1 := by
  induction n with
  | zero => simp [w]
  | succ n _ =>
    intro x hx
    obtain ⟨y, _, hy⟩ := List.mem_flatMap.1 (show x ∈ (w n).flatMap morph from hx)
    exact morph_letters y x hy

/-- An initial segment of an image is the image of an initial segment and a short rest. -/
lemma take_flatMap (L : List ℕ) : ∀ m : ℕ, ∃ j R, (L.flatMap morph).take m = (L.take j).flatMap morph ++ R ∧ |D R| ≤ 6 := by
  induction L with
  | nil => intro m; exact ⟨0, [], by simp, by simp [D_nil]⟩
  | cons x L ih =>
    intro m
    by_cases h : m ≤ (morph x).length
    · refine ⟨0, (morph x).take m, ?_, ?_⟩
      · rw [List.flatMap_cons, List.take_append_of_le_length h]; simp
      · have h1 := D_bound ((morph x).take m) (fun y hy => morph_letters x y (List.mem_of_mem_take hy))
        have h2 : ((morph x).take m).length ≤ 6 := (List.length_take_le' _ _).trans (morph_len x)
        have h3 : (((morph x).take m).length : ℝ) ≤ 6 := by exact_mod_cast h2
        linarith
    · obtain ⟨j, R, h1, h2⟩ := ih (m - (morph x).length)
      refine ⟨j + 1, R, ?_, h2⟩
      rw [List.flatMap_cons, List.take_append, List.take_of_length_le (by omega), h1, List.take_succ_cons,
        List.flatMap_cons, List.append_assoc]

/-- Every initial segment of every iterate has weight at most 40. -/
lemma D_take (n : ℕ) : ∀ m : ℕ, |D ((w n).take m)| ≤ 40 := by
  induction n with
  | zero =>
    intro m
    have h1 := D_bound ((w 0).take m) (fun y hy => w_letters 0 y (List.mem_of_mem_take hy))
    have h2 : ((w 0).take m).length ≤ 1 := (List.length_take_le' _ _)
    have h3 : (((w 0).take m).length : ℝ) ≤ 1 := by exact_mod_cast h2
    linarith
  | succ n ih =>
    intro m
    obtain ⟨j, R, h1, h2⟩ := take_flatMap (w n) m
    change |D (((w n).flatMap morph).take m)| ≤ 40
    rw [h1, D_append]
    have h3 := D_morph ((w n).take j) (fun y hy => w_letters n y (List.mem_of_mem_take hy))
    have h4 := ih j
    have lo := θ_low
    have hi := θ_high
    generalize D (((w n).take j).flatMap morph) = A at *
    generalize D ((w n).take j) = B at *
    generalize D R = C at *
    rw [abs_le] at h2 h4 ⊢
    constructor <;> nlinarith

/-- The weight of an initial segment as a sum over its letters. -/
lemma D_take_eq (L : List ℕ) : ∀ i : ℕ, i ≤ L.length →
    D (L.take i) = ∑ k ∈ Finset.range i, ((L.getD k 0 : ℝ) - θ) := by
  intro i
  induction i with
  | zero => intro _; simp [D_nil]
  | succ i ih =>
    intro hi
    rw [Finset.sum_range_succ, ← ih (by omega), List.take_succ_eq_append_getElem (by omega), D_append, D_cons, D_nil,
      List.getD_eq_getElem _ _ (by omega), add_zero]

lemma sum_shift (f : ℕ → ℝ) (m : ℕ) : ∑ k ∈ Finset.Icc 1 m, f k = ∑ k ∈ Finset.range m, f (k + 1) := by
  induction m with
  | zero => simp
  | succ m ih => rw [Finset.sum_Icc_succ_top (by omega), Finset.sum_range_succ, ih]

/-- The sum of the first `m` terms differs from `θ m` by at most 40. -/
theorem sum_bound (m : ℕ) : |(∑ k ∈ Finset.Icc 1 m, (a k : ℝ)) - θ * m| ≤ 40 := by
  have h1 := D_take m m
  have h2 := D_take_eq (w m) m (by have := w_len m; omega)
  have h3 : ∑ k ∈ Finset.Icc 1 m, (a k : ℝ) = ∑ k ∈ Finset.range m, ((w m).getD k 0 : ℝ) := by
    rw [sum_shift]
    refine Finset.sum_congr rfl fun k hk => ?_
    rw [a_eq (Finset.mem_range.1 hk)]
  rw [h2, Finset.sum_sub_distrib, Finset.sum_const, Finset.card_range, nsmul_eq_mul] at h1
  rw [h3, mul_comm θ]
  exact h1

/-- The conjecture. -/
theorem conjecture : Tendsto (fun m : ℕ => (1 / (m : ℝ)) * ∑ k ∈ Finset.Icc 1 m, (a k : ℝ)) atTop (𝓝 ((√21 + 1) / 10)) := by
  rw [tendsto_iff_norm_sub_tendsto_zero]
  refine squeeze_zero' (Eventually.of_forall fun _ => norm_nonneg _) ?_ (tendsto_const_div_atTop_nhds_zero_nat 40)
  filter_upwards [eventually_ge_atTop 1] with m hm
  have hm0 : (0 : ℝ) < m := by exact_mod_cast hm
  have h := sum_bound m
  have e : (1 / (m : ℝ)) * ∑ k ∈ Finset.Icc 1 m, (a k : ℝ) - (√21 + 1) / 10 =
      ((∑ k ∈ Finset.Icc 1 m, (a k : ℝ)) - θ * m) / m := by
    unfold θ
    first
      | (field_simp; done)
      | (field_simp; ring)
  rw [e, Real.norm_eq_abs, abs_div, abs_of_pos hm0]
  exact div_le_div_of_nonneg_right h hm0.le

end A284364

#print axioms A284364.conjecture
