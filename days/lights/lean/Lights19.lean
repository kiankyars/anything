/-
Lights Out on the 19 x 19 board: two facts, proved here and checked by Lean.

The game. Pressing a lamp flips it and its neighbours above, below, left and right.
A solvable puzzle is a pattern of lit lamps that some set of presses switches off.
Pressing a set of cells twice changes nothing, so the solvable puzzles are exactly the effects
of the sets of presses, and a set solves a puzzle when its effect is that puzzle.
(The order of the presses does not matter, and nobody needs to press a cell twice.)

What is proved (the exact statements are at the end of the file):
  Theorem 1.  Every solvable puzzle can be solved with at most 174 presses.
  Corollary.  No puzzle needs 197 presses. (OEIS A353071 lists 197 for this board.)
  Theorem 2.  Some puzzle needs exactly 164 presses.
  Together:   the number a(19) of that sequence exists and lies between 164 and 174.
Not proved: which of the numbers 164 to 174 it is.

To check the statements you only need the definitions `Board`, `Board.at`, `effect`, `cells`,
`count` just below and `IsAnswer` at the end. All the rest is proof.

How Theorem 1 works. A quiet pattern is a set of presses that changes no lamp. We have 16 quiet
patterns K1..K16 and 16 groups of cells G1..G16. The groups cover all cells but the centre.
Ki contains all of Gi and nothing of the groups before Gi. Take any solution and go through the
groups in order: if more than half of Gi is pressed, add Ki. This flips all of Gi and does not
touch the groups before it. In the end at most half of each group is pressed, rounded down,
and perhaps the centre: 174 in all.

How Theorem 2 works. Two solutions of a puzzle differ by a quiet pattern. The first row of a quiet
pattern decides all the other rows (light chasing), and this shows that every quiet pattern is a
sum of 16 patterns. So the puzzle has at most 2^16 = 65536 solutions, and Lean counts the presses
of every one of them.

How to run it: `lean Lights19.lean` with the Lean version named in the file `lean-toolchain`
(core Lean only, no Mathlib). It takes about a minute on one core and 1.5 GB of memory. No error
message means that every proof was accepted. The five lines of output name the axioms used:
only Lean's three standard ones (propext, Classical.choice, Quot.sound). There is no `sorry` and
no `native_decide`, so all computations are done by Lean's kernel.

The numbers in the data part come from ../data.json, through make_lean.py. They need no trust:
every property of them that the proof uses is checked here.
-/

namespace LightsOut

/-- A set of cells of the 19 x 19 board (row, column): `true` means "in the set".
Used both for a set of presses and for a set of lamps. -/
def Board := Fin 19 → Fin 19 → Bool

/-- Is the place in row `r`, column `c` in the set? Places off the board never are. -/
def Board.at (p : Board) (r c : Int) : Bool :=
  if h : (0 ≤ r ∧ r < 19) ∧ (0 ≤ c ∧ c < 19) then
    p ⟨r.toNat, by omega⟩ ⟨c.toNat, by omega⟩
  else false

/-- The lamps that change when every cell of `p` is pressed once.
A lamp flips once for a press on itself, above it, below it, left of it and right of it. -/
def effect (p : Board) : Board := fun r c =>
  let i : Int := r.val
  let j : Int := c.val
  p.at i j ^^ p.at (i - 1) j ^^ p.at (i + 1) j ^^ p.at i (j - 1) ^^ p.at i (j + 1)

/-- All 361 cells, row by row. -/
def cells : List (Fin 19 × Fin 19) :=
  (List.finRange 19).flatMap fun r => (List.finRange 19).map fun c => (r, c)

/-- The number of cells in the set. -/
def count (p : Board) : Nat := cells.countP fun x => p x.1 x.2

/-! ## Small checks of the definitions -/

/-- The list `cells` has every cell exactly once: the numbers 19 r + c run through 0, 1, ..., 360. -/
example : cells.map (fun x => 19 * x.1.val + x.2.val) = List.range 361 := by decide +kernel

/-- The lamps that change after one press in a corner, on an edge, and in the inner part. -/
example : cells.filter (fun x => effect (fun r c => r == 0 && c == 0) x.1 x.2) =
    [(0, 0), (0, 1), (1, 0)] := by decide +kernel
example : cells.filter (fun x => effect (fun r c => r == 18 && c == 6) x.1 x.2) =
    [(17, 6), (18, 5), (18, 6), (18, 7)] := by decide +kernel
example : cells.filter (fun x => effect (fun r c => r == 5 && c == 7) x.1 x.2) =
    [(4, 7), (5, 6), (5, 7), (5, 8), (6, 7)] := by decide +kernel

-- BEGIN DATA
/-! ## The data, written by make_lean.py from data.json

A set of cells is written as a number: cell (r, c) is bit 19 r + c. -/

