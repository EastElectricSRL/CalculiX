# Memory error in a linear or frequency step with MPCs

I found no issue for it.

**Symptom.** ccx can abort (for example "double free") in a `*STATIC` or `*FREQUENCY` step after a nonlinear step with contact, if equations and a rigid body depend on each other.

**Cause.** `src/cascade.c` can move the MPC fields. `linstatic.c`, `arpack.c` and `arpackcs.c` did not return the new addresses to `CalculiX.c`.

**Change.** The two fields are passed by address. No formula is changed. The patches for 2.24 and master are different.

**Check.** Look at the exit status: the `.dat` file is complete before the abort.

| deck | expected | 2.22 (Windows) | 2.24, master | patched |
|---|---|---|---|---|
| `mpcrealloc1.inp` | U1 = 0.01, finishes | aborts | aborts | finishes |
| `mpcrealloc2.inp` | finishes | aborts | aborts | finishes |

**Limits.** An unpatched ccx can also finish by chance. The changes in `arpackcs.c` and `CalculiXstep.c` have no test.
