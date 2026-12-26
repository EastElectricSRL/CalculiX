# PaStiX with *UNCOUPLED TEMPERATURE-DISPLACEMENT

[Forum topic 4430](https://calculix.discourse.group/t/4430)

**Symptom.** With contact friction or network elements ccx stops, or gives a wrong force with "Job finished". Only with PaStiX.

**Cause.** `src/pastix.c`, `pastix_csc_conversion`: the upper triangle of the merged unsymmetric matrix is read at the wrong place.

**Change.** One line, the same in `src/pastix.c` and in the PaStiX 6.4.0 file in `cmake/compat`.

**How the code works.** `au` holds the lower triangle, then the upper one. The long index is the start of the upper triangle:

| matrix | start |
|---|---|
| symmetric | 0 (the same values are used) |
| unsymmetric, as given by the caller | `*nzs3` |
| unsymmetric, merged with the previous pattern | `nzsTotal` |

The merge loop above writes to `auPtr[kTotal + nzsTotal]`, and then `au` points to `auPtr`. The old test `*nzs == *nzs3` does not say whether the matrix was merged. The flag `merged` does; the merge branch sets it, and the same line already uses it. The index of `aub` is changed too, but `aub` is read only if the matrix is not merged.

**Check.**

| deck | right value |
|---|---|
| `two_cubes_friction.inp` | force at TOP -22860 (by hand) |
| `four_cubes_gas.inp` | gas 278.46, 258.58, 240.23, 223.29 (by hand) |
| `two_cubes_silent.inp` | force at TOP -29436 (SPOOLES); master (ca981bc) with PaStiX gave +3301 in one run, with "Job finished" |

ccx 2.22 with SPOOLES gives -22860 in the first deck.

**Limits.** Tested on Linux aarch64 only. The full test suite was run on master with this patch alone, on 2.24 only with all patches together.
