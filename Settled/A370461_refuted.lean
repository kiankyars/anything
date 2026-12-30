/-
OEIS A370461: Minimum diameter of a Cayley digraph on the cyclic group Z_n with two generators.
Conjecture (Miquel A. Fiol, Mar 18 2024), verbatim from the entry:
  "Empirical: For n<>3, the value of a(n) is either floor(sqrt(3n))-1 or floor(sqrt(3n)) (A202304)."
Result: DISPROVED
Counterexample: n = 463. Here floor(sqrt(3*463)) = floor(sqrt(1389)) = 37, but for every choice of two generators some
element of Z_463 needs at least 38 steps (in fact a(463) = 38). This is the smallest counterexample (search by program over
all n <= 463); the next ones are 502, 677, 853, 856, 873, 963, 1073, ...; at n = 3316 the value is even floor(sqrt(3n)) + 2.
Idea of the check: 463 is prime, so one may scale the generators to (1, c); for each of the 463 values of c the kernel checks
that a listed element x is not of the form i + j*c with i + j <= 37.
-/
import Mathlib

namespace A370461

/-- Every element of `Z_n` is reached from `0` in at most `k` steps, where each step adds the generator `g` or `h`.
Since a Cayley digraph looks the same from every vertex, this says that its diameter is at most `k`. -/
def Reach (n : ℕ) (g h : ZMod n) (k : ℕ) : Prop :=
  ∀ x : ZMod n, ∃ i j : ℕ, i + j ≤ k ∧ x = i * g + j * h

/-- `a n` is the minimum diameter over all pairs of generators. -/
noncomputable def a (n : ℕ) : ℕ := sInf {k | ∃ g h : ZMod n, Reach n g h k}

/-- the same definition as a program (only used for the comparison with the data) -/
def reachB (n g h k : ℕ) : Bool :=
  (List.range n).all fun x => (List.range (k + 1)).any fun i => (List.range (k + 1 - i)).any fun j =>
    (i * g + j * h) % n == x
def aB (n : ℕ) : ℕ :=
  ((List.range (n + 1)).find? fun k => (List.range n).any fun g => (List.range n).any fun h => reachB n g h k).getD 0

-- agreement with the OEIS data, n = 1, ..., 14
#guard ((List.range 14).map fun n => aB (n + 1)) = [0,1,1,2,2,3,3,3,4,4,4,5,5,5]

