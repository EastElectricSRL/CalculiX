# Beams with a turned section or large rotations

[Issue 124](https://github.com/Dhondtguido/CalculiX/issues/124)

**Needs.** [03-rigid-body-mpc](../03-rigid-body-mpc/README.md), [09-coupling-on-edges](../09-coupling-on-edges/README.md), [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md), [12-mpc-between-steps](../12-mpc-between-steps/README.md), [14-rotations-in-several-steps](../14-rotations-in-several-steps/README.md), [15-shell-rotations](../15-shell-rotations/README.md). Apply all in the order of their numbers, this one last. A moment that is new in an NLGEOM step can still crash ccx without [17-mean-rotation-memory](../17-mean-rotation-memory/README.md); add it. If a `*DYNAMIC` step follows a static one, ccx can stop, crash or give NaN without [30-dynamic-after-static](../30-dynamic-after-static/README.md); add it too.

**Needed by.** [53-round-beam-section](../53-round-beam-section/README.md).

**Symptom.** Wrong bending for a moment or a rotation if the section is not parallel to the global axes, and in NLGEOM with two components. No message.

**Cause.** The mean rotation is taken from the corners one by one. Reported by victorkemp, explained by sandervdbroek.

**Change.** The rotation vector of the whole section is used. Other ways were proposed before: sandervdbroek, in [issue 124](https://github.com/Dhondtguido/CalculiX/issues/124#issuecomment-6324051025), equations about the axes of the section, linked to the global rotations; victorkemp, in the same issue, knots at these nodes, after his earlier pull requests [39](https://github.com/Dhondtguido/CalculiX/pull/39) and [49](https://github.com/Dhondtguido/CalculiX/pull/49). Thanks to both. In NLGEOM the stiffness of the moment is added.

**How the code works.** The label `MEANROTBSB` marks a beam section. Its tenth character is now used, so the angle node is written to columns 11 to 20 (patch 14: 10 to 20). `usermpc.f` (start) and `umpc_mean_rot.f` (iterations) then call `beamsectionrot.f` and skip the old loop over the corners.

| new routine | what it does |
|---|---|
| `beamsectionrot.f` | rotation of the section (less than pi) and its derivatives |
| `beamrotpivot.f` | chooses the dependent term; up to three equations share four nodes |
| `beamrotini.f` | start angle if the beam is already deformed |
| `beamrotasym.f` | sets `nasym=1` if a moment acts |
| `beamrotstiff.f` | adds the stiffness of the moment |

- `(icascade==2)?nodempcref:nodempc`: the angle is found as term 13. `cascade.c` can change the terms; `nodempcref` is the copy made before.
- `beamrotstiff.f` calls `beamsectionrot.f` twice per displacement, with +h and -h (central difference).

**Check.** `beam_turned_section.inp`, tip from theory: U1 = 0, U2 = -0.02857. ccx 2.22 and 2.24 give U1 = 0.0495; patched U1 = 0, U2 = -0.02857.

**The same beam in the preprocessors.** Cantilever of 100 mm, section 10 x 10 mm turned by 30 degrees, rotation of 0.01 rad about x at the tip. Tip displacement in mm, beam theory U1 = 0, U2 = -0.5. Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches: U1, U2 | With patches: U1, U2 |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | B32R | 0.2165, -0.1250 | 0, -0.5000 |
| [FreeCAD 1.1.4](preprocessors/freecad-1.1.4.inp) | B32R | 0.2165, -0.1250 | 0, -0.5000 |
| [Mecway 37](preprocessors/mecway-37.inp) | B32R | 0.2165, -0.1250 | 0, -0.5000 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | B32R | 0.2165, -0.1250 | 0, -0.5000 |

All decks have the same nodes, elements, supports and loads. The decks are as the programs write them; I built the models with scripts. Gmsh makes the mesh ([beam.geo](preprocessors/beam.geo)), the rest of that deck is AI-written. Mecway writes metres. The scripting interface of PrePoMax 3.0.0 has no beam section.

**Limits.** **Results change:** in NLGEOM a prescribed rotation is now a rotation vector, as for `*RIGID BODY`. With a round or elliptic section only 71 to 76 % of a prescribed rotation arrives, as before ([topic 1286](https://calculix.discourse.group/t/1286)); [53-round-beam-section](../53-round-beam-section/README.md) solves this. Without [23-restart-moments-axisymmetric](../23-restart-moments-axisymmetric/README.md) a restart file written after a new moment in an NLGEOM step can crash ccx when it is read.
