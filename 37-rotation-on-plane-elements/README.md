# Rotations and moments in nodes of plane and axisymmetric elements

[Pull request 200](https://github.com/Dhondtguido/CalculiX/pull/200) by oursland, [FreeCAD issue 10865](https://github.com/FreeCAD/FreeCAD/issues/10865)

**Author.** oursland found the cause and wrote the repair. All changed lines are oursland's, nothing was adapted. Thank you. The decks and this text are mine.

**Needs.** No other patch. It applies before or after the others of this list.

**Needed by.** plane-rotation-nonzero (not yet available, see the [manual](../MANUAL.md)).

**Symptom.** A node of a plane stress, plane strain or axisymmetric element is held in the directions 1 to 6, or a moment acts on it. ccx crashes without a message, or stops with "mpc of type is unknown", or runs. It depends on what was in memory.

**Cause.** For a rotation or a moment `gen3dboun.f` and `gen3dforc.f` generate a mean rotation equation over the nodes `knor(indexk+lstart)` to `knor(indexk+lend)`. `lstart`, `lend`, `linc` and `ialeatoric` are set for shells (`L`) and beams (`B`) only. For other elements the loop runs with undefined values.

**Change.** An `else` for all other elements: a rotational SPC is ignored with a warning, a moment stops with an error.

**Why this is right.** Plane and axisymmetric elements interpolate displacements only; no term of their stiffness contains a rotation of a node. An SPC on such a rotation cannot change the solution. A moment has no conjugate degree of freedom, so there would be no equilibrium: it cannot be ignored. `gen3dforc.f` already stops in this way if the node is a knot without rotations.

**Check.** Values from theory are in [expected.txt](expected.txt).

| deck | right | 2.22 | 2.24 and master | patched |
|---|---|---|---|---|
| `plane_rotation.inp`, U1 of nodes 2, 12, 13 | 0.001 | stops, "mpc of type is unknown" | the same stop | 0.001 |
| `axi_rotation.inp`, U2 of nodes 3, 4 | 3.183099E-3 | crash | crash or right, changes from run to run | 3.183099E-3 |
| `plane_moment.inp` | stop, code 201, names node 2 | crash | crash | stop, code 201, names node 2 |

AddressSanitizer on 2.24: read outside a field in `usermpc.f:321` (`axi_rotation`), crash in `gen3dforc.f:690` (`plane_moment`); patched: nothing.

**The same model in the preprocessors.** A plane plate with a fixed edge, pulled with a stress of 1, U1 at the end from theory 0.01. Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | CPS4 | crash | 0.0100 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | CPS4 | crash | 0.0100 |
| [FreeCAD 1.1.4](preprocessors/freecad-1.1.4.inp) | CPS4 | crash | 0.0100 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | CPS4 | 0.0100 | 0.0100 |
| [Mecway 37](preprocessors/mecway-37.inp) | CPS4 | 0.0100 | 0.0100 |

PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [plane.geo](preprocessors/plane.geo); the other cards are AI-written. FreeCAD writes the directions 1 to 6 for a fixed edge of a plane model, so its users need this patch. PrePoMax and Mecway write 1 and 2 only; that is why their decks run without the patch. Mecway writes metres. Otherwise all decks have the same nodes, elements and loads.

**Limits.**

- A model with a moment on a plane element that ran by luck now stops. This is also so for a moment of zero.
- A prescribed rotation different from zero is ignored too, with the same warning.
- In a nonlinear `*DYNAMIC` step such a rotation is still an error, as before; the patch does not change that branch.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0: the decks here and the full test suite, with 1 and 4 threads. With 1 thread no result changed. With 4 threads the suite was judged on the `.dat` files and exit codes only, against clean runs, with a limit of 1e-6 of the largest value or three times the spread of the clean runs: nothing above it, except a few `*CFD` decks which change from run to run with and without the patch (see patch 28). One of these, `cousegcomp` on master, failed the limit with this patch: one of 4 runs was 4.7e-3 away from the nearest clean run; the limit was 3.5e-3. In 40 more runs of each program the limit was passed once with the patch and never without it, which proves no difference. The patch changes only `gen3dboun.f` and `gen3dforc.f`. In 2.24 the decks `leifer2`, `load1` and `truss2` stop there with and without the patch. Patches 31 to 43 all together: on Linux x86_64, PaStiX 6.5, one thread, alone and after patches 01 to 28 (12, 20 and 27 as they were before their correction, and with one more patch which is not published yet); every `.dat` and `.frd` file of the suite is the same with and without them. Together with 29, 30 and the corrected 12, 20 and 27 I only checked that they apply.

There is no warranty; check the results for your own models.
