# Equations and ties on a rigid body

[Issue 387](https://github.com/Dhondtguido/CalculiX/issues/387), [issue 311](https://github.com/Dhondtguido/CalculiX/issues/311)

**Symptom.** Zero reaction at the reference node in 2D models, a `*TIE` on a rigid body is lost, or an `*EQUATION` is not satisfied after a large rotation.

**Cause.** `src/cascade.c` substitutes a nonlinear MPC into a linear one. The result is valid for increments, but was used for total displacements. With face-to-face contact, `src/nonlingeo.c` did not repeat the substitution.

**Change.** `cascade.c`, `nonlingeo.c`, `nonlinmpc.f`. The reference file of `test/scheibe` was wrong and is replaced.

**Check.**

| deck | by hand | 2.22, 2.24, master | patched |
|---|---|---|---|
| `rigidf2f1.inp`, RF1 at node 90 | 40 | 0 | 40 |
| `rigidf2f2.inp`, U1 at node 90 | 0.02 | 0 | 0.02 |

**Limits.** Dynamic steps with face-to-face contact are not tested. Not solved: a dynamic step after a static one, and an NLGEOM step after a linear one. In the test suite seven decks change within the convergence tolerance; `truss2` stops with and without the patch, at another increment.
