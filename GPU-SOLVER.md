# CalculiX with a solver plugin interface (GPU solver via cuDSS)

This repository is a fork of [CalculiX](https://github.com/Dhondtguido/CalculiX)
by Guido Dhondt. The branch `cudss` (this one) adds two commits on top of
CalculiX master:

1. a memory leak fix in the PaStiX 6.4.0 interface
   (`cmake/compat/pastix/v6.4.0/pastix.c`);
2. an optional **external sparse direct solver plugin interface**:
   `CCX_SOLVER_PLUGIN=/path/to/plugin.so` makes CalculiX offer every linear
   system to the plugin before PaStiX. Without the variable nothing changes.

The same two commits, without this file, are on branch `solver-plugin`,
proposed for inclusion in CalculiX.

The first plugin is **[ccx-cudss](https://github.com/EastElectricSRL/ccx-cudss)**: NVIDIA's cuDSS sparse
direct solver on the GPU. Static, contact, implicit dynamic, heat transfer,
eigenvalue, buckling, substructure and steady state dynamics analyses run on
the GPU; whatever it declines or fails goes to PaStiX as before. CalculiX
itself contains no NVIDIA code; cuDSS is installed separately from NVIDIA.

## Build and try

```sh
# CalculiX with PaStiX 6.4.0 and 64-bit integers (see INSTALL.md for dependencies)
git clone -b cudss https://github.com/EastElectricSRL/CalculiX.git CalculiX
cmake -S CalculiX -B build -DCMAKE_BUILD_TYPE=Release -DPASTIX=ON -DCALCULIX_INT64=ON
cmake --build build -j

# the plugin (needs the CUDA Toolkit and cuDSS from NVIDIA)
git clone https://github.com/EastElectricSRL/ccx-cudss ccx-cudss
cmake -S ccx-cudss -B ccx-cudss/build -DCMAKE_BUILD_TYPE=Release -Dcudss_DIR=<cuDSS>/lib/cmake/cudss
cmake --build ccx-cudss/build

export CCX_SOLVER_PLUGIN=$PWD/ccx-cudss/build/libccx_cudss.so
export OMP_NUM_THREADS=8
build/CalculiX -i job
```

Measurements and the validation against the CalculiX test suite are in the
ccx-cudss repository. Reports of results that differ from PaStiX are very
welcome: please open an issue there, with the input deck if you can share it.

Maintained by EAST ELECTRIC SRL. CalculiX is licensed under the GNU GPL
version 2, see `LICENSE`.
