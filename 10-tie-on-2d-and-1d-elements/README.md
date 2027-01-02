# *TIE with a slave face on plane, axisymmetric, shell and beam elements

[Issue 174](https://github.com/Dhondtguido/CalculiX/issues/174), [issue 34](https://github.com/Dhondtguido/CalculiX/issues/34), [forum topic 1660](https://calculix.discourse.group/t/1660)

**Needs.** No other patch. If the root of a shell is held in 1 to 6, add [15-shell-rotations](../15-shell-rotations/README.md) and what it needs; without it ccx can crash there.

**Needed by.** [12-mpc-between-steps](../12-mpc-between-steps/README.md), [14-rotations-in-several-steps](../14-rotations-in-several-steps/README.md), [15-shell-rotations](../15-shell-rotations/README.md), [16-beam-section-rotation](../16-beam-section-rotation/README.md), [19-initial-velocity](../19-initial-velocity/README.md), [20-rigid-body-explicit](../20-rigid-body-explicit/README.md), [23-restart-moments-axisymmetric](../23-restart-moments-axisymmetric/README.md), [24-force-on-quadratic-shells-explicit](../24-force-on-quadratic-shells-explicit/README.md), [26-tie-with-common-nodes](../26-tie-with-common-nodes/README.md), [30-dynamic-after-static](../30-dynamic-after-static/README.md), [53-round-beam-section](../53-round-beam-section/README.md), tie-plane-warning (not yet available, see the [manual](../MANUAL.md)).

**Symptom.** Slave nodes stay free. Huge or wrong displacements; the only sign is "DOF not active" warnings.

**Cause.** The slave nodes are already used in the equations of the expanded element, so `src/gentiedmpc.f` skips them. Published by Guido Dhondt (topic 1660) and sandervdbroek (174).

**Change.** The node of the user is tied and the expanded nodes follow it. sandervdbroek proposed this idea first, in [issue 174](https://github.com/Dhondtguido/CalculiX/issues/174#issuecomment-6668125874): tie the underlying 2-D nodes, as a node surface does. Thank you. The code here is one way to do it.

**How the code works.** The ties are generated once, after the input of the first step. Later steps can add loads and SPC's in tied nodes. `tiedstep.f` tells which case applies (`itied`: 0 no tie, 1 first step, 2 later step).

| Place | What it does and why |
|---|---|
| `expandednodes.f` | `iexpnode(i)`: user node from which node `i` was expanded; negative for plane and axisymmetric elements, where only the in-plane directions are tied. |
| `gentiedmpcexp.f` | Puts the equations of the expansion into the tie equation and solves it for another free node of the same expansion (the user node only if there is no other). |
| `gentiedmpc.f` | If no such node is free, the equation is stored and solved at the end for another node, normally a master node. It is done last because that node may be a slave node of another tie. `nmpc+1` is passed as `nmpc_`: `tiedcontact.c` has already reserved the space, but increases `nmpc_` only afterwards. |
| `mpcinsert.f` | Adds a linear equation (Gauss elimination). After each replacement the loop starts again, because a term which was removed can come back. The small routines after `contains` share the local term list, and `move_alloc` enlarges it like `RENEW` in C. The original `.f` files use neither (Fortran 90 and 2003). `gentiedmpcexp.f` and `gen3dtielink.f` also use `contains`. |
| `mpcexchange.f` | Solves an existing equation for another node. |
| `gen3dtielink.f`, `gen3dtransmpc.f`, `tiespc.f`, `tietransspc.f` | Use `mpcinsert.f` or `mpcexchange.f` for loads, SPC's and equations in nodes of the user, if the model contains a tie. |
| `CalculiX.c`, `ikmpcold` | The dependent terms can change while the number of MPC's stays the same. Then the MPC's must be cascaded again. |
| `checkeigdof.c`, `&nactdofeig` | Stops if the equation numbers differ from those of the `*FREQUENCY` step; it keeps a copy of them in `nactdofeig`. Address of a pointer: the routine allocates or resizes the field with `RENEW`, so the caller needs the new address. `tiedcontact.c` does the same with `&nodempc`. |
| `electromagnetics.c`, `NULL` | Passed with 0 elements, so `iponor` and `knor` are never read. |

**Check.** `tie_plane.inp`, uniform stress. From theory: vertical stress 1, displacement at the top 0.002. ccx 2.22 and 2.24 give more than 1e12; patched: exact.

**The same model in the preprocessors.** Two plane plates joined with `*TIE`, stress 1, displacement at the top in mm, theory 0.002. Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | CPS4 | -4.5E12 | 0.00201 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | CPS4 | -2.8E12 | 0.00201 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | CPS4 | -6.2E12 | 0.00201 |
| [Mecway 37](preprocessors/mecway-37.inp) | CPS4 | -1.5E13 | 0.00201 |
| [FreeCAD 1.1.4](preprocessors/freecad-1.1.4.inp) | CPS4 | 3.2E12 | 0.00202 |

The first four decks have the same nodes, elements, supports and loads, so they give the same values. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [tie.geo](preprocessors/tie.geo); the other cards are AI-written. The two parts have 2 and 3 elements at the tie on purpose; they do not match, so the result is not exactly 0.002. Without the patch the system of equations is singular: the huge values are only rounding errors and differ from deck to deck. FreeCAD cannot set the number of elements on an edge, so its mesh is finer (4 and 3 elements at the tie) and the value is a little different. Its two parts have a gap of 0.001, because FreeCAD does not distinguish two edges at the same place.

**Limits.** A modal step now stops if a force acts for the first time after `*FREQUENCY` on a degree of freedom that the modes do not contain. The result of `test/thread` changes, because all slave nodes are tied now; the patch does not replace `thread.dat.ref`.
