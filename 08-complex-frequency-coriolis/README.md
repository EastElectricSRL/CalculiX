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

**The same model in the preprocessors.** Five C3D8 blocks on an axis which rotates with 30 rad/s, each held at its base, with a rigid top that can only move in x and y. Without rotation the frequencies are sqrt(3G/rho)/h = 1000, 1100, 1200 and 1300 rad/s, each twice; the fifth block is very stiff (20000). With rotation, theory gives these values minus and plus 30. The first 6 are 970, 1030, 1070, 1130, 1170 and 1230 rad/s. The table gives the values of step 3, `*COMPLEX FREQUENCY, CORIOLIS`, in rad/s. Solver: 2.24 and master `ca981bc` without patches (same values), and master with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | C3D8 | 970, 1030, 1070, 1130, 1170, 1330 | 970, 1030, 1070, 1130, 1170, 1230 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | C3D8 | 970, 1030, 1070, 1130, 1170, 1330 | 970, 1030, 1070, 1130, 1170, 1230 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | C3D8 | 970, 1030, 1070, 1130, 1170, 1330 | 970, 1030, 1070, 1130, 1170, 1230 |

All decks have the same nodes, elements, supports and loads, so they give the same values. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [spin.geo](preprocessors/spin.geo); the other cards are AI-written. Without the patch 1230 and 1270 are missing and 1330 takes the sixth place, without a message. FreeCAD 1.1.4 and Mecway 37 write no `*COMPLEX FREQUENCY` step.

**Limits.** A rigid body mode gives a small value, not exactly 0. The full test suite was run on master with this patch alone; on 2.24 only rotor decks with it alone, and the suite with all patches together. The first complex frequency in `rotor2.dat` now differs from `test/rotor2.dat.ref`, which the patch does not replace.
