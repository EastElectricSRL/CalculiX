# Changelog: CalculiX 2.24 fork with the solver plugin interface

Changes of the `cudss` branch relative to upstream CalculiX. The branch is based on upstream CalculiX master at
commit 8bfcb3c, which is version 2.24 plus three later upstream commits; "CalculiX 2.24 fork" is short for that.
Versions follow Semantic Versioning; releases are tagged on the branch `cudss` as `cudss-host-v<version>` (for
example `cudss-host-v1.0.1`). Every entry names its scope from the modification policy in `GPU-SOLVER.md`: **Open**
(solver interface, checks, warnings, logging), **Gated** (precision, refinement, pivoting, solver selection) or
**Untouched** (elements, materials, contact, input cards). No change so far is in the Untouched scope.

**Published versions: 1.0.0, 1.0.1 and 1.1.3.** Versions 1.1.0, 1.1.1 and 1.1.2 were not released separately: their
changes are first published as part of 1.1.3. They keep their own entries below because each was built and validated
on its own. The dates of the 1.1 entries are the days on which the version was built.

Except for one line in `src/pastix.c` (1.1.3), all changes below are in the CMake build with PaStiX 6.4.0 or, since
1.1.0, PaStiX 6.5.0
(`cmake/compat/pastix/v6.4.0/pastix.c`, which CMake uses instead of `src/pastix.c` when `PASTIX=ON`; the directory
keeps its name for both PaStiX versions). A build with the Makefiles, or with CMake and `PASTIX4CALCULIX=ON`, uses
`src/pastix.c`, which has neither the plugin hook nor the result check.

**No warranty.** This fork is free software under the GNU General Public License, version 2, as CalculiX is. It is
distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See `LICENSE`. The "Validation" paragraphs below are
measurements on our machines and our decks; they do not prove the result of any other model. Verify results that
matter against an independent reference.

Parts of the code and of the documents were written with AI assistance (Claude, Anthropic); the commits concerned
carry a `Co-Authored-By` line.

## [1.1.3] - 2026-12-23

Release of the solver connector, and the first published version of the 1.1 series: it contains everything listed
under 1.1.2, 1.1.1 and 1.1.0 below. Coming from 1.0.1, read all four entries; the change that touches the results of
most models is the refinement stop of 1.1.0.

The change of 1.1.3 itself: it fixes a wrong matrix in `*UNCOUPLED TEMPERATURE-DISPLACEMENT` steps with an unsymmetric
matrix. It is one line (plus comments) in each of `cmake/compat/pastix/v6.4.0/pastix.c` and `src/pastix.c`. The solver
plugin interface is unchanged (version 1); plugins need no rebuild; ccx-cudss 1.0.1 works with this version without
changes.

### Fixed
- *Scope: Open (solver interface).* **The upper triangle of a merged unsymmetric matrix was read at the wrong place.**
  CalculiX stores an unsymmetric matrix in one array `au`, the lower triangle first, the upper triangle from `nzs3` on.
  When a system has as many equations as the previous one, `pastix_csc_conversion` merges the two sparsity patterns
  into a new array with the upper triangle from `nzsTotal` on. The merge was right, but the copy into the matrix for
  the solver read the upper triangle at `nzs3` whenever `nzs` and `nzs3` differ. The values were wrong, and partly
  from outside the array. Now the offset is `nzsTotal` after a merge and `nzs3` otherwise.

  All three conditions are needed:
  1. a step `*UNCOUPLED TEMPERATURE-DISPLACEMENT`, steady state or transient (here the thermal and the mechanical
     system are solved one after the other from one array, so `nzs` and `nzs3` differ);
  2. an unsymmetric matrix: contact friction, contact damping with a tangent fraction (`*CONTACT DAMPING, TANGENT
     FRACTION=...`, also without friction), generic network elements (`TYPE=D`), or any network elements with
     `*STEP, THERMAL NETWORK`; the network cases also without any contact;
  3. a merge: with face-to-face contact, and without contact, from the second iteration of each system on; with
     node-to-face contact only in the first iteration of an increment, and only if the system solved before has the
     same number of equations.

  The matrix goes to PaStiX and to the solver plugin alike, so runs with ccx-cudss are affected too. The result check
  does not see the error, because it uses the same matrix. The comment at the top of the CMake file names only two of
  the four kinds of unsymmetric matrix; the list above is the complete one.
- **The same line in `src/pastix.c`,** the file that `src/Makefile_i8` compiles, and CMake with `PASTIX4CALCULIX=ON`.
  Up to now this file was the unmodified one of CalculiX 2.24. The CMake build with `PASTIX=ON` that `GPU-SOLVER.md`
  describes does not compile it. What was tested for it: see Validation.

### Affected versions
- This fork: 1.0.0 and 1.0.1, both published, with and without a plugin, and the unreleased 1.1.0 to 1.1.2. For 1.0.0
  this is read in the source, for the others also seen in runs, except 1.1.0, which has the same line.
- CalculiX 2.24 with PaStiX, where the line comes from: seen in runs with PaStiX 6.4.0 and with PaStiX4CalculiX. The
  line is also in CalculiX master at ca981bc. SPOOLES is not affected.

### Do old results have to be recomputed?
- Only runs that meet all three conditions and were solved with one of the versions above. Most of them stopped
  (exit code 5 or 201) or crashed (exit code 139).
