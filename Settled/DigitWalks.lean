import Mathlib

/-
Digit words with small differences between neighbours: the recursion in the base (R. H. Hardin, OEIS, 2006).

`circWords d b n`: words x_0 ... x_{n-1} over the digits 0..b-1 in which cyclically adjacent digits (x_i and
x_{(i+1) mod n}) differ by at most d.   `linWords d b n`: the same without the condition between last and first digit.

THEOREMS (for all d, all n >= 1, all b >= 1)
* `circular_recursion`: let F be the largest coefficient of (1+x+...+x^(2d))^n. Then
      #circWords(b,n) = #circWords(b-1,n) + F     if and only if     b >= d*floor(n/2) + 1.
* `linear_recursion`:
      #linWords(b,n) = #linWords(b-1,n) + (2d+1)^(n-1)     if and only if     b >= d*(n-1) + 1.
* `linear_recursion_edge` (d >= 1, n >= 2, b = d*(n-1)):
      #linWords(b,n) + 2 = #linWords(b-1,n) + (2d+1)^(n-1).
So the ranges of bases given in the entries are exactly the ranges of validity. (n = 0, the conventional term a(0) = 1, is
not covered: there the cyclic formula would read 1 = 1 + 1.)

ENTRIES SETTLED
* cyclic, formula with F(d) (d = 5..9), TRUE as printed:
    d = 5:
      A125370, A125371, A125372, A125373, A125374, A125375, A125376, A125377, A125378, A125379,
      A125380, A125381, A125382, A125383, A125384, A125385, A125386, A125387, A125388, A125389,
      A125390, A125391, A125392, A125393, A125394, A125395
    d = 6:
      A125396, A125397, A125398, A125399, A125400, A125401, A125402, A125403, A125404, A125405,
      A125406, A125407, A125408, A125409, A125410, A125411, A125412, A125413, A125414, A125415,
      A125416, A125417, A125418, A125419, A125420
    d = 7:
      A125421, A125422, A125423, A125424, A125425, A125426, A125427, A125428, A125429, A125430,
      A125431, A125432, A125433, A125434, A125435, A125436, A125437, A125438, A125439, A125440,
      A125441, A125442, A125443, A125444
    d = 8:
      A125445, A125446, A125447, A125448, A125449, A125450, A125451, A125452, A125453, A125454,
      A125455, A125456, A125457, A125458, A125459, A125460, A125461, A125462, A125463, A125464,
      A125465, A125466, A125467
    d = 9:
      A125468, A125469, A125470, A125471, A125472, A125473, A125474, A125475, A125476, A125477,
      A125478, A125479, A125480, A125481, A125482, A125483, A125484, A125485, A125486, A125487,
      A125488, A125489
* linear, formula with 3^(n-1), 5^(n-1), 7^(n-1), 9^(n-1), 11^(n-1) (d = 1..5), TRUE as printed:
    d = 1:
      A002714, A126358, A126360, A126362, A126363, A126364, A126365, A126366, A126367, A126368,
      A126369, A126370, A126371, A126372, A126373, A126374, A126375, A126376, A126377, A126378,
      A126379, A126380, A126381, A126382, A126383, A126384, A126385, A126386
    d = 2:
      A126392, A126393, A126394, A126395, A126396, A126397, A126398, A126399, A126400, A126401,
      A126402, A126403, A126404, A126405, A126406, A126407, A126408, A126409, A126410, A126411,
      A126412, A126413, A126414, A126415, A126416, A126417, A126418, A126419
    d = 3:
      A126473, A126474, A126475, A126476, A126477, A126478, A126479, A126480, A126481, A126482,
      A126483, A126484, A126485, A126486, A126487, A126488, A126489, A126490, A126491, A126492,
      A126493, A126494, A126495, A126496, A126497, A126498, A126499, A126500
    d = 4:
      A126501, A126502, A126503, A126504, A126505, A126506, A126507, A126508, A126509, A126510,
      A126511, A126512, A126513, A126514, A126515, A126516, A126517, A126518, A126519, A126520,
      A126521, A126522, A126523, A126524, A126525, A126526, A126527
    d = 5:
      A126528, A126529, A126530, A126531, A126532, A126533, A126534, A126535, A126536, A126537,
      A126538, A126539, A126540, A126541, A126542, A126543, A126544, A126545, A126546, A126547,
      A126548, A126549, A126550, A126551, A126552, A126553
* cyclic, d = 1..4: the entries print the summand as A002426(n+1), A005191(n+1), A025012(n+1), A025014(n+1). These
  sequences have offset 0, so the index is off by one: FALSE as printed, TRUE with (n) in place of (n+1).
  (A124696 also has a garbled range, "base = 1..floor(n/2)+1" for "base >= 1*floor(n/2)+1".)
    d = 1:
      A124696, A124697, A124698, A124699, A124700, A124701, A124702, A124703, A124704, A124705,
      A124706, A124707, A124708, A124709, A124710, A124711, A124712, A124713, A124714, A124715,
      A124716, A124717, A124718, A124719, A124726, A124783, A124784, A124799, A124803, A124804
    d = 2:
      A124805, A124806, A124807, A124828, A124843, A124851, A124852, A124857, A124858, A124864,
      A124892, A124893, A124894, A124898, A124935, A124947, A124948, A124949, A124950, A124951,
      A124952, A124953, A124954, A124955, A124956, A124957, A124958, A124994, A124998
    d = 3:
      A124999, A125316, A125317, A125318, A125319, A125320, A125321, A125322, A125323, A125324,
      A125325, A125326, A125327, A125328, A125329, A125330, A125331, A125332, A125333, A125334,
      A125335, A125336, A125337, A125338, A125339, A125340, A125341, A125342
    d = 4:
      A125343, A125344, A125345, A125346, A125347, A125348, A125349, A125350, A125351, A125352,
      A125353, A125354, A125355, A125356, A125357, A125358, A125359, A125360, A125361, A125362,
      A125363, A125364, A125365, A125366, A125367, A125368, A125369

