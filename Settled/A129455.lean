/-
OEIS A129455: An analog of Pascal's triangle based on A129454. T(n, k) = A129454(n+1)/(A129454(n-k+1)*A129454(k+1)).
Conjecture (Peter Bala, Apr 16 2007), verbatim from the entry:
  "It appears that the T(n,k) are always integers. This would follow from the conjectured prime factorization given in A129454. Calculation suggests that the binomial coefficients C(n,k) divide T(n,k) and that T(n,k)/C(n,k) are perfect sixth powers."
Result: PROVED
Idea of the proof: Write e(d) = p if d is a power of the prime p and e(d) = 1 otherwise; then every
m >= 1 is the product of e(d) over the divisors d of m. Hence M! is the product of e(d)^floor(M/d),
and the product of gcd(i,j,k) over all i,j,k <= M is the product of e(d)^(floor(M/d)^3), because
d divides gcd(i,j,k) exactly when it divides i, j and k. With A = floor((n-k)/d), B = floor(k/d) and
floor(n/d) = A + B + c, where c is 0 or 1, the binomial coefficient C(n,k) is the product of the e(d)^c,
and (A+B+c)^3 - A^3 - B^3 - c is 3AB(A+B) or 3(A+1)(B+1)(A+B), which is always a multiple of 6.
So T(n,k)/C(n,k) is a product of sixth powers.
-/
import Mathlib

namespace A129455

open Finset

/-- A129454: `a(n) = Product_{i=1..n-1} Product_{j=1..n-1} Product_{k=1..n-1} gcd(i,j,k)`. -/
def b (n : ℕ) : ℕ :=
  ∏ i ∈ Icc 1 (n - 1), ∏ j ∈ Icc 1 (n - 1), ∏ k ∈ Icc 1 (n - 1), Nat.gcd i (Nat.gcd j k)

/-- A129455: `T(n,k) = A129454(n+1) / (A129454(n-k+1) * A129454(k+1))`, a rational number. -/
def T (n k : ℕ) : ℚ := (b (n + 1) : ℚ) / ((b (n - k + 1) : ℚ) * (b (k + 1) : ℚ))

-- agreement with the OEIS data (rows 0 to 6)
#guard (List.range 8).map b = [1,1,1,2,6,1536,7680,8806025134080]
#guard (List.range 7).flatMap (fun n => (List.range (n + 1)).map (T n)) =
  [1,1,1,1,2,1,1,3,3,1,1,256,384,256,1,1,5,640,640,5,1,1,1146617856,
   2866544640,244611809280,2866544640,1146617856,1]

/-- `e d = p` if `d` is a power of the prime `p`, and `e d = 1` otherwise. -/
def e (d : ℕ) : ℕ := if IsPrimePow d then d.minFac else 1

lemma e_pos (d : ℕ) : 0 < e d := by
  unfold e; split_ifs
  · exact Nat.minFac_pos d
  · exact one_pos

lemma e_cast (d : ℕ) : (e d : ℝ) = Real.exp (ArithmeticFunction.vonMangoldt d) := by
  unfold e
  rw [ArithmeticFunction.vonMangoldt_apply]
  split_ifs with h
  · rw [Real.exp_log]; exact_mod_cast Nat.minFac_pos d
  · simp

/-- every `m ≥ 1` is the product of `e d` over its divisors `d` -/
lemma prod_e {m : ℕ} (hm : m ≠ 0) : ∏ d ∈ m.divisors, e d = m := by
  have : ((∏ d ∈ m.divisors, e d : ℕ) : ℝ) = (m : ℝ) := by
    push_cast
    rw [Finset.prod_congr rfl (fun d _ => e_cast d), ← Real.exp_sum,
      ArithmeticFunction.vonMangoldt_sum, Real.exp_log]
    exact_mod_cast Nat.pos_of_ne_zero hm
  exact_mod_cast this

lemma prod_e' {n m : ℕ} (hm : 1 ≤ m) (hmn : m ≤ n) :
    ∏ d ∈ Icc 1 n, (if d ∣ m then e d else 1) = m := by
  rw [← Finset.prod_filter]
  conv_rhs => rw [← prod_e (m := m) (by omega)]
  refine Finset.prod_congr ?_ (fun _ _ => rfl)
  ext d
  simp only [mem_filter, mem_Icc, Nat.mem_divisors]
  constructor
  · rintro ⟨_, h⟩; exact ⟨h, by omega⟩
  · rintro ⟨h, _⟩
    exact ⟨⟨Nat.pos_of_dvd_of_pos h (by omega), (Nat.le_of_dvd (by omega) h).trans hmn⟩, h⟩

/-- there are `⌊M/d⌋` multiples of `d` in `1..M` -/
lemma prod_mult (M d c : ℕ) : ∏ k ∈ Icc 1 M, (if d ∣ k then c else 1) = c ^ (M / d) := by
  have h : Icc 1 M = Ioc 0 M := by
    ext x; simp only [mem_Icc, mem_Ioc]; omega
  rw [← Finset.prod_filter, Finset.prod_const, h, Nat.Ioc_filter_dvd_card_eq_div]

