# *DYNAMIC with reduced elements

[Issue 358](https://github.com/Dhondtguido/CalculiX/issues/358)

**Needs.** No other patch.

**Needed by.** [19-initial-velocity](../19-initial-velocity/README.md), [20-rigid-body-explicit](../20-rigid-body-explicit/README.md), [24-force-on-quadratic-shells-explicit](../24-force-on-quadratic-shells-explicit/README.md). Useful with [48-dynamic-after-restart](../48-dynamic-after-restart/README.md).

**Symptom.** Wrong start of a `*DYNAMIC` step, or random values, with S4R, CPS4R, CPE4R, CAX4R, M3D4R and B31R.

**Cause.** `src/allocation.f` reserves one integration point, but the mass matrix uses 8. Found and explained by sandervdbroek.

**Change.** This is the fix which sandervdbroek published in [issue 358](https://github.com/Dhondtguido/CalculiX/issues/358) on 1 December 2026: `ipdyn=max(ipdyn,8)` for the six element types in `allocation.f`. He also built and tested it for S4R. It is his work, thank you; I only put it into a patch file.

**How the code works.** `ipdyn` in `allocation.f` is the number of integration points needed in dynamic steps. For `*DYNAMIC` the routine copies it to `mi(1)`, the second dimension of `xstiff` and other fields. `gen3delem.f` expands all these elements into C3D8R. For the initial accelerations `nonlingeo.c` computes the mass matrix with `intscheme=1`, and `e_c3d.f` then uses 8 points for C3D8R. The entry for C3D8R in the same `if` block has 8 already. `mi(1)=max(mi(1),1)` stays as it is, because the elements themselves have one point.

**Check.** This folder has no deck of my own. The two S4R decks in issue 358 show the error; with the fix both give the same result there.
