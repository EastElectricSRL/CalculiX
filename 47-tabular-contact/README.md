# Surface-to-surface contact: `TABULAR` laws, initial overlap, sizes of fields

[Pull request 205](https://github.com/Dhondtguido/CalculiX/pull/205) by oursland (part of [issue 187](https://github.com/Dhondtguido/CalculiX/issues/187)), [issue 316](https://github.com/Dhondtguido/CalculiX/issues/316) by sandervdbroek (part), [topic 200](https://calculix.discourse.group/t/200) by vicmw

**Credits.**

- `TABULAR` contact without force: cause and repair by oursland, pull request 205. The symptom was reported in 2022 by ashinbrot ([topic 1423](https://calculix.discourse.group/t/1423)).
- The same in the two thermal routines: cause and repair by sandervdbroek, issue 316 and his comment in pull request 205.
- Contact too soft during the first step: reported by vicmw in 2020. Guido Dhondt found the line which causes it and considered limiting it to the first increment (topic 200, post 11). The repair here follows that idea: the overlap is measured only in the geometry at the start of the step. The code is mine.
- The temperature at which the table is read, the energy past the last point, and the sizes of the polygon fields are mine.

Thank you.

**Needs.** No other patch. It applies before or after the others of this list. The text is the same for 2.24 and master.

**Symptom.** With `TYPE=SURFACE TO SURFACE`:

1. `PRESSURE-OVERCLOSURE=TABULAR` gives no contact force, or a crash with a long table. A `*GAP CONDUCTANCE` table with more than 20 points gives a wrong heat flow, with every contact law.
2. In a static first step with several increments the contact is too soft in the middle of the step. More increments make it worse. Without friction the end of the step is right; with friction it is not.
3. Slave faces with 6 or 8 nodes and sides bent inwards: the contact force can be much too small.

There is no message.

**Cause.**

1. The curve is stored in `plconloc(1..800)` and its number of points in `plconloc(801)`. The surface-to-surface routines read `plconloc(81)` and have room for 20 points.
2. An overlap g at the start of the step is removed linearly: the program uses clear + g(1-θ), θ from 0 to 1. `gencontelem_f2f.f` measures g again in every increment, in the deformed geometry. The compression of the contact spring is then taken for initial overlap and is removed too. The manual describes this ("at the start of each increment in the first step"), but the contact law of the input is not respected.
3. The slave face is cut with the master face. The polygon can have more corners than the 13 for which there is room.

**Change.**

1. The number of points is read from `plconloc(801)`, with room for 200 points, the most the program returns. The table is read at the mean temperature of the two surfaces in the contact point; before, the temperature was the one left from another element, or was not set yet. Past the last point the contact energy used the pressure instead of the overlap; this is also corrected for node to surface.
2. g is always measured in the geometry at the start of the step. A point which had no opposite face there has g = 0. The same holds for a step in which a contact pair is activated again by `*MODEL CHANGE`.
3. Each cutting edge adds at most half of the number of corners: 8, 12, 18, 27, 40. There is now room for 40. Some tests which read a field before its start or behind its end are split in two.

**Check.** Small decks, most of them two cubes of 1 mm; the values from theory are in the decks. 2.22, 2.24 and master give the same values without the patch, except where noted.

| deck | theory | without | patched |
|---|---|---|---|
| `tabular_pressure.inp`, force | 60 N | **0** | 60.00 N |
| `tabular_conductance.inp`, heat flow | 3333.3 | **3151 to 3206** (not always the same) | 3333.3 |
| `long_conductance_table.inp`, 30 points, heat flow | 3333.3 | **0** | 3333.3 |
| `four_increments.inp`, force at 1/4, 1/2, 3/4 and 1 | 12.6, 25.2, 37.8, 50.4 N | 12.6, **18.1**, **26.7**, 50.4 N | 12.6, 25.2, 37.8, 50.4 N |
| `friction_after_pressing.inp`, friction force at the end of step 1 | 1.40 N | **1.066 N** | 1.399 N |
| `cut_face.inp`, force | 126.0 N | **78.7 N** | 122.3 N |
| `energy_past_table.inp`, node to surface, contact energy | 0.17 | **9999.87** | 0.17 |

Friction from theory: stick slope 2000 N/mm³, friction coefficient 0.1. In increments 1 and 2 the cube slips: at t = 0.5 the friction force is 0.1·10 = 1 N. Then it sticks: 1 + 2000·0.0002 = 1.4 N.

The 3 % which remain in `cut_face.inp` are not from the sizes: the program cuts with straight lines between the nodes and integrates in its own points of the cut face. A separate small script which does the same gives 122.34 N too.

**The same model in the preprocessors.** The two cubes of `tabular_pressure.inp`, contact force in N, theory 60. Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | C3D8 | 0 | 60.000 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | C3D8 | 0 | 60.000 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | C3D8 | 0 | 60.000 |

All decks have the same nodes, elements, supports and loads, so they give the same values. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [tabular.geo](preprocessors/tabular.geo); the other cards are AI-written. FreeCAD 1.1.4 has no tabular contact law. Mecway 37 has one contact stiffness and no tabular law.

**Limits.**

- Results in the first step change: this is the repair. In the test suite `changefric` and `fricloop` change by about 5 % of the largest displacement before the end of step 1, and not at the end of the steps.
- Guido Dhondt wrote that the old behaviour seems to help convergence in some examples. In the test suite, with 1 thread, the `.sta` files did not change.
- Past the last point of a table the pressure is constant, so the contact has no stiffness there. If an iteration goes past the end the calculation can lose increments or stop, with SPOOLES with "matrix found to be singular". Let the table go well beyond the overlap you expect.
- There is one more contact search in each increment of such a step. I did not measure the time on a large model.
- Not repaired: the node-to-surface part of issue 316 (wrong pressure for the conductance); an error like point 2 with node to surface and an initial overlap (`gencontelem_n2f.f`); a pressure table with several temperatures with node to surface; a crash if one single triangular master face covers a slave face with 8 nodes bent inwards.
- Not tested: curved surfaces, tetrahedra, cyclic symmetry and restart with point 2. For mortar contact I only checked that no field is exceeded.

**Tested.** All three parts together, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0:

- 49 small decks with 1 and 4 threads on both versions, compared with values from theory, 24 of them at every increment (sliding, new and lost contact, several steps, `*MODEL CHANGE`, `*CLEARANCE`), and the seven decks here.
- With AddressSanitizer in the files of this patch, 2.24, 1 thread, SPOOLES, 51 decks: no memory error in these files; without the patch there are errors in 43 decks. One of these decks, a table which is passed in the first iterations, stops with SPOOLES with and without the patch; with PaStiX it now finishes with the right value.
- The full test suite with 1 and 4 threads on both versions. With 1 thread only `changefric`, `fricloop` and `plate` (rounding) change. With 4 threads some `*CFD` decks differ too, as they do from run to run without this patch (see patch 28); the largest difference is 0.007 in `cousegcomp` (2.24); two clean runs of this deck differ by up to 0.009. `poi2dturb` could not be judged for the same reason. The suite has no deck with a surface-to-surface `TABULAR` law.

After these tests I moved the declaration of two variables in `nonlingeo.c` to another line, so that the patch applies together with patch 17; nothing else changed, and I did not compile it again. Together with the other patches I only checked that it applies.

There is no warranty; check the results for your own models.