/-- The chain for Theorem 1: (quiet pattern, group), in the order in which they are treated. -/
def chain : List (Nat × Nat) := [
  (0x88003b80000800ed800828003b802a880db580aaa80383820208eeed80802b83bbaaa283583622020380382002, 0x8000000000000000000000000000000000000000000000000000000000000000),
  (0x1141536c6b4554501b77115577077414101adad41006ac6a84114b76c714401b071840547006b40047000740004, 0x40000),
  (0x22020ee0e20222db6d6808a8ee000882a000d622288eeee20028dbb6082080e0e00aa800d600088000e0000800, 0x800000000000000000000000000000),
  (0x54145ac6dd1551ddb0155445dc1d841416b6b100416ac6a94410c6dda011471c1b15010ac01d10015c00190001, 0x40000000000000000000000000000000000000000000000000000000000),
  (0x22200eee020020dbb628208ee0e22aa8d6d60aa8800ee028280db600a08000e002a800d600088000e00008000, 0x220000000000000000000000000008000000000000000000000000000000),
  (0x8000b800388008d8036280a3b83ba888a35b582a2a000000a8a835b58a222bb83b8a028d8036200238003a0002, 0x400000000000000),
  (0x55501aab050051dab644515ab1b54004c6c71005401ab044440db701114001b0040400c700154001b00014000, 0x2000000000000000000000000000000000000000000000000000000000000000000000000),
  (0x189050bf1b519559b2c687905fa407f98100587ffe95feff207589ef755912cf4a17ab2c58340624704f0506407, 0x800000000000000000000000000000000000000000000000000),
  (0x10d41f22c55d95c58580ffdf39e7d1240f985d980936e28eaafe46c587ae701fa31b5f54f746a13047a40723004, 0x2000000000000000),
  (0x106fa310e65695a65d1e63630bf6eab185fe920559f65294eeb929d8ac6a50f619918d8c926c19c6729c853a607, 0x20000000000000000000080000200000000000000000000000000000000000000000000000000000000),
  (0xa5f5379cb2faa510256ce5362b2d5e88e1371f027634285cc440357d7bb620f5dbc248af28d9d4822e5b83ea20, 0x4000001000000400000000000000000000000000),
  (0x1aa9c455d5f035945fd81926d58066ec895e7a62045598334498cb9c683f32a5a87f795cd048befac6cf673d284, 0x4000000000000001020040000000000088020040000000000808008000000000802000000),
  (0x15328ab9db861a0bc30f2cfa9362633118d4fd0e2b51feff672294a5226b34838c7106877f2893c7a649c5b0cb1, 0x9000020200000000000000200080a0002200044000000000004a00000420000200088000060000a0400),
  (0x4fafdee4f4b5528b3829cfc5fa157959a1009395594aaaa500339aa308565df0b57c69c09301ce3714e451d307, 0x100044420000000000000100401000100000018000000000010000002114000200800000000000040500107),
  (0x17f6e67c0ba898b44c9f7c1f7677b5c41c4c1b89545adab6e50178dabe34566bb0c5f07d33d43e73397aca1f8b8, 0x1c26254018018a0481d08026456b044184c1281145a4004c40170108a304421b0c48021339024713860ca05838),
  (0x1e3d8dab0a3de55db782f7fd9aa1078986014d3e4825babb3b728cef348512ca0b11775c4c651b8ec11b101a2c0, 0x1e3d8dab0a3de55db782f7fd9aa1078986014d3e4825babb3b728cef348512ca0b11775c4c651b8ec11b101a2c0)]

/-- The centre, the only cell in no group. -/
def centre : Nat := 2 ^ 180

/-- The hard puzzle for Theorem 2 is the effect of these 164 presses. -/
def hardPresses : Nat :=
  0xd56abc830b255f00afa0700dc1872041472efb874981b4f81f655028439cae1867a7e701dc168fa21a7480f789

/-- A basis of the quiet patterns. Each comes with a column of the first row that is pressed
in this pattern and in no other of the list. -/
def basis : List (Nat × Fin 19) := [
  (0x54145ac6dd1551ddb0155445dc1d841416b6b100416ac6a94410c6dda011471c1b15010ac01d10015c00190001, 0),
  (0x8000b800388008d8036280a3b83ba888a35b582a2a000000a8a835b58a222bb83b8a028d8036200238003a0002, 1),
  (0x1141536c6b4554501b77115577077414101adad41006ac6a84114b76c714401b071840547006b40047000740004, 2),
  (0x22200eee020020dbb60820a0e0ee0aaa20d6d608aa80ee000a0a00db60082800e0000aa000d600088000e00008, 3),
  (0x141452c6db15515db00654446c1dc5140506b6b54002b6da85005b6b7115045b1c184155701ad40113001c40010, 4),
  (0x88003b800800036e00a0803b8008aa035b60aaa838380820236eeea0083bb838a2aad835820223803820020, 5),
  (0x141506c6b195455db76c55552c7705010401add44006dab691500c01da051071b0715554ac6b110441c07010040, 6),
  (0x20220e0ee22202d6db6a880800ee2a088d60008a220eeee0a0020dbb6082080e0e00aa800d600088000e000080, 7),
  (0x111057771ac01501dadb50146c6db11050c6adc15557701d80505ddb6c11413001c14550adac111101c1c010100, 8),
  (0x88883bbb800008eeed888828003ba22a8eedb600aa3b83ba2a0a036d882823803808aa0db58022203838020200, 9),
  (0x44515ddb6c0144b700605502c6b1c44546c76a14545dc7754414dadb155041c0700154076b0144403070040400, 10),
  (0x22020ee0e20222db6d6808a8ee000882a000d622288eeee20028dbb6082080e0e00aa800d600088000e0000800, 11),
  (0x1154476ad904116c6c1440076db1d10156c6ac4111076dc04450006c01010071c0115006ac01510031c0041000, 12),
  (0x800838038880835836aa8a383bb8200aeeed88082038382aaa0db580aa2003b8020a00ed80002003b80022000, 13),
  (0x55501aab050051dab644515ab1b54004c6c71005401ab044440db701114001b0040400c700154001b00014000, 14),
  (0x22200eee020020dbb628208ee0e22aa8d6d60aa8800ee028280db600a08000e002a800d600088000e00008000, 15)]

/-- Light chasing from a single press in the first row, for the columns that are left.
These patterns change lamps in the last row only. -/
def chased : List (Nat × Fin 19) := [
  (0x104114076dc0445c006d41011c71c051506aac101102adc014500c6c00010031c0015000ac00110001c00010000, 16),
  (0x880800383a2aaaedb580aa2383b82a0a036d802820003800aa0035800a2003b8000a000d800020003800020000, 17),
  (0x5005401ab144446db715114301b0440401c70145402ab0004400b700114001b000040007000140003000040000, 18)]

-- END DATA

/-! ## Sums of press sets -/

def add (p q : Board) : Board := fun r c => p r c ^^ q r c

theorem at_add (p q : Board) (r c : Int) : (add p q).at r c = (p.at r c ^^ q.at r c) := by
  unfold Board.at; split <;> simp [add]

