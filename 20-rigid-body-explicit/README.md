# Rigid bodies on shells and beams in explicit dynamics

[Issue 59](https://github.com/Dhondtguido/CalculiX/issues/59), [issue 367](https://github.com/Dhondtguido/CalculiX/issues/367)

Reported by FEA-eng (issue 59) and sandervdbroek (issue 367, membranes). For trusses sandervdbroek found the cause: `gen3dtruss.f` adds an equation against rotation about the truss axis, and it depends on other equations (comment of 3 November 2026 in issue 59).

**Needs.** [03-rigid-body-mpc](../03-rigid-body-mpc/README.md), [09-coupling-on-edges](../09-coupling-on-edges/README.md), [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md), [18-dynamic-reduced-elements](../18-dynamic-reduced-elements/README.md), [19-initial-velocity](../19-initial-velocity/README.md). Apply all in the order of their numbers, this one last. If a `*DYNAMIC` step follows a static one, ccx can stop, crash or give NaN without [30-dynamic-after-static](../30-dynamic-after-static/README.md); add it too, with the patches it needs (12, 14, 15).

**Needed by.** [24-force-on-quadratic-shells-explicit](../24-force-on-quadratic-shells-explicit/README.md).

**Symptom.** ccx stops with a `*RIGID BODY` on shells, beams, trusses or plane elements in `*DYNAMIC, EXPLICIT`. With a force or an `*EQUATION` the mass can be wrong.

**Cause.** The equations of the expanded nodes give a mass matrix that is not diagonal; the other terms are dropped.

**Change.** The equations are replaced by equivalent ones for which the mass stays diagonal (`src/gen3dexplicit.f`, new).

**How the code works.**

- `gen3dexplicit.f` (new) writes each corner displacement as the node value plus or minus new unknowns. The signs in `is` make the mixed mass terms cancel.
- `checkexplmpc.c` (new) replaces the general stop in `nonlingeo.c`. It accepts only equations which lose no mass term.
- `iexpl` is a new argument down to `gen3dtruss.f`: there the equation against rotation about the truss axis is left out.
- `save trussexpl` keeps this for the next steps: another procedure then stops with a message. `data` gives it a start value, because after a restart the first call is not in step 1.
- `RENEW` of `adb` and `aub`: `remastruct.c` can change the number of unknowns, but does not resize these two in an explicit step.
- The check at the end of the explicit branch in `nonlingeo.c` reads the solution once per increment. An explicit step usually solves no system of equations and has no convergence check, so nothing else would notice NaN. ccx stops with a message (exit code 201) in the first increment in which the solution is not finite. sandervdbroek reported NaN with exit code 0 before, with other causes: [issue 217](https://github.com/Dhondtguido/CalculiX/issues/217) and [issue 289](https://github.com/Dhondtguido/CalculiX/issues/289).
- `rigidnope.f` (new) replaces three equal `if` blocks; it also knows shells, beams and plane elements.

**Check.** `rigid_explicit.inp`, theory U1 = 0.0125. ccx 2.22 and 2.24 stop; patched 0.0125.

Explicit step after a static step, and a model which is not possible in an explicit step:

| deck | right | 2.22 and 2.24 | patched |
|---|---|---|---|
| `beam_static_explicit.inp`, U3 of the tip after half a period and after one period | -5.67 and -1.92 (theory); -5.60 and -1.92 (solid elements) | "singular system of equations" | with patch 30: -5.58 and -1.93 |
| `block_plane_explicit.inp` (`*MPC, PLANE`) | not possible in an explicit step, see the deck | NaN, exit code 0 | stops with a message, exit code 201 |

Tested together with patches 01 to 04 and 07 to 28 on Linux x86_64 with PaStiX 6.5 and one thread: 1398 small models with beams, shells and rigid bodies give identical `.dat` files with and without the check for finite values, and in the full test suite the check stops no deck. I did not compile the check together with 29, and not on aarch64.

**The same model in the preprocessors.** The free rigid plate of `rigid_explicit.inp`: force 1 at the reference node, explicit, 0.1 s. U1 at the end, theory 0.0125. Solver: 2.24 and master `ca981bc` without patches (same values), and master with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | S4R | stops | 0.0125 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | S4R | stops | 0.0125 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | S4R | stops | 0.0125 |

All decks have the same nodes, elements, supports and loads, so they give the same values. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [free.geo](preprocessors/free.geo); the other cards are AI-written. FreeCAD 1.1.4 writes no `*DYNAMIC` step, and Mecway 37 only an implicit one.

**Limits.** The check does not notice a result that is wrong but finite. `*MPC, PLANE` and `STRAIGHT` in an explicit step are still not possible. A rigid body on a layer that is also tied with `*TIE` still stops with a message. The stop for trusses in a later step is not made after a restart: `trussexpl` is not in the restart file. For a nodal force on S6, S8 or S8R in explicit dynamics use [24-force-on-quadratic-shells-explicit](../24-force-on-quadratic-shells-explicit/README.md), too.

**If you applied this patch before 28 December 2026:** add only `correction-explicit-not-finite.patch` (the same file for v2.24 and master). Some explicit steps gave NaN and ended with exit code 0.
