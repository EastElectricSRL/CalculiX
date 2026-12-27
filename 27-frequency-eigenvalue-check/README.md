# Missing or wrong eigenvalues in *FREQUENCY

[Forum topic 4428](https://calculix.discourse.group/t/4428)

Disla pointed to [topic 1073](https://calculix.discourse.group/t/1073), where similar symptoms were reported before. For `*BUCKLE`, sandervdbroek proposed a check of the results ([pull request 273](https://github.com/Dhondtguido/CalculiX/pull/273)) and victorkemp a search for the shift ([pull request 44](https://github.com/Dhondtguido/CalculiX/pull/44)); this patch does not cover `*BUCKLE`.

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
| `&nev`, `&ncv` | a repeated calculation may ask for more values; the user's numbers are restored at the end |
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

**Limits.**

- Only `*FREQUENCY` is checked, not `*BUCKLE`. Solvers other than SPOOLES, PaStiX and PARDISO get no check and no message.
- Steps with an unsymmetric matrix (contact with friction) are not checked and get no message.
- PARDISO has no count, and this branch was not run. The same holds for a ccx with both PARDISO and PaStiX. A missing eigenvalue is searched for, but in general its absence is not proven; a message says so.
- Thin plates with a/t from 3000 (a: length, t: thickness): rounding changes the low frequencies, with or without the patch: by some thousandths at a/t = 3000, by several percent or more at a/t = 10000. A message about rounding errors comes only if the estimated effect is larger than 1 %.
- With SPOOLES and PaStiX too the count can be impossible (`beamfsh1.inp`: singular matrix or replaced pivots); a message says so.
- The count shows that no eigenvalue is missing below tau. It does not show that each value is accurate.
- If the first ARPACK calculation fails, its values are not checked. The usual `*ERROR` is printed.
- Modes of a multiple frequency may be combined differently than before. Any such combination is right.
- The check needs more solutions, at least one more factorization for the count, and memory for about 2*nev+60 vectors (cyclic symmetry: 3*nev+60). If all wanted eigenvalues are below 2, the calculation is always repeated with another shift.
- Do not compile `eigencheck.c` with `-ffast-math`. If the processor has fused multiply-add, use `-ffp-contract=off` with gcc: `addprod` needs separate operations.
