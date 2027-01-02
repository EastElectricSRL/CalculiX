# Missing or wrong eigenvalues in *FREQUENCY

[Forum topic 4428](https://calculix.discourse.group/t/4428)

Disla pointed to [topic 1073](https://calculix.discourse.group/t/1073), where similar symptoms were reported before. For `*BUCKLE`, sandervdbroek proposed a check of the results ([pull request 273](https://github.com/Dhondtguido/CalculiX/pull/273)) and victorkemp a search for the shift ([pull request 44](https://github.com/Dhondtguido/CalculiX/pull/44)); this patch does not cover `*BUCKLE`.

**Correction (28 December 2026).** The patch in this folder now contains the correction. If you applied patch 27 before this date, add only `correction-eigencheck.patch` (the same file for v2.24 and master); do not use it together with the new patch. The earlier patch had three errors. In the first two the result was worse than with the official program:

- **One element in the cross section** (C3D20R bar, S8R strip): right eigenvalues could be replaced by wrong negative ones, with a warning. Such models have modes with neither stiffness nor mass. They are now removed (at most 20); a message on the screen tells how many.
- **More eigenvalues requested than the model has** (small models of C3D8R, S4R, CPS4R): right values could be lost behind huge wrong ones, with a warning. The list now ends at the number of finite eigenvalues, with a message on the screen. The official program prints huge wrong values there, too.
- **External solver library**, for example our connector: segmentation fault, or a count for another matrix, without a message. Now there is no count, and the `.dat` file says so.

If a `*FREQUENCY` step with the earlier patch gave a warning in the `.dat` file, please repeat it. I found these errors in my own patch. One case is still open, see the first point of "Limits".

**Symptom.** `*FREQUENCY` can skip an eigenvalue, or give a wrong one, without a message. Typical cases: a double frequency of a symmetric part appears once; a negative eigenvalue is missing. Steps which use the modes are then wrong too.

**Cause.** ARPACK works with the fixed shift `sigma=1` (`src/arpack.c`, `src/arpackcs.c`).

- It returns the eigenvalues closest to 1. A large negative one is far away and is skipped.
- It starts from one vector. In exact arithmetic it finds only one copy of a multiple eigenvalue.
- Rounding errors disturb it if the structure is free or very thin, or if the eigenvalues are small in the units used.

**Change.** The first ARPACK calculation is as before. Then the new routine `eigencheck` checks the list with K and M, searches for missing eigenvectors and, with SPOOLES and PaStiX, counts the eigenvalues. A list which passes is not changed. Else it is corrected. If doubt remains, there is a warning on the screen and in the `.dat` file.

**How the code works.** `arpack.c` and `arpackcs.c` call `eigencheck` after `dseupd`. Its steps 1 to 8 are described at the top of `src/eigencheck.c`. The count is the number of negative pivots of K-tau*M (Sylvester).

| construction | why |
|---|---|
| `goto arpack_newshift` (`arpackcs_newshift` in `arpackcs.c`) | return value 1 means: factorize again with the new `sigma`. A loop would indent more than 250 unchanged lines. `readfrd.c` also uses `goto`. |
| `&nev`, `&ncv` | a repeated calculation may ask for more values; the user's numbers are restored at the end; `nev` is smaller if the model has fewer finite eigenvalues |
| `&scheck` (`double **`) | `eigencheck` allocates this field, may move it with `RENEW`, needs it in the next call and frees it in the last one; compare `nodempcp` in `nonlingeo.c` |
| `ieig[12]` | counters kept between the calls, reset at the end |
| `long long n` | sizes like `(2*nev+30)*neq` can exceed a 32-bit `ITG`; `arpack.c` does the same for `z` |
| `RENEW(z,...)` | only `nev` of the `ncv` columns are needed; `arpackcs.c` keeps one more if `nev` is odd, because its loop on double modes reads it |
| `nostop` in `spooles.c` | `factor` calls `exit` for a singular matrix; during the count it must return |
| `addprod` | sum of products in twice the working precision; the order of the operations matters |
| `pastix_inertia` twice | `cmake/compat` has its own copy of `pastix.c` |

**Check.** `disc_2_x.inp` and `disc_2_y.inp`: a disc fixed at its hole, two frequencies requested, then `*STEADY STATE DYNAMICS` with a force of 1 N in one of two points 90 degrees apart. By symmetry the first frequency is double and both decks must give the same amplitude.

| result | right value | 2.22 and 2.24 (SPOOLES) | patched (SPOOLES, PaStiX) |
|---|---|---|---|
| frequencies, Hz | two equal | 1653, 1751 | 1653, 1653 |
| amplitude at the loaded point, 1653 Hz, `disc_2_x.inp`, mm | same as `disc_2_y.inp` | 0.00438 | 0.01439 |
| amplitude at the loaded point, 1653 Hz, `disc_2_y.inp`, mm | same as `disc_2_x.inp` | 0.01061 | 0.01439 |

With three frequencies requested, ccx gives 0.01463 mm in both directions, with and without the patch.

`beam_sens_freq_coord2.inp` of the test suite has the eigenvalue -1.25111e14 (complete solution of the matrices with LAPACK). Without the patch it is missing. With the patch it is found, with a warning that the stiffness matrix is not positive definite. So the list differs from the reference file; the same holds for `beam_sens_freq_coord3.inp`. The lists of `segmentbeam.inp`, `segmenttet.inp` and `fullseg.inp` change too (double eigenvalues).

For the correction (by hand: see the decks):

| deck | by hand | 2.22 | earlier patch 27 | corrected |
|---|---|---|---|---|
| `bar_frequency.inp`, C3D20R, first two eigenvalues | 2.140E8 twice (Bernoulli) | 2.13796E8 twice | -8.15E8, -6.96E8, warning | 2.13796E8 twice |
| `bar_mass_2_3.inp`, C3D8R, 3 requested | 2 values: 1.847708E11, 6.276768E12 | -9.36E24, then the two right values | not run separately | the two right values |

I tested the correction on Linux x86_64 with PaStiX and one thread, together with patches 01 to 04 and 07 to 28. On 1230 small models with a dense solution of the same matrices, 897 lists were right without patch 27, 1123 with it and the first change, 1168 with the second one. No list which was right without patch 27 is wrong with the correction in this set. Not tested: SPOOLES, aarch64, and together with 29 and 30.

**The same model in the preprocessors.** A disc 100 x 3 mm, fixed at its hole of 20 mm, two frequencies requested, in Hz. The lowest one is double. Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | C3D20 | 1652.5, 1751.3 | 1652.5, 1652.5 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | C3D20 | 1550.0, 1658.5 | 1550.0, 1550.0 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | C3D20 | 1535.6, 1638.9 | 1535.6, 1535.6 |
| [Mecway 37](preprocessors/mecway-37.inp) | C3D20 | 1550.0, 1658.5 | 1550.0, 1550.0 |

The gmsh deck has its mesh from [disc.geo](preprocessors/disc.geo); the other cards are AI-written. The meshes are regular, so the two frequencies are exactly equal. With a free mesh (C3D10 from gmsh and FreeCAD) they differ a little and both are found without the patch. The meshes are coarse; the values of the programs are not meant to be compared with each other. The Mecway deck uses the mesh from gmsh.

**Limits.**

- **Still open:** if a part of the model is much lighter or much softer than the rest (density ratio of about 1E-10 or smaller, ratio of the moduli of about 1E-12 or smaller), and at least as many eigenvalues are requested as the rest of the model has, right values can be lost although the official program gives them. Mostly there is a warning; in a few cases there is only the `*ERROR` of ARPACK or an `*INFO` message. In a few of these cases ccx crashes where the official program does not: `dseupd` writes behind the end of `d` after `info=-9999`. This error is in the official program, too; the patch meets it more often. fgr named the allocation of `d` in `arpack.c` as the cause and gave a quick fix ([topic 4201](https://calculix.discourse.group/t/4201/13)); davidosterberg described memory corruption after `info=-9999` and proposed a change ([issue 382](https://github.com/Dhondtguido/CalculiX/issues/382), [pull request 383](https://github.com/Dhondtguido/CalculiX/pull/383)). For such models request fewer eigenvalues than the rest of the model has.
- With an external solver library a missing eigenvalue far from the shift can stay undetected.
- Only `*FREQUENCY` is checked, not `*BUCKLE`. Solvers other than SPOOLES, PaStiX and PARDISO get no check and no message.
- Steps with an unsymmetric matrix (contact with friction) are not checked and get no message.
- PARDISO has no count, and this branch was not run. The same holds for a ccx with both PARDISO and PaStiX. A missing eigenvalue is searched for, but in general its absence is not proven; a message says so.
- Thin plates with a/t from 3000 (a: length, t: thickness): rounding changes the low frequencies, with or without the patch: by some thousandths at a/t = 3000, by several percent or more at a/t = 10000. A message about rounding errors comes only if the estimated effect is larger than 1 %.
- With SPOOLES and PaStiX too the count can be impossible (`beamfsh1.inp`: singular matrix or replaced pivots; modes with neither stiffness nor mass; an external solver library); a message says so.
- The count shows that no eigenvalue is missing below tau. It does not show that each value is accurate.
- If the first ARPACK calculation fails, its values are not checked. The usual `*ERROR` is printed.
- Modes of a multiple frequency may be combined differently than before. Any such combination is right.
- The check needs more solutions, at least one more factorization for the count, and memory for about 2*nev+60 vectors (cyclic symmetry: 3*nev+60). If all wanted eigenvalues are below 2, the calculation is always repeated with another shift.
- Do not compile `eigencheck.c` with `-ffast-math`. If the processor has fused multiply-add, use `-ffp-contract=off` with gcc: `addprod` needs separate operations.
