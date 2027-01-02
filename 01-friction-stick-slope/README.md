# *FRICTION without a stick slope

[Issue 359](https://github.com/Dhondtguido/CalculiX/issues/359)

**Symptom.** Penalty contact has no friction if the stick slope is left out. There is no message. TIED contact slides.

**Cause.** `src/frictions.f` sets the default only if the contact type is known, but `*FRICTION` is read before `*CONTACT PAIR`. Found and explained by sandervdbroek in issue 359.

**Change.** The fix is also his proposal in that issue: apply the default once the contact type is known. I wrote the code for it: `src/contactpairs.f` sets the default of the manual (first elastic constant of the first material, divided by 2) for penalty contact and writes a warning.

**Needed by.** later-penalty-stick-slope (not yet available, see the [manual](../MANUAL.md)).

**How the code works.** The default is set in `contactpairs.f` because `mortar` (the contact type) is -2 until `*CONTACT PAIR` is read. So the test for penalty contact in `frictions.f` fails.

`i` is the surface interaction, found by the loop above the new lines. `elcon(6,1,i)` is the friction coefficient, `elcon(7,1,i)` the stick slope and `elcon(1,1,1)` the first elastic constant of the first material. `frictions.f` uses the same formula.

The two `if` are nested on purpose. Fortran may evaluate both sides of an `.and.`, and `elcon(7,...)` exists only if `ncmat_` is at least 7. The same file does this for `elcon(3,...)`.

**Check.** `friction4.inp`, tangential force from theory: 10.5 in step 2, 20 in step 3.

| | step 2 | step 3 |
|---|---|---|
| 2.22 | 10.5 | 20 |
| 2.24, master | 0 | 0 |
| patched | 10.5 | 20 |

**The same contact in the preprocessors.** A block of 10 x 10 x 5 mm is pressed with 1 MPa on a fixed plate and moved by 0.05 mm, friction coefficient 0.2. Tangential force in N, Coulomb's law 20. Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | C3D8I | 0 | 20.000 |
| [FreeCAD 1.1.4](preprocessors/freecad-1.1.4.inp) | C3D4 | 0 | 20.000 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | C3D8I | 0 | 20.000 |
| [Mecway 37](preprocessors/mecway-37.inp) | C3D8I | 20.000 | 20.000 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | C3D8I | 0 | 20.000 |

Four decks have the same nodes, elements, supports and loads. FreeCAD makes tetrahedra, so its mesh is another one (627 nodes instead of 222). The force is the same because by Coulomb's law it depends only on the pressure and the friction coefficient, not on the mesh.

Mecway writes friction only together with a stick slope, so its deck does not need this patch.

In FreeCAD I left a gap of 0.001 mm between the two parts and set `Adjust` to 0.002 mm. FreeCAD finds the contact faces by their position: if the parts touch exactly, it writes the faces of both parts into both surfaces, and ccx does not converge. My first FreeCAD model had no gap.

The decks are as the programs write them; I built the models with scripts. Gmsh makes the mesh ([contact.geo](preprocessors/contact.geo)), the rest of that deck is AI-written. PrePoMax writes `Solver=Pardiso`: I removed it for this run, because my ccx has no PARDISO. Mecway writes metres.

**Limits.** Not changed: a mortar or massless pair that is switched to penalty contact later, and a restart file written without the patch. Without the patch, give the stick slope in the deck.
