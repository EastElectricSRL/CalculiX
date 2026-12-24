# *COMPLEX FREQUENCY, CORIOLIS

[Forum topic 4424](https://calculix.discourse.group/t/4424)

**Symptom.** Wrong or missing eigenvalues, exit code 0. `test/rotor2` can change from run to run.

**Cause.** `src/coriolissolve.f` searches the roots one by one from starting values. It can miss roots or accept a value that is no root.

**Change.** One call of LAPACK `dgeev` gives all roots. Only `coriolissolve.f` changes.

It replaces the patches I posted in the topic; do not combine them. The CalculiX authors may solve it in another way.

**Check.** Lowest values, step 3:

| deck | exact | 2.22 |
|---|---|---|
| `coriolis_twins.inp` | 970, 1030, 1170, 1230 | 959.5, 970, 1030, 1059.5 |
| `coriolis_skip.inp` | 950, 1050, 1150, 1250 | 1050, 1150, 1350, 2150 |

Patched: exact.

**Limits.** A rigid body mode gives a small value, not exactly 0. The full test suite was run on master; on 2.24 only rotor decks. The first line of `rotor2.dat` now differs from `test/rotor2.dat.ref`, which the patch does not replace.
