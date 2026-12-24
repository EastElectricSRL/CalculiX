# PaStiX with *UNCOUPLED TEMPERATURE-DISPLACEMENT

[Forum topic 4430](https://calculix.discourse.group/t/4430)

**Symptom.** With contact friction or network elements ccx stops, or gives a wrong force with "Job finished". Only with PaStiX.

**Cause.** `src/pastix.c`, `pastix_csc_conversion`: the upper triangle of the merged unsymmetric matrix is read at the wrong place.

**Change.** One line, the same in `src/pastix.c` and in the PaStiX 6.4.0 file in `cmake/compat`.

**Check.**

| deck | right value |
|---|---|
| `two_cubes_friction.inp` | force at TOP -22860 (by hand) |
| `four_cubes_gas.inp` | gas 278.46, 258.58, 240.23, 223.29 (by hand) |
| `two_cubes_silent.inp` | force at TOP -29436 (SPOOLES); 2.24 with PaStiX gave +3301 |

ccx 2.22 with SPOOLES gives -22860 in the first deck.

**Limits.** Tested on Linux aarch64 only. The full test suite was run on master, not on 2.24; both files are the same there.