- **A run that finished can be wrong: repeat it** with this version or with SPOOLES. With CalculiX 2.24 and
  PaStiX4CalculiX a two-element model ended with "Job finished" and a reaction force of 17 N instead of 44166 N in 12 of
  25 runs, and of 78 N in 12 of 12 runs of another series. With this fork we have not seen a wrong result at the end
  of a run (about 670 small affected models, 1.0.1 and 1.1.2; nearly all stopped), but cannot exclude it.
- CalculiX 2.24 with PaStiX is no reference for these models: it has the same error.
- All other results: not because of this error. Their matrices are the same as before.

### Known limitations
- As in 1.1.2, except that `src/pastix.c` now has the fix of this entry. It still has neither the plugin hook nor the
  result check, and the flag logic described under 1.1.2, Fixed, is unchanged there.
- The result check compares a solution with the matrix the solver was given. It cannot see an error made while that
  matrix is built, such as the one fixed here.
- With 4 threads the complex eigenvalues of the test-suite deck `rotor2` can differ by several percent from run to
  run, with exit code 0 and without a message (3.0 % and 4.6 % on two values, between two runs of 1.1.2). This is not
  new in 1.1.3 and not fixed by it.

### Validation
One aarch64 Linux machine (gcc 13.3), PaStiX 6.5.0 with the optional patch, the same build options and PaStiX build
as 1.1.2, `PASTIX_MIXED_PRECISION=0` unless stated. All object files except `pastix.c.o` and the build date are equal to
those of 1.1.2, apart from the build path. "Byte-identical" as in 1.1.1. The binary was built from the same source
files as in this release, except the documents, the PaStiX patch directory and `src/pastix.c`, none of which the build
reads.
- **Affected models against SPOOLES**, 8 small generated models (friction with face-to-face and node-to-face contact,
  steady state and transient, network elements without contact), without a plugin: 144 of 144 runs finish (1, 4 and 5
  threads, default and double precision, 3 runs each), and 80 of 80 in a second series (1 and 4 threads, 5 runs
  each). Largest difference from SPOOLES at the end of the run: 2.3e-14 of the largest value of a printed quantity.
  1.1.2 finishes 6 of 80 in the second series, all six on one model with node-to-face contact.
- **664 further small affected models**, one thread, without a plugin: 660 finish, at most 4.0e-11 from SPOOLES; the
  other 4 stop with exit code 201, with SPOOLES too.
- **Ten further models made for a second, independent check**, without a plugin, 1 and 4 threads: contact damping with a
  tangent fraction and no friction, network elements with and without friction and with `*STEP, THERMAL NETWORK`,
  friction in three steps, transient steps, uncoupled and coupled steps mixed, and two unaffected models. 20 of 20 runs
  finish, at most 1.9e-13 from SPOOLES. 1.1.2 stops on all eight affected models.
- **A larger affected model with ccx-cudss 1.0.1** (friction, face-to-face contact, steady state, 25376 equations; two
  runs with 4 threads, one with 5): all 12 systems of each run solved on the GPU, none redone by PaStiX, `.dat` files
  byte-identical to SPOOLES. 1.1.2 did not finish this model in 10 runs.
- **Three more large affected models with ccx-cudss 1.0.1,** 4 threads, two runs each: generic network elements without
  contact (34380 equations, steady state), friction (25376 equations, transient, two steps), and contact damping with a
  tangent fraction and no friction (25376 equations, transient). 6 of 6 runs finish, with every system solved on the
  GPU (18, 29 and 10 per run) and none redone by PaStiX. At the end of the run they are at most 9.3e-13 from SPOOLES
  (built from CalculiX master at ca981bc), apart from one temperature in one run that differs by one unit in the last
  printed digit. 1.1.2 finishes none of the three (one run each): exit code 201 on the network model, where the result
  check had accepted all 45 GPU solves, and a crash (exit code 139) on the other two.
- **The 8 small models with ccx-cudss 1.0.1 loaded** (1 thread once, 4 threads twice): 24 of 24 runs finish, at most
  3.8e-16 from SPOOLES at the end of the run. These systems are below the size threshold of the plugin, so PaStiX
  solves them.
- **Whole test suite, one thread, without a plugin:** exit codes, `.dat` and `.frd` files byte-identical to 1.1.2 on
  all 643 decks (5 of them write no `.frd`).
- **Whole test suite, 4 threads, without a plugin,** one run of 1.1.3 against two runs of 1.1.2: exit codes equal on
  all 643 decks. The `.dat` file differs on 199 and 196 decks, between the two runs of 1.1.2 on 193; the `.frd` file on
  79 and 74, between the runs of 1.1.2 on 78. Outside the tolerance of the suite: 7 and 5 decks, between the runs of
  1.1.2 7, all among the same 7 decks. On 3 further decks only the substructure matrix file `.mtx` differs, in all
  three comparisons.
- **With ccx-cudss 1.0.1 at its default thresholds, one thread:** the 23 decks of the suite that reach the GPU. (The
  other decks have systems below the size threshold or none; they were not run with the plugin loaded.) All finish,
  with the same number of GPU solves as 1.1.2 on every deck (74 single solves, 813 on kept factorizations). 6 solves
  were rejected by ccx-cudss in single precision and redone by it in double precision, the same as with 1.1.2; none
  was redone by PaStiX. 12 decks are byte-identical to 1.1.2 and 10 within the tolerance of the suite. On `rotor` the
  values of a double mode change places between runs, in 2 of 5 runs with either version.