/-- For each `c < 463` a pair `(c, x)` such that `x` is not of the form `i + j * c` modulo 463 with `i + j ≤ 37`. -/
def wit : List (ℕ × ℕ) :=
  [(0,38),(1,38),(2,75),(3,110),(4,143),(5,174),(6,203),(7,230),(8,255),(9,278),(10,299),(11,318),(12,335),
   (13,350),(14,363),(15,374),(16,383),(17,390),(18,395),(19,398),(20,399),(21,398),(22,395),(23,390),(24,383),
   (25,374),(26,363),(27,454),(28,335),(29,318),(30,329),(31,278),(32,319),(33,294),(34,203),(35,446),(36,143),
   (37,331),(38,334),(39,38),(40,399),(41,438),(42,38),(43,38),(44,349),(45,346),(46,128),(47,38),(48,287),
   (49,391),(50,386),(51,38),(52,38),(53,105),(54,423),(55,416),(56,432),(57,206),(58,38),(59,42),(60,410),
   (61,415),(62,185),(63,352),(64,353),(65,170),(66,38),(67,38),(68,62),(69,404),(70,403),(71,135),(72,38),
   (73,264),(74,257),(75,260),(76,38),(77,38),(78,38),(79,63),(80,319),(81,392),(82,327),(83,318),(84,73),(85,38),
   (86,396),(87,58),(88,305),(89,390),(90,127),(91,38),(92,38),(93,38),(94,52),(95,80),(96,276),(97,281),(98,276),
   (99,92),(100,70),(101,386),(102,383),(103,38),(104,42),(105,266),(106,267),(107,66),(108,42),(109,53),(110,40),
   (111,386),(112,260),(113,45),(114,38),(115,38),(116,38),(117,47),(118,78),(119,101),(120,116),(121,346),
   (122,243),(123,238),(124,96),(125,360),(126,75),(127,38),(128,353),(129,234),(130,227),(131,225),(132,38),
   (133,38),(134,58),(135,74),(136,76),(137,64),(138,208),(139,38),(140,41),(141,60),(142,61),(143,38),(144,338),
   (145,58),(146,333),(147,205),(148,200),(149,201),(150,43),(151,38),(152,38),(153,38),(154,38),(155,38),(156,62),
   (157,93),(158,118),(159,137),(160,150),(161,157),(162,158),(163,153),(164,142),(165,154),(166,102),(167,318),
   (168,114),(169,38),(170,140),(171,320),(172,317),(173,39),(174,38),(175,50),(176,297),(177,298),(178,65),
   (179,38),(180,124),(181,115),(182,299),(183,41),(184,38),(185,38),(186,38),(187,62),(188,83),(189,94),(190,95),
   (191,86),(192,293),(193,38),(194,41),(195,95),(196,88),(197,95),(198,38),(199,38),(200,54),(201,71),(202,74),
   (203,63),(204,77),(205,77),(206,38),(207,46),(208,267),(209,266),(210,67),(211,38),(212,50),(213,55),(214,38),
   (215,46),(216,55),(217,38),(218,52),(219,42),(220,57),(221,51),(222,49),(223,51),(224,40),(225,38),(226,38),
   (227,38),(228,38),(229,38),(230,38),(231,38),(232,38),(233,56),(234,89),(235,118),(236,143),(237,164),(238,181),
   (239,194),(240,203),(241,208),(242,209),(243,206),(244,199),(245,213),(246,173),(247,154),(248,163),(249,170),
   (250,73),(251,232),(252,233),(253,38),(254,134),(255,234),(256,233),(257,38),(258,38),(259,211),(260,219),
   (261,209),(262,224),(263,228),(264,38),(265,38),(266,53),(267,137),(268,143),(269,135),(270,69),(271,38),
   (272,207),(273,200),(274,215),(275,217),(276,41),(277,38),(278,38),(279,45),(280,74),(281,93),(282,201),
   (283,101),(284,91),(285,69),(286,40),(287,202),(288,203),(289,38),(290,38),(291,58),(292,183),(293,180),
   (294,190),(295,38),(296,50),(297,182),(298,64),(299,181),(300,57),(301,45),(302,39),(303,39),(304,45),(305,43),
   (306,38),(307,38),(308,38),(309,38),(310,50),(311,82),(312,108),(313,128),(314,142),(315,150),(316,152),
   (317,148),(318,167),(319,122),(320,162),(321,72),(322,155),(323,158),(324,38),(325,38),(326,154),(327,109),
   (328,96),(329,97),(330,38),(331,38),(332,48),(333,135),(334,143),(335,137),(336,147),(337,38),(338,47),
   (339,140),(340,63),(341,139),(342,135),(343,154),(344,39),(345,40),(346,38),(347,38),(348,38),(349,62),(350,87),
   (351,104),(352,113),(353,114),(354,130),(355,92),(356,100),(357,38),(358,127),(359,129),(360,38),(361,38),
   (362,109),(363,114),(364,64),(365,111),(366,126),(367,122),(368,117),(369,38),(370,38),(371,38),(372,59),
   (373,86),(374,103),(375,110),(376,107),(377,94),(378,104),(379,38),(380,44),(381,99),(382,91),(383,108),
   (384,101),(385,38),(386,38),(387,44),(388,73),(389,90),(390,95),(391,90),(392,69),(393,81),(394,97),(395,96),
   (396,41),(397,38),(398,43),(399,70),(400,83),(401,82),(402,67),(403,85),(404,81),(405,38),(406,38),(407,59),
   (408,68),(409,61),(410,77),(411,77),(412,38),(413,50),(414,64),(415,60),(416,69),(417,38),(418,47),(419,64),
   (420,63),(421,38),(422,41),(423,62),(424,61),(425,38),(426,52),(427,58),(428,38),(429,54),(430,59),(431,40),
   (432,53),(433,38),(434,51),(435,38),(436,53),(437,46),(438,59),(439,51),(440,45),(441,41),(442,39),(443,39),
   (444,41),(445,45),(446,51),(447,42),(448,38),(449,38),(450,39),(451,38),(452,38),(453,38),(454,38),(455,38),
   (456,38),(457,38),(458,38),(459,38),(460,38),(461,38),(462,38)]

lemma wit_fst : wit.map Prod.fst = List.range 463 := by decide +kernel

-- note 17594 = 38 * 463
lemma wit_ok : (wit.all fun p => (List.range 38).all fun j =>
    decide (37 < j + (p.2 + 17594 - j * p.1) % 463)) = true := by decide +kernel

