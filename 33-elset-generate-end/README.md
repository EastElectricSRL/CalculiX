# *ELSET, GENERATE with an end value after the last element

[Pull request 189](https://github.com/Dhondtguido/CalculiX/pull/189). **oursland found the cause and wrote the repair.** Taken from that pull request: one line of `src/noelsets.f`. Left out: all other parts (new checks of input). The decks are mine.

**Needs.** No other patch. It applies before or after the others of this list.

**Symptom.** ccx warns that the end value was "replaced by ne", but uses the highest node number. If it is smaller than the element numbers, elements are missing in the set: loads or sections are lost without a message. If it is larger, the set contains elements which do not exist.

**Cause.** `ialset(nalset+2)=nk` in the branch for element sets, copied from the branch for node sets.

**Why the change is right.** A set `first, last, step` is read everywhere as "from `first` while less than `last`, and `last`". `ne` is the largest valid element number, `nk` belongs to nodes. The lines before guarantee `first <= ne`. The value now agrees with the warning. Decks without this warning are not affected.

**Check.** `set_end_lost.inp`: four cubes with pressure 1, reaction 4 from theory; ccx 2.24 gives 1. `set_end_beyond.inp`: the same with other numbers; ccx 2.24 writes outside its fields in `solidsections.f` and aborts.

**Limits.** If the end value is not `first + n*step`, `ne` itself is still added to the set; this is the same for node sets. A step of zero or less is not checked when the end value is replaced. The set is cut at the highest number known where the card stands: define elements first.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0: the decks here and the full test suite, with 1 and 4 threads. With 1 thread no result changed. With 4 threads the suite was judged on the `.dat` files and exit codes only, against clean runs, with a limit of 1e-6 of the largest value or three times the spread of the clean runs: nothing above it, except a few `*CFD` decks which change from run to run with and without the patch (see patch 28). In 2.24 the decks `leifer2`, `load1` and `truss2` stop there with and without the patch. Patches 31 to 43 all together: on Linux x86_64, PaStiX 6.5, one thread, alone and after patches 01 to 28 (12, 20 and 27 as they were before their correction, and with one more patch which is not published yet); every `.dat` and `.frd` file of the suite is the same with and without them. Together with 29, 30 and the corrected 12, 20 and 27 I only checked that they apply.

There is no warranty; check the results for your own models.
