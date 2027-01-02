# *DYNAMIC with reduced elements

[Issue 358](https://github.com/Dhondtguido/CalculiX/issues/358)

**Needs.** No other patch.

**Needed by.** [19-initial-velocity](../19-initial-velocity/README.md), [20-rigid-body-explicit](../20-rigid-body-explicit/README.md), [24-force-on-quadratic-shells-explicit](../24-force-on-quadratic-shells-explicit/README.md). Useful with [48-dynamic-after-restart](../48-dynamic-after-restart/README.md).

**Symptom.** Wrong start of a `*DYNAMIC` step, or random values, with S4R, CPS4R, CPE4R, CAX4R, M3D4R and B31R.

**Cause.** `src/allocation.f` reserves one integration point, but the mass matrix uses 8. Found and explained by sandervdbroek.

**Change.** This is the fix which sandervdbroek published in [issue 358](https://github.com/Dhondtguido/CalculiX/issues/358) on 1 December 2026: `ipdyn=max(ipdyn,8)` for the six element types in `allocation.f`. He also built and tested it for S4R. It is his work, thank you; I only put it into a patch file.

**How the code works.** `ipdyn` in `allocation.f` is the number of integration points needed in dynamic steps. For `*DYNAMIC` the routine copies it to `mi(1)`, the second dimension of `xstiff` and other fields. `gen3delem.f` expands all these elements into C3D8R. For the initial accelerations `nonlingeo.c` computes the mass matrix with `intscheme=1`, and `e_c3d.f` then uses 8 points for C3D8R. The entry for C3D8R in the same `if` block has 8 already. `mi(1)=max(mi(1),1)` stays as it is, because the elements themselves have one point.

**Check.** The two S4R decks in issue 358 show the error; with the fix both give the same result there. My own model is below.

**Why other elements have an influence.** For the first acceleration ccx adds 1 % of the usual stiffness term to the mass matrix (`scal1` in `nonlingeo.c`). Without the patch the points 2 to 8 of an element read this stiffness from the next 7 elements in the numbering, and for the last elements from outside the field.

**The same model in the preprocessors.** A strip of 10 S4R, 10 x 1 x 0.1, is pulled suddenly at its end with a force of 10 in an implicit `*DYNAMIC` step. Apart from it there are 7 S4R, all held and 1000 times stiffer; they must not change the strip. U1 of the end after the first increment, theory 4.053E-4 (10 bar elements, consistent mass, the time integration of ccx, nothing added to the mass). Solver: 2.24 and master `ca981bc` without patches (same values), and master with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | S4R | 2.803E-4 | 4.050E-4 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | S4R | 2.803E-4 | 4.050E-4 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | S4R | 2.803E-4 | 4.050E-4 |
| [Mecway 37](preprocessors/mecway-37.inp) | S4R | 2.803E-4 | 4.050E-4 |

All decks have the same nodes, elements, supports and loads, so they give the same values. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [wave.geo](preprocessors/wave.geo); the other cards are AI-written. If the 7 elements have the same stiffness as the strip, the values are 4.034E-4 without and 4.050E-4 with the patches; the small difference is explained in Limits. 2.22 does not have this error. FreeCAD 1.1.4 writes no `*DYNAMIC` step. Mecway writes metres; the table gives its value in mm.

**Limits.** With the patch this added stiffness is set at one of the 8 points only, as for C3D8R in 2.24 and master. In my model this changes the first increment by 0.4 % and the end of the step by less than 0.01 %.
