# Networks with typed and generic elements

[Pull request 196](https://github.com/Dhondtguido/CalculiX/pull/196) by oursland

**Author.** oursland found the cause and wrote the repair. All changed lines are oursland's, nothing was adapted. Thank you. The decks and this text are mine.

**Needs.** No other patch. It applies before or after the others of this list.

**Symptom.** New in 2.24, 2.22 is right. A network contains elements with a `TYPE` on `*FLUID SECTION` and generic elements without it. In a liquid network ccx stops: "a branch of the network seems to be a liquid branch, however, element 6 has label D". In a gas network it finishes, but the temperature behind the generic element is NaN.

**Cause.** `checkforhomnet.f` starts at an inlet or outlet and visits the neighbours in `inoeln`. In 2.24 `networkelementpernode.f` puts all elements with label `D` into this field. The check needs three things that only the typed elements have: an entry in `ieg` (only those are activated again at the end), nodes in `itg`, and a type.

**Change.** Elements that are not in `ieg` are skipped, like elements that were already visited.

**Why this is right.** The routine asks whether a branch mixes gas, liquid and channel elements. A generic element has no such type, it only carries heat with a given mass flow, so it cannot make a branch inhomogeneous. `nident` needs a sorted field; `envtemp.f` fills `ieg` in increasing order. All end nodes of typed elements are in `itg` when the check is called, also those shared with a generic element, because `envtemp.f` adds them again.

**Check.** Values from theory are in [expected.txt](expected.txt).

| deck | right | 2.22 | 2.24 and master | patched |
|---|---|---|---|---|
| `mixed_network.inp`, pressure in nodes 2, 4, 6 | 1.03E5, 1.02E5, 1.01E5 | right | stops | right |
| `mixed_gas.inp`, temperature in node 12 | 300 | 300 | NaN, exit code 0 | 300 |

AddressSanitizer on 2.24, `mixed_gas.inp`: read of freed memory in `preinitialnet.f:70` and `:795`, because the generic element stayed deactivated; patched: nothing.

**Limits.** A node between two typed elements which also belongs to a generic element needs an initial pressure (node 4 in `mixed_network.inp`): `preinitialnet.f` counts the generic element, too, and stops with "belongs to more than 2 network elements". The same network without the generic element does not need it. The patch leaves this as it is. Both decks prescribe the temperature in the node shared by the two kinds of elements. If it is unknown, 2.22 with SPOOLES stops with a singular matrix. This was so before and the patch does not change it.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0: the decks here and the full test suite, with 1 and 4 threads. With 1 thread no result changed. With 4 threads the suite was judged on the `.dat` files and exit codes only, against clean runs, with a limit of 1e-6 of the largest value or three times the spread of the clean runs: nothing above it, except a few `*CFD` decks which change from run to run with and without the patch (see patch 28). In 2.24 the decks `leifer2`, `load1` and `truss2` stop there with and without the patch. Patches 31 to 43 all together: on Linux x86_64, PaStiX 6.5, one thread, alone and after patches 01 to 28 (12, 20 and 27 as they were before their correction, and with one more patch which is not published yet); every `.dat` and `.frd` file of the suite is the same with and without them. Together with 29, 30 and the corrected 12, 20 and 27 I only checked that they apply.

There is no warranty; check the results for your own models.