- **Canary decks of ccx-cudss** (12, with the plugin, one thread): the 11 checked decks are within tolerance.
- **One-equation decks** (1.1.2): `contdamp1` and `dashpot5` with ccx-cudss loaded, 4 and 5 threads, task limit 256: all
  finish, files byte-identical to 1.1.2.
- **The conversion alone:** the function of each file, called with 160 000 random matrices and compared with a dense
  matrix built separately: none wrong; without the fix 23 279 wrong, all of them merged matrices with different `nzs`
  and `nzs3`. This was done for the CMake file of 1.1.3 and for both files of CalculiX 2.24 with the same change.
- **`src/pastix.c`:** tested in CalculiX 2.24, not in this fork. 2.24 with this change and PaStiX4CalculiX finishes 20
  of 20 runs of 10 small models (8 of them affected; 1 and 4 threads), at most 2.2e-15 from SPOOLES, and 20 of 20 runs
  of the ten further models above, at most 1.9e-13. An eleventh model of the first set stops with SPOOLES too. With
  the same line changed, but without the comment, it finishes 171 of 171 affected models on one thread, at most
  4.7e-13 from SPOOLES. The file in this fork differs from the one in those 40 runs only in one comment line and
  compiles to a byte-identical object file with the flags of that build. It also compiles with the flags of
  `src/Makefile_i8`. Not done: a build of this fork with a Makefile or with `PASTIX4CALCULIX=ON`, and the test suite
  with this file.
- **x86-64:** 1.1.3 itself was not run there. 1.1.2 with the same correction, written in a slightly different way, was
  run on the machine described under 1.1.2 with two of the affected models (default and double precision with PaStiX,
  and every system sent to ccx-cudss 1.0.1 on an NVIDIA RTX A6000; 1 and 4 threads, 5 runs each): 60 of 60 runs finish,
  at most 7.9e-7 of the largest value of a field from SPOOLES on aarch64. 1.1.2 finishes 0 of 60. The test suite on
  one thread is byte-identical with and without the correction on all 643 decks.
- Not measured for 1.1.3: network elements with `*STEP, THERMAL NETWORK` on the GPU, macOS, PaStiX 6.4.0, unmodified
  PaStiX 6.5.0, the whole suite in the default mixed precision and with every system on the GPU.

## [1.1.2] - not released separately

Built and validated on 2026-12-22 (commit 895136b), but never released on its own: first published as part of 1.1.3.

Patch version of the solver connector: fix PaStiX instance/thread leak for one-equation systems; hangs under process
limits. It is one line (plus comments) in `cmake/compat/pastix/v6.4.0/pastix.c`. Results are unchanged against 1.1.1.
The solver plugin interface is unchanged (version 1); plugins need no rebuild; ccx-cudss 1.0.1 works with this version
without changes. New files: an optional patch for PaStiX with its license texts, which the CalculiX build does not read.

### Added
- *Scope: Open (speed, optional, outside CalculiX).* **The patch for PaStiX 6.5.0 that our builds of 1.1.0, 1.1.1 and
  1.1.2 use is published with 1.1.3:** `cmake/compat/pastix/patches/pastix-6.5.0-bcsc-parallel-init.patch`. It changes
  PaStiX, not CalculiX, is applied by hand before PaStiX is built, and is not needed to build or run this version.
  License: GNU LGPL version 3, as PaStiX. How to apply it: `GPU-SOLVER.md`, "Build and try". Measurements and limits:
  1.1.0, Known limitations.

### Fixed
- *Scope: Open (memory and thread release).* **A PaStiX instance and its worker threads were not freed when no solve
  of the data set had completed.** `pastix_cleanup` frees the previous matrix structure and PaStiX instance only when
  the flag `firstIter` is cleared, and the flag was cleared only at the end of a solve that completed (and on the
  NaN and mixed-precision redo paths). In three cases `pastix_solve_generic` returns without clearing it: a system of
  **one equation** (solved directly as `x = b / a`, PaStiX is not called), a **right hand side of zeros**, and a first
  solve that **fails** in PaStiX. In these cases the next `pastix_init` created a new instance while the old one,
  with its (threads - 1) idle worker threads, stayed allocated until the end of the run. The same returns are in the
  sources of 1.0.1 (its last known limitation) and of upstream CalculiX at commit 8bfcb3c; the figures below were
  measured with 1.1.1, 1.0.1 was not run on these decks.
  1. With one equation the flag is never cleared, so **every** solve leaks one instance. With one thread no worker
     threads exist and nothing visible happens. With more threads the process collects threads until it reaches
     a limit on the number of tasks (for example `TasksMax` of a systemd service or `ulimit -u`): with a limit of
     256 tasks it stopped after 83 solves with 4 threads and after 61 solves with 5 threads, then either waited
     forever or crashed (segmentation fault) inside PaStiX. Concerned are models whose linear system has exactly
     one unknown, such as a single spring or dashpot (the test-suite decks `contdamp1`, `contdamp2`, `contdamp3`,
     `dashpot5`, `dashpot6`, 201 solves each).
  2. A right hand side of zeros or a failed solve before the first completed one leaks one instance per call, up to
     the first completed solve: a few instances per run on the test-suite decks concerned. Largest number of threads
     in the process with 4 solver threads, 1.1.1 -> 1.1.2: `contact13` 15 -> 11, `modelchel3` 17 to 19 -> 11 to 15.

  Now `firstIter` is cleared right after `pastixInit()`: from there on an instance exists and `pastix_cleanup` has
  to free it. The other readers of the flag get the same meaning, "this data set has an instance":
  `pastix_csc_conversion` detaches a freed matrix array from the old structure before that structure is released
  (before, the old structure kept a dangling pointer, but it was never released), and `pastix_set_globals`, when
  it switches back to a data set, forces a full rebuild of the CSC arrays only for a data set without an instance;
  otherwise the conversion compares the sparsity pattern with the previous one and reuses it only if it is equal,
  so this decides speed, not the matrix. `pastix_main_generic`, when it switches a data set to double precision,
  forces that rebuild if an instance exists. Nothing that is factorized or solved changes: only when memory and
  threads are released.

