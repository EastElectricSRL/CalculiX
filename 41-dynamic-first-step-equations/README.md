# First implicit dynamic step with `*KINEMATIC` or MEANROT

[Pull request 258](https://github.com/Dhondtguido/CalculiX/pull/258) by sandervdbroek, part of [issue 233](https://github.com/Dhondtguido/CalculiX/issues/233). **sandervdbroek found the cause and wrote the repair.** The first proposals, in issue 233, were other ones (I did not test them). The change of the pull request is unmodified. FEA-eng confirmed the problem in the issue. I only made the decks and tested it.

**Needs.** No other patch. It applies before or after the others of this list.

**Symptom.** The first step is an implicit `*DYNAMIC` step and the model has a `*KINEMATIC` coupling with rotations or a MEANROT `*MPC`. All free nodes stand still, there is no message and ccx ends with code 0. The same happens in a later `*DYNAMIC` step if the model has a `*TRANSFORM`; there my deck aborts, because PaStiX reads outside a field. What happens depends on the build: other builds of 2.24 and master, and 2.22 on Windows, stop with `error allocating memory` in the same deck.

**Cause.** For these equations `cascade.c` sets `icascade=1`, and `CalculiX.c` then leaves the structure of the matrix to `remastruct` in `nonlingeo.c`. A dynamic step first calculates the initial accelerations. This calls `nonlinmpc.f` with `newstep=0`, which resets `icascade` to 0 before `remastruct` is reached. The step has no equations. `nzs[2]`, the number of terms of the matrix, has no value yet, so `mafillsmmain.c` asks for a random amount of memory: this is why one build gives zeros and another one stops.

**Change.** `icascade=1` is kept through that one call, if the calculation is implicit.

**Why this is right.** The coefficients of these equations depend on the displacements, so the matrix can only be set up after `nonlinmpc.f`. A static step does it in this order, because there the first call has `newstep=1`. Now the dynamic step does the same. Later increments are not changed. With contact the reset does not happen (`ncont` is not 0), so contact models were right before and stay the same.

**Check.** Both decks are bars of a few C3D8 which are twisted slowly in a first `*DYNAMIC` step, without Poisson effect. Stretch and twist then grow linearly along the bar, so the values in the middle are known from theory.

| deck, node | | theory | 2.24 and master | patched |
|---|---|---|---|---|
| `dynamic_twist.inp`, `*KINEMATIC`, node 33 | u1 | 0.018 | 0 | 0.018 |
| | u2 | -0.0024 | 0 | -0.0023988 |
| | u3 | 0.0024 | 0 | 0.0024012 |
| `dynamic_meanrot.inp`, MEANROT, node 23 | u1 | 0.009 | 0 | 0.0090003 |
| | u3 | -0.009 | 0 | -0.0089998 |

The small rest is the finite rotation of the end, up to 7e-5 of the largest value. More models, also patched on both versions:

- reference node turned by 0.5 rad, compared with the exact positions: equal to all printed digits; with NLGEOM 7e-6 with the default convergence limits and 2e-12 with tight limits;
- reference node free under a force, compared with linear equations: equal;
- MEANROT, slow motion, compared with `*STATIC`: difference 6e-6, displacements up to 0.17;
- `*STATIC`, then `*DYNAMIC`, with `*TRANSFORM`: equal;
- surface to surface contact below a coupling: the same column moved with and without coupling agrees to 1e-8, same output with and without the patch.

**The same model in the preprocessors.** A bar 100 x 4 x 4 of four C3D8; its end has a `*KINEMATIC` coupling and is slowly pulled by 0.03 and turned by 0.002 in a first `*DYNAMIC` step. U1, U2, U3 at x = 50, y = z = 2, theory 0.015, -0.002, 0.002. Solver: 2.24 and master `ca981bc` without patches (same values), and master with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | C3D8 | stops: `error allocating memory` | 0.0150, -0.0020, 0.0020 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | C3D8 | stops: `error allocating memory` | 0.0150, -0.0020, 0.0020 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | C3D8 | stops: `error allocating memory` | 0.0150, -0.0020, 0.0020 |

All decks have the same nodes, elements, supports and loads, so they give the same values. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [twist.geo](preprocessors/twist.geo); the other cards are AI-written. FreeCAD 1.1.4 writes no `*KINEMATIC` coupling. Mecway 37 writes `*RIGID BODY` instead of `*KINEMATIC`, so it does not give this model.

**Limits.** Explicit dynamics is not repaired: the free nodes still stand still without a message. The author says so, too.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0: the decks here and the full test suite, with 1 and 4 threads. With 1 thread no result changed. With 4 threads the suite was judged on the `.dat` files and exit codes only, against clean runs, with a limit of 1e-6 of the largest value or three times the spread of the clean runs: nothing above it, except a few `*CFD` decks which change from run to run with and without the patch (see patch 28). In 2.24 the decks `leifer2`, `load1` and `truss2` stop there with and without the patch. Patches 31 to 43 all together: on Linux x86_64, PaStiX 6.5, one thread, alone and after patches 01 to 28 (12, 20 and 27 as they were before their correction, and with one more patch which is not published yet); every `.dat` and `.frd` file of the suite is the same with and without them. Together with 29, 30 and the corrected 12, 20 and 27 I only checked that they apply.
The suite has no deck for this problem. The test deck of the pull request is not included.

There is no warranty; check the results for your own models.
