# *COUPLING on the edge of shells and plane elements

[Issue 207](https://github.com/Dhondtguido/CalculiX/issues/207), [forum topic 2654](https://calculix.discourse.group/t/2654)

**Needs.** No other patch.

**Needed by.** [12-mpc-between-steps](../12-mpc-between-steps/README.md), [14-rotations-in-several-steps](../14-rotations-in-several-steps/README.md), [15-shell-rotations](../15-shell-rotations/README.md), [16-beam-section-rotation](../16-beam-section-rotation/README.md), [20-rigid-body-explicit](../20-rigid-body-explicit/README.md), [23-restart-moments-axisymmetric](../23-restart-moments-axisymmetric/README.md), [24-force-on-quadratic-shells-explicit](../24-force-on-quadratic-shells-explicit/README.md), [30-dynamic-after-static](../30-dynamic-after-static/README.md), [53-round-beam-section](../53-round-beam-section/README.md).

**Symptom.** With a surface on the edge of a shell, plane or axisymmetric element the wrong nodes are coupled. A `*DISTRIBUTING` force can be lost without a message.

**Cause.** `src/couplings.f` picks the nodes as for a solid element. Found and explained by sandervdbroek in a comment to issue 207, which was opened by FEA-eng.

**Change.** The basic fix is also his proposal there: take the nodes of the edge from the element of the user, and the weights of `*DISTRIBUTING` from the edge. I wrote the code and added the rest: force and moment are in equilibrium, the thickness direction of shells is used, and cases that cannot work stop with a message.

**How the code works.** `couplings.f` reads the card before the elements are expanded, so it has to work with the nodes and the thickness of the user element.

| Place | What it does and why |
|---|---|
| `face2dnodes.f` | Nodes of one face of the user element. `nopes=0` means: not such an element. |
| `face2darea.f` | Area of the face per node. First call with `npt=0`: areas only, `xnode` is neither read nor written then, so `xn` is passed in its place. Shell edges are visited again when all nodes are known, to get the direction of the thickness. |
| `edgenormals.f`, `shellnormal.f` | This direction, with the angle limits of `gen3dnor.f`. The loop runs twice: first the reference normal, then the mean normal. |
| `rig(node)=-2` | Asks `gen3dnor.f` for a knot in this node. `gen3dnor.f` overwrites the value. |
| `coeffc(0,*)` | `10*node+dof+0.5`, as before. New are dof 4-6 (moments) and 7-9 (moment about a straight membrane edge, kept in the reference node). |
| `membranemoments.f` | Checks this last moment. `calinput.f` calls it after all cards of the step are read, because the loads are not known earlier. |
| `readinput.c` | Puts the thickness, section and normal cards before `*COUPLING` in the reading order. |

**Check.** `coupling_plane.inp`, end displacement from theory: 0.01. ccx 2.22 and 2.24 give 0; patched 0.01.

**The same model in the preprocessors.** A CPS8 strip 10 x 1, pulled with a force of 1 through a distributing coupling on its end. U1 of the end, theory 0.0100. Solver: 2.24 and master `ca981bc` without patches (same values), and master with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | CPS8 | 0 | 0.0100 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | CPS8 | 0 | 0.0100 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | CPS8 | 0 | 0.0100 |

All decks have the same nodes, elements, supports and loads, so they give the same values. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [strip.geo](preprocessors/strip.geo); the other cards are AI-written. FreeCAD 1.1.4 has no distributing coupling. Mecway 37 has this coupling only for 3D analyses.

**Limits.** Beams have no usable face: ccx now stops with a message. It also stops for a moment about the straight edge of a membrane, which cannot carry it.
