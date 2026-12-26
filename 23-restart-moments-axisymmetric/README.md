# *RESTART with moments and with axisymmetric elements

I found no issue for it.

**Needs.** [03-rigid-body-mpc](../03-rigid-body-mpc/README.md), [09-coupling-on-edges](../09-coupling-on-edges/README.md), [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md), [12-mpc-between-steps](../12-mpc-between-steps/README.md), [14-rotations-in-several-steps](../14-rotations-in-several-steps/README.md). Apply all in the order of their numbers, this one last. A moment that is new in an NLGEOM step can still crash ccx without [17-mean-rotation-memory](../17-mean-rotation-memory/README.md); add it.

**Symptom.** After a restart: stop, crash or wrong displacements if a moment was new in an NLGEOM step. With axisymmetric elements a new force is 180 times too large, without a message, or ccx crashes.

**Cause.** The file does not contain all terms of new equations, and the factor for axisymmetric elements is not set after reading.

**Change.** The number of terms is taken from the equations when the file is written. The factor is set from the elements. The file format is the same.

**How the code works.**

- `CalculiX.c`: `nodempc` and `coefmpc` hold linked lists; `nodempc[3*k-1]` is the position of the next term, 0 at the end. The new loop follows each list and takes the highest position. `restartwrite.f` writes positions 1 to `mpcend`. The same loop stood after the restoring of the equations (patch 12); I moved it to where the file is written. `CalculiXstep.c`, the main program for calls from other programs, gets the same loop.
- `restarts.f`: `restartread.f` sets `mpcfree=mpcend+1`. A term at `mpcfree` or higher is not in the file. The test comes before the term is read. `nodempc` has one dimension in `restarts.f`, so the link of term k is `nodempc(3*k)`.
- `calinput.f`: `elements.f` sets `iaxial=180` for CAX elements. In the file these elements have the expanded label, with `A` as character 7.

**Check.** Run the `write` deck, copy its `.rout` file to the name of the `read` deck with the ending `.rin`, run the `read` deck. The last step must be the same in both. The numbers are in `test/beamrotread.dat.ref` and `test/axirsread.dat.ref`, which the patch adds.

**Limits.** Incomplete old files are refused with a message; run the first job again.
