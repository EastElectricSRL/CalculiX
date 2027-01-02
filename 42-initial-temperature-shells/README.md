# Initial temperature on shells, beams and plane elements

[Pull request 270](https://github.com/Dhondtguido/CalculiX/pull/270) by sandervdbroek, [issue 251](https://github.com/Dhondtguido/CalculiX/issues/251). **sandervdbroek found the cause, proposed the repair first in issue 251 and wrote the pull request.** The change is unmodified. FEA-eng confirmed the problem in the issue. I only made this deck and tested it.

**Needs.** No other patch. It applies before or after the others of this list.

**Symptom.** Shells, beams, plane or axisymmetric elements have an initial temperature, but no `*TEMPERATURE`. From step 2 on their temperature is 1.2357 instead of the initial value: false thermal stress, no message. With a temperature gradient this already happens in step 1.

**Cause.** 1.2357111319 marks a node without a temperature. In step 1 `checktemp.f` replaces the marker by the initial temperature, but only in the expanded nodes. In every step `gen3dtemp.f` copies the value of the original node to the expanded nodes. The original node still has the marker, and `checktemp.f` runs only in step 1. A gradient changes the marker, so it is not found even in step 1.

**Change.** One line in `gen3dtemp.f`: nodes with the marker are skipped.

**Why this is right.** The marker is not a temperature. The skipped expanded nodes keep what they have: in step 1 the marker, which is then replaced by the initial value of each expanded node (with the gradient); later the temperature of the step before. Nodes with a `*TEMPERATURE` do not have the marker and are treated as before.

**Check.** `initial_temperature.inp`: shell, plane and beam element, held in the long direction, E = 1000, alpha = 0.001, initial temperature 50. The largest stress from theory is E alpha dT.

| step | expected | 2.24 and master | patched |
|---|---|---|---|
| 1, no `*TEMPERATURE` | 0 | 0 | 0 |
| 2, no `*TEMPERATURE` | 0 | 48.764 in all three | 0 |
| 3, shell heated to 60 | -10 shell, 0 others | -10 shell, 48.764 others | -10 shell, 0 others |

48.764 = 1000 x 0.001 x (50 - 1.2357). ccx 2.22 gives the same false stress. The result is also right with NLGEOM, in `*DYNAMIC`, after a restart, with an initial gradient, and if the shell has a `*TEMPERATURE` only in step 1.

**The same model in the preprocessors.** A shell held at both ends, initial temperature 50, two steps without `*TEMPERATURE`. Stress in step 1 and step 2, theory 0 and 0. Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | S8 | 0, 48.764 | 0, 0 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | S8 | 0, 48.764 | 0, 0 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | S8 | 0, 48.764 | 0, 0 |

All decks have the same nodes, elements, supports and loads. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [temperature.geo](preprocessors/temperature.geo); the other cards are AI-written. FreeCAD 1.1.4 and Mecway 37 write one step only.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0: the decks here and the full test suite, with 1 and 4 threads. With 1 thread no result changed. With 4 threads the suite was judged on the `.dat` files and exit codes only, against clean runs, with a limit of 1e-6 of the largest value or three times the spread of the clean runs: nothing above it, except a few `*CFD` decks which change from run to run with and without the patch (see patch 28). In 2.24 the decks `leifer2`, `load1` and `truss2` stop there with and without the patch. Patches 31 to 43 all together: on Linux x86_64, PaStiX 6.5, one thread, alone and after patches 01 to 28 (12, 20 and 27 as they were before their correction, and with one more patch which is not published yet); every `.dat` and `.frd` file of the suite is the same with and without them. Together with 29, 30 and the corrected 12, 20 and 27 I only checked that they apply.
The suite has no deck for this problem. The test deck of the pull request is not included.

There is no warranty; check the results for your own models.