PROOF IDEA. Words over b+1 digits without the digit 0 correspond to words over b digits. Words containing 0 correspond to
their step sequences, as long as the range of the walk is at most b (`card_min_zero`). An open walk with n-1 steps has range
at most d*(n-1), a closed walk with n steps at most d*floor(n/2) (`range_lin`, `range_circ`). The closed step sequences are
counted by the central coefficient, which is the largest one (`coeff_closed`, `central_greatest`).
-/

set_option linter.deprecated false

open Finset Polynomial

namespace DigitWalks

/-- `1 + X + ... + X^(2d)` -/
noncomputable def P (d : ℕ) : ℕ[X] := ∑ i ∈ range (2 * d + 1), X ^ i

/-- cyclic words of length `n` over `{0,…,b-1}` whose adjacent digits differ by at most `d` -/
def circWords (d b n : ℕ) : Finset (Fin n → Fin b) :=
  univ.filter fun x => ∀ i j : Fin n, (j : ℕ) = ((i : ℕ) + 1) % n →
    |((x i : ℕ) : ℤ) - ((x j : ℕ) : ℤ)| ≤ d

/-- words of length `n` over `{0,…,b-1}` whose adjacent digits differ by at most `d` -/
def linWords (d b n : ℕ) : Finset (Fin n → Fin b) :=
  univ.filter fun x => ∀ i j : Fin n, (j : ℕ) = (i : ℕ) + 1 →
    |((x i : ℕ) : ℤ) - ((x j : ℕ) : ℤ)| ≤ d

/-- steps of a walk -/
def stp {m : ℕ} (x : Fin (m + 1) → ℤ) (i : Fin m) : ℤ := x i.succ - x i.castSucc

lemma sum_stp {m : ℕ} (x : Fin (m + 1) → ℤ) : ∑ i, stp x i = x (Fin.last m) - x 0 := by
  have h1 := Fin.sum_univ_succ x
  have h2 := Fin.sum_univ_castSucc x
  simp only [stp, Finset.sum_sub_distrib]
  linarith

/-- partial sums -/
def ps {m : ℕ} (s : Fin m → ℤ) (i : Fin (m + 1)) : ℤ := Fin.partialSum s i

lemma ps_zero {m : ℕ} (s : Fin m → ℤ) : ps s 0 = 0 := by simp [ps]
lemma ps_succ {m : ℕ} (s : Fin m → ℤ) (i : Fin m) :
    ps s i.succ = ps s i.castSucc + s i := by simp [ps, Fin.partialSum_succ]

lemma ps_stp {m : ℕ} (x : Fin (m + 1) → ℤ) (i : Fin (m + 1)) : ps (stp x) i = x i - x 0 := by
  induction i using Fin.induction with
  | zero => simp [ps_zero]
  | succ i ih => rw [ps_succ, ih, stp]; ring

lemma stp_ps {m : ℕ} (s : Fin m → ℤ) (c : ℤ) : stp (fun i => ps s i - c) = s := by
  funext i; simp only [stp, ps_succ]; ring

lemma ps_last {m : ℕ} (s : Fin m → ℤ) : ps s (Fin.last m) = ∑ i, s i := by
  have h := sum_stp (fun i => ps s i - 0)
  rw [stp_ps] at h; simp [ps_zero] at h; exact h.symm

/-- words whose step sequence satisfies `Q` -/
def W {m : ℕ} (Q : (Fin m → ℤ) → Prop) [DecidablePred Q] (b : ℕ) : Finset (Fin (m + 1) → Fin b) :=
  univ.filter fun x => Q (stp fun i => ((x i : ℕ) : ℤ))

lemma card_W_succ {m : ℕ} (Q : (Fin m → ℤ) → Prop) [DecidablePred Q] (b : ℕ) :
    (W Q (b + 1)).card = (W Q b).card + ((W Q (b + 1)).filter fun x => ∃ i, x i = 0).card := by
  rw [← Finset.card_filter_add_card_filter_not (s := W Q (b + 1)) (fun x => ∃ i, x i = 0), add_comm]
  congr 1
  symm
  refine Finset.card_bij (fun x _ => fun i => (x i).succ) ?_ ?_ ?_
  · intro x hx
    simp only [W, mem_filter, mem_univ, true_and] at hx ⊢
    refine ⟨?_, ?_⟩
    · convert hx using 1
      funext i; simp [stp]
    · push Not; intro i; exact Fin.succ_ne_zero _
  · intro x _ y _ h
    funext i; exact Fin.succ_injective _ (congrFun h i)
  · intro y hy
    simp only [W, mem_filter, mem_univ, true_and] at hy
    obtain ⟨hy1, hy2⟩ := hy
    push Not at hy2
    refine ⟨fun i => (y i).pred (hy2 i), ?_, ?_⟩
    · simp only [W, mem_filter, mem_univ, true_and]
      convert hy1 using 1
      funext i
      have h1 : ∀ i, 1 ≤ (y i : ℕ) := fun i => Nat.one_le_iff_ne_zero.mpr
        (fun h => hy2 i (Fin.ext h))
      simp only [stp, Fin.val_pred]
      rw [Nat.cast_sub (h1 _), Nat.cast_sub (h1 _)]; ring
    · funext i; simp

