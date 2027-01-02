# Round and elliptic beams with a prescribed or held rotation

[Forum topic 1286](https://calculix.discourse.group/t/1286)

**Needs.** [03-rigid-body-mpc](../03-rigid-body-mpc/README.md), [09-coupling-on-edges](../09-coupling-on-edges/README.md), [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md), [12-mpc-between-steps](../12-mpc-between-steps/README.md), [14-rotations-in-several-steps](../14-rotations-in-several-steps/README.md), [15-shell-rotations](../15-shell-rotations/README.md), [16-beam-section-rotation](../16-beam-section-rotation/README.md), [30-dynamic-after-static](../30-dynamic-after-static/README.md). Apply all in the order of their numbers, this one last. Add [17-mean-rotation-memory](../17-mean-rotation-memory/README.md).

**Needed by.** held-rotation-poisson (not yet available, see the [manual](../MANUAL.md)).

**Symptom.** B32 and B32R with `SECTION=CIRC`, no message:

- a prescribed rotation arrives only by about 75 %;
- a held rotation, also with the value zero, makes the bar too stiff. With the torsion held in all nodes of a simply supported bar the deflection is 12 % of the right one, the first frequency 2.9 times and the buckling load 8.4 times too large. **This is not safe for a design.**

The wrong shape was reported by vicmw in topic 1286, who recommends `SECTION=PIPE` with a wall as thick as the radius. That is still the way out without this patch.

**Cause.** `src/gen3dboun.f` ties each middle node of the section to the mean of its two corner nodes. In a round section the corners are at 0.354 t from the section axes and the middle nodes at 0.5 t (`gen3dfrom1d.f`), so the mean of the corners is not the middle node and the section cannot rotate as a rigid body.

**Change.** `gen3dboun.f` only. The equation gets two more terms, the opposite corners.

**How the code works.** With the corners 1, 2 next to the middle node, the opposite corners 3, 4 and `cmid` = c:

    2*u_mid = (1+c)/2*(u_1+u_2) + (1-c)/2*(u_3+u_4)

| construction | why |
|---|---|
| `cmid=sqrt(2)` for `lakon(8:8)='C'` | ratio of 0.5 t to 0.354 t, the same for both axes of an ellipse |
| `cmid=1` else | gives the old equation; results with `RECT`, `BOX` and `PIPE` are identical to the last bit with one thread |
| `midfix(j,mod(k+1,4)+1)` | corners of the opposite side |

The coefficients on the right add up to 2, so a translation passes. The equation is linear in the positions: it holds for rotations of any size, any axis, a uniform expansion and `OFFSET1`, `OFFSET2`.

**Check.** Round bar, diameter 10, length 100.

| deck | theory | 2.24 | patched |
|---|---|---|---|
| `round_bar_torsion_held.inp`, U2 at node 6 | 0.2055 | 0.0255 | 0.2085 |
| `round_bar_turned.inp`, U2 at node 11 | 1 | 0.7543 | 1.0000 |

The two decks are also in the patch, as `beamcirchold` and `beamcircrot` of the test suite.

**The same model in the preprocessors.** A round bar, diameter 10, length 100, turned by 0.01 at one end. Displacement of the other end in mm, theory 1. Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | B32R | 0.754 | 1.000 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | B32R | 0.754 | 1.000 |
| [FreeCAD 1.1.4](preprocessors/freecad-1.1.4.inp) | B32R | 0.754 | 1.000 |
| [Mecway 37](preprocessors/mecway-37.inp) | B32R | 1.000 | 1.000 |

All decks have the same nodes, elements, supports and loads. The gmsh deck has its mesh from [round.geo](preprocessors/round.geo); the other cards are AI-written. Mecway writes the round bar as `SECTION=PIPE` with a wall as thick as the radius, so its deck does not need this patch. PrePoMax has no beam sections.

**Limits.**

- **Results change:** `beammix` and `section4` of the test suite; their new references are in the patch. In `section4` the stress of the round bar is now uniform, 1.7593e5, as in theory.
- **With a Poisson ratio a held rotation still makes the bar too stiff**, for all sections: the tie also blocks the change of shape of the section in bending. Reported by sandervdbroek in [issue 326](https://github.com/Dhondtguido/CalculiX/issues/326), not solved here. The two decks above have nu = 0. The first one with nu = 0.3 (0.2065 from theory):

  | torsion held | 2.24 | patched |
  |---|---|---|
  | in node 1 only | 0.1394 | 0.2046 |
  | in all nodes | 0.0313 | 0.1771 |

  With nu = 0.3 hold a rotation only in the nodes where it is needed.
- The round section is one element with 8 nodes: its moment of inertia is 2.3 % below that of the circle. This is not changed.
- A restart file written without the patch keeps the old equations.

**Tested.** With the patches it needs and 17, against the same set without it; both programs also contain [pull request 352](https://github.com/Dhondtguido/CalculiX/pull/352) by gebab88, without which PaStiX 6.4.0 stops in some decks with 4 threads. 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0, 1 and 4 threads: 598 small decks of my own and the full test suite. 9 of the 598 miss their criterion also with this patch, because of the deck, its reference value or its tolerance; without this patch 428 of the first 578 fail. All decks without a round section give identical files with 1 thread. In the suite only `beammix` and `section4` change. `contact15lin` and `mohr1` stop on 2.24 in the same way with and without this patch and show nothing. `rotor2` contains no beams; on 2.24 its result with 4 threads differs from the one with 1 thread also without this patch. Together with all patches 01 to 50 and pull request 357 I only checked that it applies.

There is no warranty; check the results for your own models.
