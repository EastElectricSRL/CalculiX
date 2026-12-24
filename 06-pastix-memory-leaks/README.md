# Two memory leaks in src/pastix.c

I found no issue for them.

**Symptom.** Memory use grows each time PaStiX falls back to double precision, or returns a solution with NaN.

**Cause.** `src/pastix.c` returns without freeing a copy of the right hand side: `b_backup` in `pastix_main_generic`, `b` in `pastix_solve_generic`.

**Change.** One `SFREE` in each place. Results do not change.

This is for PaStiX4CalculiX. For PaStiX 6.4.0 see [pull request 352](https://github.com/Dhondtguido/CalculiX/pull/352).

**Check.** I have no small deck of my own. Run `axiplane`, `leifer2` or `load1` from the `test` folder with `CCX_LOG_ALLOC=1` and compare the allocated and freed addresses. A ccx with SPOOLES cannot show it.

**Limits.** `test/truss2` stops with an error by itself and then still leaves memory allocated.