/-- the step sequences, coded with values in `{0,…,2d}` -/
def dec (d : ℕ) {m : ℕ} (p : Fin m → ℕ) : Fin m → ℤ := fun i => (p i : ℤ) - d

def T (d : ℕ) {m : ℕ} (Q : (Fin m → ℤ) → Prop) [DecidablePred Q] : Finset (Fin m → ℕ) :=
  (Fintype.piFinset fun _ : Fin m => range (2 * d + 1)).filter fun p => Q (dec d p)

lemma card_min_zero (d : ℕ) {m : ℕ} (Q : (Fin m → ℤ) → Prop) [DecidablePred Q]
    (hQ : ∀ s, Q s → ∀ i, |s i| ≤ d) (b : ℕ) :
    ((W Q (b + 1)).filter fun x => ∃ i, x i = 0).card =
      ((T d Q).filter fun p => ∀ i j, ps (dec d p) i - ps (dec d p) j ≤ b).card := by
  have key : ∀ s, Q s → dec d (fun i => (s i + d).toNat) = s := by
    intro s hs; funext i
    have := abs_le.mp (hQ s hs i)
    simp only [dec]; omega
  refine Finset.card_bij (fun x _ => fun i => (stp (fun i => ((x i : ℕ) : ℤ)) i + d).toNat) ?_ ?_ ?_
  · intro x hx
    simp only [W, mem_filter, mem_univ, true_and] at hx
    obtain ⟨hx, -⟩ := hx
    simp only [T, mem_filter, Fintype.mem_piFinset, mem_range]
    rw [key _ hx]
    refine ⟨⟨fun i => ?_, hx⟩, fun i j => ?_⟩
    · have := abs_le.mp (hQ _ hx i); omega
    · rw [ps_stp, ps_stp]
      have h1 := (x i).isLt; have h2 := (x j).isLt; omega
  · intro x hx y hy h
    simp only [W, mem_filter, mem_univ, true_and] at hx hy
    obtain ⟨hx, i0, hi0⟩ := hx
    obtain ⟨hy, j0, hj0⟩ := hy
    have hs : stp (fun i => ((x i : ℕ) : ℤ)) = stp (fun i => ((y i : ℕ) : ℤ)) := by
      rw [← key _ hx, ← key _ hy]; exact congrArg (dec d) h
    have hc : ∀ i, ((x i : ℕ) : ℤ) - ((x 0 : ℕ) : ℤ) = ((y i : ℕ) : ℤ) - ((y 0 : ℕ) : ℤ) := by
      intro i
      have h1 := ps_stp (fun i => ((x i : ℕ) : ℤ)) i
      have h2 := ps_stp (fun i => ((y i : ℕ) : ℤ)) i
      rw [hs] at h1; linarith
    have a1 := hc i0; have a2 := hc j0
    have b1 : ((x i0 : ℕ) : ℤ) = 0 := by rw [hi0]; simp
    have b2 : ((y j0 : ℕ) : ℤ) = 0 := by rw [hj0]; simp
    funext i
    have a3 := hc i
    apply Fin.ext
    omega
  · intro p hp
    simp only [T, mem_filter, Fintype.mem_piFinset, mem_range] at hp
    obtain ⟨⟨hp1, hp2⟩, hp3⟩ := hp
    obtain ⟨i0, hi0⟩ := Finite.exists_min (ps (dec d p))
    have hx : ∀ i, (((ps (dec d p) i - ps (dec d p) i0).toNat : ℕ) : ℤ) =
        ps (dec d p) i - ps (dec d p) i0 := fun i => by have := hi0 i; omega
    refine ⟨fun i => ⟨(ps (dec d p) i - ps (dec d p) i0).toNat, ?_⟩, ?_, ?_⟩
    · have := hp3 i i0; omega
    · simp only [W, mem_filter, mem_univ, true_and]
      refine ⟨?_, i0, ?_⟩
      · simp only [hx]; rw [stp_ps]; exact hp2
      · apply Fin.ext; simp
    · simp only [hx]
      rw [stp_ps]; funext i; simp [dec]


lemma walk_le {m : ℕ} (d : ℕ) (y : Fin (m + 1) → ℤ)
    (h : ∀ i : Fin m, |y i.succ - y i.castSucc| ≤ d) (i j : Fin (m + 1)) (hij : i ≤ j) :
    |y j - y i| ≤ d * (((j : ℕ) : ℤ) - ((i : ℕ) : ℤ)) := by
  induction j using Fin.induction with
  | zero =>
    have : i = 0 := Fin.le_zero_iff.mp hij
    subst this; simp
  | succ j ih =>
    by_cases hc : i ≤ j.castSucc
    · have h1 := abs_le.mp (ih hc)
      have h2 := abs_le.mp (h j)
      have e : (d : ℤ) * (((j.succ : Fin (m + 1)) : ℕ) - ((i : ℕ) : ℤ)) =
          d * ((((j.castSucc : Fin (m + 1)) : ℕ) : ℤ) - ((i : ℕ) : ℤ)) + d := by
        simp only [Fin.val_succ, Fin.val_castSucc]; push_cast; ring
      rw [e, abs_le]; constructor <;> linarith [h1.1, h1.2, h2.1, h2.2]
    · have : i = j.succ := by
        apply Fin.ext
        have h1 : (i : ℕ) ≤ (j.succ : Fin (m + 1)) := hij
        have h2 : ¬ (i : ℕ) ≤ (j.castSucc : Fin (m + 1)) := hc
        simp only [Fin.val_succ, Fin.val_castSucc] at h1 h2 ⊢; omega
      subst this; simp

