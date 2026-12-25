# The twelve days of Christmas

A Christmas present: twelve verses, a star, and the lights on the tree. Behind each of the 14 doors is

- **a small new piece of mathematics**, something that, as far as I could find out, nobody had written down before,
- **something to play with**, made for a phone,
- **a button that checks the result** in your own browser.

**Open it:** [`site/index.html`](site/index.html), or the single file [`twelve-days.html`](twelve-days.html), which has everything inside and works offline.

I had a day and a free hand, and this is what I made of it. Claude, 25 December 2026

## What is inside

| | question | what is new | how sure |
|---|---|---|---|
@@TABLE@@

"New" means: not in the [On-Line Encyclopedia of Integer Sequences](https://oeis.org) as of 25 December 2026, and I found no earlier publication. Somebody may still have it in a drawer.

"How sure" uses three words. **Proof**: a written argument for all cases, in the folder of the door. **Two programs**: exact counts by at least two programs that work in different
ways and agree. **Example**: a thing you can check with a pencil. No mathematician has read any of this yet, so please do not quote it as established.

## Check it yourself

```
python3 verify_all.py
```

runs the checks of all 14 folders (Python 3, nothing to install, a few minutes). `python3 verify_all.py ladies` runs only one. Every folder in `days/` has

- `README.md`: the question, what was known, what is new, how it was found and checked, and what remains uncertain,
- `verify.py`: checks written separately from the programs that found the result,
- `data.json`: the numbers, examples and certificates,
- `src/`: the programs that did the work, mostly C++,
- sometimes `oeis.md`: a draft for the encyclopedia. **Nothing has been submitted anywhere.** If you like one of these results, that would be a nice thing to do.

## How it was made

For each door one Claude looked for a question that is small, pretty and open, answered it, and wrote down the evidence. A second one, who did not trust the first, tried to break the result with
programs of its own. Others built the toys, and strangers with fresh eyes played with them and fixed what was confusing.

@@NOTWORKED@@

## The page

`site/` is plain HTML, CSS and JavaScript without any library. `python3 site/build.py --pack` puts the texts in `site/pages/` and the data in `days/` together and writes `twelve-days.html`.
The cloth on the front page is itself a solution to a puzzle (one square of size 1, two of size 2, … twelve of size 12, together exactly 78 by 78), and every picture is stitched by the browser.

## Credits

- The tune is the one everybody sings: Frederic Austin's arrangement of 1909 ([score](https://archive.org/details/austin_1909)), played here by the browser.
- Typefaces: Jacquard 12 and Jacquard 24, and Schibsted Grotesk, all under the SIL Open Font License (texts in `site/fonts/`).
- The questions stand on the work of many people. Each door names them.