### Do old results have to be recomputed?
- No. Runs that finished are not affected: the fix changes no number (see Validation). Runs that hung or crashed
  with several threads on a one-equation model can be repeated with this version, or with one thread on the version
  used before.
- Coming from 1.0.1: see also "Do old results have to be recomputed?" under 1.1.1.

### Known limitations
- As in 1.1.1, 1.1.0 and 1.0.1, except the last point of the 1.0.1 list (early returns that leave a factorization
  unfreed), which is fixed here.
- A one-equation model is now about 2 ms per solve slower on one thread (`contdamp1`, 201 solves: 0.10 s with 1.1.1,
  0.54 s with 1.1.2): the instance that used to be left behind is now finalized each time. With more than one
  thread 1.1.1 did not finish these models under a task limit. No slowdown was seen on the other decks.
- The build with the Makefiles (`src/pastix.c`, PaStiX4CalculiX) has the same flag logic and is not changed here.
- Wrong matrix in uncoupled temperature-displacement steps with an unsymmetric matrix: fixed in 1.1.3.

### Validation
One aarch64 Linux machine (gcc 13.3), PaStiX 6.5.0 with the patch named under 1.1.0, Known limitations, the
same build options and PaStiX build as 1.1.1, `PASTIX_MIXED_PRECISION=0`. "Byte-identical" as in 1.1.1.
- **One-equation decks under a task limit of 256** (`contdamp1`, `dashpot5`; 1, 4 and 5 threads; without a plugin
  and with ccx-cudss 1.0.1 loaded, default thresholds): 1.1.1 finishes on one thread only; with 4 and 5 threads it
  stops after 82 or 83 (4 threads), respectively 61 (5 threads) PaStiX instances, with 249 to 254 threads in the
  process, and hangs or crashes. 1.1.2 finishes every run with 201 instances; the largest thread count in the
  process is at most 17 (3 to 5 with one thread). The `.dat` files of the 4- and 5-thread runs pass
  `test/datcheck.pl` against the one-thread run and are in fact byte-identical to it, and the one-thread `.dat`
  files are byte-identical to 1.1.1. The same holds for `contdamp2`, `contdamp3` and `dashpot6` without a plugin.
- **Whole test suite, one thread, without a plugin:** exit codes, `.dat` and `.frd` files byte-identical to 1.1.1 on
  all 644 decks; the host checks the same 29604 solves.
- **Whole test suite, one thread, with ccx-cudss 1.0.1** at its default thresholds: exit codes equal on all 644
  decks; 633 decks byte-identical to one run of 1.1.1 and 632 to a second one, while two runs of 1.1.1 give 632;
  the decks that differ are the decks with mixed-precision GPU solves that also differ between two runs of one
  binary, with differences of the same size. Same counts of checked solves (29627) and of plugin solves.
  With every system on the GPU: exit codes equal on all 644 decks; 399 decks byte-identical to each of two runs of
  1.1.1, which agree with each other on 402; the same decks print `TO CHECK`; the same 181 kept factorizations with
  12931 solves, all checked. Three decks (`beammrlin`, `shell3`, and `segmentsmooth` at the default thresholds)
  differed from 1.1.1 by more than ten times the difference between the two 1.1.1 runs (at most 3.8e-8 of the
  largest value); six further runs of each binary give the same spread within 1.1.1 alone (3.5e-8, 1.5e-8, 2.5e-9).
- **Several threads on decks with a right hand side of zeros** (`substructure`, `contact13`, `thermomech2`,
  `modelchel3`, `contact15`; 4 threads, without a plugin): every run finishes with both versions; the `.dat` files
  are byte-identical or, on two decks, differ by at most 1.3e-12 of the largest value, as between repeated runs of
  one version with several PaStiX threads.
- **Kept factorization with plugins** (the 1.1.1 checks: a generated massless-contact deck, six test-suite decks
  with massless contact and three with cavity radiation; ccx-cudss 1.0.1, also made to fail on purpose): no solve
  unchecked, the same numbers of checked solves and PaStiX refactorizations as 1.1.1; result files byte-identical
  to 1.1.1 except two cavity-radiation decks (at most 2.7e-15 of the largest value, GPU run-to-run noise as in 1.1.1).
- **Canary decks of ccx-cudss** (12): without a plugin byte-identical to 1.1.1 (default and double precision);
  with ccx-cudss (default thresholds with `PASTIX_MIXED_PRECISION=0` and with the default mixed precision, and every
  system on the GPU) all within tolerance, with the run-to-run differences already seen between two runs of 1.1.1.
