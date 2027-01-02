# Labels of network elements: sets with GENERATE, and branches

[Pull request 192](https://github.com/Dhondtguido/CalculiX/pull/192) by oursland

**Author.** oursland found both causes and wrote both repairs. All changed lines are oursland's, nothing was adapted. Thank you. The decks and this text are mine.

**Needs.** No other patch. It applies before or after the others of this list.

**Symptom.** Two independent defects.

1. Restrictors, orifices or vortices for a liquid (parameter `LIQUID`) assigned with `*ELSET, GENERATE`: ccx stops with "specific gas constant is close to zero".
2. A gas network with `BRANCH` elements whose numbers are not 1, 2, 3 and so on, for example because a solid has number 1: ccx crashes, or starts with other pressures.

**Cause.**

1. `fluidsections.f`: a range is stored as first element, last element, minus increment. In the loop over the range the element is `k`, but the label was changed in `lakon(ialset(j))`, that is `lakon(-1)`. The elements between the first and the last one kept the gas label. `lakon(-1)` lies before the field.
2. `initialnet.f`: `nelem=ieg(i)` is the element, but the label was read from `lakon(i)`. If element `i` is a branch and `nelem` is not, the properties of `nelem` are used as element numbers.

**Change.** `lakon(k)` and `lakon(nelem)`.

**Why this is right.** The result must not depend on how a set is written or how elements are numbered. All other lines of the two loops already use `k` and `nelem`.

**Check.** Values from theory are in [expected.txt](expected.txt).

| deck | right | 2.22 | 2.24 and master | patched |
|---|---|---|---|---|
| `liquid_generate.inp`, pressure in nodes 2, 4, 6 | 1.03E5, 1.02E5, 1.01E5 | stops | stops | right |
| `gas_split.inp`, mass flow in nodes 3, 7, 12 | 6.17314E-2, 1.06388E-2, 5.10926E-2 | crash | crash | right |

AddressSanitizer on 2.24, `gas_split.inp`: reads outside the fields in `initialnet.f:510` to `:537`; patched: nothing.

**Limits.** The second repair changes the pressures with which the iteration starts, so the number of iterations can change in models with branches. Orifice types that are not allowed for liquids are now refused in a `GENERATE` set too, as they are in a list.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0: the decks here and the full test suite, with 1 and 4 threads. With 1 thread no result changed. With 4 threads the suite was judged on the `.dat` files and exit codes only, against clean runs, with a limit of 1e-6 of the largest value or three times the spread of the clean runs: nothing above it, except a few `*CFD` decks which change from run to run with and without the patch (see patch 28). In 2.24 the decks `leifer2`, `load1` and `truss2` stop there with and without the patch. Patches 31 to 43 all together: on Linux x86_64, PaStiX 6.5, one thread, alone and after patches 01 to 28 (12, 20 and 27 as they were before their correction, and with one more patch which is not published yet); every `.dat` and `.frd` file of the suite is the same with and without them. Together with 29, 30 and the corrected 12, 20 and 27 I only checked that they apply.

There is no warranty; check the results for your own models.