lemma no_one (c : ZMod 463) : ¬ Reach 463 1 c 37 := by
  intro h
  have hmem : c.val ∈ wit.map Prod.fst := by rw [wit_fst]; exact List.mem_range.2 (ZMod.val_lt c)
  obtain ⟨p, hp, hpc⟩ := List.mem_map.1 hmem
  have h2 := List.all_eq_true.1 wit_ok p hp
  obtain ⟨x, hx⟩ : ∃ x, x = p.2 := ⟨_, rfl⟩
  obtain ⟨i, j, hij, hxe⟩ := h (x : ZMod 463)
  have h3 := List.all_eq_true.1 h2 j (List.mem_range.2 (by omega))
  have h4 : 37 < j + (x + 17594 - j * c.val) % 463 := by
    have h4' := of_decide_eq_true h3
    rw [hpc, ← hx] at h4'
    exact h4'
  have h5 : (x + 17594 - j * c.val) % 463 = i := by
    have hc := ZMod.val_lt c
    have hle : j * c.val ≤ x + 17594 := by
      have : j * c.val ≤ 37 * 463 := Nat.mul_le_mul (by omega) hc.le
      omega
    have h6 : ((x + 17594 - j * c.val : ℕ) : ZMod 463) = ((i : ℕ) : ZMod 463) := by
      rw [Nat.cast_sub hle]
      have h0 : ((17594 : ℕ) : ZMod 463) = 0 := (ZMod.natCast_eq_zero_iff _ _).2 (by norm_num)
      rw [Nat.cast_add, h0, Nat.cast_mul, ZMod.natCast_zmod_val, hxe]
      ring
    have h7 := (ZMod.natCast_eq_natCast_iff' _ _ _).1 h6
    rw [h7]
    exact Nat.mod_eq_of_lt (by omega)
  omega

lemma no_pair (g h : ZMod 463) : ¬ Reach 463 g h 37 := by
  haveI : Fact (Nat.Prime 463) := ⟨by norm_num⟩
  have main : ∀ g h : ZMod 463, g ≠ 0 → ¬ Reach 463 g h 37 := by
    intro g h hg hr
    apply no_one (g⁻¹ * h)
    intro x
    obtain ⟨i, j, hij, hx⟩ := hr (g * x)
    have e : g⁻¹ * g = 1 := inv_mul_cancel₀ hg
    refine ⟨i, j, hij, ?_⟩
    calc x = g⁻¹ * (g * x) := by rw [← mul_assoc, e, one_mul]
      _ = g⁻¹ * (i * g + j * h) := by rw [hx]
      _ = i * 1 + j * (g⁻¹ * h) := by linear_combination (i : ZMod 463) * e
  by_cases hg : g = 0
  · by_cases hh : h = 0
    · intro hr
      obtain ⟨i, j, _, hx⟩ := hr 1
      subst hg; subst hh
      simp at hx
    · intro hr
      apply main h g hh
      intro x
      obtain ⟨i, j, hij, hx⟩ := hr x
      exact ⟨j, i, by omega, by rw [hx]; ring⟩
  · exact main g h hg

theorem a_463 : 37 < a 463 := by
  by_contra hcon
  have hne : {k | ∃ g h : ZMod 463, Reach 463 g h k}.Nonempty :=
    ⟨463, 1, 0, fun x => ⟨x.val, 0, by have := ZMod.val_lt x; omega, by simp⟩⟩
  obtain ⟨g, h, hr⟩ := Nat.sInf_mem hne
  apply no_pair g h
  intro x
  obtain ⟨i, j, hij, hx⟩ := hr x
  exact ⟨i, j, by unfold a at hcon; omega, hx⟩

/-- The empirical statement is false (at n = 463). -/
theorem conjecture_false :
    ¬ ∀ n : ℕ, 1 ≤ n → n ≠ 3 → a n = Nat.sqrt (3 * n) - 1 ∨ a n = Nat.sqrt (3 * n) := by
  intro H
  have h1 := H 463 (by norm_num) (by norm_num)
  have h2 : Nat.sqrt (3 * 463) ≤ 37 := by
    have l1 := Nat.sqrt_le (3 * 463)
    by_contra h
    push Not at h
    nlinarith
  have h3 := a_463
  rcases h1 with h | h <;> omega

end A370461

#print axioms A370461.conjecture_false
