/-
OEIS A324017: Square array A(m,n) (m>=1, n>=1) read by antidiagonals: A(m,n) = (2*n - 1)^^m mod (2*n)^m
  (see Comments for definition of ^^).
Conjecture (Davis Smith, Mar 28 2019, third of three in the entry), verbatim from the entry:
  "Conjecture: For m > 1, where (2*n - 1)^^m == j (mod (2*n)^(m + 1)), A(m + 1,n) = j. For example,
   A(6,3) = 563 and A(6,4) = 16115; 11^^3 == 563 (mod 12^3) and 11^^3 == 16115 (mod 12^4)."
Result: DISPROVED
Idea of the proof: The claim says that the tower of height m already has the right last m+1 digits in
  base 2n.  In general only the last m digits are right.  A counterexample is m = 2, n = 3 (and there is
  a smaller one, m = 2, n = 2: 3^^2 = 27, but A(3,2) = 3^27 mod 64 = 59):
  5^^2 = 5^5 = 3125 leaves the remainder 101 modulo 6^3 = 216, but A(3,3) = 5^(5^5) mod 216 = 29
  (this 29 is also what the table of the entry shows).  The remainders 101 and 29 agree modulo 6^2 only.
-/
import Mathlib

namespace A324017_3

/-- Tetration `b^^m`: `b^^0 = 1` and `b^^(m+1) = b^(b^^m)`. -/
def tet (b : ℕ) : ℕ → ℕ
  | 0 => 1
  | m + 1 => b ^ tet b m

/-- `A(m,n) = (2n-1)^^m mod (2n)^m`. -/
def A (m n : ℕ) : ℕ := tet (2 * n - 1) m % (2 * n) ^ m

-- the first three rows of the array (row 3 only for n = 1, 2, 3)
#guard (List.range 8).map (fun i => A 1 (i + 1)) = [1, 3, 5, 7, 9, 11, 13, 15]
#guard (List.range 8).map (fun i => A 2 (i + 1)) = [1, 11, 29, 55, 89, 131, 181, 239]
#guard (List.range 3).map (fun i => A 3 (i + 1)) = [1, 59, 29]

/-- the counterexample: `5^^2 = 3125 ≡ 101 (mod 6^3)`, but `A(3,3) = 29` -/
theorem counterexample : tet 5 2 % 6 ^ 3 = 101 ∧ A 3 3 = 29 := by
  constructor
  · decide +kernel
  · decide +kernel

/-- **The third conjecture of A324017 is false** (`j` is the remainder, i.e. `j < (2n)^(m+1)`). -/
theorem conjecture : ¬ ∀ m n j : ℕ, 1 < m → 1 ≤ n → j < (2 * n) ^ (m + 1) →
    tet (2 * n - 1) m ≡ j [MOD (2 * n) ^ (m + 1)] → A (m + 1) n = j := by
  intro h
  have h1 := h 2 3 101 (by norm_num) (by norm_num) (by norm_num) (by
    have := counterexample.1
    exact this)
  have h2 := counterexample.2
  have h3 : A (2 + 1) 3 = A 3 3 := rfl
  omega

end A324017_3

#print axioms A324017_3.conjecture
