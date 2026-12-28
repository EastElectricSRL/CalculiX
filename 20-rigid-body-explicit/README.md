# Rigid bodies on shells and beams in explicit dynamics

[Issue 59](https://github.com/Dhondtguido/CalculiX/issues/59), [issue 367](https://github.com/Dhondtguido/CalculiX/issues/367)

Reported by FEA-eng (issue 59) and sandervdbroek (issue 367, membranes). For trusses sandervdbroek found the cause: `gen3dtruss.f` adds an equation against rotation about the truss axis, and it depends on other equations (comment of 3 November 2026 in issue 59).

**Needs.** [03-rigid-body-mpc](../03-rigid-body-mpc/README.md), [09-coupling-on-edges](../09-coupling-on-edges/README.md), [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md), [18-dynamic-reduced-elements](../18-dynamic-reduced-elements/README.md), [19-initial-velocity](../19-initial-velocity/README.md). Apply all in the order of their numbers, this one last. If a `*DYNAMIC` step follows a static one, ccx can stop, crash or give NaN without [30-dynamic-after-static](../30-dynamic-after-static/README.md); add it too, with the patches it needs (12, 14, 15).

**Symptom.** ccx stops with a `*RIGID BODY` on shells, beams, trusses or plane elements in `*DYNAMIC, EXPLICIT`. With a force or an `*EQUATION` the mass can be wrong.

**Cause.** The equations of the expanded nodes give a mass matrix that is not diagonal; the other terms are dropped.

**Change.** The equations are replaced by equivalent ones for which the mass stays diagonal (`src/gen3dexplicit.f`, new).

**How the code works.**

- `gen3dexplicit.f` (new) writes each corner displacement as the node value plus or minus new unknowns. The signs in `is` make the mixed mass terms cancel.
- `checkexplmpc.c` (new) replaces the general stop in `nonlingeo.c`. It accepts only equations which lose no mass term.
- `iexpl` is a new argument down to `gen3dtruss.f`: there the equation against rotation about the truss axis is left out.
- `save trussexpl` keeps this for the next steps: another procedure then stops with a message. `data` gives it a start value, because after a restart the first call is not in step 1.
- `RENEW` of `adb` and `aub`: `remastruct.c` can change the number of unknowns, but does not resize these two in an explicit step.
- `rigidnope.f` (new) replaces three equal `if` blocks; it also knows shells, beams and plane elements.

**Check.** `rigid_explicit.inp`, by hand U1 = 0.0125. ccx 2.22 and 2.24 stop; patched 0.0125.

**Limits.** A rigid body on a layer that is also tied with `*TIE` still stops with a message. The stop for trusses in a later step is not made after a restart: `trussexpl` is not in the restart file. For a nodal force on S6, S8 or S8R in explicit dynamics use [24-force-on-quadratic-shells-explicit](../24-force-on-quadratic-shells-explicit/README.md), too.
