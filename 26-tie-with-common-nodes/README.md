# *TIE between surfaces with common nodes

[Issue 288](https://github.com/Dhondtguido/CalculiX/issues/288), found and explained by sandervdbroek. He also proposed two of the changes used here: no equation but a warning for a common node, and an error if slave and master are the same surface. My addition is the treatment of ties that depend on each other, for example the same tie given twice with slave and master exchanged.

**Needs.** [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md). Apply it first.

**Needed by.** tie-plane-warning (not yet available, see the [manual](../MANUAL.md)), tie-same-faces (not yet available, see the [manual](../MANUAL.md)).

**Symptom.** ccx never ends if the slave and master surface of a `*TIE` share nodes, or if the same tie is given twice with slave and master exchanged.

**Cause.** A common node is tied to itself: the equation is 0 = 0.

**Change.** No equation is written for a common node; there is a warning. If slave and master have the same surface name, as in the deck of issue 288, ccx stops with an error. Ties that depend on each other are combined, and only the equations that follow from the others are left out (`src/tiedmpccircular.f`, `src/gentiedmpclate.f`, new).

**How the code works.**

- `gentiedmpc.f` marks the master nodes (`imaster`). It stores equations for later in `nodelate` and `ratiolate`; a negative node number means a circular equation.
- `tiedmpccircular.f` replaces dependent terms on both sides and looks for a common one.
- `gentiedmpclate.f` passes the stored equations to `mpcinsert.f` (patch 10).
- The loop in `tiedcontact.c`: Fortran cannot enlarge a C field. If `nodempc` is too small, `mpcinsert.f` changes nothing, `ilate` stays at this equation, C enlarges the fields and calls again. `cascade.c` enlarges them in the same way. The new addresses go back through `nodempcp` and `coefmpcp`, as before.
- `contains`: these small routines share the local lists. `move_alloc` enlarges a list, like `RENEW` in C.

**Check.** U3 at the top, theory 0.002: `tie_common.inp` (common nodes) and `tie_reversed.inp` (tie given in both directions). ccx 2.22 does not end and repeats the same warning; patched 0.002.

**The same model in the preprocessors.** Two cubes with a `*TIE`; the cubes have one edge in common. U3 at the top, theory 0.002. Without patches: ccx 2.22, stopped after 20 s. With patches: master `ca981bc` with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | C3D8 | does not end | 0.002000 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | C3D8 | does not end | 0.002000 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | C3D8 | does not end | 0.002000 |
| [Mecway 37](preprocessors/mecway-37.inp) | C3D8I | does not end | 0.002000 |
| [FreeCAD 1.1.4](preprocessors/freecad-1.1.4.inp) | C3D4 | does not end | 0.002000 |

The first four decks have the same nodes, supports and loads. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [common.geo](preprocessors/common.geo); the other cards are AI-written. Mecway writes C3D8I instead of C3D8; with this uniform stress both give the same value. FreeCAD makes tetrahedra, 24 in each cube; with this uniform stress the value is the same. The edge is common there too, but at the opposite edge the cubes have a gap of 0.001, because FreeCAD does not distinguish two faces at the same place.

**Limits.** Equations 0 = 0 written only with `*EQUATION` are not treated. The same faces under two surface names are not recognized as the same surface. On plane elements a node tied to itself is left out without a warning.
