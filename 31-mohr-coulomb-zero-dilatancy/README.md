# Mohr-Coulomb with zero dilatancy

[Pull request 184](https://github.com/Dhondtguido/CalculiX/pull/184) by oursland. **oursland found the cause and wrote the repair.** gebab88 found the same cause and was the first to apply the tolerance to all four region tests, not only to the two of region I ([pull request 350](https://github.com/Dhondtguido/CalculiX/pull/350)). The last commit of pull request 184 (Durbul, 19 December, co-authored by gebab88) takes this over and is included. I adapted one place, made the decks and tested the change.

**Needs.** No other patch. It applies before or after the others of this list.

**Symptom.** `*MOHR COULOMB` with dilatancy angle 0 and no cohesion stops with `too many cutbacks`. The same deck can run on one computer and stop on another: the author saw it with `mohr1` of the test suite on aarch64; I see the same with 2.24; on x86 `mohr1` runs. In master `mohr1` has the angle 0.0001 since `35f6286` and passes, but the problem stays for the angle 0 (Durbul, in the pull request).

**Cause.** The stress is returned to one of four regions of the yield surface. The region is chosen by the sign of products which are exactly zero if the stress is on a boundary, so round-off decides. In shear without cohesion and dilatancy the stress is on such a boundary. If round-off selects the apex, the matrix there is singular.

**Change.** The products are divided by the lengths of their vectors and compared with 1e-10 instead of 0. The determinant in the apex region is tested relative to its terms, not against 1e-30.

**Adapted.** ccx 2.24 already has the test `|det| < 1e-30` at the last place, so that part of the pull request does not fit. The relative test replaces this line. The rest is unchanged.

**Why this is right.** On a boundary both returns give the same stress, so the choice does not matter there. An error of 1e-10 in the angle moves the stress by 1e-10 of its size. With zero dilatancy s6 = s1 - s2: the three flow directions are dependent, no plastic flow can change the pressure, and the apex cannot be reached. A smaller increment is then the only right answer.

**Check.** `cohesionless_shear.inp`: twelve cubes in simple shear in different directions, no pressure, no cohesion. There is no strength, so all stresses are zero. 2.22, 2.24 and master: `too many cutbacks`. Patched: largest stress 1e-14.

`mohr_coulomb_yield.inp`: phi = 30, c = 10, so k = 3 and 2 c sqrt(k) = 34.641; yield if k s1 - s3 = 34.641. It has the right values before and after the patch:

| axial stress | by hand | ccx |
|---|---|---|
| compression, side pressures 0 and 2 | -34.6410 | -34.6410 |
| compression, side pressures 10 and 12 | -64.6410 | -64.6410 |
| tension, side pressures 0 and 2 | 10.8803 | 10.8803 |

The volume change is elastic only, as it must be. Dilatancy 10 and 30 degrees: same output before and after.

**Limits.** Another problem remains, with and without this patch. If two principal stresses are exactly equal (one element, equal side pressures), the tangent has the term `(sc(1)-sc(2))/(sb(1)-sb(2))`, which is 0/0. ccx then stops with `Solution contains NaN` or with cutbacks. This is why the side pressures above are different.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0: the decks here and the full test suite, with 1 and 4 threads. With 2.24 `mohr1` stops there without the patch and finishes with it. All other decks: with 1 thread no result changed. With 4 threads the suite was judged on the `.dat` files and exit codes only, against clean runs, with a limit of 1e-6 of the largest value or three times the spread of the clean runs: nothing above it, except a few `*CFD` decks which change from run to run with and without the patch (see patch 28). In 2.24 the decks `leifer2`, `load1` and `truss2` stop there with and without the patch. Patches 31 to 43 all together: on Linux x86_64, PaStiX 6.5, one thread, alone and after patches 01 to 28 (12, 20 and 27 as they were before their correction, and with one more patch which is not published yet); every `.dat` and `.frd` file of the suite is the same with and without them. Together with 29, 30 and the corrected 12, 20 and 27 I only checked that they apply.

There is no warranty; check the results for your own models.
