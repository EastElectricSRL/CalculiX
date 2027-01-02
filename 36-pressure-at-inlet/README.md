# Initial pressure next to an inlet or outlet

[Pull request 199](https://github.com/Dhondtguido/CalculiX/pull/199) by oursland

**Author.** oursland found the cause and wrote the repair in `v2.24.patch` and `master-ca981bc.patch`. All changed lines there are oursland's, nothing was adapted. Thank you. `addition.patch` and the decks are mine and not part of that work.

**Needs.** No other patch. **Apply two files: first `v2.24.patch` or `master-ca981bc.patch`, then `addition.patch`** (the same file for both versions). They apply before or after the others of this list.

**Why two files.** What the pull request changes is right, but it is not complete: with a given mass flow and no initial pressure at the inlet, a run can still fail if there are several elements between inlet and outlet.

**Symptom.** The pull request: ccx reads memory before the field `v`; I have no deck where this is seen in the results. The addition: a false stop, "loss coefficients for a user element do not apply to reversed flow".

**Cause.** `preinitialnet.f` estimates a pressure and compares it with the pressure of the next node. If the next element is an inlet or outlet, `networkneighbor.f` returns node 0 and `v(2,0)` is read. If there is no neighbour, `nodenei` was not set at all.

**Change.** No comparison if the node is 0; `nodenei` starts with 0.

**Why this is right.** Node 0 means "the network ends here". There is no pressure with which the estimate could be in conflict. All other places in the routine already treat 0 in this way.

**Check.** `inflow_one.inp`, one restrictor, theory 1.01E5 in node 2: right in 2.22, 2.24 and patched. AddressSanitizer: 2.24 and master read 16 bytes before `v` in `preinitialnet.f:328`; patched: nothing.

**What is missing.** `inflow_three.inp` has three equal restrictors in series; from theory 1.03E5, 1.02E5 and 1.01E5. 2.22, 2.24, master and 2.24 with pull request 199 stop with "loss coefficients for a user element do not apply to reversed flow".

The estimate starts at the outlet. The pressure of the next node is not known yet, which the routine stores as 0. 0 is smaller than the estimate, so the branch is analysed again with the ratio of the pressures at its ends. The pressure at the inlet is also still 0: the ratio is 1.E5/0, and all pressures of the branch become NaN, also the prescribed one. Traced in a copy of the program.

**The addition.** `addition.patch`, 9 lines: if the pressure at one end is not known, keep the small slope. Until now this case could only give NaN or 0. With it `inflow_three.inp` gives the values from theory, with 1 and 4 threads, in v2.24 and master, and AddressSanitizer (v2.24) reports nothing.

**Limits.** The test suite never reaches the lines of the addition (counted: 0 of its 105 network decks). Its only evidence are my own decks: four reach it, all with the pressures from theory. Without the addition give an initial pressure at the inlet. `preinitialnet.f` also demands an initial pressure at the inlet or not, depending on the order of the element numbers; neither patch changes this.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0: the decks here and the full test suite, with 1 and 4 threads. With 1 thread no result changed. With 4 threads the suite was judged on the `.dat` files and exit codes only, against clean runs, with a limit of 1e-6 of the largest value or three times the spread of the clean runs: nothing above it. In 2.24 the decks `leifer2`, `load1` and `truss2` stop there with and without the patch. Patches 31 to 43 all together: on Linux x86_64, PaStiX 6.5, one thread, alone and after patches 01 to 28 (12, 20 and 27 as they were before their correction, and with one more patch which is not published yet); every `.dat` and `.frd` file of the suite is the same with and without them. Together with 29, 30 and the corrected 12, 20 and 27 I only checked that they apply.

There is no warranty; check the results for your own models.