- **Second check** on a new sample of 59 test-suite decks with binaries rebuilt from the sources, one thread: without
  a plugin 59 byte-identical to 1.1.1; with ccx-cudss 1.0.1 58, as between two runs of 1.1.1. The deck that differs
  is `rotor2` in both pairs: by 8.6e-7 of the largest value between the versions in that run, where the two runs of
  1.1.1 differ by 1.4e-10. Six more runs of each binary all stay within 1.8e-10 of the CPU result, so the larger
  value is taken as rare run-to-run noise of the GPU solves; every solve passed the check.
- **x86-64** (one Linux machine: Intel Xeon of the Ice Lake generation, 8 virtual CPUs, gcc 13.3, OpenBLAS 0.3.28 with
  64-bit integers, PaStiX 6.5.0 with the optional patch, NVIDIA RTX A6000; `PASTIX_MIXED_PRECISION=0`), 643 decks:
  - one thread, without a plugin: exit codes, `.dat` and `.frd` files byte-identical to 1.1.1 on all decks. One deck
    (`cubesmortar2`) prints `RESULT NOT VERIFIED` (backward error 1.56e-11), with 1.1.1 too;
  - one thread, with ccx-cudss 1.0.1 at its default thresholds: exit codes equal to 1.1.1 on all decks, `.dat` files
    byte-identical on 638 and `.frd` files on 637, the others within the tolerance of the suite. Between two runs of
    1.1.2: 638 and 636, with `rotor` (a double mode) outside the tolerance;
  - 4 threads with a limit of 256 tasks: the whole suite ends. The five one-equation decks finish in 10 of 10 runs,
    with 1.1.1 in 0 of 10. Against one thread, 10 decks are outside the tolerance of the suite: `beamt6`,
    `circ10dload`, `circ10p`, `cousegcomp`, `induction2`, `rotor`, `rotor2`, `segment`, `segmenttemp` and
    `sens_modalstress`. All but `rotor2` were run 5 more times with 1.1.1 and with 1.1.2: both versions deviate on
    these nine. On `rotor2` one printed eigenvalue was off by 4.6 % in this run, see 1.1.3, Known limitations;
  - 1.1.1 with ccx-cudss and every system sent to the GPU, one thread, one run: 7 decks end with an error, the six of
    CalculiX 2.24 and `truss2`. Of the other 636, 10 are outside the tolerance of the suite against PaStiX alone:
    `beamfsh1`, `beamt6`, `circ10dload`, `circ10p`, `induction2`, `rotor`, `segment`, `segmenttemp`, `sens_modalstress`
    and `zerocoeff`;
  - a one-equation model is about 3.5 ms per solve slower than with 1.1.1 on one thread.
- Not measured for 1.1.2: macOS, the right-hand-side-of-zeros case on a model of our own. 1.1.2 was not
  built against PaStiX 6.4.0; the last version built and run on it is 1.1.1.

## [1.1.1] - not released separately

Built and validated on 2026-12-21 (commit 5d7770c), but never released on its own: first published as part of
1.1.3.

Patch version of the solver connector. The one change against 1.1.0 is a fix in
`cmake/compat/pastix/v6.4.0/pastix.c`. Without a solver plugin the program behaves exactly as 1.1.0. The solver
plugin interface is unchanged (version 1); plugins need no rebuild; ccx-cudss 1.0.1 works with this version without
changes.

### Fixed
- *Scope: Open (check, warning).* **Plugin solves on a kept factorization were not checked in explicit dynamics with
  massless contact.** In `*DYNAMIC, EXPLICIT` with `*CONTACT PAIR, TYPE=MASSLESS` a solver plugin factorizes the mass
  matrix once and serves every increment, while massless contact converts and factorizes its own matrix in a second
  PaStiX data set (CP) in between. The host counted that conversion as "the matrix the plugin factorized was
  replaced", although the two data sets keep their matrices apart. Consequences in 1.0.1 (and in 1.1.0), with any
  plugin that keeps a factorization:
  1. the plugin's solutions in these steps were not checked by the host; the run ended with
     `*WARNING: N plugin solves could NOT be checked (the host matrix had been replaced); check the results`;
  2. when the plugin failed or refused one of these solves, PaStiX could not refactorize: the plugin was asked for
     its last solution, which it keeps with a warning or answers by stopping the run (exit code 201), where
     CalculiX with PaStiX alone runs the deck.

  Now only conversions of the main (BASIC) data set are counted, and `pastix_solve` switches to that data set before
  it uses the matrix for the check or for the PaStiX refactorization. In these steps every plugin solve is checked
  (backward error at most 1e-12, as everywhere else), and a failed plugin solve is redone by PaStiX on the same
  matrix, as in a frequency step. Cavity radiation, the other user of the additional data sets, takes the same code
  path; no test-suite deck combines it with a kept factorization, so that combination is not measured on a deck.
- *Scope: Open (logging).* Where the main matrix really was replaced between the plugin factorization and a solve
  (no such sequence was found in the callers or in the test suite), the host now says so before it asks the plugin
  for its last solution: `solver plugin failed and the factorized matrix is no longer held by CalculiX:`
  `PaStiX cannot refactorize, the plugin is asked for its last solution` (two lines).

