# `SOLVER=MATRIXSTORAGE`: memory not freed

I found this with the memory checker of gcc, in the test deck `beamb2.inp`. I found no earlier report of it, on GitHub or on the forum.

**Needs.** No other patch. It applies before or after the others of this list. The change is the same for 2.24 and master.

**Symptom.** None in the results. `*FREQUENCY`, `*BUCKLE` or `*HEAT TRANSFER` with `SOLVER=MATRIXSTORAGE` writes the matrices and stops. One field of 4·`nk` integers (`nk`: number of nodes) is not freed. The program ends right after that, so the memory goes back to the system: in practice this is harmless. But a ccx built with AddressSanitizer ends with an error in such a step, and when the output goes to a file the text of the step is lost, with the "Job finished" line. That disturbs tests of other changes.

**Cause.** `src/matrixstorage.c` allocates `nactdofinv` (the node and direction of every equation), writes the file `.dof` with it and returns without freeing it. All other fields of the routine are freed.

**Change.** One line before the file is closed: `SFREE(nactdofinv);`. The field is local; no other routine uses it.

**Check.** Five decks with one element: `ms_freq.inp`, `ms_buckle.inp`, `ms_heat.inp`, `ms_transf.inp` (local axes) and `ms_cyclic.inp` (cyclic symmetry). By hand, for a ccx with 4-byte integers: 4 directions (0 to 3), 8 nodes, so 128 bytes are lost. `beamb2.inp` and `beamf4.inp` of the test suite have 261 nodes: 4176 bytes.

| ccx with AddressSanitizer | five small decks | `beamb2`, `beamf4` |
|---|---|---|
| by hand | 128 bytes each | 4176 bytes each |
| without the patch | 128 bytes each, `matrixstorage.c:574` | 4176 bytes each, `matrixstorage.c:574` |
| patched | nothing lost | nothing lost |

The heads of the small decks also give the sums of the matrices by hand (for `ms_cyclic.inp` only their size); the files agree with them, with and without the patch.

**Limits.** This patch changes only the memory. While reading the routine I saw another error, which it does not repair: with `*TRANSFORM` and `*FREQUENCY, SOLVER=MATRIXSTORAGE, GLOBAL=NO`, if some nodes have local axes but the last node of the mesh has none, the stiffness matrix is written in local axes and the mass matrix in global axes, without a message. None of the decks here shows it.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0, with 1 and 4 threads: the seven decks above. All matrix files (`.sti`, `.mas`, `.str`, `.con`, `.dof`) and `.dat` files are identical with and without the patch. No deck writes `.sph` (transient heat transfer); that path I only read. These two are the only decks of the test suite with `MATRIXSTORAGE`, so I did not run the rest of the suite. The memory check ran on 2.24 with SPOOLES, 4-byte integers and 1 thread, together with patch 27; `matrixstorage.c` is the same file in master. Together with the other patches I only checked that it applies.

There is no warranty; check the results for your own models.
