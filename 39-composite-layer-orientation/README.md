# Composite shell: layer without orientation

[Pull request 236](https://github.com/Dhondtguido/CalculiX/pull/236) by sandervdbroek, [issue 220](https://github.com/Dhondtguido/CalculiX/issues/220). **sandervdbroek found the cause, proposed the repair first in issue 220 and wrote the pull request.** The change is unmodified. FEA-eng confirmed the problem in the issue. I only made the deck and tested it.

**Needs.** No other patch. It applies before or after the others of this list.

**Symptom.** In `*SHELL SECTION, COMPOSITE` a layer without an orientation takes the orientation of the layer before it. The stiffness is wrong, without a message.

**Cause.** `shellsections.f` keeps the orientation in one variable. A layer with an orientation overwrites it and nothing sets it back.

**Change.** Every layer starts with the orientation of the section (global axes if the section has none). This is what the manual and the comment in the file say.

**Check.** `composite_two_plates.inp`: strain 5.E-4 in x, E1 = 140000, E2 = 9000, G12 = 5000, no Poisson effect. Laminate theory: the layers act in parallel.

- Plate A, two S6, width 25, section without orientation, layers 90 / none / none / 90: 5.E-4 * 25 * (0.5 E2 + 1.0 E1) = 1806.25.
- Plate B, one S8R, width 20, section turned by 60 degrees, layers 0 / none / 90 / none / 0: a layer at 60 degrees has the stiffness E1/16 + 9 E2/16 + 3 G12/4 = 17562.5; 5.E-4 * 20 * (0.4 E1 + 0.8 * 17562.5 + 0.3 E2) = 727.5.

| | force A | force B |
|---|---|---|
| theory | 1806.25 | 727.5 |
| 2.22, 2.24 and master | 168.75 | 1181.18 |
| patched | 1806.25 | 727.50 |

More models, both versions patched:

- nu12 = 0.3 and u2 = 0: A11 = 46.41776 from theory, 46.41776 in ccx;
- nu12 = 0.3 and free in y: A11 - A12^2/A22 = 0.4627586 from theory, 0.4627584 with 2 x 2 elements. One single element gives 0.4611, also with the orientation written out, so this is the coarse mesh and not the patch;
- S6 with OFFSET and five layers, and a section whose first layer has no orientation: same output as with all orientations written out.

**Note.** Decks with such layers get other results than before. The new ones are the ones described in the manual.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0: the decks here and the full test suite, with 1 and 4 threads. With 1 thread no result changed. With 4 threads the suite was judged on the `.dat` files and exit codes only, against clean runs, with a limit of 1e-6 of the largest value or three times the spread of the clean runs: nothing above it, except a few `*CFD` decks which change from run to run with and without the patch (see patch 28). In 2.24 the decks `leifer2`, `load1` and `truss2` stop there with and without the patch. Patches 31 to 43 all together: on Linux x86_64, PaStiX 6.5, one thread, alone and after patches 01 to 28 (12, 20 and 27 as they were before their correction, and with one more patch which is not published yet); every `.dat` and `.frd` file of the suite is the same with and without them. Together with 29, 30 and the corrected 12, 20 and 27 I only checked that they apply.
The suite has no deck for this problem. The test deck of the pull request is not included.

There is no warranty; check the results for your own models.
