# Changelog: CalculiX 2.24 fork with the solver plugin interface

Changes of the `cudss` branch (CalculiX 2.24 plus the optional solver plugin hook) relative to upstream CalculiX.
Versions follow Semantic Versioning; releases are tagged on the branch `cudss` as `cudss-host-v<version>` (for
example `cudss-host-v1.0.1`). Every entry names its scope from the modification policy in `GPU-SOLVER.md`: **Open**
(solver interface, checks, warnings, logging), **Gated** (precision, refinement, pivoting, solver selection) or
**Untouched** (elements, materials, contact, input cards). No change so far is in the Untouched scope.

All changes below are in the CMake build with PaStiX 6.4.0 (`cmake/compat/pastix/v6.4.0/pastix.c`, which CMake uses
instead of `src/pastix.c` when `PASTIX=ON`). A build with the Makefiles uses `src/pastix.c`, which has neither the
plugin hook nor the result check.

## [1.0.1] - 2026-12-19

Fixes the host side of ccx-cudss issue #1, reported by Martin Leskovjan: a wrong result without any warning on
ill-conditioned models, with or without a solver plugin. Affects upstream CalculiX 2.24 built with CMake and
PaStiX 6.4.0. Use it with ccx-cudss 1.0.1 (tag `v1.0.1`), which fixes the plugin side. Both must be updated: with
ccx-cudss 1.0.1 on the 1.0.0 host, the canary deck `thin_plate` (below the plugin's size threshold, so solved by the
host's PaStiX) still gave a tip deflection of 0.002 to 0.013 mm instead of 187.68 mm in five runs at the default
thresholds, with exit code 0 and no warning. The solver plugin interface is unchanged (version 1).

A version built on PaStiX 6.5.0 will follow shortly.

### Fixed
- *Scope: Open (check, warning) and Gated (precision).* **Wrong result without a warning on ill-conditioned models
  (thin plates).** Three causes in the PaStiX 6.4.0 interface:
  1. `PASTIX_MIXED_PRECISION` was never read by this interface (only `src/pastix.c` reads it), so every solve used
     single precision factors, also with `PASTIX_MIXED_PRECISION=0`.
  2. `pastix_solve_generic` ignored the outcome of the refinement: PaStiX returns success when the refinement stops at
     the iteration limit, and the only test was a NaN in the first entry of the solution.
  3. Nothing compared the solution with the system.
  Effect: on the canary deck `thin_plate` of ccx-cudss (plate 1000 x 100 x 1 mm, 3960 equations, the plate of the
  issue), the 1.0.0 host at its default settings gave a tip deflection of about 0.01 mm instead of 187.68 mm (CalculiX
  2.24 with PaStiX in double precision), with exit code 0 and no message. The value changes from run to run (0.009 to
  0.015 mm in four runs).
  Now every solve is checked (see Changed). A mixed precision solve that fails the check is redone in double
  precision. The default precision is unchanged (mixed, as upstream).
- *Scope: Open.* **Plugin results are checked by the host** with the same rule, single solves and solves on a kept
  factorization. A rejected plugin result is solved again by PaStiX, and the plugin is not asked a second time for that
  system. Plugin solves that cannot be checked, because the host matrix was already replaced, are counted and reported
  with a warning at the end of the run.
- *Scope: Open.* **Memory leaks after a rejected or NaN solve:** the first factorization was not freed before the
  double precision redo, and the copy of the right hand side leaked on every redo.
- *Scope: Open.* **Several right hand sides:** the zero test and the one-equation shortcut looked only at the first
  column, and a NaN or infinite column could be hidden in the check by a later finite column.

### Changed
- *Scope: Open (check, warning).* **Result check of every linear solve.** Measure: the larger of the global backward
  error `||b - A x||_2 / || |A||x| + |b| ||_2` and the row-wise one `max_i |r_i| / (|A||x| + |b|)_i`, threshold 1e-12
  (`CCX_VERIF_ACC`; 0 switches the check off, with a warning; values outside [0, 1) are refused). The global measure
  alone accepts a solution that is wrong in a soft block next to a stiff block (`tests/canary/formula.py` in
  ccx-cudss). Rows at noise level (`(|A||x|+|b|)_i <= 1000 eps (||A_i||_1 ||x||_inf + |b_i|)`) are measured against
  `(|A||x|)_i + ||A_i||_1 ||x||_inf`: unknowns below about 2e-13 of `max|x|` cannot be checked row by row, and the
  largest number of such rows per solve is printed at the end of the run. `CCX_VERIF_RULE=global` uses the global
  measure alone, with a warning, and also switches off the refinement below.
- *Scope: Gated (refinement), on by default.* A double precision solve that fails the rule gets up to 3 refinement
  steps on the FP64 residual, each kept only if the measure drops.
- *Scope: Open (warning).* **Two warning tiers** for a double precision solve that still fails:
  `result check: TO CHECK` (result kept, compare it with a reference or with the reactions) when only the row-wise
  measure fails, the global measure is below the threshold and the row-wise one is at most 1e-6; otherwise
  `*WARNING: RESULT NOT VERIFIED`.
- *Scope: Open (logging).* A summary line `result check: ...` at the end of the run (solves checked, redone in double
  precision, plugin results redone, kept with a warning, largest backward error of the kept results, row-wise
  refinement steps, results to check).
- *Scope: Gated (precision), opt-in.* `PASTIX_MIXED_PRECISION=0` now forces double precision; a value other than 0
  or 1 is reported.

### Added
- *Scope: Gated (refinement), opt-in.* `CCX_PASTIX_REFINE_STOP=rounding`: the refinement stops at the rounding level
  of `A x` (`8 eps || |A||x| + |b| || / ||b||` of the most demanding column, never below 1e-12) instead of the fixed
  target 1e-12, which most systems cannot reach (they then run all 50 steps). If the result check then fails, one
  more refinement with the fixed target follows. Default `fixed`: unchanged. A line
  `refinement: N steps in M PaStiX solves` is printed at the end in both modes. Idea and first patch:
  Martin Leskovjan.

### Known limitations
- Builds with the Makefiles (`src/pastix.c`) have neither the result check nor the solver plugin hook.
- A singular model (no supports) can pass the check with huge displacements.
- Rows at noise level cannot be checked row by row (their number is reported).
- An accepted solve is not an exact one: the error of the solution can be larger than the backward error by up to
  the condition number of the system.
- Five decks of the CalculiX test suite can end with exit code 0, no warning and a result outside the suite
  tolerance of CalculiX 2.24 with PaStiX in double precision: `circ10p`, `circ10dload`, `zerocoeff` (default mixed
  precision, and with every system on the GPU), `sens_modalstress` (with a solver plugin loaded) and `segmentbeam2`
  (occasionally, with more than one thread). Every linear solve in them passes the check (backward error below
  1e-14); the check bounds the backward error, not the error of the result, so it does not detect these
  differences. Plain CalculiX 2.24 shows differences of the same kind and size on these decks (for
  `sens_modalstress`: PaStiX on one thread); with every system on the GPU the values differ but are not larger. See
  "Known limitations" in `VALIDATION.md` of ccx-cudss.
- Upstream early returns (one equation, zero right hand side) can leave a first factorization unfreed, as upstream.

### Validation
- CalculiX test suite (643 decks), host 1.0.1 alone: 624 decks equal to the suite reference in the default mixed precision (629 equal to CalculiX 2.24 with PaStiX in double precision) and 626 with PASTIX_MIXED_PRECISION=0 (632); 0 crashes, 0 timeouts; 47 mixed precision solves failed the check and were redone in double precision; row-wise refinement (on by default) used in 8 decks; TO CHECK on 6 decks (7 in double precision), RESULT NOT VERIFIED on none. The suite was not run with the row-wise refinement switched off.
- Canary decks of ccx-cudss (`tests/canary`) on the host branch `cudss` at the commit that will be tagged
  `cudss-host-v1.0.1`: all checked decks within tolerance, with PaStiX at the default settings and with ccx-cudss
  1.0.1 forced onto the GPU.

## [1.0.0] - 2026-12-16 (commits d33560f, 92150f2, 8cbaf8b; tag `cudss-host-v1.0.0`)

### Added
- *Scope: Open.* Optional external sparse direct solver plugin (`CCX_SOLVER_PLUGIN`, `src/ccx_solver_plugin.h`): single solves and
  factorizations reused by many solves are offered to a shared library; PaStiX solves whatever the plugin declines.
- *Scope: Gated (opt-out).* With a plugin loaded, reused factorizations that stay on PaStiX run on one thread, to be reproducible
  (`CCX_PLUGIN_PASTIX_1THREAD=0` switches this off).
- `GPU-SOLVER.md`.

### Fixed
- *Scope: Open.* **Memory leak in `pastix_cleanup`:** the sparse matrix and the PaStiX instance were freed only when `redo` was
  set, so they leaked each time a factorization was reused. Effect: memory grew with every reused factorization in
  long nonlinear runs; results were not affected.
