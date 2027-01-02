# User elements beside beams or shells

[Pull request 348](https://github.com/Dhondtguido/CalculiX/pull/348). **brunopostle found the cause, proposed the repair first in [issue 170](https://github.com/Dhondtguido/CalculiX/issues/170) and wrote the pull request.** The change is in `v2.24.patch` and `master-ca981bc.patch`, unmodified. The false stop was reported before, without the cause, by acet in [forum topic 2911](https://calculix.discourse.group/t/2911). `addition.patch` and the decks are mine.

**Needs.** No other patch. **Apply two files: first `v2.24.patch` or `master-ca981bc.patch`, then `addition.patch`** (the same file for both versions). They apply before or after the others of this list.

The pull request alone is not recommended: it repairs the false stop, but opens a silent wrong result. See "Why not alone".

**Symptom.** A model with a user element (U1, US3) and a beam or shell stops: "first thickness in node 1 of element 8 is zero".

**Cause.** `gen3delem.f` collects the nodes of beams and shells for the expansion. User elements are not excluded. No branch sets their number of nodes `numnod`, so the value of the element before is used, and thicknesses are read which do not exist (AddressSanitizer: read outside a field with US3).

**What is right.** User elements are not expanded, so they do not belong in this list. If the two parts have no common node the results are exact: `user_beam.inp` 0.3 and 0.2142857, `user_shell.inp` 0.03 and -0.01125.

**Why not alone.** `user_beam_common.inp`: a U1 beam and a B31 beam share node 12. After the expansion the B31 has new nodes. `gen3dconnect.f` ties them to the old node for solid, spring and mass elements, but not for user elements. The parts are not connected: node 12 does not move, from theory it moves by 0.1, and the job ends without a message. Without the patch the false stop prevents this. The defect in `gen3dconnect.f` is older than the pull request, but the patch makes it reachable.

The result even depends on the load: with a force on node 12 itself (also a very small one) the program makes an equation for this node, and the parts are connected as by a hinge. The same happens with plane elements.

**The addition.** `addition.patch`, 20 lines. ccx stops if a node belongs to a user element and to a beam, shell or plane element, and names the node and the element. Two parts can be connected with separate nodes and `*EQUATION`.

| deck | theory | pull request alone | with the addition |
|---|---|---|---|
| `user_beam.inp`, `user_shell.inp` | 0.3 and 0.2142857; 0.03 and -0.01125 | right | right |
| `user_beam_common.inp` | 0.1 | 0, no message | stops, names node 12 and element 9 |
| `user_beam_equation.inp` | 0.1 | 0.1 | 0.1 |

AddressSanitizer (v2.24) reports nothing in the changed routine. A user element with a node of a solid element is still accepted.

**Limits.** The stop also refuses models with a force on the common node, which the pull request alone connects as a hinge. They stopped before the pull request too. The other way, user elements in the list of `gen3dconnect.f`, needs a study of the rotations.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0: the decks here and the full test suite, with 1 and 4 threads. With 1 thread no result changed. With 4 threads the suite was judged on the `.dat` files and exit codes only, against clean runs, with a limit of 1e-6 of the largest value or three times the spread of the clean runs: nothing above it, except a few `*CFD` decks which change from run to run with and without the patch (see patch 28). In 2.24 the decks `leifer2`, `load1` and `truss2` stop there with and without the patch. Patches 31 to 43 all together: on Linux x86_64, PaStiX 6.5, one thread, alone and after patches 01 to 28 (12, 20 and 27 as they were before their correction, and with one more patch which is not published yet); every `.dat` and `.frd` file of the suite is the same with and without them. Together with 29, 30 and the corrected 12, 20 and 27 I only checked that they apply. The test deck of the pull request is not included.

There is no warranty; check the results for your own models.
