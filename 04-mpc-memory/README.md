# Memory error in a linear or frequency step with MPCs

I found no issue for it.

**Symptom.** ccx can abort (for example "double free") in a `*STATIC` or `*FREQUENCY` step after a nonlinear step with contact, if equations and a rigid body depend on each other.

**Cause.** `linstatic.c`, `arpack.c` and `arpackcs.c` call `remastructar.c`, which calls `cascade.c`. There `RENEW` (realloc) can move `nodempc` and `coefmpc` to a new address. The routines received these pointers by value, so `CalculiX.c` kept the old address, used it and freed it again.

**Change.** The address of the two pointers is passed (`ITG **nodempcp`, `double **coefmpcp`), as the original code does for `kon` in these routines and for `nodempc` in `nonlingeo.c`. For a routine that only changes the values in a field, the pointer alone is enough. No formula is changed. The patches for 2.24 and master are different.

**How the code works.** Each routine copies the two addresses into the local pointers `nodempc` and `coefmpc` at the start, so all other lines stay as they were. Directly after `remastructar` it writes them back (`*nodempcp=nodempc;*coefmpcp=coefmpc;`), because no other call there can move the fields. I do not wait until the end of the routine, because `linstatic.c` has two `return`. If `remastructar` is not called, the addresses do not change.

`ipompc` and `labmpc` keep a plain pointer: `cascade.c` does not reallocate them.

**Check.** Look at the exit status: the `.dat` file is complete before the abort.

| deck | expected | 2.22 (Windows) | 2.24, master | patched |
|---|---|---|---|---|
| `mpcrealloc1.inp` | U1 = 0.01, finishes | aborts | aborts | finishes |
| `mpcrealloc2.inp` | finishes | aborts | aborts | finishes |

**Limits.** An unpatched ccx can also finish by chance. The changes in `arpackcs.c` and `CalculiXstep.c` have no test.
