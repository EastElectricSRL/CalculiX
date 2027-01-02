# Implicit dynamics with contact: increment stays at the minimum

[Issue 378](https://github.com/Dhondtguido/CalculiX/issues/378) by Simon-BLD (SimonBetlinski on the forum, [topic 4383](https://calculix.discourse.group/t/4383))

**Credits.** Simon-BLD found the cause and proposed the repair of `checkimpacts.f` first; johanngil confirmed the problem on another model. The change of `checkimpacts.f` below follows that proposal, in both places. The part for tied contact and the part for the energy in master are mine; in [topic 4392](https://calculix.discourse.group/t/4392) the same author found that 2.24 stores and reads this energy at different places, and proposed another repair. Master `ca981bc` then changed the reading; my part corrects that change. Thank you.

**Needs.** No other patch. It applies before or after the others of this list. The files for 2.24 and master are different.

**Symptom.** `*DYNAMIC` without `EXPLICIT` and without `DIRECT`, with contact. The increment falls to the smallest allowed size and stays there. The job runs on, but the time does not advance. There is no error message; the output only repeats `*INFO in checkimpacts` with the smallest increment as the new limit. It happens

- node to surface: while the gap is open but small, and after a rebound;
- surface to surface, `TIED`: as soon as the contact is in tension.

**Cause.** The next increment is limited to 100 periods of the contact springs. `storecontactprop.f` takes this period only from springs under pressure. If there are none it stays zero, and `checkimpacts.f` limits the increment to zero. Zero means "no period known" here, not "very short period".

**Change.**

- `checkimpacts.f`: without a period only the growth of the increment is limited, by the factors which are there already (1.01 for node to surface, 1.1 for surface to surface). With a period nothing changes.
- `storecontactprop.f`: a tied spring has the same stiffness in tension and in compression, so its period 2π√(m/K) does not depend on the sign of the force. It is now used in tension too.
- Only master, `calcenergy.f`, `results.c`, `CalculiX.h`: since `ca981bc` the energy of surface-to-surface contact is read from the wrong place. It is stored behind the `ne0` structural elements and read without `ne0`. The energies in the log are wrong, there is "energy lost due to friction" without friction, and the balance of energy also controls the increment. 2.24 does not have this error.

**Check.** A steel cube of 10 mm and a fixed plate, speed v = 1000 mm/s, m = 7.8E-6 t, K = 1E4 N/mm. From theory the peak force is v√(Km) = 279.3 N.

| | increments | time reached | peak force |
|---|---|---|---|
| `impact_gap.inp`, gap 0.004 mm: 2.22, 2.24 and master | 300, stopped by `INC` | **1.0E-7 s** | - |
| the same, patched | 154 | 1.2E-4 s, the end | 279.1 N |
| `tied_tension.inp`, cube tied, moving away: 2.22, 2.24 and master | 300, stopped by `INC` | **1.0E-7 s** | - |
| the same, patched | 137 | 1.2E-4 s, the end | 279.1 N |

With `*DYNAMIC, DIRECT` and increments of 1E-7 s both give 279.1 N in 2.24 and master without the patch.

`contact_energy.inp`: a cube pressed into the plate and moved sideways with friction. Energies in the log, in mJ:

| | stored in the contact | lost by friction |
|---|---|---|
| theory, 2.22 and 2.24 | 5.0020E-3 | 1.9996E-2 |
| master | **4.6709E-3** | **1.8672E-2** |
| master, patched | 5.0020E-3 | 1.9996E-2 |

**The same model in the preprocessors.** The cube of `impact_gap.inp` with one element for the cube and one for the plate. Time reached and peak force, theory 279.3 N. Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | C3D8 | 1.0E-7 s, - | 1.2E-4 s, 279.1 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | C3D8 | 1.0E-7 s, - | 1.2E-4 s, 279.1 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | C3D8 | 1.0E-7 s, - | 1.2E-4 s, 279.1 |

All decks have the same nodes, elements, supports and loads. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [impact.geo](preprocessors/impact.geo); the other cards are AI-written. In PrePoMax I set the smallest increment to 1E-12 and the tension at infinity to 1E-6. Mecway writes `DIRECT`, so its decks do not need this patch. FreeCAD 1.1.4 writes no `*DYNAMIC` step.

**Limits.**

- The time increments change in such models, so the results change a little too.
- If the balance of energy is violated, the program halves the increment. With an open gap this has no lower limit except the smallest increment, and with node to surface the increment then grows by only 1 % each time. Such a job needs more increments, so set `INC` high enough. One of my small decks stopped at its `INC=301` after 67 % of the time; with `INC=5000` it reached the end after 519 increments (run on master). Without the patch it is stuck after the first increment.
- An older error stays in 2.24: with surface-to-surface contact where only a part of the points touches, the contact energy in the log is wrong (topic 4392). `partial_contact.inp`, theory 1.6667E-3 mJ: 2.22 and 2.24 give 0, master 1.6482E-3, master with this patch 1.6667E-3. `CELS` in the `.dat` file is not changed by this patch: in such a model it stays wrong in both versions (0 in this deck). For node to surface I only read the code: there the energy is stored and read in a similar way in both versions.
- With `TIED` the increment is limited to one period of the contact spring, now in tension as it already was under pressure. A stiff tied contact gives small increments.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0. 24 small impact decks with 1 and 4 threads on both versions, one of them only up to its `INC` (see Limits); on master also nine decks for the energies, compared with values from theory.

The full test suite with 1 and 4 threads on 2.24 and with 1 thread on master: with 1 thread no `.dat`, `.sta` or `.frd` file changed. With 4 threads six `*CFD` decks (`couette1`, `couette2`, `couette5`, `couseg`, `cousegcomp`, `slant`) differ. For five of them the difference is at most 3E-5 of the largest value in the file. For `cousegcomp` it is 0.003 of the value, more than between two clean runs of mine (0.0002). The changed lines are only reached in `*DYNAMIC` steps with contact, which these decks do not have, and `*CFD` with several threads changes from run to run without this patch as well (see patch 28). `poi2dturb` with 4 threads could not be judged for the same reason. Only three decks of the suite reach `checkimpacts.f` (`contdamp1`, `contdamp2`, `contdamp3`); their increments did not change. Together with the other patches I only checked that it applies.

There is no warranty; check the results for your own models.
