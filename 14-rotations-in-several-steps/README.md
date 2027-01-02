# Moments and rotations on beams and shells in several steps

[Issue 13](https://github.com/Dhondtguido/CalculiX/issues/13), [forum topic 1352](https://calculix.discourse.group/t/1352)

**Needs.** [09-coupling-on-edges](../09-coupling-on-edges/README.md), [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md). Apply all in the order of their numbers, this one last. A moment that is new in an NLGEOM step can still crash ccx without [17-mean-rotation-memory](../17-mean-rotation-memory/README.md); add it.

**Needed by.** [12-mpc-between-steps](../12-mpc-between-steps/README.md), [15-shell-rotations](../15-shell-rotations/README.md), [16-beam-section-rotation](../16-beam-section-rotation/README.md), [23-restart-moments-axisymmetric](../23-restart-moments-axisymmetric/README.md), [24-force-on-quadratic-shells-explicit](../24-force-on-quadratic-shells-explicit/README.md), [30-dynamic-after-static](../30-dynamic-after-static/README.md), [53-round-beam-section](../53-round-beam-section/README.md).

**Symptom.** After `*BOUNDARY, OP=NEW`, or with a new moment, a rotation of a beam or shell node is lost or the displacements are huge. Often no message.

**Cause.** `OP=NEW` removes a hidden boundary condition but not its equation. The next step then writes the equation twice. The first part was published by sandervdbroek.

**Change.** The equation of the first step is found and used again. sandervdbroek named this possibility for moments in [issue 231](https://github.com/Dhondtguido/CalculiX/issues/231). A moment on a shell which is inclined to the axes now acts with its part in the shell plane. He found this error too and proposed this correction in [issue 247](https://github.com/Dhondtguido/CalculiX/issues/247). Thank you. His [pull request 259](https://github.com/Dhondtguido/CalculiX/pull/259) corrects the check for drilling moments and changes one of the same lines in `gen3dforc.f`.

**How the code works.**

| routine | what it does |
|---|---|
| `usermpc.f` | writes the angle node into columns 10 to 20 of the label, as `KNOT` labels hold a number. `cascade.c` can replace the terms, so they do not show it. |
| `meanrotnodes.f` (new) | finds the angle nodes of a section |
| `meanroteq.f` (new) | links a third rotation in the shell plane to the two existing ones |
| `meanrotforc.f` (new) | makes a node for an oblique moment. The factor is in the equation, because a later `*CLOAD` overwrites the value. |
| `boundarys.f` | sets `ne2boun` to zero for `OP=NEW`: its indices are not valid any more |

`gen3dboun.f` calls the first two new routines, `gen3dforc.f` the first and the third. After `bounadd.f` or `forcadd.f` the index is looked up with `nident`, since these routines can reuse an entry; `nboun` or `nforc` would then be wrong. `lstart` (3 or 4) is also the number of section nodes.

**Check.** `shellobmom.inp`, node 32, U3. The strip is inclined by 30 degrees, so the moment in the plane is M cos 30: 2.22 gives 1/cos^2 30 = 1.33 times too much in step 1.

| | step 1 | step 3 |
|---|---|---|
| right value | -0.0167 | -0.0263 |
| 2.22 | -0.0223 | 2.6E8 |
| patched | -0.0167 | -0.0263 |

**The same model in the preprocessors.** A shell strip inclined by 30 degrees. Step 1: a moment about y. Step 2: a moment about z is added. U3 at the end in mm, theory -0.0214 and -0.0337. Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | S8 | -0.0286, 3.5E6 | -0.0214, -0.0338 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | S8 | -0.0286, 3.5E6 | -0.0214, -0.0338 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | S8 | -0.0286, -0.0286 | -0.0214, -0.0338 |

All decks have the same nodes, elements, supports and loads. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [steps.geo](preprocessors/steps.geo); the other cards are AI-written. Without the patch the new moment of the PrePoMax deck is lost without a message. FreeCAD 1.1.4 and Mecway 37 write one step only.

**Limits.** Results change for moments on inclined shells. **Restart files written without the patch are refused** if a rotation is held or a moment acts on a beam or shell node, and in most cases if the model has truss elements (they have a hidden equation of the same kind); run the first job again. A released rotation of B32 and B32R leaves a difference of about 1 %.
