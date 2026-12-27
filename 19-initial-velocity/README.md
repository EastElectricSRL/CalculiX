# Initial velocity on shells, beams and plane elements

[Issue 63](https://github.com/Dhondtguido/CalculiX/issues/63), [forum topic 710](https://calculix.discourse.group/t/710)

Reported in forum topic 710 and by FEA-eng in issue 63. JohnM, Calc_em and Disla (topic 710) and jeduffy3 (issue 63) already described the reason: the values do not reach the expanded nodes. Without the patch, a dummy `*SURFACE, TYPE=NODE` on the same nodes is a known workaround for some models (Calc_em, [forum topic 1910](https://calculix.discourse.group/t/1910/5)).

**Needs.** [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md), [18-dynamic-reduced-elements](../18-dynamic-reduced-elements/README.md). Apply all in the order of their numbers, this one last.

**Symptom.** `*INITIAL CONDITIONS, TYPE=VELOCITY` or `DISPLACEMENT` is ignored without a message.

**Cause.** `src/gen3delem.f` copies the values to the expanded nodes only if the model has temperatures.

**Change.** They are always copied.

**How the code works.** The new loop in `gen3delem.f` uses the same links as `gen3dtemp.f`: `iponoel2d` and `inoel2d` give the elements of a node, `iponor` and `knor` give its expanded nodes (8 for a beam, 3 for the others). It runs only in the first step.

A node in several elements is visited several times. This is needed, because each element can have its own expanded nodes; if they are shared, the same values are written again.

For axisymmetric elements `phi=(k-2)*thicke/2` is minus half the sector angle for `k=1`, zero for `k=2` and plus half for `k=3`, as for the coordinates in `gen3dfrom2d.f`. The loop comes after the call of `gen3dtemp.f`, which copies the radial value without turning it.

**Check.** `velocity_shell.inp`, free flight, by hand (0.005, -0.01, 0.02). ccx 2.22 and 2.24 give 0; patched: exact.

**Limits.** With CPS4, CPE4, CAX4, CPS8R, CPE8R or CAX8R in an implicit step, [22-mass-plane-axisymmetric](../22-mass-plane-axisymmetric/README.md) is needed too.