theorem effect_add (p q : Board) : effect (add p q) = add (effect p) (effect q) := by
  funext r c
  simp only [effect, at_add, add]
  generalize p.at _ _ = a1
  generalize p.at _ _ = a2
  generalize p.at _ _ = a3
  generalize p.at _ _ = a4
  generalize p.at _ _ = a5
  generalize q.at _ _ = b1
  generalize q.at _ _ = b2
  generalize q.at _ _ = b3
  generalize q.at _ _ = b4
  generalize q.at _ _ = b5
  revert a1 a2 a3 a4 a5 b1 b2 b3 b4 b5
  decide

/-- A set of cells written as a number: cell (r, c) is bit 19 r + c. -/
def ofBits (m : Nat) : Board := fun r c => m.testBit (19 * r.val + c.val)

/-- Pressing `p` changes no lamp. -/
def Quiet (p : Board) : Prop := ∀ r c, effect p r c = false

theorem effect_add_quiet (p k : Board) (h : Quiet k) : effect (add p k) = effect p := by
  rw [effect_add]; funext r c; simp [add, h r c]

/-! ## A fast check that a pattern is quiet, on whole numbers -/

set_option exponentiation.threshold 400

/-- All cells but the last column, and all cells but the first column. -/
def notLast : Nat := (cells.map fun x => if x.2.val = 18 then 0 else 2 ^ (19 * x.1.val + x.2.val)).sum
def notFirst : Nat := (cells.map fun x => if x.2.val = 0 then 0 else 2 ^ (19 * x.1.val + x.2.val)).sum

/-- The effect of `m` as a number; bits from 361 on have no meaning. -/
def effectBits (m : Nat) : Nat :=
  m ^^^ (m <<< 19) ^^^ (m >>> 19) ^^^ ((m &&& notLast) <<< 1) ^^^ ((m &&& notFirst) >>> 1)

theorem masks : ∀ r c : Fin 19, notLast.testBit (19 * r.val + c.val) = decide (c.val < 18) ∧
    notFirst.testBit (19 * r.val + c.val) = decide (0 < c.val) := by decide +kernel

theorem at_ofBits (m : Nat) (a b : Int) : (ofBits m).at a b =
    (decide ((0 ≤ a ∧ a < 19) ∧ (0 ≤ b ∧ b < 19)) && m.testBit (19 * a.toNat + b.toNat)) := by
  unfold Board.at ofBits; split <;> simp [*]

theorem effect_ofBits (m : Nat) (hm : m < 2 ^ 361) (r c : Fin 19) :
    effect (ofBits m) r c = (effectBits m).testBit (19 * r.val + c.val) := by
  have hr := r.isLt
  have hc := c.isLt
  have big : ∀ i, 361 ≤ i → m.testBit i = false := fun i hi =>
    Nat.testBit_lt_two_pow (Nat.lt_of_lt_of_le hm (Nat.pow_le_pow_right (by omega) hi))
  have e1 : (ofBits m).at (r.val : Int) (c.val : Int) = m.testBit (19 * r.val + c.val) := by
    rw [at_ofBits, decide_eq_true (by omega), Bool.true_and]; rfl
  have e2 : (ofBits m).at ((r.val : Int) - 1) (c.val : Int) =
      (decide (19 * r.val + c.val ≥ 19) && m.testBit (19 * r.val + c.val - 19)) := by
    rw [at_ofBits]
    by_cases h : 0 < r.val
    · rw [decide_eq_true (by omega), decide_eq_true (by omega)]
      congr 2; omega
    · rw [decide_eq_false (by omega), decide_eq_false (by omega)]; simp
  have e3 : (ofBits m).at ((r.val : Int) + 1) (c.val : Int) = m.testBit (19 + (19 * r.val + c.val)) := by
    rw [at_ofBits]
    by_cases h : r.val < 18
    · rw [decide_eq_true (by omega), Bool.true_and]
      congr 1; omega
    · rw [decide_eq_false (by omega), big (19 + (19 * r.val + c.val)) (by omega), Bool.false_and]
  have e4 : (ofBits m).at (r.val : Int) ((c.val : Int) - 1) =
      (decide (19 * r.val + c.val ≥ 1) &&
        (m.testBit (19 * r.val + c.val - 1) && notLast.testBit (19 * r.val + c.val - 1))) := by
    rw [at_ofBits]
    by_cases h : 0 < c.val
    · have := (masks r ⟨c.val - 1, by omega⟩).1
      have e : 19 * r.val + c.val - 1 = 19 * r.val + (c.val - 1) := by omega
      simp only at this
      rw [e, this, decide_eq_true (by omega), decide_eq_true (by omega), decide_eq_true (by omega),
        Bool.and_true]
      congr 2; omega
    · rw [decide_eq_false (by omega)]
      by_cases h2 : 0 < r.val
      · have := (masks ⟨r.val - 1, by omega⟩ 18).1
        have e : 19 * r.val + c.val - 1 = 19 * (r.val - 1) + 18 := by omega
        have f : (18 : Fin 19).val = 18 := rfl
        simp only [f] at this
        rw [e, this]; simp
      · rw [decide_eq_false (by omega)]; simp
  have e5 : (ofBits m).at (r.val : Int) ((c.val : Int) + 1) =
      (m.testBit (1 + (19 * r.val + c.val)) && notFirst.testBit (1 + (19 * r.val + c.val))) := by
    rw [at_ofBits]
    by_cases h : c.val < 18
    · have := (masks r ⟨c.val + 1, by omega⟩).2
      have e : 1 + (19 * r.val + c.val) = 19 * r.val + (c.val + 1) := by omega
      simp only at this
      rw [e, this, decide_eq_true (by omega), decide_eq_true (by omega), Bool.and_true]
      congr 2
    · rw [decide_eq_false (by omega)]
      by_cases h2 : r.val < 18
      · have := (masks ⟨r.val + 1, by omega⟩ 0).2
        have e : 1 + (19 * r.val + c.val) = 19 * (r.val + 1) + 0 := by omega
        have f : (0 : Fin 19).val = 0 := rfl
        simp only [f] at this
        rw [e, this]; simp
      · rw [big (1 + (19 * r.val + c.val)) (by omega), Bool.false_and, Bool.false_and]
  simp only [effect, effectBits, Nat.testBit_xor, Nat.testBit_and, Nat.testBit_shiftLeft,
    Nat.testBit_shiftRight, e1, e2, e3, e4, e5]

