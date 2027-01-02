# Explicit dynamics: wrong time increment for orthotropic and anisotropic materials

I found no issue or forum topic about this (28 December 2026). The four causes were found while testing my other patches, with the help of AI (Claude); the patch is my own.

**Needs.** No other patch. It applies to 2.24 and to master (`ca981bc`), alone or on top of patches 01 to 28.

**Symptom.** `*DYNAMIC, EXPLICIT` with an orthotropic or anisotropic material: the wave speed that ccx prints is too small or too large, and so the time increment is wrong. If it is too large, the calculation can become unstable: the displacements are NaN, and ccx still ends with "Job finished" and exit code 0. If it is too small, only time is lost. `*FREQUENCY` with the stable increment of explicit dynamics requested (fourth parameter) uses the same speed.

Isotropic elastic materials are not affected, except with `*EXPANSION, TYPE=ORTHO`. Materials with plasticity or hyperelasticity also pass through the changed routine; I did not test them. Stiffness and stresses were always calculated with the right constants.

**Cause.** The increment follows from the largest wave speed of the material. Four things go wrong on the way to it:

| | file | what happens | when |
|---|---|---|---|
| A | `linel.f` | constants 10 to 21 are never written | isotropic material with `*EXPANSION, TYPE=ORTHO` and `NLGEOM`, without orientation; the result depends on what the memory holds |
| B | `anisomaxwavspd.f` | D1212 and D2323 are exchanged | orthotropic, D1212 different from D2323; the speed can be wrong |
| C | `calcstabletimeincvol.f` | rotated constants are read as if they were not rotated | orthotropic, with an `*ORIENTATION` that is not parallel to the global axes |
| D | `anisomaxwavspd.f` | the search starts at the global x-direction, climbs to the nearest maximum and stops there | orthotropic or anisotropic, if the global x-direction is a local maximum, for example a material which is stiffer along y than along x |

B, C and D give the same wrong number in every run.

**Change.**

- `linel.f` sets constants 10 to 21 to zero, as the orthotropic branch of the same file does.
- `anisomaxwavspd.f` calls the existing routine `orthotropic.f`, which knows the order of the 9 constants.
- `calcstabletimeincvol.f` lets `materialdata_me.f` check whether there are 9 or 21 constants.
- `anisomaxwavspd.f` checks all directions after the old search.

**How the check of all directions works.**

- In direction n the speeds c of plane waves follow from the Christoffel matrix G_ik = n_j C_ijkl n_l: its eigenvalues are ρc². Let M be the largest value of ρc² over all directions, reached in direction n0.
- For a stable material (no negative strain energy) the largest eigenvalue of G(n) in any other direction n is at least M cos²(n,n0). So a maximum cannot be arbitrarily narrow, and a grid with a finite number of directions can miss it only by a known amount.
- The grid has 1651 directions on half a sphere. Each n0 is so close to one of them that the cosine is at least 0.99901. If no direction of the grid has a larger value than the one found, the speed is less than 0.1 % below the right one. It is never above it.
- If a direction has a larger value, its eigenvector is the next direction. Since n and the eigenvector can be exchanged in C, the value cannot decrease.
- Where the old search was right, its result is kept unchanged.

**Check.** Both decks are explained with the theory in their comments (mm, N, s, tonne).

| deck | value | right, from theory | 2.24 and master | patched |
|---|---|---|---|---|
| `wave_speed.inp` | speed, material 1 (cause B) | 8660254 | 7071068 | 8660254 |
| | speed, material 2 (cause C) | 9287088 | 5711668 | 9287088 |
| | speed, material 3 (cause A) | 6000980 | 6008935 (depends on the memory) | 6000980 |
| | time increment | 5.716781e-7 | 7.508377e-7 | 5.716781e-7 |
| `wave_speed_direction.inp` | speed (cause D) | 1.0e7 | 5.0e6 | 1.0e7 |
| | time increment | 5.309225e-7 | 1.061845e-6 | 5.309225e-7 |
| | largest displacement | 0.28126 (*) | NaN, exit code 0 | 0.28126 |

(*) not from theory: from the same body with axes 1 and 2 exchanged, which ccx calculates correctly also without the patch.

With 2.22 on Windows I get the same wrong speeds and increments and the same NaN; only material 3 is right there.

Further tests, one thread:

- 9000 material matrices, most of them made to be difficult for the search: the old search was wrong by more than 1e-6 in 1249, at worst 4.35 times too small. With the patch the largest error is 0.096 %. The 7450 results that were right before did not change in any digit.
- 131 explicit models on 2.24 and master, alone and on top of patches 01 to 27: without the patch 50 have a wrong speed; with it all are within 0.1 %.
- The full test suite gives identical `.dat`, `.frd`, `.sta` and `.cvg` files with and without the patch, on the same four versions. So the suite does not cover these errors.

**Try it.** In a folder with the two decks:

    for m in wave_speed wave_speed_direction; do
      ccx $m | grep -E "Wave Speed for mat|SELECTED"
    done

**The same model in the preprocessors.** One free C3D8 cube with an orthotropic material: E = 1.E5, Poisson's ratios 0, G12 = 9.E4, G13 = G23 = 2.E4, density 2.E-9. The fastest wave runs along (1,1,0): c = sqrt((E/2 + G12)/density) = 8366600. The value is the wave speed which ccx prints. Solver: 2.24 and master `ca981bc` without patches (same values), and master with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | C3D8 | 7071068 | 8366600 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | C3D8 | 7071068 | 8366600 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | C3D8 | 7071068 | 8366600 |

All decks have the same nodes, elements, supports and loads, so they give the same values. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [cube.geo](preprocessors/cube.geo); the other cards are AI-written. FreeCAD 1.1.4 writes no explicit step. Mecway 37 writes implicit steps only.

**Limits.**

- With the right increment a calculation can take longer than before, in my models up to 1.7 times (stiff direction not along the axes), and up to twice in the second deck.
- The check costs about 0.2 ms per element, once at the start of an explicit step. For a material that is given as anisotropic but is almost isotropic it can take up to 33 ms.
- For materials that are not isotropic ccx prints the speed of the last element, not the largest one of the material. The increment is calculated for each element, so it is not affected. I did not change this.
- I tested on Linux x86_64 with gcc 15.2 and PaStiX 6.5 (its interface file `pastix.c` was adapted, the same in all versions compared), not on aarch64. The set of 01 to 27 had patch 12 before its correction of 28 December, pull request 357 (now patch 54) and one patch for round beams that is not published yet. I did not compile it together with patch 28, which changes other files. Not tested: user materials, plasticity, hyperelasticity, `*FREQUENCY` with cyclic symmetry, mass scaling with a given increment.
