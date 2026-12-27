# *COMPLEX FREQUENCY, CORIOLIS

[Forum topic 4424](https://calculix.discourse.group/t/4424)

**Symptom.** Wrong or missing eigenvalues, exit code 0. `test/rotor2` can change from run to run.

**Cause.** `src/coriolissolve.f` searches the roots one by one from starting values. It can miss roots or accept a value that is no root.

**Change.** The idea is from Durbul ([forum topic 4424, post 2](https://calculix.discourse.group/t/4424/2)): rewrite the quadratic eigenvalue problem so that no Newton iterations are needed. My version does this with one call of LAPACK `dgeev`, which gives all roots. Only `coriolissolve.f` changes.

**How the code works.** With `l=i*w` the quadratic problem becomes a real standard one of order `2*nev`; the header of the routine gives the matrix.

- `a` and `b` are now real `(2*nev,2*nev)`. `complexfreq.c` allocates `4*nev*nev` doubles for each, exactly this size.
- `iter` and `temp` are not used, but stay in the list: `CalculiX.h` and `complexfreq.c` need no change.
- `dgeev` returns a complex vector in two columns, real part in `jmin`, imaginary part in `jmin+1`.
- `w` and `-conjg(w)` are the same motion, so one is kept. `eigb(j)=-1` marks a value as used or dropped.
- The largest component is scaled to 1, as in `dlz.f`.
- `work` (8*nev values) is allocated here: `temp` of the caller has 4*nev*nev values, which is too few for nev=1.

It replaces the patches I posted first in the topic; do not combine them. Durbul wrote that the CalculiX authors will probably solve it in this way too. If they do, use their version.

**Check.** Lowest values, step 3:

| deck | exact | 2.22 |
|---|---|---|
| `coriolis_twins.inp` | 970, 1030, 1170, 1230 | 959.5, 970, 1030, 1059.5 |
| `coriolis_skip.inp` | 950, 1050, 1150, 1250 | 1050, 1150, 1350, 2150 |

Patched: exact.

**Limits.** A rigid body mode gives a small value, not exactly 0. The full test suite was run on master with this patch alone; on 2.24 only rotor decks with it alone, and the suite with all patches together. The first complex frequency in `rotor2.dat` now differs from `test/rotor2.dat.ref`, which the patch does not replace.
