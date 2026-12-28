# `*ORIENTATION` with `*DISTRIBUTION` and an additional rotation

[Pull request 237](https://github.com/Dhondtguido/CalculiX/pull/237) by sandervdbroek, [issue 218](https://github.com/Dhondtguido/CalculiX/issues/218). **sandervdbroek found the cause, proposed the repair first in issue 218 and wrote the pull request.** The change is unmodified. FEA-eng confirmed the problem in the issue. I only made the deck and tested it.

**Needs.** No other patch. It applies before or after the others of this list.

**Symptom.** The additional rotation angle is right only for the first line of the distribution, the default. All other elements are practically not turned. No message.

**Cause.** `orientations.f` converts the angle to radians inside the loop over the lines and stores it in the same variable. Line k gets angle x (pi/180)^k.

**Change.** The angle is converted once, before the loop.

**Check.** `distribution_tilt.inp`: four blocks 2 x 3 x 5, one C3D20R each, E1 = 45000, E2 = E3 = 12000, nu13 = 0.3, G13 = 4500, tension 60 in z, additional rotation 20 degrees about the local axis 2. From the rotation of the compliance tensor, with t the angle between the local axis 3 and z:

    1/Ez = cos(t)^4/E3 + sin(t)^4/E1 + sin(t)^2 cos(t)^2 (1/G13 - 2 nu13/E1),  u3 = 60 * 5/Ez

| block | t | by hand | 2.24 and master | patched |
|---|---|---|---|---|
| 1, default line | 0 + 20 | 2.605752E-2 | 2.605752E-2 | 2.605752E-2 |
| 2 | 35 + 20 | 1.954157E-2 | 2.576656E-2 | 1.954157E-2 |
| 3, in the y-z plane | 0 + 20 | 2.605752E-2 | 2.500000E-2 | 2.605752E-2 |
| 4 | 90 + 20 | 1.201337E-2 | 6.666667E-3 | 1.201337E-2 |

ccx 2.22 gives the same wrong values as 2.24.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0: the decks here and the full test suite, with 1 and 4 threads. With 1 thread no result changed. With 4 threads the suite was judged on the `.dat` files and exit codes only, against clean runs, with a limit of 1e-6 of the largest value or three times the spread of the clean runs: nothing above it, except a few `*CFD` decks which change from run to run with and without the patch (see patch 28). In 2.24 the decks `leifer2`, `load1` and `truss2` stop there with and without the patch. Patches 31 to 43 all together: on Linux x86_64, PaStiX 6.5, one thread, alone and after patches 01 to 28 (12, 20 and 27 as they were before their correction, and with one more patch which is not published yet); every `.dat` and `.frd` file of the suite is the same with and without them. Together with 29, 30 and the corrected 12, 20 and 27 I only checked that they apply.
The suite has no deck for this problem. The test deck of the pull request is not included.

There is no warranty; check the results for your own models.
