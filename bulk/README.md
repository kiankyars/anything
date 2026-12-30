# Bulk proofs

`proved.csv` has one line for each OEIS entry with at least one proved formula. `results/` has the details, and `errata.csv` lists the printed lines that need a correction.

## Counting families (engine `tm.hpp`)

1. **Read the entry.** `prep.py`, `prep2.py` and `prep3.py` take the sequence name, the published terms and the guessed formula from the OEIS text and write them to `claims/`. The second handles columns and rows of tables, the third generating functions, polynomials and closed forms.
2. **Build the machine.** The program of the family (`families/*.cpp`) turns the name into a finite automaton, so that a(n) = u·M^(n−n₀)·v with nonnegative integer entries. States with the same future are merged exactly.
3. **Compare.** All published terms must come out, otherwise the sequence is dropped (`MODEL_MISMATCH`).
4. **Decide.** For a recurrence of order r the defect at n is u·M^(n−r−n₀)·D with the vector D = M^r·v − c₁M^(r−1)·v − … − c_r·v. If M^s·D = 0 for some s, or if the defect vanishes at as many consecutive n as the machine has states (Cayley–Hamilton), it vanishes for ever. This is computed modulo several 61-bit primes whose product exceeds a proved bound for every number involved, so the answer is exact. The first few n are checked against the published terms.

Polynomials, closed forms and generating functions are turned into a recurrence plus initial values. `Settled/Method.lean` proves the principle behind step 4 in Lean; the C++ program itself is not verified in Lean. `recheck.py` repeats steps 3 and 4 with plain integers and shares no code with the engine.

`verify.sh FAMILY` does all of this again from scratch. About 200 sequences need another mode of the program or a helper script from `families/helpers/`, for example lattice point counts or formulas "for n mod m = r"; `verify.sh` reports them as not reproduced, and `verify_extras.sh` proves them again.

## Other families

| Folder in `families/` | Statements | Method |
|---|---|---|
| `plouffe_products`, `plouffe_others` | Simon Plouffe's values of sums a(n)/exp(nπ) | The generating function is an eta or theta product. Its value is reduced to an algebraic number, which is shown to be 1 exactly or by Liouville's inequality with certified interval arithmetic. |
| `mathar_sums`, `mathar_algebraic` | R. J. Mathar's recurrences with polynomial coefficients | Creative telescoping, or a differential operator applied to the known generating function. |
| `barker_automata` | Colin Barker's formulas for cellular automata | A finite certificate describes every cell at every time. |
| `barker_arrays` | Colin Barker's formulas for arrays and words | As in the counting families. |
| `digit_walks` | numbers whose neighbouring digits differ by a bounded amount | A count of step sequences by their range. A general theorem on this is due to Wiktorowicz (2026). |
| `hardin_polynomials` | polynomial formulas | Counting order patterns, or Ehrhart theory with the needed number of exact values. |

The scripts in these folders are the ones that were run. `/workdir` in them stands for the working folder with a copy of the OEIS data, so they need small changes to run elsewhere.

## Words used in `results/`

- `PROVED`: true for every n from `from` or `claimed_from` on. For claims written `ord:N` the entry gives only the order N of the recurrence; the proof says that the shortest recurrence has order N and holds from `from` on.
- `FALSE`: fails at `fails_at`. For formulas printed with "for n mod m = r" the engine tested a stronger statement, so such a line is not an erratum. Trust `errata.csv`, not this word alone.
- `UNDECIDED`, `NO_MODEL`, `MODEL_MISMATCH`, `TIMEOUT`, `TOO_BIG`: nothing is claimed.
- `WITHDRAWN`: a cross-check found the argument incomplete; the reason is given.
- `correction`: a cross-check changed what the line may claim.
