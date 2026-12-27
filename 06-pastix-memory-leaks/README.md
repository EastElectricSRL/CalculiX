# Two memory leaks in src/pastix.c

Both leaks were found and first fixed by gebab88 for the PaStiX 6.4.0 interface: [pull request 352](https://github.com/Dhondtguido/CalculiX/pull/352), commits f0ee4ae and db1ed71. This patch puts the same two lines into `src/pastix.c`, the interface for PaStiX4CalculiX. His commit db1ed71 already says that `src/pastix.c` has the same code path.

**Symptom.** Memory use grows each time PaStiX falls back to double precision, or returns a solution with NaN.

**Cause.** `src/pastix.c` returns without freeing a copy of the right hand side: `b_backup` in `pastix_main_generic`, `b` in `pastix_solve_generic`.

**Change.** One `SFREE` in each place. Results do not change.

**How the code works.** Both fields are local copies, allocated with `NNEW` in the same routine. The `SFREE` at the end of the routine is not reached, because these branches return earlier.

In `pastix_main_generic` the new line comes after the recursive call. That call has its own `b_backup`, so nothing is freed twice. The branch for `rc == -2` needs no change: it does not return and reaches the `SFREE` at the end.

In `pastix_solve_generic` one `SFREE(b)` before the inner `if` serves both `return -1` and `return -2`. `b` is not used after it; the caller has its own copy, `b_backup`.

This patch is for PaStiX4CalculiX only. For PaStiX 6.4.0 use pull request 352 by gebab88.

**Check.** I have no small deck of my own. Run `axiplane`, `leifer2` or `load1` from the `test` folder with `CCX_LOG_ALLOC=1` and compare the allocated and freed addresses. A ccx with SPOOLES cannot show it.

**Limits.** `test/truss2` stops with an error by itself and then still leaves memory allocated.
