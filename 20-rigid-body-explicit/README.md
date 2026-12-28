# Rigid bodies on shells and beams in explicit dynamics

[Issue 59](https://github.com/Dhondtguido/CalculiX/issues/59), [issue 367](https://github.com/Dhondtguido/CalculiX/issues/367)

Reported by FEA-eng (issue 59) and sandervdbroek (issue 367, membranes). For trusses sandervdbroek found the cause: `gen3dtruss.f` adds an equation against rotation about the truss axis, and it depends on other equations (comment of 3 November 2026 in issue 59).

**Needs.** [03-rigid-body-mpc](../03-rigid-body-mpc/README.md), [09-coupling-on-edges](../09-coupling-on-edges/README.md), [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md), [18-dynamic-reduced-elements](../18-dynamic-reduced-elements/README.md), [19-initial-velocity](../19-initial-velocity/README.md). Apply all in the order of their numbers, this one last. If a `*DYNAMIC` step follows a static one, ccx can stop, crash or give NaN without [30-dynamic-after-static](../30-dynamic-after-static/README.md); add it too, with the patches it needs (12, 14, 15).

**Correction (28 December 2026).** The patch in this folder now contains the correction. If you applied patch 20 before this date, add only `correction-explicit-not-finite.patch` (the same file for v2.24 and master); do not use it together with the new patch. What was wrong: in some models an explicit step gave NaN, and ccx ended with "Job finished" and exit code 0. I found this for beams with a static step before the explicit one. The official program stops there with "singular system of equations"; with patch 16 (and 20) it ran on and gave NaN. Two changes belong together:

- [30-dynamic-after-static](../30-dynamic-after-static/README.md) removes the cause, and these models give the right results.
- The correction here stops ccx with a message (exit code 201) in the first increment in which the solution is not finite, whatever the reason.

Finite results do not change. NaN with exit code 0 in explicit steps was reported before by sandervdbroek, with other causes: [issue 217](https://github.com/Dhondtguido/CalculiX/issues/217) and [issue 289](https://github.com/Dhondtguido/CalculiX/issues/289). I did not find a proposal for a general stop; the correction is my own.

**Symptom.** ccx stops with a `*RIGID BODY` on shells, beams, trusses or plane elements in `*DYNAMIC, EXPLICIT`. With a force or an `*EQUATION` the mass can be wrong.

**Cause.** The equations of the expanded nodes give a mass matrix that is not diagonal; the other terms are dropped.

**Change.** The equations are replaced by equivalent ones for which the mass stays diagonal (`src/gen3dexplicit.f`, new).

**How the code works.**

- `gen3dexplicit.f` (new) writes each corner displacement as the node value plus or minus new unknowns. The signs in `is` make the mixed mass terms cancel.
- `checkexplmpc.c` (new) replaces the general stop in `nonlingeo.c`. It accepts only equations which lose no mass term.
- `iexpl` is a new argument down to `gen3dtruss.f`: there the equation against rotation about the truss axis is left out.
- `save trussexpl` keeps this for the next steps: another procedure then stops with a message. `data` gives it a start value, because after a restart the first call is not in step 1.
- `RENEW` of `adb` and `aub`: `remastruct.c` can change the number of unknowns, but does not resize these two in an explicit step.
- The check at the end of the explicit branch in `nonlingeo.c` (correction) reads the solution once per increment. An explicit step usually solves no system of equations and has no convergence check, so nothing else would notice NaN.
- `rigidnope.f` (new) replaces three equal `if` blocks; it also knows shells, beams and plane elements.

**Check.** `rigid_explicit.inp`, by hand U1 = 0.0125. ccx 2.22 and 2.24 stop; patched 0.0125.

For the correction:

| deck | right | 2.22 and 2.24 | patches 01 to 28 before the correction | corrected |
|---|---|---|---|---|
| `beam_static_explicit.inp`, U3 of the tip after half a period and after one period | -5.67 and -1.92 (by hand); -5.60 and -1.92 (solid elements) | "singular system of equations" | NaN, exit code 0 | with patch 30: -5.58 and -1.93 |
| `block_plane_explicit.inp` (`*MPC, PLANE`) | not possible in an explicit step, see the deck | NaN, exit code 0 | NaN | stops with a message, exit code 201 |

I tested the correction together with patches 01 to 04 and 07 to 28, the correction of patch 12 and an earlier version of patch 30 that differs in a few lines, on Linux x86_64 with PaStiX 6.5 and one thread: 1398 small models with beams, shells and rigid bodies give identical `.dat` files with and without it. In the full test suite it stops no deck. This set also had one correction of patch 27 that is not published yet. I did not compile it together with 29, and not on aarch64. The small file also applies to the official source, but I did not compile it there.

**Limits.** The correction does not notice a result that is wrong but finite. `*MPC, PLANE` and `STRAIGHT` in an explicit step are still not possible. A rigid body on a layer that is also tied with `*TIE` still stops with a message. The stop for trusses in a later step is not made after a restart: `trussexpl` is not in the restart file. For a nodal force on S6, S8 or S8R in explicit dynamics use [24-force-on-quadratic-shells-explicit](../24-force-on-quadratic-shells-explicit/README.md), too.
