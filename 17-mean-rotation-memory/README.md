# Memory of mean rotation equations

[Issue 299](https://github.com/Dhondtguido/CalculiX/issues/299) (part), found and explained by sandervdbroek, and [forum topic 1156](https://calculix.discourse.group/t/1156)

**Needs.** No other patch.

**Needed by.** [25-equations-in-modal-dynamics](../25-equations-in-modal-dynamics/README.md). Useful with [14-rotations-in-several-steps](../14-rotations-in-several-steps/README.md), [15-shell-rotations](../15-shell-rotations/README.md), [16-beam-section-rotation](../16-beam-section-rotation/README.md), [23-restart-moments-axisymmetric](../23-restart-moments-axisymmetric/README.md), [53-round-beam-section](../53-round-beam-section/README.md).

**Symptom.** Crash in `*MODAL DYNAMIC` with a moment or a held rotation on a beam or shell, or in a step in which a moment is new.

**Cause.** `src/nonlinmpc.f` writes outside its fields: `nonlingeo.c` does not update their size and `dyna.c` passes null pointers.

**Change.** In `dyna.c` the fields are allocated as sandervdbroek proposed, with code, in [issue 299](https://github.com/Dhondtguido/CalculiX/issues/299). Thank you. In modal dynamics the mean rotation equations stay linear, as in the modes; this follows his remark in the [same issue](https://github.com/Dhondtguido/CalculiX/issues/299#issuecomment-6615778227) that the modes cannot follow changed coefficients. New here: the size is also updated in `nonlingeo.c`.

**How the code works.** `nonlinmpc.f` needs `aux(7*n)` and `iaux(2*n)`, n = terms of the longest equation.

- `nonlingeo.c` counts n, as the end of `cascade.c` does, because equations can be new in this step.
- `maxlenaux` is the allocated size. `maxlenmpc` cannot be used for this: `cascade.c` changes it.
- The size is checked before both calls in the increment, since `cascade.c` can run after each of them. `RENEW` is enough: `nonlinmpc.f` fills the fields before it reads them.
- `dyna.c` passes a copy of the labels, `labmpcupd`. `nonlinmpc.f` skips an equation with a blank label, so the mean rotation equations keep their coefficients. The other routines still get `labmpc`. Patch 25 removes these two calls.

**Check.**

| deck | right value | 2.22 | patched |
|---|---|---|---|
| `knotmodal.inp` | U3 = 0.06852 (direct integration) | crash | 0.06854 |
| `mpcfields.inp` | U3 between -0.0435 and -0.0405 (theory) | crash | -0.0428 |

**Limits.** `*MODAL DYNAMIC` with an `*EQUATION`, `*KINEMATIC` or `*RIGID BODY` on nodes which are knots needs [25-equations-in-modal-dynamics](../25-equations-in-modal-dynamics/README.md), too.
