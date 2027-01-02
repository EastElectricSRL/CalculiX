# Buckling after a heated step

[Issue 296](https://github.com/Dhondtguido/CalculiX/issues/296) by sandervdbroek

**Author.** sandervdbroek found the cause and proposed this change in the issue, tested on an earlier master. FEA-eng confirmed the problem. Mine are only the comment in the code, the patch files, the two decks and the tests below. Thank you.

**Needs.** No other patch. It applies before or after the others of this list.

**Needed by.** buckling-factor-check (not yet available, see the [manual](../MANUAL.md)), heated-lengths (not yet available, see the [manual](../MANUAL.md)).

**Symptom.** A step changes the temperature, and a `*BUCKLE` step with `PERTURBATION` follows. The buckling factors are wrong, without a message. They do not scale with the load any more: half the load does not give twice the factor.

**Cause.** `arpackbu.c` calculates the stresses of the buckling load from the displacements of this load alone, but `results()` also gets the initial temperatures and those of the previous step. It subtracts the thermal strain, which is not in these displacements. The buckling load gets the false stress -E alpha dT / (1 - 2 nu) (isotropic material) in all three normal directions, and the factor multiplies it as if it were a load.

**Change.** The temperatures of the previous step are used for both fields, for the buckling load and for the stresses of the modes. The thermal strain is then zero and the material data are still those at the end of the previous step, as section 6.9.4 (Buckling analysis) of the manual for 2.23 says. `arpack.c` does the same for `*FREQUENCY` with `PERTURBATION`.

**Why this is right.** The thermal strain belongs to the state before buckling. Its stresses, if the part cannot expand freely, are in the stiffness matrix already (`sti`) and stay there.

**Check.** A column 1 x 1 x 20, clamped at the bottom, heated without stress. First buckling factor:

| deck | theory (Euler) | 2.22, not patched | patched |
|---|---|---|---|
| `column_heated.inp` | 10.80 | 4.774 | 10.7808 |
| the same with pressure 1 instead of 10 | 107.95 | 6.576 | 107.808 |
| the same, heated by 10 | 10.80 | 0.658 | 10.7819 |
| the same, not heated | 10.80 | 10.7806 | 10.7806 |
| `column_hot_modulus.inp`, E halved by the heating | 10.80 | 0.766 | 10.7936 |

2.22: Windows, one thread. Patched: 2.24 and master on Linux, checked within 1e-5. The file is the same in 2.24 and master; the issue shows the wrong factors for 2.23. The stresses of the buckling load in `column_heated.inp` are now 0, 0, -10; before they were -6.3, -6.3, -16.3.

Further decks: NLGEOM in the first step, a coupled or uncoupled temperature-displacement step before, a beam (B32R), and a column on an elastic block which the heating puts under stress. The free ones give the factor of the cold model again, apart from the expansion. The column on the block gives the factor of unpatched 2.22 with the heating replaced by an equal initial stress, and half of it for twice the load. All within 1e-5. Two heated shell decks ran but were not judged: their matrix is singular. Without `PERTURBATION`, or if the temperature did not change, the factors are the same as before.

**The same model in the preprocessors.** A column 1 x 1 x 20, heated by 1 without stress, then `*BUCKLE` with the pressure 10. Buckling factor, Euler 10.80. Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | C3D20 | 7.174 | 10.785 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | C3D20 | 7.174 | 10.785 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | C3D20 | 7.174 | 10.785 |

All decks have the same nodes, elements, supports and loads, so they give the same values. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [column.geo](preprocessors/column.geo); the other cards are AI-written. FreeCAD 1.1.4 writes one step only. In Mecway 37 the buckling factor multiplies all loads, so the heating cannot stay constant.

**Limits.**

- A small error remains. For a part that expands freely the factor is too high by about alpha dT, for example 0.1 % for steel at 100 degrees, for a pressure and for a force. With thermal stress I have no exact value to compare. It comes from the stiffness matrix of all `PERTURBATION` steps, `*FREQUENCY` has it as well. In the table: 10.7936 in the last row against 10.7806 for the same mesh not heated.
- `*TEMPERATURE` placed before `*BUCKLE` in the buckling step is ignored without a message. The manual does not allow it. This is not changed.
- Other known problems of `*BUCKLE`, such as missing factors ([issue 74](https://github.com/Dhondtguido/CalculiX/issues/74)) or factors near 1 with a singular matrix ([issue 265](https://github.com/Dhondtguido/CalculiX/issues/265)), are not part of this patch.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0: 44 small decks with 1 and 4 threads; the full test suite with 1 and 4 threads on 2.24 and with 1 thread on master. In the suite no `.dat` file changed with 1 thread. With 4 threads six `*CFD` decks (`couette1`, `couette2`, `couette5`, `couseg`, `cousegcomp`, `slant`) differ by at most 0.005; `*CFD` with several threads changes from run to run without this patch as well (see patch 28). The suite has no deck with `PERTURBATION` in a `*BUCKLE` step. The five restart decks (`beamread`, `beamread2`, `beamread3`, `beamread4`, `beamhtfc2`) need the restart file of another deck; I ran them separately, with the same results as without the patch. `poi2dturb` with 4 threads could not be judged, it changes from run to run without the patch as well. Together with the other patches I only checked that it applies.

There is no warranty; check the results for your own models.