### Do old results have to be recomputed?
- Only runs **with a solver plugin** are concerned, and only those whose log ends with
  `plugin solves could NOT be checked`. Those solves were not verified by the host.
- On our decks (a generated deck and the six test-suite decks with massless contact, ccx-cudss 1.0.1) the unchecked
  solutions were correct: the result files of 1.1.1 are byte-identical to those of the version without the fix. That
  is a measurement on these decks, not a guarantee for another model: rerun with 1.1.3 if the result matters.
- Logs without that warning, and all runs without a plugin, are not affected by this fix.

### Known limitations
- As in 1.1.0 and 1.0.1.
- With more than one solver thread, and with the mixed-precision GPU solves of ccx-cudss, results are not
  reproducible bit for bit from run to run. This is not new.
- When a plugin fails in the middle of an eigenvalue iteration, PaStiX takes over and the iteration continues, so
  one iteration can hold solves of two solvers. Measured on one test-suite deck (`segmentface`: cyclic symmetry,
  rigid body modes, a matrix that is singular at rounding level) with a development build of this host and a test
  plugin made to fail at a chosen solve: with the failure at the third solve of the iteration, two eigenvalues
  differ by 4e-4 and 1.0e-3 from those of PaStiX alone, where the same plugin without a failure differs by
  2.6e-7; every solve of both solvers passed the result check (backward error at most 2.4e-15). With the failure
  at another solve the difference was 2e-6 or less. This is not fixed in 1.1.3 either.

### Validation
One aarch64 Linux machine (gcc 13.3), PaStiX 6.5.0 with the patch named under 1.1.0, Known limitations,
`PASTIX_MIXED_PRECISION=0`, one thread per run unless stated.
"Test suite" means all 644 `.inp` files in `test/`. "1.1.0" is the binary built from the commit before the fix.
"Byte-identical" means identical apart from the date and time lines CalculiX writes into the file headers.
- **Without a plugin:** on every test-suite deck the `.dat` and `.frd` files and the exit code are byte-identical
  to 1.1.0. The 12 canary decks of ccx-cudss (`tests/canary`) and 44 decks written by FreeCAD: byte-identical.
- **Massless contact with ccx-cudss 1.0.1** (a generated two-block deck with 9618 equations and the six test-suite
  decks with massless contact): with 1.1.0 1249 solves on a kept factorization were not checked by the host; with
  1.1.1 none, the host checks 1249 solves more, and none is rejected. The result files of 1.1.0 and 1.1.1 are
  byte-identical. On the three test-suite decks with cavity radiation nothing changes (the plugin keeps no
  factorization there).
- **Plugin made to fail on purpose** (acceptance threshold of ccx-cudss set to a value no solution can meet) on the
  seven massless-contact decks: with 1.1.0 the plugin's last solution was used 1249 times with a warning and PaStiX
  never took over; with 1.1.1 PaStiX refactorizes once per deck, no last solution is used, and the result files are
  byte-identical to a run without a plugin on six decks; the seventh differs by at most 5.5e-13 of the largest value
  of a result block, from its GPU solves outside the kept factorization.
- **Whole test suite with ccx-cudss 1.0.1:** exit codes equal to 1.1.0 on every deck. At its default size limit 633
  decks are byte-identical and 11 differ in one pair of runs, 632 and 12 in a second pair; two runs of one binary
  give the same (633 and 11 with 1.1.0, 632 and 12 with 1.1.1). The differences between the versions have the size
  of those between two runs of one binary: up to 3e-5 of the largest value in the file on one deck with complex
  eigenvalues (`rotor`), below 1e-8 on the others. With every system sent to the GPU the six massless-contact decks
  lose the warning (1049 unchecked solves -> 0); 400 to 402 decks are byte-identical between the two versions and
  402 between two runs of one binary. Here two runs of one binary already differ by up to a few 1e-2 on the two
  mesh refinement decks `circ10p` and `circ10dload`, by about 1e-3 on `segmenttemp` and `truss2` and by less than
  1e-4 on all others, with either version; the differences between the versions are of the same size. Five decks
  differ between the versions by more than ten times the difference between two runs of one binary; on these five
  the difference is small (at most 2.3e-10 of the largest value, one digit in the last printed decimal), and
  repeated single runs give the same spread with either version.
- **Matrix really replaced** (test hook, never part of a release, that converts another matrix right after the
  plugin factorization): replaced in the main data set, 1.1.1 warns exactly as 1.1.0 and does not check against the
  foreign matrix; converted in the second data set, as massless contact does, 1.1.1 checks every solve and all pass.
- **Default mixed precision** (`PASTIX_MIXED_PRECISION` not set), without a plugin, one thread: 40 test-suite
  decks, the seven massless-contact decks and the 12 canary decks give byte-identical result files with 1.1.0 and
  1.1.1. The whole test suite was not repeated in mixed precision for 1.1.1.
- **PaStiX 6.4.0:** 1.1.1 built against PaStiX 6.4.0 gives byte-identical result files to the build against
  PaStiX 6.5.0 on the same 59 decks (without a plugin, one thread, `PASTIX_MIXED_PRECISION=0`). The whole test
  suite was not repeated on 6.4.0.
- **Several threads:** three threads with ccx-cudss on seven massless-contact decks (the six of the test suite and
  a second generated deck with 7812 equations): the same behaviour and results as on one thread. Five threads: one
  further model of ours only. Not measured for 1.1.1: macOS. For x86-64 see 1.1.2.
