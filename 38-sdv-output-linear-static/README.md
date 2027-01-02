# SDV on *EL FILE in a linear *STATIC step

[Pull request 234](https://github.com/Dhondtguido/CalculiX/pull/234). **sandervdbroek found the cause and proposed the repair first in [issue 221](https://github.com/Dhondtguido/CalculiX/issues/221); the pull request has the same lines.** They are in `v2.24.patch` and `master-ca981bc.patch`, unmodified. FEA-eng confirmed the crash in the issue. `addition.patch` is my extension of the same idea to three other files. The decks are mine.

**Needs.** No other patch. **Apply two files: first `v2.24.patch` or `master-ca981bc.patch`, then `addition.patch`** (the same file for both versions). They apply before or after the others of this list.

**Symptom.** Segmentation fault after the solution, if the material has `*DEPVAR` and SDV is requested on `*EL FILE`.

**Cause.** The nodal field `xstaten` is never allocated in `linstatic.c`. `extrapolate.f` writes to address 0.

**Why the change is right.** `extrapolate.f` writes `nstate_` values for each of the `nk` nodes, and `frd.c` reads as many: the size is `nstate_*nk`. It is the size used in `nonlingeo.c` and `dyna.c`. The field is allocated only under the condition under which it is written, and both paths of `linstatic.c` (static, substructure) are covered. No number changes in a job which finished before.

**The same defect in other files.**

| file | step | state |
|---|---|---|
| `arpack.c`, `arpackbu.c`, `steadystate.c` | `*FREQUENCY`, `*BUCKLE`, `*STEADY STATE DYNAMICS` | crash shown; corrected in the addition, two lines per place |
| `arpackcs.c`, `complexfreq.c` | `*FREQUENCY` with cyclic symmetry, `*COMPLEX FREQUENCY` | crash shown; **not corrected**: the values must also be copied to all `ngraph` sectors |
| `electromagnetics.c` | electromagnetic steps | only read: never allocated; not tested |

A new SDV request is refused in `*FREQUENCY` and `*BUCKLE`, but a request made in an earlier step stays active. With pull request 234 alone, a linear static step with SDV followed by `*FREQUENCY` passes the first step and still crashes in the second.

**Check.** An elastic material keeps its initial state variables; extrapolation of a linear field is exact. The decks are a rod of two C3D20R along y. From theory SDV1 = 3 and 8 in the two elements, 5.5 in the nodes between them, and SDV2 = 6 y - 4, from -4 to 26 (`expected.txt`). `sdv_static.inp` and `sdv_substructure.inp` need the first patch, the others the addition. The planes x = 0 and z = 0 are held (in `sdv_buckle.inp` the foot is clamped), because C3D20R has zero energy modes.

**Limits.** The extrapolation table in `extrapolate.f` has three to four digits, so the nodal values differ by up to 4e-5 of the largest value. This is not touched. Modes show the state variables of the last step, not a modal quantity.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0: the decks here and the full test suite, with 1 and 4 threads. With 1 thread no result changed. With 4 threads the suite was judged on the `.dat` files and exit codes only, against clean runs, with a limit of 1e-6 of the largest value or three times the spread of the clean runs: nothing above it. In 2.24 the decks `leifer2`, `load1` and `truss2` stop there with and without the patch. Patches 31 to 43 all together: on Linux x86_64, PaStiX 6.5, one thread, alone and after patches 01 to 28 (12, 20 and 27 as they were before their correction, and with one more patch which is not published yet); every `.dat` and `.frd` file of the suite is the same with and without them. Together with 29, 30 and the corrected 12, 20 and 27 I only checked that they apply. The test deck of the pull request is not included.

There is no warranty; check the results for your own models.