/-- The check: `m` is small enough and no lamp in the first `n` rows changes. -/
def calm (n m : Nat) : Bool := decide (m < 2 ^ 361) && effectBits m % 2 ^ (19 * n) == 0

theorem calm_spec (n m : Nat) (h : calm n m = true) (r c : Fin 19) (hn : r.val < n) :
    effect (ofBits m) r c = false := by
  simp only [calm, Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at h
  have hc := c.isLt
  rw [effect_ofBits m h.1]
  have h2 := congrArg (fun x => Nat.testBit x (19 * r.val + c.val)) h.2
  simp only [Nat.testBit_mod_two_pow, Nat.zero_testBit] at h2
  rw [decide_eq_true (by omega)] at h2
  simpa using h2

theorem quiet_of_calm (m : Nat) (h : calm 19 m = true) : Quiet (ofBits m) :=
  fun r c => calm_spec 19 m h r c r.isLt

/-! ## The chain -/

/-- The number of cells of `q` in the group `g`. -/
def inGroup (q : Board) (g : Nat) : Nat := cells.countP fun x => ofBits g x.1 x.2 && q x.1 x.2

theorem countP_flip (l : List (Fin 19 × Fin 19)) (q k g : Board)
    (h : ∀ r c, g r c = true → k r c = true) :
    l.countP (fun x => g x.1 x.2 && add q k x.1 x.2) + l.countP (fun x => g x.1 x.2 && q x.1 x.2)
      = l.countP (fun x => g x.1 x.2) := by
  induction l with
  | nil => simp
  | cons x l ih =>
    simp only [List.countP_cons]
    have hx := h x.1 x.2
    cases hg : g x.1 x.2 <;> cases hq : q x.1 x.2 <;> cases hk : k x.1 x.2 <;>
      simp_all [add] <;> omega

/-- The properties of the chain that are checked by computation. Each entry is (quiet pattern, group). -/
def good : List (Nat × Nat) → Prop
  | [] => True
  | (k, g) :: rest =>
    calm 19 k = true ∧ g &&& k = g ∧ (∀ y ∈ rest, y.1 &&& g = 0) ∧ good rest

instance good_dec : (l : List (Nat × Nat)) → Decidable (good l)
  | [] => isTrue trivial
  | (k, g) :: rest =>
    have := good_dec rest
    inferInstanceAs (Decidable (calm 19 k = true ∧ g &&& k = g ∧ (∀ y ∈ rest, y.1 &&& g = 0) ∧ good rest))

theorem peel : ∀ (l : List (Nat × Nat)), good l → ∀ p : Board, ∃ q : Board,
    effect q = effect p ∧
    (∀ r c, (∀ y ∈ l, ofBits y.1 r c = false) → q r c = p r c) ∧
    (∀ y ∈ l, inGroup q y.2 ≤ cells.countP (fun x => ofBits y.2 x.1 x.2) / 2)
  | [], _, p => ⟨p, rfl, fun _ _ _ => rfl, by simp⟩
  | (k, g) :: rest, ⟨hk, hg, hd, hr⟩, p => by
    -- first deal with the group g
    have hsub : ∀ r c, ofBits g r c = true → ofBits k r c = true := by
      intro r c h
      have h2 := congrArg (fun m => Nat.testBit m (19 * r.val + c.val)) hg
      simp only [Nat.testBit_and] at h2
      simp only [ofBits] at h ⊢
      rw [h] at h2; simpa using h2
    have hflip := countP_flip cells p (ofBits k) (ofBits g) hsub
    have step : ∃ p' : Board, effect p' = effect p ∧
        (∀ r c, ofBits k r c = false → p' r c = p r c) ∧
        inGroup p' g ≤ cells.countP (fun x => ofBits g x.1 x.2) / 2 := by
      by_cases hle : inGroup p g ≤ cells.countP (fun x => ofBits g x.1 x.2) / 2
      · exact ⟨p, rfl, fun _ _ _ => rfl, hle⟩
      · refine ⟨add p (ofBits k), effect_add_quiet _ _ (quiet_of_calm k hk), fun r c h => by simp [add, h], ?_⟩
        unfold inGroup at hle ⊢
        omega
    obtain ⟨p', he, hsame, hhalf⟩ := step
    -- then the later groups; their patterns do not touch g
    obtain ⟨q, hq1, hq2, hq3⟩ := peel rest hr p'
    have hgq : inGroup q g = inGroup p' g := by
      unfold inGroup
      apply List.countP_congr
      intro x _
      cases hgx : ofBits g x.1 x.2 with
      | false => simp
      | true =>
        have : q x.1 x.2 = p' x.1 x.2 := by
          apply hq2
          intro y hy
          have h2 := congrArg (fun m => Nat.testBit m (19 * x.1.val + x.2.val)) (hd y hy)
          simp only [Nat.testBit_and, Nat.zero_testBit] at h2
          simp only [ofBits] at hgx ⊢
          rw [hgx] at h2; simpa using h2
        simp [this]
    refine ⟨q, hq1.trans he, ?_, ?_⟩
    · intro r c h
      rw [hq2 r c (fun y hy => h y (List.mem_cons_of_mem _ hy))]
      exact hsame r c (h (k, g) (List.mem_cons_self _ _))
    · intro y hy
      cases hy with
      | head => rw [hgq]; exact hhalf
      | tail _ hy => exact hq3 y hy

/-- If the groups (and the set `z`) cover all cells of `l`, the parts add up to at least the whole. -/
theorem cover (q : Board) (z : Nat) (gs : List Nat) (l : List (Fin 19 × Fin 19))
    (h : ∀ x ∈ l, ofBits z x.1 x.2 = true ∨ ∃ g ∈ gs, ofBits g x.1 x.2 = true) :
    l.countP (fun x => q x.1 x.2) ≤ l.countP (fun x => ofBits z x.1 x.2) +
      (gs.map fun g => l.countP fun x => ofBits g x.1 x.2 && q x.1 x.2).sum := by
  induction l with
  | nil => simp
  | cons x l ih =>
    have ih := ih (fun y hy => h y (List.mem_cons_of_mem _ hy))
    have hx := h x (List.mem_cons_self _ _)
    have hsum : ∀ gs : List Nat,
        (gs.map fun g => (x :: l).countP fun x => ofBits g x.1 x.2 && q x.1 x.2).sum =
        (gs.map fun g => l.countP fun x => ofBits g x.1 x.2 && q x.1 x.2).sum +
        (gs.map fun g => if (ofBits g x.1 x.2 && q x.1 x.2) = true then 1 else 0).sum := by
      intro gs
      induction gs with
      | nil => simp
      | cons g gs ih2 =>
        rw [List.map_cons, List.sum_cons, ih2, List.countP_cons]
        simp only [List.map_cons, List.sum_cons]
        omega
    have hone : ∀ gs : List Nat, (∃ g ∈ gs, ofBits g x.1 x.2 = true) → q x.1 x.2 = true →
        1 ≤ (gs.map fun g => if (ofBits g x.1 x.2 && q x.1 x.2) = true then 1 else 0).sum := by
      intro gs
      induction gs with
      | nil => intro ⟨g, hg, _⟩; cases hg
      | cons g gs ih2 =>
        intro ⟨g', hg', hb⟩ hq
        simp only [List.map_cons, List.sum_cons]
        cases hg' with
        | head => simp [hb, hq]
        | tail _ hg' => have := ih2 ⟨g', hg', hb⟩ hq; omega
    rw [hsum]
    simp only [List.countP_cons]
    cases hq : q x.1 x.2 with
    | false => simp [hq] at *; omega
    | true =>
      cases hx with
      | inl hz => simp [hz]; omega
      | inr hg => have := hone gs hg hq; simp only [hq, if_true] at this ⊢; omega

/-! ## The checks on the chain, by computation -/

theorem chain_good : good chain := by decide +kernel

theorem chain_covers : ∀ x ∈ cells, ofBits centre x.1 x.2 = true ∨
    ∃ g ∈ chain.map Prod.snd, ofBits g x.1 x.2 = true := by decide +kernel

theorem chain_sum : cells.countP (fun x => ofBits centre x.1 x.2) +
    (chain.map fun y => cells.countP (fun x => ofBits y.2 x.1 x.2) / 2).sum = 174 := by decide +kernel

theorem sum_le (q : Board) : ∀ l : List (Nat × Nat),
    (∀ y ∈ l, inGroup q y.2 ≤ cells.countP (fun x => ofBits y.2 x.1 x.2) / 2) →
    ((l.map Prod.snd).map fun g => inGroup q g).sum ≤
      (l.map fun y => cells.countP (fun x => ofBits y.2 x.1 x.2) / 2).sum
  | [], _ => by simp
  | y :: l, h => by
    have h1 := h y (List.mem_cons_self _ _)
    have h2 := sum_le q l (fun z hz => h z (List.mem_cons_of_mem _ hz))
    simp only [List.map_cons, List.sum_cons]
    omega

/-! ## Every quiet pattern is a sum of patterns from the basis -/

/-- Light chasing: if the first row is empty and no lamp above the last row changes,
then nothing is pressed. -/
theorem chase (u : Board) (h0 : ∀ c, u 0 c = false)
    (h : ∀ r c, r.val < 18 → effect u r c = false) :
    ∀ (n : Nat) (hn : n < 19) (c : Fin 19), u ⟨n, hn⟩ c = false := by
  intro n
  induction n using Nat.strongRecOn with
  | ind n ih =>
    intro hn c
    cases n with
    | zero => exact h0 c
    | succ m =>
      have e := h ⟨m, by omega⟩ c (by show m < 18; omega)
      have z : ∀ (r' c' : Int), r' ≤ m → u.at r' c' = false := by
        intro r' c' hr
        unfold Board.at
        split
        · exact ih _ (by omega) _ _
        · rfl
      have t : u.at ((m : Int) + 1) (c.val : Int) = u ⟨m + 1, hn⟩ c := by
        unfold Board.at
        rw [dif_pos (by omega)]
        rfl
      simp only [effect] at e
      rw [t, z m c.val (by omega), z (m - 1) c.val (by omega), z m (c.val - 1) (by omega),
        z m (c.val + 1) (by omega)] at e
      simpa using e

/-- `p` plus the patterns of `ks` that are switched on in `es`. -/
def mix (p : Board) : List (Nat × Fin 19) → List Bool → Board
  | k :: ks, e :: es => mix (fun r c => p r c ^^ (e && ofBits k.1 r c)) ks es
  | _, _ => p

def zero : Board := fun _ _ => false

theorem mix_eq : ∀ (ks : List (Nat × Fin 19)) (es : List Bool) (p : Board) (r c : Fin 19),
    mix p ks es r c = (p r c ^^ mix zero ks es r c)
  | [], es, p, r, c => by simp [mix, zero]
  | k :: ks, [], p, r, c => by simp [mix, zero]
  | k :: ks, e :: es, p, r, c => by
    simp only [mix]
    rw [mix_eq ks es, mix_eq ks es (fun r c => zero r c ^^ (e && ofBits k.1 r c))]
    simp [zero]

theorem effect_step (p : Board) (e : Bool) (k : Board) (r c : Fin 19) (h : effect k r c = false) :
    effect (fun r c => p r c ^^ (e && k r c)) r c = effect p r c := by
  cases e with
  | false => simp
  | true =>
    have := congrFun (congrFun (effect_add p k) r) c
    simp only [add, h] at this
    simpa using this

theorem effect_mix : ∀ (ks : List (Nat × Fin 19)) (es : List Bool) (p : Board) (r c : Fin 19),
    (∀ k ∈ ks, effect (ofBits k.1) r c = false) → effect (mix p ks es) r c = effect p r c
  | [], es, p, r, c, _ => by simp [mix]
  | k :: ks, [], p, r, c, _ => by simp [mix]
  | k :: ks, e :: es, p, r, c, h => by
    simp only [mix]
    rw [effect_mix ks es _ r c (fun y hy => h y (List.mem_cons_of_mem _ hy)),
      effect_step _ _ _ _ _ (h k (List.mem_cons_self _ _))]

/-- Each pattern has a press in its own column of the first row; the later ones have none there. -/
def pivots : List (Nat × Fin 19) → Prop
  | [] => True
  | k :: ks => ofBits k.1 0 k.2 = true ∧ (∀ y ∈ ks, ofBits y.1 0 k.2 = false) ∧ pivots ks

instance pivots_dec : (l : List (Nat × Fin 19)) → Decidable (pivots l)
  | [] => isTrue trivial
  | k :: ks =>
    have := pivots_dec ks
    inferInstanceAs (Decidable (ofBits k.1 0 k.2 = true ∧ (∀ y ∈ ks, ofBits y.1 0 k.2 = false) ∧ pivots ks))

theorem clear : ∀ (ks : List (Nat × Fin 19)), pivots ks → ∀ d : Board, ∃ es : List Bool,
    es.length = ks.length ∧ (∀ y ∈ ks, mix d ks es 0 y.2 = false) ∧
    (∀ c, (∀ y ∈ ks, ofBits y.1 0 c = false) → mix d ks es 0 c = d 0 c)
  | [], _, d => ⟨[], rfl, by simp, fun _ _ => rfl⟩
  | k :: ks, ⟨h1, h2, h3⟩, d => by
    obtain ⟨es, a1, a2, a3⟩ := clear ks h3 (fun r c => d r c ^^ (d 0 k.2 && ofBits k.1 r c))
    refine ⟨d 0 k.2 :: es, by simp [a1], ?_, ?_⟩
    · intro y hy
      simp only [mix]
      cases hy with
      | head => rw [a3 _ h2]; simp [h1]
      | tail _ hy => exact a2 y hy
    · intro c hc
      simp only [mix]
      rw [a3 c (fun y hy => hc y (List.mem_cons_of_mem _ hy))]
      simp [hc k (List.mem_cons_self _ _)]

/-! ## The checks on the basis, by computation -/

theorem basis_calm : ∀ k ∈ basis, calm 19 k.1 = true := by decide +kernel
theorem basis_quiet : ∀ k ∈ basis, Quiet (ofBits k.1) := fun k hk => quiet_of_calm _ (basis_calm k hk)
theorem basis_pivots : pivots basis := by decide +kernel
theorem chased_pivots : pivots chased := by decide +kernel
theorem chased_calm : ∀ k ∈ chased, calm 18 k.1 = true := by decide +kernel
theorem first_row : ∀ c : Fin 19, (∃ y ∈ chased, y.2 = c) ∨
    ((∃ y ∈ basis, y.2 = c) ∧ ∀ y ∈ chased, ofBits y.1 0 c = false) := by decide +kernel
theorem chased_last : ∀ x y z : Bool, (∀ c, effect (mix zero chased [x, y, z]) 18 c = false) →
    x = false ∧ y = false ∧ z = false := by decide +kernel

/-- Every quiet pattern is a sum of patterns from the basis. -/
theorem complete (d : Board) (hd : Quiet d) :
    ∃ es : List Bool, es.length = 16 ∧ ∀ r c, mix d basis es r c = false := by
  obtain ⟨es, a1, a2, _⟩ := clear basis basis_pivots d
  refine ⟨es, a1, ?_⟩
  generalize hd1 : mix d basis es = d1 at a2
  have q1 : Quiet d1 := by
    intro r c
    rw [← hd1, effect_mix basis es d r c (fun k hk => basis_quiet k hk r c)]
    exact hd r c
  obtain ⟨fs, b1, b2, b3⟩ := clear chased chased_pivots d1
  have u0 : ∀ r c, mix d1 chased fs r c = false := by
    intro r c
    refine chase (mix d1 chased fs) ?_ ?_ r.val r.isLt c
    · intro c
      cases first_row c with
      | inl h => obtain ⟨y, hy, hc⟩ := h; rw [← hc]; exact b2 y hy
      | inr h =>
        obtain ⟨⟨y, hy, hc⟩, hz⟩ := h
        rw [b3 c hz, ← hc]; exact a2 y hy
    · intro r c hr
      rw [effect_mix chased fs d1 r c (fun k hk => calm_spec 18 _ (chased_calm k hk) r c hr)]
      exact q1 r c
  have same : d1 = mix zero chased fs := by
    funext r c
    have := u0 r c
    rw [mix_eq] at this
    revert this
    cases d1 r c <;> cases mix zero chased fs r c <;> simp
  match fs, b1 with
  | [x, y, z], _ =>
    obtain ⟨hx, hy, hz⟩ := chased_last x y z (fun c => by rw [← same]; exact q1 18 c)
    subst hx; subst hy; subst hz
    intro r c
    rw [same]
    simp [mix, zero, chased]

/-- The solutions of the puzzle made by `p` are `p` plus the sums of the basis. -/
theorem solutions (p q : Board) (h : effect q = effect p) :
    ∃ es : List Bool, es.length = 16 ∧ q = mix p basis es := by
  have hd : Quiet (add q p) := by
    intro r c; rw [effect_add, h]; simp [add]
  obtain ⟨es, h1, h2⟩ := complete _ hd
  refine ⟨es, h1, ?_⟩
  funext r c
  have := h2 r c
  rw [mix_eq] at this ⊢
  revert this
  simp only [add]
  cases q r c <;> cases p r c <;> cases mix zero basis es r c <;> simp

/-! ## Counting the presses of all 65536 solutions at once

`f : List Bool → Nat` gives a number for each choice of 16 switches. All 65536 numbers are packed
into one big number, 9 bits each. -/

/-- The size of a block of `2 ^ n` packed numbers. -/
def W (n : Nat) : Nat := 512 ^ (2 ^ n)

theorem W_succ (n : Nat) : W (n + 1) = W n * W n := by
  unfold W; rw [Nat.pow_succ, Nat.mul_two, Nat.pow_add]

/-- `X` is the packed list of the values of `f` on all lists of `n` switches. -/
def Packs : Nat → Nat → (List Bool → Nat) → Prop
  | 0, X, f => X = f []
  | n + 1, X, f => ∃ X0 X1, X = X0 + W n * X1 ∧
      Packs n X0 (fun es => f (false :: es)) ∧ Packs n X1 (fun es => f (true :: es))

theorem packs_add : ∀ (n X Y : Nat) (f g : List Bool → Nat), Packs n X f → Packs n Y g →
    Packs n (X + Y) (fun es => f es + g es)
  | 0, X, Y, f, g, h1, h2 => by simp only [Packs] at *; rw [h1, h2]
  | n + 1, X, Y, f, g, ⟨X0, X1, h1, h2, h3⟩, ⟨Y0, Y1, k1, k2, k3⟩ => by
    refine ⟨X0 + Y0, X1 + Y1, ?_, packs_add n _ _ _ _ h2 k2, packs_add n _ _ _ _ h3 k3⟩
    rw [h1, k1, Nat.mul_add]; omega

theorem packs_zero : ∀ n : Nat, Packs n 0 (fun _ => 0)
  | 0 => rfl
  | n + 1 => ⟨0, 0, by simp, packs_zero n, packs_zero n⟩

theorem packs_lt : ∀ (n X : Nat) (f : List Bool → Nat), Packs n X f →
    (∀ es, es.length = n → f es < 512) → X < W n
  | 0, X, f, h, hf => by simp only [Packs] at h; rw [h]; exact hf [] rfl
  | n + 1, X, f, ⟨X0, X1, h1, h2, h3⟩, hf => by
    have a := packs_lt n X0 _ h2 (fun es he => hf _ (by simp [he]))
    have b := packs_lt n X1 _ h3 (fun es he => hf _ (by simp [he]))
    rw [h1, W_succ]
    calc X0 + W n * X1 < W n + W n * X1 := by omega
      _ = W n * (X1 + 1) := by rw [Nat.mul_add]; omega
      _ ≤ W n * W n := Nat.mul_le_mul_left _ b

/-- Unpack `X` and check that all `2 ^ n` numbers are at least `m`. -/
def allGe (m : Nat) : Nat → Nat → Bool
  | 0, X => Nat.ble m X
  | n + 1, X => allGe m n (X % W n) && allGe m n (X / W n)

theorem allGe_spec (m : Nat) : ∀ (n X : Nat) (f : List Bool → Nat), Packs n X f →
    (∀ es, es.length = n → f es < 512) → allGe m n X = true → ∀ es, es.length = n → m ≤ f es
  | 0, X, f, h, _, hc, es, he => by
    simp only [Packs] at h
    cases es with
    | nil => rw [← h]; exact Nat.le_of_ble_eq_true hc
    | cons _ _ => simp at he
  | n + 1, X, f, ⟨X0, X1, h1, h2, h3⟩, hf, hc, es, he => by
    have hf0 : ∀ es, es.length = n → f (false :: es) < 512 := fun es he => hf _ (by simp [he])
    have hf1 : ∀ es, es.length = n → f (true :: es) < 512 := fun es he => hf _ (by simp [he])
    have a := packs_lt n X0 _ h2 hf0
    have hm : X % W n = X0 := by rw [h1, Nat.add_mul_mod_self_left, Nat.mod_eq_of_lt a]
    have hd : X / W n = X1 := by
      rw [h1, Nat.add_mul_div_left _ _ (by omega), Nat.div_eq_of_lt a, Nat.zero_add]
    simp only [allGe, Bool.and_eq_true, hm, hd] at hc
    cases es with
    | nil => simp at he
    | cons e es =>
      have he2 : es.length = n := by simpa using he
      cases e with
      | false => exact allGe_spec m n X0 _ h2 hf0 hc.1 es he2
      | true => exact allGe_spec m n X1 _ h3 hf1 hc.2 es he2

/-- One cell: pressed at first (`b`) or not, then flipped by each switch that is on in `es`
and whose pattern contains the cell (`ts`). -/
def val : Bool → List Bool → List Bool → Bool
  | b, t :: ts, e :: es => val (b ^^ (e && t)) ts es
  | b, _, _ => b

/-- (W n, packed values of `val false ts`, packed values of `val true ts`), n = length of ts. -/
def packCell : List Bool → Nat × Nat × Nat
  | [] => (512, 0, 1)
  | t :: ts =>
    match packCell ts with
    | (w, a, b) => match t with
      | true => (w * w, a + w * b, b + w * a)
      | false => (w * w, a + w * a, b + w * b)

theorem packCell_spec : ∀ ts : List Bool, (packCell ts).1 = W ts.length ∧
    Packs ts.length (packCell ts).2.1 (fun es => (val false ts es).toNat) ∧
    Packs ts.length (packCell ts).2.2 (fun es => (val true ts es).toNat)
  | [] => ⟨rfl, rfl, rfl⟩
  | t :: ts => by
    obtain ⟨h1, h2, h3⟩ := packCell_spec ts
    cases t with
    | true =>
      refine ⟨?_, ⟨_, _, ?_, h2, h3⟩, ⟨_, _, ?_, h3, h2⟩⟩
      · simp only [packCell, h1]; exact (W_succ _).symm
      · simp only [packCell, h1]
      · simp only [packCell, h1]
    | false =>
      refine ⟨?_, ⟨_, _, ?_, h2, h2⟩, ⟨_, _, ?_, h3, h3⟩⟩
      · simp only [packCell, h1]; exact (W_succ _).symm
      · simp only [packCell, h1]
      · simp only [packCell, h1]

/-- Which patterns of `ks` contain the cell `x`. -/
def types (ks : List (Nat × Fin 19)) (x : Fin 19 × Fin 19) : List Bool :=
  ks.map fun k => ofBits k.1 x.1 x.2

theorem mix_val : ∀ (ks : List (Nat × Fin 19)) (es : List Bool) (p : Board) (x : Fin 19 × Fin 19),
    mix p ks es x.1 x.2 = val (p x.1 x.2) (types ks x) es
  | [], es, p, x => by simp [mix, val, types]
  | k :: ks, [], p, x => by simp [mix, val, types]
  | k :: ks, e :: es, p, x => by
    simp only [mix, types, List.map_cons, val]
    exact mix_val ks es _ x

/-- The packed numbers of presses, summed over the cells of `l`. -/
def total (p : Board) (ks : List (Nat × Fin 19)) : List (Fin 19 × Fin 19) → Nat
  | [] => 0
  | x :: l => (match p x.1 x.2 with
    | true => (packCell (types ks x)).2.2
    | false => (packCell (types ks x)).2.1) + total p ks l

theorem total_spec (p : Board) (ks : List (Nat × Fin 19)) : ∀ l : List (Fin 19 × Fin 19),
    Packs ks.length (total p ks l) (fun es => l.countP fun x => mix p ks es x.1 x.2)
  | [] => by simpa [total] using packs_zero ks.length
  | x :: l => by
    have hl : (types ks x).length = ks.length := by simp [types]
    have h := packCell_spec (types ks x)
    rw [hl] at h
    have ih := total_spec p ks l
    have e : (fun es => (x :: l).countP fun x => mix p ks es x.1 x.2) =
        fun es => (val (p x.1 x.2) (types ks x) es).toNat + l.countP fun x => mix p ks es x.1 x.2 := by
      funext es
      rw [List.countP_cons, mix_val, Nat.add_comm]
      cases val (p x.1 x.2) (types ks x) es <;> rfl
    rw [e]
    unfold total
    apply packs_add _ _ _ _ _ _ ih
    cases p x.1 x.2 with
    | true => exact h.2.2
    | false => exact h.2.1

theorem count_lt (p : Board) : count p < 512 := by
  have h : count p ≤ cells.length := List.countP_le_length _
  have : cells.length = 361 := by decide +kernel
  omega

/-- The computation over all 65536 solutions. -/
theorem all_solutions : allGe 164 16 (total (ofBits hardPresses) basis cells) = true := by
  decide +kernel

theorem hard_count : count (ofBits hardPresses) = 164 := by decide +kernel

/-! ## The theorems -/

/-- **Theorem 1.** For every set of presses `p` there is a set `q` that changes the same lamps
and has at most 174 presses. So every solvable puzzle can be solved with at most 174 presses. -/
theorem upper_bound (p : Board) : ∃ q : Board, effect q = effect p ∧ count q ≤ 174 := by
  obtain ⟨q, h1, _, h3⟩ := peel chain chain_good p
  refine ⟨q, h1, ?_⟩
  have a := cover q centre (chain.map Prod.snd) cells chain_covers
  have b := sum_le q chain h3
  have c := chain_sum
  unfold inGroup at b
  unfold count
  omega

/-- **Corollary.** No puzzle needs 197 presses. -/
theorem no_puzzle_needs_197 :
    ¬ ∃ p : Board, ∀ q : Board, effect q = effect p → 197 ≤ count q := by
  intro ⟨p, h⟩
  obtain ⟨q, h1, h2⟩ := upper_bound p
  have := h q h1
  omega

/-- **Theorem 2.** There is a set `p` of 164 presses such that every set `q` that changes the
same lamps has at least 164 presses. So the puzzle made by `p` needs exactly 164 presses. -/
theorem lower_bound : ∃ p : Board, count p = 164 ∧
    ∀ q : Board, effect q = effect p → 164 ≤ count q := by
  refine ⟨ofBits hardPresses, hard_count, fun q h => ?_⟩
  obtain ⟨es, h1, h2⟩ := solutions _ q h
  rw [h2]
  exact allGe_spec 164 16 _ _ (total_spec (ofBits hardPresses) basis cells)
    (fun es _ => count_lt _) all_solutions es h1

/-- `n` is the answer for the 19 x 19 board, a(19) in OEIS A353071: every solvable puzzle can be
solved with at most `n` presses, and some solvable puzzle cannot be solved with fewer. -/
def IsAnswer (n : Nat) : Prop :=
  (∀ p : Board, ∃ q : Board, effect q = effect p ∧ count q ≤ n) ∧
  (∃ p : Board, ∀ q : Board, effect q = effect p → n ≤ count q)

/-- **Both bounds together.** The answer lies between 164 and 174. -/
theorem answer_range (n : Nat) (h : IsAnswer n) : 164 ≤ n ∧ n ≤ 174 := by
  obtain ⟨h1, p, h2⟩ := h
  constructor
  · obtain ⟨p, _, hp⟩ := lower_bound
    obtain ⟨q, hq1, hq2⟩ := h1 p
    have := hp q hq1
    omega
  · obtain ⟨q, hq1, hq2⟩ := upper_bound p
    have := h2 q hq1
    omega

/-- There is such a number (so the last theorem is not empty talk). -/
theorem answer_exists : ∃ n, IsAnswer n := by
  have least : ∀ n, (∀ p : Board, ∃ q : Board, effect q = effect p ∧ count q ≤ n) →
      ∃ m, IsAnswer m := by
    intro n
    induction n with
    | zero => intro h; exact ⟨0, h, zero, fun _ _ => Nat.zero_le _⟩
    | succ n ih =>
      intro h
      by_cases hn : ∀ p : Board, ∃ q : Board, effect q = effect p ∧ count q ≤ n
      · exact ih hn
      · obtain ⟨p, hp⟩ := Classical.not_forall.mp hn
        refine ⟨n + 1, h, p, fun q hq => ?_⟩
        by_cases hc : count q ≤ n
        · exact absurd ⟨q, hq, hc⟩ hp
        · omega
  exact least 174 upper_bound

end LightsOut

#print axioms LightsOut.upper_bound
#print axioms LightsOut.no_puzzle_needs_197
#print axioms LightsOut.lower_bound
#print axioms LightsOut.answer_range
#print axioms LightsOut.answer_exists
