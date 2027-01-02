# Mass of plane and axisymmetric elements in implicit dynamics

[Issue 306](https://github.com/Dhondtguido/CalculiX/issues/306)

**Needs.** No other patch. With PaStiX 6.4.0 and several threads add [pull request 352](https://github.com/Dhondtguido/CalculiX/pull/352), see the [main page](../README.md#pastix-640-with-several-threads).

**Symptom.** CPS4, CPE4, CAX4, CPS8R, CPE8R and CAX8R have half their mass in `*DYNAMIC`. No message.

**Cause.** `src/e_c3d.f` integrates half the thickness and does not double the mass. Published by sandervdbroek.

**Change.** The mass is doubled, like the stiffness. sandervdbroek proposed this change in issue 306, as a possible fix that he had not built or tested. My part is the exact condition (`mass.eq.1`) and the tests.

**How the code works.** `nonlingeo.c` computes the mass matrix once, before the first increment, with `mass=1`. In an implicit step it sets `intscheme=1` for this call. The block in `e_c3d.f` which adds the mirrored half (`iperm`) was only executed for `intscheme=0`. `intscheme=1` gives more integration points to C3D8R, C3D20R and C3D4, but these plane and axisymmetric elements have 4 points over half the thickness in both cases. So the block is needed in both cases. I extended the condition and did not copy the block. In this call it therefore also completes the stiffness matrix and the load vector of the element.

**Check.** `mass_plane.inp`, free body, theory U1 = 0.0125. ccx 2.22 and 2.24 give 0.025; patched 0.0125.

**The same model in the preprocessors.** A free plate with a constant force in an implicit `*DYNAMIC` step, U1 from theory 0.0125. Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | CPS4 | 0.0250 | 0.0125 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | CPS4 | 0.0250 | 0.0125 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | CPS4 | 0.0250 | 0.0125 |
| [Mecway 37](preprocessors/mecway-37.inp) | CPS4 | 0.0250 | 0.0125 |

All decks have the same nodes, elements, supports and loads, so they give the same values. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [plate.geo](preprocessors/plate.geo); the other cards are AI-written. FreeCAD 1.1.4 writes no `*DYNAMIC` step.

**Limits.** All implicit dynamic results with these elements change.
