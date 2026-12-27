# Equations and rigid bodies in several steps

[Issue 226](https://github.com/Dhondtguido/CalculiX/issues/226), [issue 325](https://github.com/Dhondtguido/CalculiX/issues/325)

**Needs.** [03-rigid-body-mpc](../03-rigid-body-mpc/README.md), [09-coupling-on-edges](../09-coupling-on-edges/README.md), [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md), [14-rotations-in-several-steps](../14-rotations-in-several-steps/README.md). Apply all in the order of their numbers, this one before the last.

**Correction (28 December 2026).** The patch in this folder now contains the correction. If you applied patch 12 before this date, add only `correction-dynamic-steps.patch` (the same file for v2.24 and master); do not use it together with the new patch. The earlier patch gave a wrong result in this case: `*KINEMATIC` or MEANROT (a moment or rotation on a beam or shell), and a `*DYNAMIC` step after another step. In an explicit step the model did not move, without a message; an implicit step crashed, and so did a step with `*COUPLED` or `*UNCOUPLED TEMPERATURE-DISPLACEMENT`. If you used patch 12 for such models, please repeat these calculations. In the official program the same error exists only if the first step is dynamic. sandervdbroek found its cause ([issue 233](https://github.com/Dhondtguido/CalculiX/issues/233)) and corrected implicit steps ([pull request 258](https://github.com/Dhondtguido/CalculiX/pull/258)). The correction here is one line in `CalculiX.c`; it also covers explicit steps and can be used together with his.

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

**Check.**

| deck | right value | 2.22 | patched |
|---|---|---|---|
| `rigidturned.inp`, first eigenvalue | 1.0336E7 (same model, not turned) | 2.0439E7 | 1.0336E7 |
| `rigidshell1.inp`, step 2, node 2, U1 and U3 | -4.596977, 8.414710 (by hand) | stops | right |

Dynamic step after a static step:

| deck | right value, step 2, U1 of nodes 9 and 109 | earlier patch 12 | corrected |
|---|---|---|---|
| `static_explicit.inp` | 2.93793E-3 (official 2.24, and the bar without coupling) | 2.00000E-3, no message | 2.93793E-3 |
| `static_dynamic.inp` | 4.0E-3 (by hand) | crash | 3.999985E-3 |

The official test suite was run with 4 threads on both versions, twice with the correction and twice without it. The correction causes no difference; none of the decks with other values there reaches the new line.

**Limits.** It contains the idea of [pull request 252](https://github.com/Dhondtguido/CalculiX/pull/252) by sandervdbroek and changes the same lines; use one of the two. **Do not use it without [14-rotations-in-several-steps](../14-rotations-in-several-steps/README.md):** a model with a released edge then gives huge displacements without a message.
