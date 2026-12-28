# Missing temperature or global result file

[Pull request 186](https://github.com/Dhondtguido/CalculiX/pull/186). **oursland found the cause and wrote the repair.** sandervdbroek described the case of `*TEMPERATURE, FILE=` in a comment there. Adapted: only the comment in the code is shorter. The decks are mine.

**Needs.** No other patch. It applies before or after the others of this list.

**Symptom.** `*TEMPERATURE, FILE=` with a missing file: one line in the output, then, in a first step, the job ends as usual with 1.2357 degrees in all nodes. `*SUBMODEL` and `*CRACK PROPAGATION`: a false message about memory.

**Cause.** `readfrd` sets the numbers of nodes and elements to -1 and returns -1. Nobody looks at the return value, and the checks which follow look for 0.

**Why the change is right.** `readfrd` returns 1 after success and -1 only if the file cannot be opened, has no frd header, or cannot be positioned; in these cases there is nothing to compute with. The value 1.2357111319 is the mark of ccx for "no value given", not a temperature. Where the file can be read nothing changes. Four submodel decks of the suite give the same files as before when their global result file is there.

**Check.** `temp_missing.inp`, `global_missing.inp` and `crack_missing.inp` stop with exit code 201 and the name of the file. `temp_read.inp` (run `temp_make.inp` first): u = 1.2E-5 * 100 * 1 = 1.2E-3 before and after.

**Limits.** If the file is there but has no temperatures for the step in `BSTEP=`, ccx 2.24 only prints an INFO and still computes with 1.2357 degrees. sandervdbroek describes this in the pull request, too; it is not corrected here.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0: the decks here and the full test suite, with 1 and 4 threads. The three decks with a missing file were run on x86_64 only; on aarch64 I ran the same decks with a file which is there but is no frd-file. With 1 thread no result changed. With 4 threads the suite was judged on the `.dat` files and exit codes only, against clean runs, with a limit of 1e-6 of the largest value or three times the spread of the clean runs: nothing above it, except a few `*CFD` decks which change from run to run with and without the patch (see patch 28). In 2.24 the decks `leifer2`, `load1` and `truss2` stop there with and without the patch. Patches 31 to 43 all together: on Linux x86_64, PaStiX 6.5, one thread, alone and after patches 01 to 28 (12, 20 and 27 as they were before their correction, and with one more patch which is not published yet); every `.dat` and `.frd` file of the suite is the same with and without them. Together with 29, 30 and the corrected 12, 20 and 27 I only checked that they apply.

There is no warranty; check the results for your own models.
