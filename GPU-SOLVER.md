# CalculiX with a solver plugin interface (GPU solver via cuDSS)

This repository is a fork of [CalculiX](https://github.com/Dhondtguido/CalculiX)
by Guido Dhondt. The branch `cudss` (this one) adds to CalculiX master at
commit 8bfcb3c (version 2.24 plus three later upstream commits):

1. a memory leak fix in the PaStiX interface of the CMake build
   (`cmake/compat/pastix/v6.4.0/pastix.c`, used for PaStiX 6.4.0 and 6.5.0);
2. an optional **external sparse direct solver plugin interface**:
   `CCX_SOLVER_PLUGIN=/path/to/plugin.so` makes CalculiX offer every linear
   system to the plugin before PaStiX. Without the variable nothing changes;
3. since `cudss-host-v1.0.1`, a **result check of every linear solve** in the
   same interface, for PaStiX and for the plugin (see below);
4. since `cudss-host-v1.1.3`, a build on **PaStiX 6.5.0** (the interface
   still supports 6.4.0) and a PaStiX refinement that stops at the rounding
   level;
5. since `cudss-host-v1.1.3`, a fix for a wrong matrix in uncoupled
   temperature-displacement steps, in this interface and in `src/pastix.c`.

Current version: **cudss-host 1.1.3** (tag `cudss-host-v1.1.3`), to be used
with ccx-cudss 1.0.1 (tag `v1.0.1`) or later. The solver plugin interface is
version 1 since 1.0.0.

**No warranty.** This fork is free software under the GNU General Public
License, version 2, as CalculiX is. It is distributed in the hope that it
will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See `LICENSE`. The
result check described below bounds the backward error of each linear solve;
it does not prove that the result of a model is right. Verify results that
matter against an independent reference.

The first two, without this file, are on branch `solver-plugin`, proposed for
inclusion in CalculiX. Every change is listed in `CHANGELOG-ccx-ee.md`.

The first plugin is **[ccx-cudss](https://github.com/EastElectricSRL/ccx-cudss)**: NVIDIA's cuDSS sparse
direct solver on the GPU. Static, contact, implicit dynamic, heat transfer,
eigenvalue, buckling, substructure and steady state dynamics analyses run on
the GPU; whatever it declines or fails goes to PaStiX as before. CalculiX
itself contains no NVIDIA code; cuDSS is installed separately from NVIDIA.

## Fixed in cudss-host 1.0.1: wrong results without a warning

Up to `cudss-host-v1.0.0`, the PaStiX interface
(`cmake/compat/pastix/v6.4.0/pastix.c`) and the ccx-cudss plugin 1.0.0 could
return a wrong result without any warning on badly conditioned models, such
as thin plates meshed with solid elements: PaStiX in mixed precision was
accepted with only a NaN check, and `PASTIX_MIXED_PRECISION=0` was not read.
Details and causes are in
[ccx-cudss issue #1](https://github.com/EastElectricSRL/ccx-cudss/issues/1).

Fixed with **both** parts updated: host branch `cudss`, tag
`cudss-host-v1.0.1`, and ccx-cudss tag `v1.0.1`. The host now checks every
solve, its own and the plugin's, with the backward error (the larger of the
global and the row-wise measure, threshold 1e-12), redoes a rejected mixed
precision solve in double precision and warns when even double precision
fails. With only the plugin updated, the host's own solves stay unchecked:
ccx-cudss 1.0.1 on the 1.0.0 host still gave a wrong `thin_plate` canary
result at the default thresholds. Results of thin or badly conditioned
models computed with the earlier versions should be checked again.

The check is only in the CMake build with PaStiX 6.4.0 or 6.5.0 (this
file's build instructions). A build with the Makefiles, or with CMake and
`PASTIX4CALCULIX=ON`, uses `src/pastix.c`, which has neither the check nor
the plugin hook.

## New in cudss-host 1.1.3 (includes 1.1.0, 1.1.1 and 1.1.2, which were not released separately)

The release before this one is 1.0.1. Everything that 1.1.0, 1.1.1 and
1.1.2 changed is in 1.1.3.

- **Fixed in 1.1.3: wrong matrix in `*UNCOUPLED TEMPERATURE-DISPLACEMENT`
  steps with an unsymmetric matrix** (contact friction, contact damping
  with a tangent fraction, generic network elements (`TYPE=D`), or any
  network elements with `*STEP, THERMAL NETWORK`). After a merge of sparsity
  patterns, mostly from the second iteration on, PaStiX and the solver
  plugin got wrong values in the upper triangle. The error comes from
  CalculiX 2.24 and is also in the published versions 1.0.0 and 1.0.1. Most
  such runs stopped; **a run that finished can be wrong and should be
  repeated** with this version or with SPOOLES. The result check did not see
  the error, because it used the same matrix. Other models are not affected.
  The same line is fixed in `src/pastix.c`, which was tested in CalculiX
  2.24 but not in a build of this fork. Details in `CHANGELOG-ccx-ee.md`.
- **Fixed in 1.1.2:** with more than one PaStiX thread, a model whose linear
  system has a single equation (for example one spring or one dashpot) left
  a PaStiX instance and its worker threads behind on every solve. Under a
  limit on the number of tasks (a systemd `TasksMax`, `ulimit -u`) such a
  run hung or crashed after some tens of solves. The instance is now freed;
  results are unchanged by this fix. Details in `CHANGELOG-ccx-ee.md`.
- **PaStiX 6.5.0** (1.1.0). The interface builds unchanged against PaStiX
  6.5.0 and is still written for 6.4.0 too; the 1.1 versions were validated
  on 6.5.0 (on 6.4.0 only 59 decks were run, with 1.1.1 and identical
  results; 1.1.2 and 1.1.3 were not built against it). Build PaStiX 6.5.0 with
  the options used for 6.4.0 (64-bit integers, Scotch; no MPI, PaRSEC,
  StarPU or CUDA is needed for the CPU static scheduler); the PaStiX option
  `PASTIX_WITH_FORTRAN` is called `PASTIX_BUILD_FORTRAN` in 6.5.0. The
  PaStiX version is printed once per run: `PaStiX 6.5.0 (compiled
  against)`.
- **The PaStiX refinement stops at the rounding level of `A x` by default**
  (1.1.0; never below 1e-12) instead of always aiming at 1e-12, which some
  systems cannot reach. On our models the stop saves most in frequency
  steps. The result check is unchanged, but the solution is no longer
  iterated down to the last digits. Against 1.0.1 we measured about 1e-10
  (relative) on a static model and a few 1e-4 on a very ill-conditioned one
  (a thin plate meshed with solid elements); on three test-suite decks a
  result changes visibly (`CHANGELOG-ccx-ee.md`, 1.1.0, Known limitations).
  `CCX_PASTIX_REFINE_STOP=fixed` restores the 1.0.1 behaviour.
- **Fixed in 1.1.1:** with a solver plugin, the solves of
  `*DYNAMIC, EXPLICIT` steps with `*CONTACT PAIR, TYPE=MASSLESS` were not
  checked by the host (the log ended with
  `*WARNING: N plugin solves could NOT be checked ...`) and PaStiX could not
  take over when the plugin failed there. Now they are checked like all
  others. Logs of 1.0.1 runs with that warning: see "Do old results have to
  be recomputed?" in `CHANGELOG-ccx-ee.md`.
- **Optional patch for PaStiX 6.5.0** that shortens the setup of every
  factorization, in `cmake/compat/pastix/patches/`. See "Build and try".

## Settings (environment variables)

Read by the PaStiX interface and the plugin host of this fork:

| Variable | Default | Meaning |
|---|---|---|
| `CCX_SOLVER_PLUGIN` | not set: no plugin | path of the plugin shared library; needs a build with 64-bit integers |
| `PASTIX_MIXED_PRECISION` | mixed precision, as upstream | `0`: every PaStiX solve in double precision; a value other than `0` or `1` is reported |
| `CCX_PASTIX_REFINE_STOP` | `rounding` | `fixed`: refinement target 1e-12 as in 1.0.1; any other value is reported and `rounding` is used |
| `CCX_VERIF_ACC` | `1e-12` | threshold of the result check; `0` switches the check off, with a warning; values outside [0, 1) are refused |
| `CCX_VERIF_RULE` | global and row-wise measure | `global`: global measure only, with a warning |
| `CCX_PLUGIN_PASTIX_1THREAD` | on when a plugin is loaded | `0`: factorizations reused by many solves that stay on PaStiX use all threads again |

Unchanged from upstream and also read there: `OMP_NUM_THREADS` (or
`MKL_NUM_THREADS`), `CCX_NPROC_EQUATION_SOLVER`, `PASTIX_GPU`,
`PASTIX_ORDERING`, `PASTIX_SCHEDULER`. The settings of the cuDSS plugin
(`CCX_CUDSS_*`) are described in the ccx-cudss repository.

## What the result check prints

At the end of every run:

```
 result check: N solves checked, N mixed precision solves redone in double precision, N plugin results redone by PaStiX, N kept with a warning, largest backward error X, N row-wise refinement steps, N to check (row-wise only)
 refinement: N steps in M PaStiX solves, as PaStiX reports them per call (stop: rounding level of A*x, default)
```

During the run, when a solve fails the check:

```
 *WARNING: PaStiX mixed precision result rejected (backward error X > 1e-12); redoing in double precision
 *WARNING: solver plugin result rejected (backward error X > 1e-12); PaStiX solves this system
 solver plugin failed, refactorizing with PaStiX
 result check: TO CHECK: row-wise backward error X > 1e-12 in double precision, global measure Y below the threshold; result kept (compare with a reference or with the reactions)
 *WARNING: RESULT NOT VERIFIED: backward error X > 1e-12 in double precision (very ill-conditioned system); check the results
```

The first three need no action: the system was solved again and checked
again. `TO CHECK` and `RESULT NOT VERIFIED` mean that the result was kept
although the check failed: compare it with a reference before you use it.
Two more lines can appear at the end:

```
 result check: at most N rows per solve at noise level (unknowns below 2e-13 of max|x|): the row-wise rule cannot check those
 *WARNING: N plugin solves could NOT be checked (the host matrix had been replaced); check the results
```

The check compares the solution with the matrix the solver was given. It
cannot see an error made while that matrix is built, such as the one fixed
in 1.1.3.

An accepted solve is not an exact one: the error of the solution can be
larger than the backward error by up to the condition number of the system,
and a model without supports can pass the check with huge displacements.
On very thin plates a result from the GPU can be off by several percent, and
change from run to run, although every solve passes the check: on the canary
deck `large_plate` (4000 x 400 x 1 mm) the deviation from the reference was
2 % to 6 % with ccx-cudss 1.0.1 and 0.3 % to 0.6 % with PaStiX alone. Compare
such models with a run without the plugin.

## Build and try

The solver plugin interface needs CalculiX with 64-bit integers, and then
**every numerical library linked into CalculiX must use 64-bit integers
too**:

- BLAS and LAPACK with the 64-bit integer (ILP64) interface;
- ARPACK-ng built with `INTERFACE64=ON`;
- PaStiX 6.5.0 (or 6.4.0) built with `PASTIX_INT64=ON`, which in turn needs
  a Scotch built with 64-bit integers. In our build the `cblas.h` and
  `lapacke.h` that PaStiX ships (32-bit integers) were replaced by those of
  our 64-bit BLAS; we did not test a build without this step;
- no SPOOLES: it has no 64-bit integer version, and the CMake build switches
  it on unless told otherwise.

CMake does not test the integer size of the libraries it finds. With
`-DBLA_SIZEOF_INTEGER=8` its BLAS and LAPACK search looks only for the
library names used for 64-bit integer builds (for example `libopenblas64`,
`libblas64`, `liblapack64`) and stops if there is none. Without that option,
and for ARPACK and SPOOLES in any case, a library with 32-bit integers
installed in a standard path is taken without an error: the configuration
prints the warning `assert BLAS/LAPACK is ILP64 to avoid ABI mismatch`
(it prints it for every 64-bit build without MKL), the build links, and the
program then passes 64-bit integers to routines that expect 32-bit ones:
expect crashes, missing eigenvalues or wrong numbers. Check the libraries
CMake reports (`Found BLAS: ...`, `Found LAPACK: ...`) and the ARPACK it uses before you
build.

**Optional: a patch for PaStiX 6.5.0.** PaStiX rebuilds its internal copy of
the matrix (block CSC) on one thread at every factorization.
`cmake/compat/pastix/patches/pastix-6.5.0-bcsc-parallel-init.patch` does this
step with OpenMP and takes `A^t` from the already sorted `A`. CalculiX builds
and runs without it; our own measurements since 1.1.0 were made with it
unless stated otherwise. To use it, patch the PaStiX source before you build
PaStiX, then build PaStiX with the same options as without it:

    tar xzf pastix-6.5.0.tar.gz
    cd pastix-6.5.0
    patch -p1 < <CalculiX>/cmake/compat/pastix/patches/pastix-6.5.0-bcsc-parallel-init.patch

The configuration of PaStiX must print `Found OpenMP_C`; without OpenMP the
step stays on one thread. Set `OMP_NUM_THREADS`: it gives the number of
threads of this step, and `CCX_NPROC_EQUATION_SOLVER` does not limit it. If
`OMP_NUM_THREADS` is not set, OpenMP usually takes all cores. No option
changes in the CalculiX build. Another program that links the static PaStiX
library through its CMake package must call `find_package(OpenMP)` before
`find_package(PASTIX)`.

Measured on an aarch64 Linux machine (NVIDIA GB10), 5 threads, a static model
with 63 million nonzeros: "Time to initialize internal csc" 4.6 s without the
patch, 0.84 s with it, per factorization; the factorization itself is not
faster. On the test suite (643 decks, one thread, host 1.1.0) the `.dat` and
`.frd` files are byte-identical with and without it, apart from the date and
time lines in the file headers. Not tested: matrices with an unsymmetric
pattern or duplicate entries, MPI, a variable number of dof per node, general
matrices in single precision or complex arithmetic, and a PaStiX build
without OpenMP. The patch is for 6.5.0 only.

The patch is a modification of PaStiX and is under the license of PaStiX, the
GNU LGPL version 3 (texts in the same directory), not under the GPL version 2
of CalculiX. It is not part of PaStiX and comes WITHOUT ANY WARRANTY.

```sh
# CalculiX with PaStiX 6.5.0 (or 6.4.0) and 64-bit integers; needs CMake 3.28 or later.
# INSTALL.md describes the dependencies (it names PaStiX v6.4.0: the same steps hold for 6.5.0).
# <BLAS>, <PaStiX>, <ARPACK>: the install prefixes of the 64-bit integer libraries.
git clone -b cudss-host-v1.1.3 https://github.com/EastElectricSRL/CalculiX.git CalculiX
cmake -S CalculiX -B build -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_COMPILER=gcc -DCMAKE_Fortran_COMPILER=gfortran \
  -DCALCULIX_INT64=ON -DBLA_SIZEOF_INTEGER=8 -DMKL=OFF -DSPOOLES=OFF -DPASTIX=ON \
  -DCMAKE_PREFIX_PATH="<BLAS>;<PaStiX>;<ARPACK>" \
  -DPASTIX_DIR=<PaStiX>/lib/cmake/pastix \
  -Darpackng_DIR=<ARPACK>/lib/cmake/arpackng
cmake --build build -j

# the plugin (needs the CUDA Toolkit and cuDSS from NVIDIA)
git clone -b v1.0.1 https://github.com/EastElectricSRL/ccx-cudss ccx-cudss
cmake -S ccx-cudss -B ccx-cudss/build -DCMAKE_BUILD_TYPE=Release -Dcudss_DIR=<cuDSS>/lib/cmake/cudss
cmake --build ccx-cudss/build

export CCX_SOLVER_PLUGIN=$PWD/ccx-cudss/build/libccx_cudss.so
export OMP_NUM_THREADS=8
build/CalculiX -i job
```

What the options do:

| Option | Meaning |
|---|---|
| `-DCALCULIX_INT64=ON` | 64-bit integers in CalculiX (off by default) |
| `-DBLA_SIZEOF_INTEGER=8` | CMake's BLAS and LAPACK search looks for a 64-bit integer library, by its name |
| `-DMKL=OFF` | BLAS and LAPACK from CMake's own search, not Intel MKL (this is the default) |
| `-DSPOOLES=OFF` | no SPOOLES (it is on by default) |
| `-DPASTIX=ON` | PaStiX 6.4.0 or 6.5.0 and the interface in `cmake/compat/pastix/v6.4.0/pastix.c`, with the plugin host and the result check |
| `-DCMAKE_PREFIX_PATH=...` | where CMake looks first for BLAS, LAPACK, PaStiX and ARPACK-ng |
| `-DPASTIX_DIR=...` | directory of `PASTIXConfig.cmake` |
| `-Darpackng_DIR=...` | directory of `arpackng-config.cmake` |

If several BLAS libraries are installed, `-DBLA_VENDOR=<name>` (a variable
of CMake's `FindBLAS`) selects one. No Scotch path is given: the CMake
package of PaStiX carries the paths of the Scotch, hwloc, CBLAS and LAPACKE
it was built with. `-DSCOTCH_DIR`, which `INSTALL.md` names, is not read by
this build: CMake lists it under "Manually-specified variables were not
used". Without `-DSPOOLES=OFF` the configuration either stops because
SPOOLES is missing or links a SPOOLES with 32-bit integers.

These are the options of our own build (aarch64 Linux, gcc 13.3, CMake
3.28), without its paths and without the settings that belong to our
machine and BLAS (a CPU tuning flag, include paths and one compile
definition of the BLAS library, a run path). On our machine the command as
printed stops at `Could NOT find BLAS`, because our BLAS needs that run path
to link; with the settings of our BLAS added it built the 1.1.1 sources into
a program whose result files are byte-identical to those of our own build
(49 decks, one thread). The command as printed was not tried on a second or
a clean machine; on the x86-64 machine named below our own script was used.

Sources only: no binaries are published. 1.1.3 was measured on aarch64 Linux
only. On x86-64 Linux 1.1.2 was measured (whole test suite, with and without
ccx-cudss), and 1.1.2 with the correction of 1.1.3 on two of the affected
models. macOS was not measured for the 1.1 versions. Our PaStiX 6.5.0
carries the optional patch described under "Build and try".

Measurements and the validation against the CalculiX test suite are in
`CHANGELOG-ccx-ee.md` and in the ccx-cudss repository. Reports of results that differ from PaStiX are very
welcome: please open an issue there, with the input deck if you can share it.

## Modification policy

This fork stays as close to upstream CalculiX as possible. Every change falls
into one of three scopes:

| Scope | Examples | Rule |
|---|---|---|
| **Open** | solver interface, plugin host and plugins, backward error checks, warnings, logging, speed-ups that do not change results | validated on the full CalculiX test suite (the 643 decks that `test/compare` runs: `test/` holds 644 `.inp` files, `compare` skips `circ11p.rfn.inp`) and on the canary decks of ccx-cudss (`tests/canary`) |
| **Gated** | precision, iterative refinement, pivoting, solver selection | default only if the test suite matches CalculiX 2.24 with PaStiX in double precision to round-off; otherwise opt-in. Documented exception since 1.1.0: the refinement stop at the rounding level is the default although three rounding-sensitive decks differ (changelog, 1.1.0, Known limitations); `CCX_PASTIX_REFINE_STOP=fixed` restores the earlier behaviour |
| **Untouched** | element formulations, material models, contact formulation, meaning of input cards | only for a proven bug with a reproducing case, documented in the changelog and reported upstream |

Versions follow SemVer; releases are tagged on the branch `cudss` as
`cudss-host-v<MAJOR.MINOR.PATCH>`. Every change is
listed in `CHANGELOG-ccx-ee.md` with what was wrong, how it affected results
and the version that fixes it; modified files carry a notice of the change, as
the GPL requires.

Results computed with this fork should state the solver version, and any
result that a decision rests on should be reproducible with upstream
CalculiX 2.24 and PaStiX in double precision. Exception: for the uncoupled
temperature-displacement steps named under "New in cudss-host 1.1.3",
CalculiX 2.24 with PaStiX has the same error; compare with SPOOLES there.

The fork contains no NVIDIA code and redistributes no NVIDIA files: the cuDSS
plugin is published as source only and built against cuDSS installed from
NVIDIA. This fork is based on CalculiX and is not an official CalculiX
release.

Parts of the code and of the documents of this fork were written with AI
assistance (Claude, Anthropic); the commits concerned carry a
`Co-Authored-By` line.

Maintained by EAST ELECTRIC SRL. CalculiX is licensed under the GNU GPL
version 2, see `LICENSE`. The optional patch for PaStiX in
`cmake/compat/pastix/patches/` is under the GNU LGPL version 3, see the
license texts there. There is no warranty, see above.
