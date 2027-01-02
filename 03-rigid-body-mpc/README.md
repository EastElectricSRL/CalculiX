# Equations and ties on a rigid body

[Issue 387](https://github.com/Dhondtguido/CalculiX/issues/387) (FEA-eng), [issue 311](https://github.com/Dhondtguido/CalculiX/issues/311) and [issue 339](https://github.com/Dhondtguido/CalculiX/issues/339) (sandervdbroek), [issue 83](https://github.com/Dhondtguido/CalculiX/issues/83) (victorkemp)

**Symptom.** Zero reaction at the reference node in 2D models, a `*TIE` on a rigid body is lost, or an `*EQUATION` is not satisfied after a large rotation. An NLGEOM step stops with "too many cutbacks" if a beam node has a moment or a clamp and one of its displacements is held.

**Cause.** `src/cascade.c` substitutes a nonlinear MPC into a linear one. The result is valid for increments, but was used for total displacements. Found and explained by sandervdbroek in issue 311. With face-to-face contact, `src/nonlingeo.c` did not repeat the substitution. victorkemp had seen in 2024 that versions after 2.16 decascade only in the first iteration ([forum topic 2236](https://calculix.discourse.group/t/2236)).

**Change.** The new label in `cascade.c`, similar to `SUBCYCLIC`, is the solution which sandervdbroek suggested in issue 311. I wrote the code and added the changes in `nonlingeo.c` and `nonlinmpc.f`. The reference file of `test/scheibe` was wrong and is replaced.

**Needed by.** [12-mpc-between-steps](../12-mpc-between-steps/README.md), [15-shell-rotations](../15-shell-rotations/README.md), [16-beam-section-rotation](../16-beam-section-rotation/README.md), [20-rigid-body-explicit](../20-rigid-body-explicit/README.md), [23-restart-moments-axisymmetric](../23-restart-moments-axisymmetric/README.md), [24-force-on-quadratic-shells-explicit](../24-force-on-quadratic-shells-explicit/README.md), [30-dynamic-after-static](../30-dynamic-after-static/README.md), [53-round-beam-section](../53-round-beam-section/README.md).

**How the code works.**

- `cascade.c` gives a substituted MPC the label `SUBNONLIN`, as it does with `SUBCYCLIC`. `resultsini.c` needs no change: in a nonlinear step it uses increments for every label except blank, `CYCLIC` and `SUBCYCLIC`.
- `cascade.c` first removes the label of the previous call, because `nonlingeo.c` restores the original MPCs before each iteration. At the end of the step `nonlingeo.c` removes it too.
- `nonlingeo.c` calls `remastruct` also for `icascade==2`. `cascade.c` sets this value if linear and nonlinear MPCs depend on each other.
- `nonlinmpc.f` changes `vold` of the dependent node on purpose. It calculates the old value from the original linear MPC. Otherwise the errors of the linearized increments would add up.

**Check.**

| deck | theory | 2.22, 2.24, master | patched |
|---|---|---|---|
| `rigidf2f1.inp`, RF1 at node 90 | 40 | 0 | 40 |
| `rigidf2f2.inp`, U1 at node 90 | 0.02 | 0 | 0.02 |
| `beamheld.inp`, U2 at node 11 | 0.2079 | stops | 0.2077 |

**The same model in the preprocessors.** A CPS4 plate 40 x 40; its right edge is a rigid body and is moved by 0.04. A separate contact pair, which stays open, is in the model. RF1 at the reference node, theory 40. Solver: 2.24 and master `ca981bc` without patches (same values), and master with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | CPS4 | 0 | 40.000 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | CPS4 | 0 | 40.000 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | CPS4 | 0 | 40.000 |
| [FreeCAD 1.1.4](preprocessors/freecad-1.1.4.inp) | CPS4 | 0 | 40.000 |

All decks have the same nodes, elements, supports and loads, so they give the same values. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [edge.geo](preprocessors/edge.geo); the other cards are AI-written. Mecway 37 has a rigid connection of nodes only for 3D analyses.

**Limits.** Dynamic steps with face-to-face contact are not tested. Not solved: a dynamic step after a static one, and an NLGEOM step after a linear one. In the test suite seven decks change within the convergence tolerance; `truss2` stops with and without the patch, at another increment.
