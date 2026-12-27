# *TIE between surfaces with common nodes

[Issue 288](https://github.com/Dhondtguido/CalculiX/issues/288), found and explained by sandervdbroek. He also proposed two of the changes used here: no equation but a warning for a common node, and an error if slave and master are the same surface. My addition is the treatment of ties that depend on each other, for example the same tie given twice with slave and master exchanged.

**Needs.** [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md). Apply it first.

**Symptom.** ccx never ends if the slave and master surface of a `*TIE` share nodes, or if the same tie is given twice with slave and master exchanged.

**Cause.** A common node is tied to itself: the equation is 0 = 0.

**Change.** No equation is written for a common node; there is a warning. If slave and master have the same surface name, as in the deck of issue 288, ccx stops with an error. Ties that depend on each other are combined, and only the equations that follow from the others are left out (`src/tiedmpccircular.f`, `src/gentiedmpclate.f`, new).

**How the code works.**

- `gentiedmpc.f` marks the master nodes (`imaster`). It stores equations for later in `nodelate` and `ratiolate`; a negative node number means a circular equation.
- `tiedmpccircular.f` replaces dependent terms on both sides and looks for a common one.
- `gentiedmpclate.f` passes the stored equations to `mpcinsert.f` (patch 10).
- The loop in `tiedcontact.c`: Fortran cannot enlarge a C field. If `nodempc` is too small, `mpcinsert.f` changes nothing, `ilate` stays at this equation, C enlarges the fields and calls again. `cascade.c` enlarges them in the same way. The new addresses go back through `nodempcp` and `coefmpcp`, as before.
- `contains`: these small routines share the local lists. `move_alloc` enlarges a list, like `RENEW` in C.

**Check.** U3 at the top, by hand 0.002: `tie_common.inp` (common nodes) and `tie_reversed.inp` (tie given in both directions). ccx 2.22 does not end and repeats the same warning; patched 0.002.

**Limits.** Equations 0 = 0 written only with `*EQUATION` are not treated. The same faces under two surface names are not recognized as the same surface. On plane elements a node tied to itself is left out without a warning.
