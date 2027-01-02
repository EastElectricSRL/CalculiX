# Force on a corner node of S6, S8 and S8R in explicit dynamics

I found no issue for it.

**Needs.** [03-rigid-body-mpc](../03-rigid-body-mpc/README.md), [09-coupling-on-edges](../09-coupling-on-edges/README.md), [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md), [12-mpc-between-steps](../12-mpc-between-steps/README.md), [14-rotations-in-several-steps](../14-rotations-in-several-steps/README.md), [18-dynamic-reduced-elements](../18-dynamic-reduced-elements/README.md), [19-initial-velocity](../19-initial-velocity/README.md), [20-rigid-body-explicit](../20-rigid-body-explicit/README.md). Apply all in the order of their numbers, this one last.

**Symptom.** With `*CLOAD` on the corner nodes of S6, S8 or S8R in `*DYNAMIC, EXPLICIT` the shell moves as if it had another mass. No message.

**Cause.** The corner node is connected to the expanded element by an equation. Solved for a node with mass, it gives a mass matrix that is not diagonal; the other terms are dropped.

**Change.** In an explicit step the equation is solved for the shell node, which has no mass (`src/gen3dexplforc.f`, new).

**How the code works.** `CalculiX.c` calls `gen3dexplforc.f` twice: before the explicit step (`irestore=0`) and after it (`irestore=1`). `CalculiXstep.c` is not changed.

- First call: it exchanges the first and the last term of the equation, because the first term is the dependent one. It then moves the entry in `ikmpc` and `ilmpc`, which must stay sorted.
- Second call: it changes the equations back, since the shell node may get a `*BOUNDARY` or another equation in the next step.
- `save iswap,nswap`: the list of changed equations is needed in the second call. `frditeration.f` also keeps values between calls with `save`.
- `&infree[3]` in C is `infree(4)` in Fortran: the highest node number in `iponoel2d`.
- `iuse` counts how often a degree of freedom is used in equations.

**Check.** `free_s8r_explicit.inp`, a free plate, mean U1 from theory 0.0125. ccx 2.22 gives 0.0030; patched 0.0125.

**The same model in the preprocessors.** A free shell with a constant force on its nodes in `*DYNAMIC, EXPLICIT`, mean U1 from theory 0.0125. Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | S8R | 0.0030 | 0.0125 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | S8R | 0.0030 | 0.0125 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | S8R | 0.0030 | 0.0125 |

All decks have the same nodes, elements, supports and loads. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [s8r.geo](preprocessors/s8r.geo); the other cards are AI-written. FreeCAD 1.1.4 writes no `*DYNAMIC` step. Mecway 37 writes implicit steps only.

**Limits.** The equation stays as it is if the loaded node also has a boundary condition or is used in another equation, or if the element is tied there.
