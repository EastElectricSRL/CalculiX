# CalculiX with a solver plugin interface (GPU solver via cuDSS)

This repository is a fork of [CalculiX](https://github.com/Dhondtguido/CalculiX)
by Guido Dhondt. The branch `cudss` (this one) adds to CalculiX master:

1. a memory leak fix in the PaStiX 6.4.0 interface
   (`cmake/compat/pastix/v6.4.0/pastix.c`);
2. an optional **external sparse direct solver plugin interface**:
   `CCX_SOLVER_PLUGIN=/path/to/plugin.so` makes CalculiX offer every linear
   system to the plugin before PaStiX. Without the variable nothing changes;
3. since `cudss-host-v1.0.1`, a **result check of every linear solve** in the
   same interface, for PaStiX and for the plugin (see below).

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

A version built on PaStiX 6.5.0 will follow shortly.

The check is only in the CMake build with PaStiX 6.4.0 (this file's build
instructions). A build with the Makefiles uses `src/pastix.c`, which has
neither the check nor the plugin hook.

## Build and try

```sh
# CalculiX with PaStiX 6.4.0 and 64-bit integers (see INSTALL.md for dependencies)
git clone -b cudss-host-v1.0.1 https://github.com/EastElectricSRL/CalculiX.git CalculiX
cmake -S CalculiX -B build -DCMAKE_BUILD_TYPE=Release -DPASTIX=ON -DCALCULIX_INT64=ON
cmake --build build -j

# the plugin (needs the CUDA Toolkit and cuDSS from NVIDIA)
git clone -b v1.0.1 https://github.com/EastElectricSRL/ccx-cudss ccx-cudss
cmake -S ccx-cudss -B ccx-cudss/build -DCMAKE_BUILD_TYPE=Release -Dcudss_DIR=<cuDSS>/lib/cmake/cudss
cmake --build ccx-cudss/build

export CCX_SOLVER_PLUGIN=$PWD/ccx-cudss/build/libccx_cudss.so
export OMP_NUM_THREADS=8
build/CalculiX -i job
```

Measurements and the validation against the CalculiX test suite are in the
ccx-cudss repository. Reports of results that differ from PaStiX are very
welcome: please open an issue there, with the input deck if you can share it.

## Modification policy

This fork stays as close to upstream CalculiX as possible. Every change falls
into one of three scopes:

| Scope | Examples | Rule |
|---|---|---|
| **Open** | solver interface, plugin host and plugins, backward error checks, warnings, logging, speed-ups that do not change results | validated on the full CalculiX test suite (the 643 decks that `test/compare` runs: `test/` holds 644 `.inp` files, `compare` skips `circ11p.rfn.inp`) and on the canary decks of ccx-cudss (`tests/canary`) |
| **Gated** | precision, iterative refinement, pivoting, solver selection | default only if the test suite matches CalculiX 2.24 with PaStiX in double precision to round-off; otherwise opt-in |
| **Untouched** | element formulations, material models, contact formulation, meaning of input cards | only for a proven bug with a reproducing case, documented in the changelog and reported upstream |

Versions follow SemVer; releases are tagged on the branch `cudss` as
`cudss-host-v<MAJOR.MINOR.PATCH>`. Every change is
listed in `CHANGELOG-ccx-ee.md` with what was wrong, how it affected results
and the version that fixes it; modified files carry a notice of the change, as
the GPL requires.

Results computed with this fork should state the solver version, and any
result that a decision rests on should be reproducible with upstream
CalculiX 2.24 and PaStiX in double precision.

The fork contains no NVIDIA code and redistributes no NVIDIA files: the cuDSS
plugin is published as source only and built against cuDSS installed from
NVIDIA. This fork is based on CalculiX and is not an official CalculiX
release.

Maintained by EAST ELECTRIC SRL. CalculiX is licensed under the GNU GPL
version 2, see `LICENSE`.