- **Timing:** unchanged within the run-to-run spread on four generated models (about 20 s to 75 s per run).

## [1.1.0] - not released separately

Built and validated on 2026-12-19 (commit 87d6106), but never released on its own: first published as part of
1.1.3.

Built and tested on PaStiX 6.5.0 (CPU, static scheduler). The result check of 1.0.1 is unchanged: every linear
solve is accepted only when the larger of the global and the row-wise backward error is at most 1e-12. The solver
plugin interface is unchanged (version 1); ccx-cudss 1.0.1 works with this version without changes.

### Changed
- *Scope: Gated (refinement), on by default.* **The refinement stops at the rounding level of `A x`** instead of
  the fixed target 1e-12: `8 eps || |A||x| + |b| || / ||b||` of the most demanding column, never below 1e-12. If the
  result check then fails, one more refinement with the fixed target follows, as before. This was the opt-in
  `CCX_PASTIX_REFINE_STOP=rounding` of 1.0.1 (idea and first patch: Martin Leskovjan);
  `CCX_PASTIX_REFINE_STOP=fixed` now restores the 1.0.1 behaviour, and any other value is reported and treated as
  `rounding`. Systems that cannot reach 1e-12 used to run up to 50 GMRES steps for nothing (on the test suite at most
  about 6 % of the PaStiX solves): on the CalculiX test suite (643 decks, default mixed precision, the same binary
  with both settings) the refinement steps drop from 83 957 to 26 637 and the sum of the deck times from 425 s to
  263 s. The 1e-12 check is unchanged; `TO CHECK` appears on the same decks as 1.0.1.
  **The solution is no longer iterated down to the last digits.** On our generic models it differs from a 1.0.1
  solution by about 1e-10 (relative) on a static model and by up to about 1e-7 on buckling factors. On the
  ill-conditioned canary deck `thin_plate` (plate 1000 x 100 x 1 mm), solved by PaStiX, the tip deflection now
  differs from the reference by 2.6e-4 to 2.9e-4 (relative; tolerance of the canary 1e-3), where 1.0.1 gave 4e-6 to
  3e-5 and the fixed stop gives 1e-5 to 2e-5; the backward error is about 1e-16 in all cases. With every system on
  the GPU the deviation is up to about 3e-4 with both versions. On three test-suite decks a result changes visibly,
  see Known limitations. Use `CCX_PASTIX_REFINE_STOP=fixed` where the last digits matter.
  This is a Gated change that became the default although the test suite does not match CalculiX 2.24 in double
  precision on every deck: see Known limitations.
- *Scope: Open (build).* **PaStiX 6.5.0.** The interface (`cmake/compat/pastix/v6.4.0/pastix.c`) builds unchanged
  against PaStiX 6.5.0 (same API for everything it uses) and still builds against 6.4.0. PaStiX 6.5.0 is built with
  the same options as 6.4.0 (64-bit integers, Scotch, no MPI/PaRSEC/StarPU/CUDA for the CPU static scheduler); only
  the PaStiX option `PASTIX_WITH_FORTRAN` is now called `PASTIX_BUILD_FORTRAN`. The factorization times of 6.5.0 and
  6.4.0 are equal on our models, within the run-to-run spread.
- *Scope: Open (logging).* The PaStiX version the binary was compiled against is printed once per run
  (`PaStiX 6.5.0 (compiled against)`), and the line `refinement: N steps in M PaStiX solves, ...` at the end of
  the run names the stop in use.

### Known limitations
- As in 1.0.1.
- With the rounding-level stop three rounding-sensitive decks of the test suite differ from CalculiX 2.24 with
  PaStiX in double precision also with `PASTIX_MIXED_PRECISION=0`: `circ10p` and `circ10dload` (stress-based
  `*REFINE MESH`: the refined mesh follows the computed stresses, so a change in the last digits of the solution
  moves the new nodes and a nodal stress next to a badly shaped element changes by O(1)) and `sens_modalstress`
  (sensitivity of modal stresses, which also changes with the PaStiX thread count in plain CalculiX 2.24). The
  values are reproducible (10 of 10 runs, 2 threads) and every solve passes the check. With
  `PASTIX_MIXED_PRECISION=0 CCX_PASTIX_REFINE_STOP=fixed` the `.frd` files of all three are byte-identical to
  CalculiX 2.24 in double precision (10 of 10 runs). For `sens_modalstress` the value with the new default is
  -0.1119, CalculiX 2.24 gives -0.1151 and the suite reference (`.ref`) -0.1127. Size of the change on the other two,
  one nodal stress each, default mixed precision, fixed stop -> new default (2.24 in double precision): `circ10p`
  0.874 -> -5.93 (1.613), `circ10dload` 114.3 -> 130.2 (126.6).
- More generally, results are not bit-identical to CalculiX 2.24: on one thread with `PASTIX_MIXED_PRECISION=0`,
  453 of the 644 test-suite decks give byte-identical `.dat` and `.frd` files to our build of unmodified CalculiX
  2.24 with PaStiX in double precision and 191 differ (largest: `circ10dload` 4.5e-2 and `circ10p` 2.9e-3 of the
  largest value in the file, see above; `segment` 9.5e-4 and `segmenttemp` 9.2e-4, eigenvector sign; all others
  at most 6.2e-4).
