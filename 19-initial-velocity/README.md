# Initial velocity on shells, beams and plane elements

[Issue 63](https://github.com/Dhondtguido/CalculiX/issues/63), [forum topic 710](https://calculix.discourse.group/t/710)

Reported in forum topic 710 and by FEA-eng in issue 63. JohnM, Calc_em and Disla (topic 710) and jeduffy3 (issue 63) already described the reason: the values do not reach the expanded nodes. Without the patch, a dummy `*SURFACE, TYPE=NODE` on the same nodes is a known workaround for some models (Calc_em, [forum topic 1910](https://calculix.discourse.group/t/1910/5)).

**Needs.** [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md), [18-dynamic-reduced-elements](../18-dynamic-reduced-elements/README.md). Apply all in the order of their numbers, this one last.

**Needed by.** [20-rigid-body-explicit](../20-rigid-body-explicit/README.md), [24-force-on-quadratic-shells-explicit](../24-force-on-quadratic-shells-explicit/README.md).

**Symptom.** `*INITIAL CONDITIONS, TYPE=VELOCITY` or `DISPLACEMENT` is ignored without a message.

**Cause.** `src/gen3delem.f` copies the values to the expanded nodes only if the model has temperatures.

**Change.** They are always copied.

**How the code works.** The new loop in `gen3delem.f` uses the same links as `gen3dtemp.f`: `iponoel2d` and `inoel2d` give the elements of a node, `iponor` and `knor` give its expanded nodes (8 for a beam, 3 for the others). It runs only in the first step.

A node in several elements is visited several times. This is needed, because each element can have its own expanded nodes; if they are shared, the same values are written again.

For axisymmetric elements `phi=(k-2)*thicke/2` is minus half the sector angle for `k=1`, zero for `k=2` and plus half for `k=3`, as for the coordinates in `gen3dfrom2d.f`. The loop comes after the call of `gen3dtemp.f`, which copies the radial value without turning it.

**Check.** `velocity_shell.inp`, free flight, theory (0.005, -0.01, 0.02). ccx 2.22 and 2.24 give 0; patched: exact.

**The same model in the preprocessors.** A free shell with the initial velocity (0.5, -1, 2), displacement after 0.01 s, theory (0.005, -0.01, 0.02). Solver: master `ca981bc`, without patches and with the published patches 01 to 50 and 53.

| Model | Element | Without patches | With patches |
|---|---|---|---|
| [AI-written deck](preprocessors/ai-written.inp) | S4 | 0, 0, 0 | 0.005, -0.01, 0.02 |
| [gmsh 4.15.0](preprocessors/gmsh-4.15.0.inp) | S4 | 0, 0, 0 | 0.005, -0.01, 0.02 |
| [PrePoMax 3.0.0](preprocessors/prepomax-3.0.0.inp) | S4 | 0, 0, 0 | 0.005, -0.01, 0.02 |
| [Mecway 37](preprocessors/mecway-37.inp) | S4 | 0, 0, 0 | 0.005, -0.01, 0.02 |

All decks have the same nodes, elements, supports and loads. PrePoMax writes `Solver=Pardiso`; I removed it for the run, because my ccx has no PARDISO. The gmsh deck has its mesh from [velocity.geo](preprocessors/velocity.geo); the other cards are AI-written. Mecway writes an implicit step, the others are explicit. FreeCAD 1.1.4 writes no `*DYNAMIC` step.

**Limits.** With CPS4, CPE4, CAX4, CPS8R, CPE8R or CAX8R in an implicit step, [22-mass-plane-axisymmetric](../22-mass-plane-axisymmetric/README.md) is needed too.