lemma fact_eq {n M : ℕ} (h : M ≤ n) : M.factorial = ∏ d ∈ Icc 1 n, e d ^ (M / d) := by
  have h0 : Ico 1 (M + 1) = Icc 1 M := by
    ext x; simp only [mem_Icc, mem_Ico]; omega
  have h1 : ∏ m ∈ Icc 1 M, m = ∏ m ∈ Icc 1 M, ∏ d ∈ Icc 1 n, (if d ∣ m then e d else 1) :=
    Finset.prod_congr rfl fun m hm => (prod_e' (n := n) (mem_Icc.mp hm).1
      ((mem_Icc.mp hm).2.trans h)).symm
  rw [← Finset.prod_Ico_id_eq_factorial, h0, h1, Finset.prod_comm]
  exact Finset.prod_congr rfl fun d _ => prod_mult M d (e d)

lemma b_eq {n M : ℕ} (h : M ≤ n) : b (M + 1) = ∏ d ∈ Icc 1 n, e d ^ ((M / d) ^ 3) := by
  unfold b
  rw [Nat.add_sub_cancel]
  have key : ∀ i ∈ Icc 1 M, ∀ j ∈ Icc 1 M, ∀ k ∈ Icc 1 M, Nat.gcd i (Nat.gcd j k) =
      ∏ d ∈ Icc 1 n, (if d ∣ i then (if d ∣ j then (if d ∣ k then e d else 1) else 1) else 1) := by
    intro i hi j hj k hk
    rw [mem_Icc] at hi hj hk
    have hpos : 1 ≤ Nat.gcd i (Nat.gcd j k) := Nat.gcd_pos_of_pos_left _ (by omega)
    have hle : Nat.gcd i (Nat.gcd j k) ≤ n :=
      (Nat.le_of_dvd (by omega) (Nat.gcd_dvd_left _ _)).trans (by omega)
    conv_lhs => rw [← prod_e' hpos hle]
    apply Finset.prod_congr rfl
    intro d _
    simp only [Nat.dvd_gcd_iff]
    by_cases h1 : d ∣ i <;> by_cases h2 : d ∣ j <;> by_cases h3 : d ∣ k <;> simp [h1, h2, h3]
  have s0 : ∏ i ∈ Icc 1 M, ∏ j ∈ Icc 1 M, ∏ k ∈ Icc 1 M, Nat.gcd i (Nat.gcd j k) =
      ∏ i ∈ Icc 1 M, ∏ j ∈ Icc 1 M, ∏ k ∈ Icc 1 M, ∏ d ∈ Icc 1 n,
      (if d ∣ i then (if d ∣ j then (if d ∣ k then e d else 1) else 1) else 1) :=
    Finset.prod_congr rfl fun i hi => Finset.prod_congr rfl fun j hj =>
      Finset.prod_congr rfl fun k hk => key i hi j hj k hk
  rw [s0]
  have s1 : ∀ i j : ℕ, ∏ k ∈ Icc 1 M, ∏ d ∈ Icc 1 n,
      (if d ∣ i then (if d ∣ j then (if d ∣ k then e d else 1) else 1) else 1) =
      ∏ d ∈ Icc 1 n, (if d ∣ i then (if d ∣ j then e d ^ (M / d) else 1) else 1) := by
    intro i j
    rw [Finset.prod_comm]
    apply Finset.prod_congr rfl
    intro d _
    by_cases h1 : d ∣ i <;> by_cases h2 : d ∣ j <;> simp [h1, h2, prod_mult]
  have s2 : ∀ i : ℕ, ∏ j ∈ Icc 1 M, ∏ d ∈ Icc 1 n,
      (if d ∣ i then (if d ∣ j then e d ^ (M / d) else 1) else 1) =
      ∏ d ∈ Icc 1 n, (if d ∣ i then (e d ^ (M / d)) ^ (M / d) else 1) := by
    intro i
    rw [Finset.prod_comm]
    apply Finset.prod_congr rfl
    intro d _
    by_cases h1 : d ∣ i <;> simp [h1, prod_mult]
  simp only [s1, s2]
  rw [Finset.prod_comm]
  apply Finset.prod_congr rfl
  intro d _
  rw [prod_mult, ← pow_mul, ← pow_mul]
  congr 1
  ring

lemma cube (A B δ : ℕ) (hδ : δ = 0 ∨ δ = 1) :
    ∃ s, (A + B + δ) ^ 3 = A ^ 3 + B ^ 3 + δ + 6 * s := by
  rcases hδ with rfl | rfl
  · have : Even (A * B * (A + B)) := by
      rcases Nat.even_or_odd A with h | h
      · exact (h.mul_right _).mul_right _
      · rcases Nat.even_or_odd B with h' | h'
        · exact (h'.mul_left _).mul_right _
        · exact (h.add_odd h').mul_left _
    obtain ⟨r, hr⟩ := this
    refine ⟨r, ?_⟩
    have : (A + B + 0) ^ 3 = A ^ 3 + B ^ 3 + 0 + 3 * (A * B * (A + B)) := by ring
    rw [this, hr]; ring
  · have : Even ((A + 1) * (B + 1) * (A + B)) := by
      rcases Nat.even_or_odd A with h | h
      · rcases Nat.even_or_odd B with h' | h'
        · exact (h.add h').mul_left _
        · exact ((h'.add_odd odd_one).mul_left _).mul_right _
      · exact ((h.add_odd odd_one).mul_right _).mul_right _
    obtain ⟨r, hr⟩ := this
    refine ⟨r, ?_⟩
    have : (A + B + 1) ^ 3 = A ^ 3 + B ^ 3 + 1 + 3 * ((A + 1) * (B + 1) * (A + B)) := by ring
    rw [this, hr]; ring

lemma main {n k : ℕ} (hk : k ≤ n) :
    ∃ s : ℕ, b (n + 1) = b (n - k + 1) * b (k + 1) * (n.choose k * s ^ 6) := by
  have hdiv : ∀ d ∈ Icc 1 n, ∃ δ s : ℕ, n / d = (n - k) / d + k / d + δ ∧
      (n / d) ^ 3 = ((n - k) / d) ^ 3 + (k / d) ^ 3 + δ + 6 * s := by
    intro d hd
    have hd1 : 0 < d := (mem_Icc.mp hd).1
    have h := Nat.add_div (a := n - k) (b := k) hd1
    rw [Nat.sub_add_cancel hk] at h
    obtain ⟨s, hs⟩ := cube ((n - k) / d) (k / d)
      (if d ≤ (n - k) % d + k % d then 1 else 0) (by split_ifs <;> simp)
    exact ⟨_, s, h, by rw [h]; exact hs⟩
  choose! δ s h1 h2 using hdiv
  have hch : n.choose k = ∏ d ∈ Icc 1 n, e d ^ δ d := by
    have hf := Nat.choose_mul_factorial_mul_factorial hk
    have hf' : (∏ d ∈ Icc 1 n, e d ^ δ d) * k.factorial * (n - k).factorial = n.factorial := by
      rw [fact_eq hk, fact_eq (Nat.sub_le n k), fact_eq (le_refl n), ← Finset.prod_mul_distrib,
        ← Finset.prod_mul_distrib]
      apply Finset.prod_congr rfl
      intro d hd
      rw [h1 d hd, ← pow_add, ← pow_add]
      congr 1; ring
    rw [← hf'] at hf
    exact Nat.eq_of_mul_eq_mul_right (Nat.factorial_pos _)
      (Nat.eq_of_mul_eq_mul_right (Nat.factorial_pos _) hf)
  refine ⟨∏ d ∈ Icc 1 n, e d ^ s d, ?_⟩
  rw [hch, b_eq (le_refl n), b_eq (Nat.sub_le n k), b_eq hk, ← Finset.prod_pow,
    ← Finset.prod_mul_distrib, ← Finset.prod_mul_distrib, ← Finset.prod_mul_distrib]
  apply Finset.prod_congr rfl
  intro d hd
  rw [h2 d hd, ← pow_mul, ← pow_add, ← pow_add, ← pow_add]
  congr 1; ring

lemma b_pos (M : ℕ) : 0 < b (M + 1) := by
  rw [b_eq (le_refl M)]
  exact Finset.prod_pos fun d _ => pow_pos (e_pos d) _

/-- the conjecture: for `0 ≤ k ≤ n` the number `T(n,k)` is an integer, it is divisible by the
binomial coefficient `C(n,k)`, and `T(n,k)/C(n,k)` is a perfect sixth power -/
theorem conjecture (n k : ℕ) (hk : k ≤ n) :
    ∃ t : ℕ, T n k = t ∧ n.choose k ∣ t ∧ ∃ s : ℕ, T n k / (n.choose k : ℚ) = (s : ℚ) ^ 6 := by
  obtain ⟨s, hs⟩ := main hk
  have h1 : (b (n - k + 1) : ℚ) ≠ 0 := by exact_mod_cast (b_pos (n - k)).ne'
  have h2 : (b (k + 1) : ℚ) ≠ 0 := by exact_mod_cast (b_pos k).ne'
  have h3 : (n.choose k : ℚ) ≠ 0 := by exact_mod_cast (Nat.choose_pos hk).ne'
  have hT : T n k = ((n.choose k * s ^ 6 : ℕ) : ℚ) := by
    unfold T
    rw [hs, div_eq_iff (mul_ne_zero h1 h2)]
    push_cast; ring
  refine ⟨n.choose k * s ^ 6, hT, Dvd.intro _ rfl, s, ?_⟩
  rw [hT, div_eq_iff h3]
  push_cast; ring

end A129455

#print axioms A129455.conjecture