- With ccx-cudss 1.0.1 (default thresholds, or every system on the GPU) the canary deck `large_plate` (tolerance
  1e-1; plate 4000 x 400 x 1 mm) deviates by 2e-2 to 6.2e-2 from its reference, changing from run to run, although
  every solve passes the check; with the 1.0.1 host it stayed at or below 4.8e-2 in the recorded runs. PaStiX alone
  gives 2.7e-3 to 6.3e-3. Within tolerance, with a smaller margin. Compare results of very thin plates with a run
  without the plugin.
- The measurements of this entry were made with PaStiX 6.5.0 plus our patch to PaStiX's block-CSC initialization
  (filled in OpenMP loops, `A^t` taken from the sorted `A`). The patch is optional and is published since 1.1.3 in
  `cmake/compat/pastix/patches/`. It changed no result on the test suite (643 decks, one thread: `.dat` and `.frd`
  byte-identical with and without it, same host commit); without it "Time to initialize internal csc" is longer
  (4.6 s instead of 0.84 s on a model with 63 million nonzeros, 5 threads). Not tested: matrices with an unsymmetric
  pattern or duplicate entries, MPI, a variable number of dof per node, general matrices in single precision or
  complex arithmetic.

### Validation
One aarch64 Linux machine (gcc 13.3). No count of "decks that pass" is given here: the comparison script used for
such counts in the 1.0.1 entry was found to be slightly too lenient (see the note there).
- CalculiX test suite, six configurations (default mixed precision, `PASTIX_MIXED_PRECISION=0`, with ccx-cudss
  1.0.1 at its default thresholds and with every system on the GPU, and the first two with
  `CCX_PASTIX_REFINE_STOP=fixed`): 0 crashes, 0 timeouts, the same non-zero exit codes as 1.0.1 and CalculiX 2.24
  (six decks that end with an error in CalculiX 2.24 too, plus `truss2` in mixed precision); `RESULT NOT VERIFIED`
  on no deck; `TO CHECK` on the same decks as 1.0.1.
- Generic models, 5 threads, wall time 1.0.1 (PaStiX 6.4.0) -> 1.1.0 (PaStiX 6.5.0 with the patch named above),
  mean of two runs: static, 806 880 equations: 140 -> 123 s (-12 %); contact, 8 factorizations: 164 -> 159 s
  (-3 %); frequency, 101 solves: 100 -> 49 s (-51 %); buckling: 37 -> 27 s (-28 %); beam model with static,
  nonlinear and frequency steps: 277 -> 66 s (-76 %). Every solve passed the check. On the static, frequency and
  beam models most of the gain is the refinement stop; on the buckling model it is about 2 of 10 s (28 s with
  `CCX_PASTIX_REFINE_STOP=fixed`, one run). The PaStiX patch gives up to 4 s per factorization of this size. With
  unpatched PaStiX 6.5.0 (single runs): static 127 s, contact 162 s, frequency 50 s, buckling 29 s, beam model 80 s.
  Shared machine, run-to-run spread 2 to 6 %.
- Build on PaStiX 6.4.0: compiles, and a small deck prints `PaStiX 6.4.0 (compiled against)`. The test suite was
  not repeated on 6.4.0 for this version.
- Canary decks of ccx-cudss (`tests/canary`): all checked decks within tolerance in 9 runs (host alone 3x, with
  ccx-cudss 1.0.1 on the GPU 3x, at its default thresholds, with `CCX_PASTIX_REFINE_STOP=fixed`, with
  `PASTIX_MIXED_PRECISION=0`); largest backward error 9.3e-13.

## [1.0.1] - 2026-12-19

Fixes the host side of ccx-cudss issue #1, reported by Martin Leskovjan: a wrong result without any warning on
ill-conditioned models, with or without a solver plugin. Affects upstream CalculiX 2.24 built with CMake and
PaStiX 6.4.0. Use it with ccx-cudss 1.0.1 (tag `v1.0.1`), which fixes the plugin side. Both must be updated: with
ccx-cudss 1.0.1 on the 1.0.0 host, the canary deck `thin_plate` (below the plugin's size threshold, so solved by the
host's PaStiX) still gave a tip deflection of 0.002 to 0.013 mm instead of 187.68 mm in five runs at the default
thresholds, with exit code 0 and no warning. The solver plugin interface is unchanged (version 1).

A version built on PaStiX 6.5.0 will follow shortly. (Note added with 1.1.3: published as 1.1.3, see above.)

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
- Correction of 2026-12-23 (published with 1.1.3): the counts of decks "equal to the suite reference" and "equal to
  CalculiX 2.24" in this entry were made with our own comparison script, which was too lenient: it scaled the `.dat`
  deviations by the largest value of the file instead of the block. Recounted from the stored result files with the
  unchanged `test/datcheck.pl`: equal to the suite reference 621 instead of 624 in the default mixed precision and 623
  instead of 626 with `PASTIX_MIXED_PRECISION=0`; equal to CalculiX 2.24 in double precision 626 instead of 629 and 629
  instead of 632. Exit codes, `.frd` checks and byte comparisons are not affected.
- Note added on 2026-12-23 (published with 1.1.3): "most systems cannot reach" under Added is too strong. On the test
  suite at most about 6 % of the PaStiX solves can have run all 50 steps.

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