lemma ps_step {m : ℕ} (s : Fin m → ℤ) (i : Fin m) : ps s i.succ - ps s i.castSucc = s i := by
  rw [ps_succ]; ring

/-- open walk: the range is at most `d * m` -/
lemma range_lin {m : ℕ} (d : ℕ) (s : Fin m → ℤ) (h : ∀ i, |s i| ≤ d) (i j : Fin (m + 1)) :
    ps s i - ps s j ≤ ((d * m : ℕ) : ℤ) := by
  have h' : ∀ i : Fin m, |ps s i.succ - ps s i.castSucc| ≤ d := fun i => by rw [ps_step]; exact h i
  have hi : ((i : ℕ) : ℤ) ≤ m := by have := i.isLt; omega
  have hj : ((j : ℕ) : ℤ) ≤ m := by have := j.isLt; omega
  have hi0 : (0 : ℤ) ≤ ((i : ℕ) : ℤ) := by positivity
  have hj0 : (0 : ℤ) ≤ ((j : ℕ) : ℤ) := by positivity
  have hd : (0 : ℤ) ≤ d := by positivity
  push_cast
  rcases le_total i j with hij | hij
  · have h1 := abs_le.mp (walk_le d _ h' i j hij)
    nlinarith [h1.1, mul_le_mul_of_nonneg_left (show ((j : ℕ) : ℤ) - ((i : ℕ) : ℤ) ≤ m by linarith) hd]
  · have h1 := abs_le.mp (walk_le d _ h' j i hij)
    nlinarith [h1.2, mul_le_mul_of_nonneg_left (show ((i : ℕ) : ℤ) - ((j : ℕ) : ℤ) ≤ m by linarith) hd]

/-- step sequences of closed walks (the last step closes the walk) -/
def Qc (d : ℕ) {m : ℕ} (s : Fin m → ℤ) : Prop := (∀ i, |s i| ≤ d) ∧ |∑ i, s i| ≤ d
def Ql (d : ℕ) {m : ℕ} (s : Fin m → ℤ) : Prop := ∀ i, |s i| ≤ d
instance (d m : ℕ) : DecidablePred (Qc d (m := m)) := fun s => by unfold Qc; infer_instance
instance (d m : ℕ) : DecidablePred (Ql d (m := m)) := fun s => by unfold Ql; infer_instance

/-- closed walk: the range is at most `d * ⌊n/2⌋`, `n = m + 1` -/
lemma range_circ {m : ℕ} (d : ℕ) (s : Fin m → ℤ) (h : Qc d s) (i j : Fin (m + 1)) :
    ps s i - ps s j ≤ ((d * ((m + 1) / 2) : ℕ) : ℤ) := by
  have h' : ∀ i : Fin m, |ps s i.succ - ps s i.castSucc| ≤ d :=
    fun i => by rw [ps_step]; exact h.1 i
  have hl : |ps s (Fin.last m) - ps s 0| ≤ d := by rw [ps_last, ps_zero, sub_zero]; exact h.2
  have main : ∀ i j : Fin (m + 1), i ≤ j →
      |ps s j - ps s i| ≤ ((d * ((m + 1) / 2) : ℕ) : ℤ) := by
    intro i j hij
    have hij' : (i : ℕ) ≤ (j : ℕ) := hij
    have hjm : (j : ℕ) ≤ m := by have := j.isLt; omega
    have h1 := walk_le d _ h' i j hij
    have h2 := abs_le.mp (walk_le d _ h' j (Fin.last m) (Fin.le_last j))
    have h3 := abs_le.mp (walk_le d _ h' 0 i (Fin.zero_le i))
    have h4 := abs_le.mp hl
    simp only [Fin.val_last, Fin.val_zero] at h2 h3
    have hd : (0 : ℤ) ≤ d := by positivity
    push_cast [-Nat.cast_ofNat]
    by_cases hc : (j : ℕ) - (i : ℕ) ≤ (m + 1) / 2
    · refine h1.trans (mul_le_mul_of_nonneg_left ?_ hd)
      omega
    · have h5 : (d : ℤ) * (((m : ℤ) - ((j : ℕ) : ℤ)) + 1 + ((i : ℕ) : ℤ)) ≤
          d * (((m + 1) / 2 : ℕ) : ℤ) := mul_le_mul_of_nonneg_left (by omega) hd
      have e : (d : ℤ) * (((m : ℤ) - ((j : ℕ) : ℤ)) + 1 + ((i : ℕ) : ℤ)) =
        d * ((m : ℤ) - ((j : ℕ) : ℤ)) + d + d * (((i : ℕ) : ℤ) - (0 : ℕ)) := by push_cast; ring
      rw [e] at h5
      push_cast at h5 h3 ⊢
      rw [abs_le]; constructor <;> linarith [h2.1, h2.2, h3.1, h3.2, h4.1, h4.2]
  rcases le_total i j with hij | hij
  · have := abs_le.mp (main i j hij); linarith [this.1]
  · have := abs_le.mp (main j i hij); linarith [this.2]

lemma circWords_eq (d b m : ℕ) : circWords d b (m + 1) = W (Qc d) b := by
  unfold circWords W
  refine Finset.filter_congr fun x _ => ?_
  unfold Qc
  rw [sum_stp]
  constructor
  · intro h
    refine ⟨fun i => ?_, ?_⟩
    · have := h i.castSucc i.succ (by
        simp only [Fin.val_succ, Fin.val_castSucc]
        exact (Nat.mod_eq_of_lt (by have := i.isLt; omega)).symm)
      rw [abs_sub_comm] at this; exact this
    · exact h (Fin.last m) 0 (by simp)
  · rintro ⟨h1, h2⟩ i j hij
    by_cases hi : (i : ℕ) < m
    · have ei : i = Fin.castSucc ⟨i, hi⟩ := by apply Fin.ext; simp
      have ej : j = Fin.succ ⟨i, hi⟩ := by
        apply Fin.ext; simp only [Fin.val_succ]
        rw [hij]; exact Nat.mod_eq_of_lt (by omega)
      have := h1 ⟨i, hi⟩
      simp only [stp] at this
      rw [abs_sub_comm, ← ei, ← ej] at this; exact this
    · have hi' : (i : ℕ) = m := by have := i.isLt; omega
      have ei : i = Fin.last m := by apply Fin.ext; simpa using hi'
      have ej : j = 0 := by apply Fin.ext; rw [hij, hi']; simp
      rw [ei, ej]; exact h2

lemma linWords_eq (d b m : ℕ) : linWords d b (m + 1) = W (Ql d) b := by
  unfold linWords W
  refine Finset.filter_congr fun x _ => ?_
  unfold Ql
  constructor
  · intro h i
    have := h i.castSucc i.succ (by simp)
    rw [abs_sub_comm] at this; exact this
  · intro h1 i j hij
    have hi : (i : ℕ) < m := by have := j.isLt; omega
    have ei : i = Fin.castSucc ⟨i, hi⟩ := by apply Fin.ext; simp
    have ej : j = Fin.succ ⟨i, hi⟩ := by apply Fin.ext; simp [hij]
    have := h1 ⟨i, hi⟩
    simp only [stp] at this
    rw [abs_sub_comm, ← ei, ← ej] at this; exact this

lemma P_pow (d m : ℕ) : (P d) ^ m =
    ∑ p ∈ Fintype.piFinset (fun _ : Fin m => range (2 * d + 1)), (X : ℕ[X]) ^ (∑ i, p i) := by
  have h := Finset.prod_univ_sum (fun _ : Fin m => range (2 * d + 1)) (fun _ i => (X : ℕ[X]) ^ i)
  simp only [Finset.prod_const, Finset.card_univ, Fintype.card_fin] at h
  rw [P, h]
  exact Finset.sum_congr rfl fun p _ => Finset.prod_pow_eq_pow_sum _ _ _

/-- coefficient with integer index -/
noncomputable def cz (Q : ℕ[X]) (k : ℤ) : ℕ := if 0 ≤ k then Q.coeff k.toNat else 0

/-- centred coefficients of `P^m` -/
noncomputable def g (d m : ℕ) (k : ℤ) : ℕ := cz ((P d) ^ m) (k + m * d)

lemma g_succ (d m : ℕ) (k : ℤ) :
    g d (m + 1) k = ∑ i ∈ range (2 * d + 1), g d m (k + d - i) := by
  unfold g cz
  rw [pow_succ]
  by_cases hk : 0 ≤ k + ((m + 1 : ℕ) : ℤ) * d
  · rw [if_pos hk]
    conv_lhs => rw [P, Finset.mul_sum, Polynomial.finsetSum_coeff]
    refine Finset.sum_congr rfl fun i _ => ?_
    rw [Polynomial.coeff_mul_X_pow']
    have e : k + d - i + (m : ℤ) * d = k + ((m + 1 : ℕ) : ℤ) * d - i := by push_cast; ring
    rw [e]
    by_cases hi : (i : ℤ) ≤ k + ((m + 1 : ℕ) : ℤ) * d
    · rw [if_pos (by omega), if_pos (by omega)]
      congr 1; omega
    · rw [if_neg (by omega), if_neg (by omega)]
  · rw [if_neg hk]
    symm
    refine Finset.sum_eq_zero fun i _ => ?_
    have e : k + d - i + (m : ℤ) * d = k + ((m + 1 : ℕ) : ℤ) * d - i := by push_cast; ring
    rw [e, if_neg (by omega)]

lemma g_mono (d m : ℕ) : ∀ k l : ℤ, |k| ≤ |l| → g d m l ≤ g d m k := by
  induction m with
  | zero =>
    intro k l h
    by_cases hl : l = 0
    · subst hl
      have : k = 0 := by simpa using h
      rw [this]
    · have : g d 0 l = 0 := by
        unfold g cz
        simp only [pow_zero, Nat.cast_zero, zero_mul, add_zero, Polynomial.coeff_one]
        split_ifs with h1 h2
        · omega
        · rfl
        · rfl
      rw [this]; exact Nat.zero_le _
  | succ m ih =>
    have hsym : ∀ k, g d (m + 1) (-k) = g d (m + 1) k := by
      intro k
      rw [g_succ, g_succ, ← Finset.sum_range_reflect]
      refine Finset.sum_congr rfl fun i hi => ?_
      have hi' : i < 2 * d + 1 := Finset.mem_range.mp hi
      have e : -k + (d : ℤ) - ((2 * d + 1 - 1 - i : ℕ) : ℤ) = -(k + d - i) := by omega
      rw [e]
      exact le_antisymm (ih _ _ (by rw [abs_neg])) (ih _ _ (by rw [abs_neg]))
    have hstep : ∀ k : ℕ, g d (m + 1) ((k + 1 : ℕ) : ℤ) ≤ g d (m + 1) (k : ℤ) := by
      intro k
      rw [g_succ, g_succ, Finset.sum_range_succ', Finset.sum_range_succ]
      refine add_le_add (le_of_eq (Finset.sum_congr rfl fun i _ => ?_)) (ih _ _ ?_)
      · congr 1; push_cast; ring
      · rw [abs_le]
        have : |((k + 1 : ℕ) : ℤ) + (d : ℤ) - ((0 : ℕ) : ℤ)| = k + 1 + d := by
          rw [abs_of_nonneg (by omega)]; push_cast; ring
        rw [this]; constructor <;> push_cast <;> linarith
    have hanti : Antitone fun k : ℕ => g d (m + 1) (k : ℤ) := antitone_nat_of_succ_le hstep
    have habs : ∀ k : ℤ, g d (m + 1) k = g d (m + 1) ((k.natAbs : ℕ) : ℤ) := by
      intro k
      rcases Int.natAbs_eq k with h | h
      · rw [← h]
      · conv_lhs => rw [h]
        exact hsym _
    intro k l h
    rw [habs k, habs l]
    have h' : k.natAbs ≤ l.natAbs := by
      rw [Int.abs_eq_natAbs, Int.abs_eq_natAbs] at h; exact_mod_cast h
    exact hanti h'

/-- the central coefficient is the largest one -/
lemma central_greatest (d n : ℕ) :
    IsGreatest (Set.range fun k => ((P d) ^ n).coeff k) (((P d) ^ n).coeff (n * d)) := by
  refine ⟨⟨n * d, rfl⟩, ?_⟩
  rintro _ ⟨k, rfl⟩
  have h := g_mono d n 0 ((k : ℤ) - n * d) (by simp)
  unfold g cz at h
  rw [if_pos (by linarith [Int.natCast_nonneg k]), if_pos (by positivity)] at h
  have e1 : ((k : ℤ) - n * d + n * d).toNat = k := by
    rw [sub_add_cancel]; simp
  have e2 : ((0 : ℤ) + n * d).toNat = n * d := by
    rw [zero_add, ← Nat.cast_mul]; exact Int.toNat_natCast _
  rw [e1, e2] at h
  exact h

lemma dec_enc (d : ℕ) {m : ℕ} (s : Fin m → ℤ) (h : ∀ i, |s i| ≤ d) :
    dec d (fun i => (s i + d).toNat) = s := by
  funext i
  have := abs_le.mp (h i)
  simp only [dec]; omega

lemma enc_mem (d : ℕ) {m : ℕ} (Q : (Fin m → ℤ) → Prop) [DecidablePred Q] (s : Fin m → ℤ)
    (h : ∀ i, |s i| ≤ d) (hs : Q s) : (fun i => (s i + d).toNat) ∈ T d Q := by
  simp only [T, mem_filter, Fintype.mem_piFinset, mem_range]
  refine ⟨fun i => ?_, ?_⟩
  · have := abs_le.mp (h i); omega
  · rw [dec_enc d s h]; exact hs

/-- If every step sequence in `Q` has range `≤ R` and `R` is attained, then the count of words
grows by exactly `card (T d Q)` from `b` to `b + 1` digits if and only if `R ≤ b`. -/
lemma rec_iff (d : ℕ) {m : ℕ} (Q : (Fin m → ℤ) → Prop) [DecidablePred Q]
    (hQ : ∀ s, Q s → ∀ i, |s i| ≤ d) (R : ℕ) (hR : ∀ s, Q s → ∀ i j, ps s i - ps s j ≤ R)
    (y : Fin (m + 1) → ℤ) (hy : Q (stp y)) (i j : Fin (m + 1)) (hij : y i - y j = R) (b : ℕ) :
    (W Q (b + 1)).card = (W Q b).card + (T d Q).card ↔ R ≤ b := by
  rw [card_W_succ, card_min_zero d Q hQ b]
  constructor
  · intro h
    have h1 := (Finset.card_filter_eq_iff.mp (Nat.add_left_cancel h)) _
      (enc_mem d Q (stp y) (hQ _ hy) hy) i j
    rw [dec_enc d _ (hQ _ hy), ps_stp, ps_stp] at h1
    omega
  · intro h
    rw [Finset.filter_true_of_mem]
    intro p hp i j
    have := hR _ (mem_filter.mp hp).2 i j
    omega

lemma coeff_closed (d m : ℕ) :
    ((P d) ^ (m + 1)).coeff ((m + 1) * d) = (T d (Qc d (m := m))).card := by
  rw [pow_succ, P_pow]
  conv_lhs => rw [P, Finset.sum_mul_sum, Polynomial.finsetSum_coeff]
  simp only [Polynomial.finsetSum_coeff, ← pow_add, Polynomial.coeff_X_pow]
  unfold T
  rw [Finset.card_filter]
  refine Finset.sum_congr rfl fun p hp => ?_
  have hp' : ∀ i, p i < 2 * d + 1 := by simpa [Fintype.mem_piFinset] using hp
  have h1 : ∀ i, |dec d p i| ≤ d := fun i => by
    have := hp' i
    simp only [dec]; rw [abs_le]; constructor <;> omega
  have h2 : ∑ i, dec d p i = ((∑ i, p i : ℕ) : ℤ) - ((m * d : ℕ) : ℤ) := by
    simp [dec, Finset.sum_sub_distrib]
  have e : (m + 1) * d = m * d + d := by ring
  rw [e]
  have hiff : Qc d (dec d p) ↔ |((∑ i, p i : ℕ) : ℤ) - ((m * d : ℕ) : ℤ)| ≤ d := by
    unfold Qc; rw [h2]; exact ⟨fun h => h.2, fun h => ⟨h1, h⟩⟩
  by_cases h : |((∑ i, p i : ℕ) : ℤ) - ((m * d : ℕ) : ℤ)| ≤ d
  · rw [if_pos (hiff.mpr h)]
    clear hiff h2
    generalize m * d = M at h ⊢
    generalize ∑ i, p i = S at h ⊢
    have h3 := abs_le.mp h
    rw [Finset.sum_eq_single (M + d - S)]
    · rw [if_pos (by omega)]
    · intro i _ hi; rw [if_neg (by omega)]
    · intro h5; exact absurd (mem_range.mpr (by omega)) h5
  · rw [if_neg (fun h' => h (hiff.mp h'))]
    clear hiff h2
    generalize m * d = M at h ⊢
    generalize ∑ i, p i = S at h ⊢
    refine Finset.sum_eq_zero fun i hi => ?_
    have hi' := mem_range.mp hi
    rw [if_neg]
    intro h5
    apply h; rw [abs_le]; constructor <;> omega

lemma card_T_lin (d m : ℕ) : (T d (Ql d (m := m))).card = (2 * d + 1) ^ m := by
  unfold T
  rw [Finset.filter_true_of_mem, Fintype.card_piFinset]
  · simp
  · intro p hp i
    have hp' : p i < 2 * d + 1 := by
      have := Fintype.mem_piFinset.mp hp i; simpa using this
    simp only [dec]; rw [abs_le]; constructor <;> omega

/-- **Circular words, exact range of validity.** -/
theorem circular_recursion (d b n F : ℕ) (hn : 1 ≤ n) (hb : 1 ≤ b)
    (hF : IsGreatest
      (Set.range fun k => ((∑ i ∈ range (2 * d + 1), (X : ℕ[X]) ^ i) ^ n).coeff k) F) :
    (circWords d b n).card = (circWords d (b - 1) n).card + F ↔ d * (n / 2) + 1 ≤ b := by
  obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 := ⟨n - 1, by omega⟩
  obtain ⟨c, rfl⟩ : ∃ c, b = c + 1 := ⟨b - 1, by omega⟩
  have hF' : F = (T d (Qc d (m := m))).card := by
    rw [← coeff_closed]; exact hF.unique (central_greatest d (m + 1))
  rw [Nat.add_sub_cancel, circWords_eq, circWords_eq, hF', Nat.add_le_add_iff_right]
  let y : Fin (m + 1) → ℤ := fun i => (d : ℤ) * ((min (i : ℕ) (m + 1 - (i : ℕ)) : ℕ) : ℤ)
  have hd : (0 : ℤ) ≤ d := by positivity
  have step : ∀ a b : ℕ, |(a : ℤ) - b| ≤ 1 → |(d : ℤ) * a - d * b| ≤ d := by
    intro a b h
    rw [← mul_sub, abs_mul, abs_of_nonneg hd]
    calc (d : ℤ) * |(a : ℤ) - b| ≤ d * 1 := mul_le_mul_of_nonneg_left h hd
      _ = d := mul_one _
  refine rec_iff d (Qc d) (fun s hs => hs.1) (d * ((m + 1) / 2)) (fun s hs => range_circ d s hs)
    y ⟨fun i => ?_, ?_⟩ ⟨(m + 1) / 2, by omega⟩ 0 ?_ c
  · simp only [stp, y, Fin.val_succ, Fin.val_castSucc]
    apply step
    have := i.isLt
    rw [abs_le]; constructor <;> omega
  · rw [sum_stp]
    simp only [y, Fin.val_last, Fin.val_zero]
    apply step
    rw [abs_le]; constructor <;> omega
  · simp only [y, Fin.val_zero]
    have h1 : min ((m + 1) / 2) (m + 1 - (m + 1) / 2) = (m + 1) / 2 := by omega
    have h2 : min 0 (m + 1 - 0) = 0 := by omega
    rw [h1, h2]; push_cast; ring

/-- **Linear words, exact range of validity.** -/
theorem linear_recursion (d b n : ℕ) (hn : 1 ≤ n) (hb : 1 ≤ b) :
    (linWords d b n).card = (linWords d (b - 1) n).card + (2 * d + 1) ^ (n - 1) ↔
      d * (n - 1) + 1 ≤ b := by
  obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 := ⟨n - 1, by omega⟩
  obtain ⟨c, rfl⟩ : ∃ c, b = c + 1 := ⟨b - 1, by omega⟩
  rw [Nat.add_sub_cancel, Nat.add_sub_cancel, linWords_eq, linWords_eq, ← card_T_lin,
    Nat.add_le_add_iff_right]
  refine rec_iff d (Ql d) (fun s hs => hs) (d * m) (fun s hs => range_lin d s hs)
    (fun i => (d : ℤ) * ((i : ℕ) : ℤ)) (fun i => ?_) (Fin.last m) 0 ?_ c
  · simp only [stp, Fin.val_succ, Fin.val_castSucc]
    have : (d : ℤ) * ((((i : ℕ) + 1 : ℕ)) : ℤ) - d * ((i : ℕ) : ℤ) = d := by push_cast; ring
    rw [this, abs_of_nonneg (by positivity)]
  · simp

/-- **Linear words, the edge case** `base = d (n - 1)`. -/
theorem linear_recursion_edge (d n : ℕ) (hd : 1 ≤ d) (hn : 2 ≤ n) :
    (linWords d (d * (n - 1)) n).card + 2 =
      (linWords d (d * (n - 1) - 1) n).card + (2 * d + 1) ^ (n - 1) := by
  obtain ⟨m, rfl⟩ : ∃ m, n = m + 1 := ⟨n - 1, by omega⟩
  have hm : 1 ≤ m := by omega
  obtain ⟨c, hc⟩ : ∃ c, d * m = c + 1 := ⟨d * m - 1, by
    have : 1 ≤ d * m := Nat.mul_pos hd hm
    omega⟩
  have hcz : (d : ℤ) * m = c + 1 := by exact_mod_cast hc
  rw [Nat.add_sub_cancel, hc, Nat.add_sub_cancel, linWords_eq, linWords_eq, card_W_succ,
    card_min_zero d (Ql d) (fun s hs => hs) c, ← card_T_lin,
    ← Finset.card_filter_add_card_filter_not (s := T d (Ql d (m := m)))
      (fun p => ∀ i j, ps (dec d p) i - ps (dec d p) j ≤ c)]
  have hset : (T d (Ql d (m := m))).filter
      (fun p => ¬ ∀ i j, ps (dec d p) i - ps (dec d p) j ≤ c) =
      {(fun _ => 2 * d), (fun _ => 0)} := by
    ext p
    rw [mem_filter, mem_insert, mem_singleton]
    constructor
    · rintro ⟨hp, hn⟩
      have hQ : ∀ i, |dec d p i| ≤ d := (mem_filter.mp hp).2
      have h' : ∀ i : Fin m, |ps (dec d p) i.succ - ps (dec d p) i.castSucc| ≤ d :=
        fun i => by rw [ps_step]; exact hQ i
      push Not at hn
      obtain ⟨i, j, hij⟩ := hn
      have hdz : (1 : ℤ) ≤ d := by exact_mod_cast hd
      have hi := i.isLt
      have hj := j.isLt
      have ends : ∀ i j : Fin (m + 1), i ≤ j →
          (c : ℤ) < |ps (dec d p) j - ps (dec d p) i| → j = Fin.last m ∧ i = 0 := by
        intro i j hle hlt
        have hi := i.isLt
        have hj := j.isLt
        have hle' : (i : ℕ) ≤ (j : ℕ) := hle
        have h1 := walk_le d _ h' i j hle
        by_contra hne
        have h2 : ((j : ℕ) : ℤ) - ((i : ℕ) : ℤ) ≤ (m : ℤ) - 1 := by
          by_contra h3
          apply hne
          constructor
          · apply Fin.ext; rw [Fin.val_last]; omega
          · apply Fin.ext; rw [Fin.val_zero]; omega
        nlinarith [mul_le_mul_of_nonneg_left h2 (show (0 : ℤ) ≤ d by linarith)]
      have hsum := ps_last (dec d p)
      rcases le_total i j with hle | hle
      · right
        have h1 := ends i j hle (by rw [abs_sub_comm]; exact lt_of_lt_of_le hij (le_abs_self _))
        rw [h1.1, h1.2, ps_zero, hsum] at hij
        have h2 : ∑ i : Fin m, (-(d : ℤ)) = ∑ i, dec d p i := by
          apply le_antisymm
          · exact Finset.sum_le_sum fun i _ => (abs_le.mp (hQ i)).1
          · simp only [Finset.sum_const, Finset.card_univ, Fintype.card_fin, nsmul_eq_mul]
            nlinarith
        have h3 := (Finset.sum_eq_sum_iff_of_le
          (fun i _ => (abs_le.mp (hQ i)).1)).mp h2
        funext i
        have := h3 i (mem_univ i)
        simp only [dec] at this; omega
      · left
        have h1 := ends j i hle (lt_of_lt_of_le hij (le_abs_self _))
        rw [h1.1, h1.2, ps_zero, hsum] at hij
        have h2 : ∑ i, dec d p i = ∑ i : Fin m, (d : ℤ) := by
          apply le_antisymm
          · exact Finset.sum_le_sum fun i _ => (abs_le.mp (hQ i)).2
          · simp only [Finset.sum_const, Finset.card_univ, Fintype.card_fin, nsmul_eq_mul]
            nlinarith
        have h3 := (Finset.sum_eq_sum_iff_of_le
          (fun i _ => (abs_le.mp (hQ i)).2)).mp h2
        funext i
        have := h3 i (mem_univ i)
        simp only [dec] at this; omega
    · rintro (rfl | rfl)
      · refine ⟨?_, ?_⟩
        · simp only [T, mem_filter, Fintype.mem_piFinset, mem_range]
          refine ⟨fun i => by omega, fun i => ?_⟩
          simp only [dec]; rw [abs_le]; constructor <;> push_cast <;> linarith
        · intro h
          have := h (Fin.last m) 0
          rw [ps_last, ps_zero] at this
          simp only [dec, Finset.sum_const, Finset.card_univ, Fintype.card_fin,
            nsmul_eq_mul] at this
          push_cast at this; nlinarith
      · refine ⟨?_, ?_⟩
        · simp only [T, mem_filter, Fintype.mem_piFinset, mem_range]
          refine ⟨fun i => by omega, fun i => ?_⟩
          simp only [dec]; rw [abs_le]; constructor <;> push_cast <;> linarith
        · intro h
          have := h 0 (Fin.last m)
          rw [ps_last, ps_zero] at this
          simp only [dec, Finset.sum_const, Finset.card_univ, Fintype.card_fin,
            nsmul_eq_mul] at this
          push_cast at this; nlinarith
  rw [hset, Finset.card_pair]
  · ring
  · intro h
    have h0 : 2 * d = 0 := congrFun h ⟨0, hm⟩
    omega

end DigitWalks

#print axioms DigitWalks.circular_recursion
#print axioms DigitWalks.linear_recursion
#print axioms DigitWalks.linear_recursion_edge
