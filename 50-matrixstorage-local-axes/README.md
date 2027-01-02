# `SOLVER=MATRIXSTORAGE, GLOBAL=NO`: mass matrix in local axes

I found this while reading the routine for [patch 49](../49-matrixstorage-memory/README.md). I found no earlier report of it, on GitHub or on the forum.

**Needs.** No other patch. It applies before or after the others of this list. The change is the same for 2.24 and master.

**Needed by.** matrixstorage-global-flag (not yet available, see the [manual](../MANUAL.md)).

**Symptom.** A model has local axes (`*TRANSFORM`) at some of its nodes and its matrices are written with `*FREQUENCY, SOLVER=MATRIXSTORAGE, GLOBAL=NO`. The stiffness matrix (`.sti`) is in local axes, but the mass matrix (`.mas`) can be in global axes. There is no message. Frequencies computed from the two files are then wrong. With `GLOBAL=YES` (the default) both files are in global axes and right.

**Cause.** `src/matrixstorage.c` uses the variable `itrans` for two things. First it says that there are local axes in the model. Then, in the loop which builds the transformation for the stiffness matrix, it is the number of the axes of one node. After this loop it belongs to the last node whose first displacement is an unknown. If this node has no local axes, `itrans` is 0 and the mass matrix is stored as if there were no local axes at all.

**Change.** The first use gets its own variable, `ilocal`. The three tests which select global or local storage read `ilocal`.

**Check.** Five decks: one C3D8 cube without supports, density 3. `check.py` compares the files with two values known from theory:

- the mass between two nodes joined by an edge is 3/27/2 = 1/18, only between equal global directions;
- a rigid translation gives no force and the mass 3, if each node has the components of the translation in its own axes.

It also compares each file with that of `ax_global.inp`, turned into the local axes. The last two columns are the first frequency of the free cube which is not zero, computed from the two files.

| deck | local axes | `.mas` without the patch | patched | frequency without the patch | patched |
|---|---|---|---|---|---|
| `ax_first.inp` | nodes 1 to 4 | wrong, global axes | right | 4.36 | 6.24 |
| `ax_unused.inp` | nodes 1 to 4 and a last node without element | wrong, global axes | right | 4.36 | 6.24 |
| `ax_last.inp` | nodes 5 to 8 | right | the same | 6.24 | 6.24 |
| `ax_two.inp` | two systems, all nodes | right | the same | 6.24 | 6.24 |
| `ax_global.inp` | as `ax_first`, `GLOBAL=YES` | right | the same | 6.24 | 6.24 |

To repeat it: run the five decks in one folder, then `python check.py FOLDER`.

**Limits.** The manual allows `GLOBAL=NO` only if all nodes have the same local axes and there are no SPC's and MPC's. The routine itself handles each node with its own axes, and stops with an error if there are SPC's or MPC's; I did not change that. With `*BUCKLE` and `*HEAT TRANSFER` there is no option `GLOBAL` for the matrices.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0, with 1 and 4 threads: the five decks above, the five decks of patch 49, and `beamb2` and `beamf4`, the only decks of the test suite with `MATRIXSTORAGE`; so I did not run the rest of the suite. Only the `.mas` files of `ax_first` and `ax_unused` change; all other matrix files (`.sti`, `.mas`, `.str`, `.con`, `.dof`) and the `.dat` files are identical with and without the patch. A run of the same decks with AddressSanitizer (2.24, SPOOLES, 1 thread, together with patches 27 and 49) reports nothing. `python check.py` also reads the message about the directions if the output of ccx is saved as `DECK.log`. I did not test cyclic symmetry with local axes. Together with the other patches I only checked that it applies.

There is no warranty; check the results for your own models.
