# Two rotations held at a shell node

[Issue 64](https://github.com/Dhondtguido/CalculiX/issues/64)

**Needs.** [03-rigid-body-mpc](../03-rigid-body-mpc/README.md), [09-coupling-on-edges](../09-coupling-on-edges/README.md), [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md), [12-mpc-between-steps](../12-mpc-between-steps/README.md), [14-rotations-in-several-steps](../14-rotations-in-several-steps/README.md). Apply all in the order of their numbers, this one last. A moment that is new in an NLGEOM step can still crash ccx without [17-mean-rotation-memory](../17-mean-rotation-memory/README.md); add it.

**Symptom.** Two rotations are held on an inclined shell, for example on a symmetry plane. The third one is blocked too, without a message; the shell is much too stiff.

**Cause.** `src/gen3dboun.f` compares a projected axis with one that is not projected. Published by sandervdbroek.

**Change.** One equation about the only direction in the shell plane that does not contain the free axis. sandervdbroek proposed in [issue 64](https://github.com/Dhondtguido/CalculiX/issues/64#issuecomment-6323376175) to make only one equation if both projected axes coincide. Thank you. The rule here also covers the case in which they do not.

**Symptom.** Two rotations are held on an inclined shell, for example on a symmetry plane. The third one is blocked too, without a message; the shell is much too stiff.

**Cause.** `src/gen3dboun.f` compares a projected axis with one that is not projected. Published by sandervdbroek.

**Change.** One equation about the only direction in the shell plane that does not contain the free axis. sandervdbroek proposed in [issue 64](https://github.com/Dhondtguido/CalculiX/issues/64#issuecomment-6323376175) to make only one equation if both projected axes coincide. Thank you. The rule here also covers the case in which they do not.

**Needed by.** [16-beam-section-rotation](../16-beam-section-rotation/README.md), [30-dynamic-after-static](../30-dynamic-after-static/README.md), [53-round-beam-section](../53-round-beam-section/README.md). Useful with [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md).

**How the code works.** `gen3dboun.f` counts the held rotations (`nfix`) and finds the free axis (`ifree`). `single` means that one equation is enough; otherwise the loop `do l=1,2` handles two.

- `shellrotmpc.f` (new) creates one equation with `usermpc.f`, as the old code did. The angle node is `nk+1`, because `usermpc.f` increases `nk`.
- `shellrotaxis.f` (new) is for an equation that already exists with another axis. Other equations can contain it (`cascade.c`), so I do not remove it. A linear equation defines the new angle. This replaces `meanroteq.f`.
- `ne2boun` now holds node numbers. SPC numbers change with `OP=NEW`.
- `ne2boun(1,node)` is passed for the array `nodeangle(2)`: Fortran passes the address of the first of two entries, as with `co(1,node)` for `transformatrix`.

**Check.** `shell_ring.inp`, displacement under the load, by hand 0.4836. ccx 2.22 and 2.24 give 0.0066; patched 0.4838.

**The same ring in four preprocessors.** Displacement under the load in mm, thin ring theory 0.4836. Solver: master `ca981bc`, without patches and with all published patches.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](shell_ring.inp) | S8R | 0.0066 | 0.4837 |
| [FreeCAD 1.1.4](preprocessors/freecad-1.1.4.inp) | S6 | 0.0038 | 0.4836 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | S8 | 0.0027 | 0.4823 |
| [Mecway 37](preprocessors/mecway-37.inp) | S8 | 0.0031 | 0.4818 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | S8R | 0.0066 | 0.4837 |

The decks are as the programs write them; I built the models with scripts. Gmsh makes the mesh ([ring.geo](preprocessors/ring.geo)), the rest of that deck is AI-written. PrePoMax writes `Solver=Pardiso`: I removed it for this run, because my ccx has no PARDISO. Mecway writes metres. FreeCAD, PrePoMax and Mecway open the result files of a patched ccx.

**Limits.** **Results change:** if the free axis is less than 37 degrees from the shell plane, two held rotations now hold one rotation in the plane. To hold both, prescribe all three.
