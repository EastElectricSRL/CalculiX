# Equations, couplings and rigid bodies in modal dynamics

[Issue 299](https://github.com/Dhondtguido/CalculiX/issues/299), found and explained by sandervdbroek, who also proposed the change in `dyna.c`

**Needs.** [17-mean-rotation-memory](../17-mean-rotation-memory/README.md). Apply it first.

**Symptom.** `*MODAL DYNAMIC` crashes with an `*EQUATION`, `*KINEMATIC` or `*RIGID BODY` on nodes shared by shells and beams. In a second modal step, or a step with `PERTURBATION`, dependent nodes of a rigid body have wrong displacements without a message, also in `*STEADY STATE DYNAMICS`.

**Cause.** `src/dyna.c` updates the equations as in a nonlinear step, but their terms have been combined before. `src/dynresults.f` applies some of them to the change of the displacement only.

**Change.** The modes satisfy the equations already, so the update is removed. All equations use the total displacement.

**How the code works.**

- `dyna.c`: `nonlinmpc.f` expects the terms of a rigid body or knot in a fixed order. `cascade.c` has replaced some of them, so the order is lost. Each mode satisfies the equations with the coefficients of the `*FREQUENCY` step, and so does a sum of modes. I removed both calls and the fields used only for them.
- `iabsload=2` was set together with these calls. It is still set for `iperturb[1]==1` and for user loads, as before.
- `dynresults.f`: a dependent displacement is now computed from the total values of the other terms, for all labels. The velocities in the same routine were computed like this before. There `incrementalmpc` is set but not used; I left these lines.

**Check.**

| deck | right value | 2.22 | patched |
|---|---|---|---|
| `b_equation.inp`, node 11, U3, t = 0.01 | 18.99974 (sum of the modes) | crash | 18.99975 |
| `c_rigid.inp`, node 13, U3, t = 0.01 | 12.95971 (sum of the modes) | crash | 12.95971 |
| `r_two.inp`, second step, node 22, U3, t = 0.001 | same as node 101, -0.0162323 | -0.0249411 | -0.0162323 |

`b_equation.inp` and `c_rigid.inp` are decks by sandervdbroek from issue 299 (`mdk_eq2` and `mdk_rigid`). He also published the values 18.99975 and 12.95971 from the runs that did not crash. `r_two.inp` is mine.

**The same model in the preprocessors.** A cantilever of five C3D8I with a rigid end, turned by a constant moment of 1; a `*FREQUENCY` step and two `*MODAL DYNAMIC` steps. U3 of the end nodes after the second modal step. All of them must move like the reference node, -0.016232. Solver: 2.24 and master `ca981bc` without patches (same values), and master with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | C3D8I | -0.019741 and -0.012724 | -0.016232 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | C3D8I | -0.019741 and -0.012724 | -0.016232 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | C3D8I | -0.019741 and -0.012724 | -0.016232 |

All decks have the same nodes, elements, supports and loads, so they give the same values. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [modal.geo](preprocessors/modal.geo); the other cards are AI-written. FreeCAD 1.1.4 writes no `*MODAL DYNAMIC` step. Mecway 37 writes one step only, this model has three.

**Limits.** Not tested: a rigid body or coupling whose rotation is free in an NLGEOM step before the modal step. The result may then be wrong without a message; fix these rotations with `*BOUNDARY` or check the result.
