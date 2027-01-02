# Equations and rigid bodies in several steps

[Issue 226](https://github.com/Dhondtguido/CalculiX/issues/226), [issue 325](https://github.com/Dhondtguido/CalculiX/issues/325)

**Needs.** [03-rigid-body-mpc](../03-rigid-body-mpc/README.md), [09-coupling-on-edges](../09-coupling-on-edges/README.md), [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md), [14-rotations-in-several-steps](../14-rotations-in-several-steps/README.md). Apply all in the order of their numbers, this one before the last.

**Needed by.** [15-shell-rotations](../15-shell-rotations/README.md), [16-beam-section-rotation](../16-beam-section-rotation/README.md), [23-restart-moments-axisymmetric](../23-restart-moments-axisymmetric/README.md), [24-force-on-quadratic-shells-explicit](../24-force-on-quadratic-shells-explicit/README.md), [30-dynamic-after-static](../30-dynamic-after-static/README.md), [53-round-beam-section](../53-round-beam-section/README.md), explicit-kinematic (not yet available, see the [manual](../MANUAL.md)).

**Symptom.** A frequency or linear step after an NLGEOM step gives wrong values without a message. An NLGEOM step after a linear step stops.

**Cause.** Equations that depend on each other are combined with the coefficients of another step. Published by sandervdbroek.

**Change.** They are combined again in every step. sandervdbroek proposed this first. Thank you. His [pull request 252](https://github.com/Dhondtguido/CalculiX/pull/252) does it for a linear step after an NLGEOM step; the lines in `CalculiX.c` which store the equations and copy them back follow his code. In issues [226](https://github.com/Dhondtguido/CalculiX/issues/226#issuecomment-6615768405) and [325](https://github.com/Dhondtguido/CalculiX/issues/325) he describes the solution for the opposite order. New here: both orders in one patch, restart, and the undeformed position for a step without `PERTURBATION` (`src/undeformedmpc.c`).

**How the code works.** The new lines act only if there are nonlinear equations. They are in `CalculiX.c` and in the new `undeformedmpc.c`.

- Before a linear step five fields are copied, and copied back after it. `cascade.c` changes `nodempc`, `coefmpc` and labels; `nonlinmpc.f` can also change the dependent term, so `ikmpc` and `ilmpc` are needed. The original code keeps `nodempcref` in the same way.
- `RENEW` comes before copying back, because `cascade.c` can enlarge the fields. `nodempcsav` is also the flag for copying back, so it is set to `NULL` after `SFREE`, which does not do this.
- `undeformedmpc.c` calls `nonlinmpc.f` with zero displacements. The caller has saved the fields before.
- It gets `&nk`, `&nmpc` and so on because it hands them to Fortran.
- `mpcdeformed` is 1 after a nonlinear step. It is also 1 after a restart, where the earlier steps are not known.

`CalculiXstep.c` is not changed.

For `*KINEMATIC` or MEANROT (a moment or rotation on a beam or shell) in a `*DYNAMIC` step after another step, one more line in `CalculiX.c` is needed. sandervdbroek found the cause ([issue 233](https://github.com/Dhondtguido/CalculiX/issues/233)) and corrected implicit steps ([pull request 258](https://github.com/Dhondtguido/CalculiX/pull/258)). The line here also covers explicit steps and can be used together with his.

**Check.**

| deck | right value | 2.22 | patched |
|---|---|---|---|
| `rigidturned.inp`, first eigenvalue | 1.0336E7 (same model, not turned) | 2.0439E7 | 1.0336E7 |
| `rigidshell1.inp`, step 2, node 2, U1 and U3 | -4.596977, 8.414710 (theory) | stops | right |

Dynamic step after a static step:

| deck | right value, step 2, U1 of nodes 9 and 109 | patched |
|---|---|---|
| `static_explicit.inp` | 2.93793E-3 (official 2.24, and the bar without coupling) | 2.93793E-3 |
| `static_dynamic.inp` | 4.0E-3 (theory) | 3.999985E-3 |

**The same model in the preprocessors.** A rigid plate 10 x 10. Step 1 is linear, step 2 is NLGEOM and turns the plate by 1 rad. U1 and U3 of the free edge at the end, theory -4.5970 and 8.4147. Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | S4 | stops in step 2 | -4.5970, 8.4147 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | S4 | stops in step 2 | -4.5970, 8.4147 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | S4 | stops in step 2 | -4.5970, 8.4147 |

All decks have the same nodes, elements, supports and loads, so they give the same values. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [rigid.geo](preprocessors/rigid.geo); the other cards are AI-written. FreeCAD and Mecway write one step only.

**Limits.** It contains the idea of [pull request 252](https://github.com/Dhondtguido/CalculiX/pull/252) by sandervdbroek and changes the same lines; use one of the two. **Do not use it without [14-rotations-in-several-steps](../14-rotations-in-several-steps/README.md):** a model with a released edge then gives huge displacements without a message.

**If you applied this patch before 28 December 2026:** add only `correction-dynamic-steps.patch` (the same file for v2.24 and master). Please repeat calculations with a `*DYNAMIC` or coupled temperature step after another step and `*KINEMATIC` or MEANROT: the model could stand still without a message, or ccx crashed.
