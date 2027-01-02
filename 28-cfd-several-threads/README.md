# CFD with several threads

I found no issue or forum topic about this (27 December 2026).

**Needs.** No other patch. It applies to 2.24 and to master (`ca981bc`), alone or on top of my patches 01 to 27, which do not change these two files.

**Needed by.** cfd-residual-sum (not yet available, see the [manual](../MANUAL.md)).

**Symptom.** `*CFD` with two or more threads: the residuals in the `.fcv` file differ in every run, and a steady calculation stops at another iteration each time, often too early. In compressible flow with equations or cyclic symmetry the velocities and pressures can be wrong, too. With one thread everything repeats. There is no message.

If `OMP_NUM_THREADS` is not set, the equations are still treated by all cores, although ccx writes "Using up to 1 cpu(s) for CFD".

**Cause.** Two places where several threads change the same number at the same time:

- `src/applybounfem.f`, compressible flow: one equation starts before the correction of the previous one is complete, or its correction is lost. The code assumed that no two equations use the same degree of freedom. In cyclic symmetry they do: vx and vy of a node need the same two velocities on the other side.
- `src/calcdev.f`: each thread adds the common sum to `vconmax` and `vmax`, and sets the sum back to zero while another thread may still need it. This is new in 2.24.

**Change.** These statements are executed by one thread (`omp single`). The expensive loops still use all threads.

**How the code works.**

- An equation is a·x = 0, with a scaled to length 1 by `normmpc.f`. The residual is r = a·x, and each term is corrected: x = x - r a. If two equations use the same x, the second one needs the corrected x. So the loop now runs in the order of `ilmpc`, as with one thread. Sharing the equations between threads would need a list of the equations that belong together; the loop is too short for this.
- `calcdev.f`: the sums over the nodes are still made by all threads (`reduction`). Only the assignments between the loops are inside `omp single`. The other threads wait at its end, so none uses an old or a deleted sum.
- With one thread nothing changes: same operations, same order.

**Check.** I made 100 runs for each number of threads and each version. PaStiX used one thread. The ranges are from both versions, 2.24 and master.

| deck | right value | 2, 3, 4 threads, unpatched | patched |
|---|---|---|---|
| `two_walls.inp`, vx of node 1 | -3 (theory) | often -1 or 3; almost no run has all nodes right | -3, all nodes right |
| `couette_flow.inp`, iterations | 252 (one thread) | 133 to 252 | 252 |
| `test/poi2dturb.inp`, iterations | 535 (one thread) | 465 to 537 | 535 |
| `test/cousegcomp.inp`, `.dat` file | as with one thread | 2 threads: same; 3 and 4: different in all runs, pressure up to 1 % off | same in all runs |

A second series of 50 runs each, with a separate build, confirmed the table. In it 3 of the 300 unpatched runs of `two_walls.inp` had all nodes right, all with 2 threads; in my 600 runs there was none.

With one thread, all 16 `*CFD` decks of the test suite give identical `.dat`, `.frd` and `.fcv` files with and without the patch. With 4 threads and the patch they repeat exactly; without it `slant.inp` stops after about 1800 instead of 2625 iterations.

`two_walls.inp` is one iteration of a uniform flow with 403 equations that all use node 1; the values from theory are explained in the deck. `couette_flow.inp` is the flow between a fixed and a moving wall, exact solution vx = y.

**Try it.** In an empty folder with the two decks, on Linux:

    export CCX_NPROC_EQUATION_SOLVER=1
    for t in 1 2 3 4; do
      for k in 1 2 3 4 5; do
        OMP_NUM_THREADS=$t ccx two_walls > /dev/null
        echo "two_walls, $t threads: $(cksum < two_walls.dat)"
        OMP_NUM_THREADS=$t ccx couette_flow > /dev/null
        echo "couette_flow, $t threads: $(tail -1 couette_flow.fcv)"
      done
    done

- `two_walls`: the number must be the same in all lines. Compare the whole file: node 1 alone can be right by chance.
- `couette_flow`: the first number is the last iteration, 252 in all lines with the patch. Without it, it changes with 2 or more threads.
- Use 2.24 or master. In 2.22 the second place does not exist, and `couette_flow.inp` with several threads often runs to the limit of 5000 iterations. This is another behaviour, which I did not study.

ThreadSanitizer reports both places without the patch and none of them with it. It still reports four variables that all threads set to the same value (`nref`, `xtu`, `xkin` in `applybounfem.f`, `ca` in `presgradient.f`); this has no effect.

**Limits.**

- Equations with common terms are corrected once per iteration, one after the other. The last one is satisfied, the earlier ones only approximately, unless they are independent as in cyclic symmetry. This is the method of ccx and not changed.
- With another number of threads the last digits can differ, because the element contributions are added in another order. If PaStiX uses several threads, they can also differ from run to run (`poi2dturb.inp`: 3e-15).
- I tested on Linux x86_64 with gcc 15.2 and PaStiX 6.5 (its interface file `pastix.c` was adapted, the same in all versions compared). On Linux aarch64 I ran 22 `*CFD` decks 20 times each with 1 to 4 threads, and the full test suite with 1 and 4 threads, on 2.24 and master: the patched version repeats, and with one thread the suite gives the same files as without the patch. Together with patches 01 to 27 I compiled it and ran the `*CFD` decks: same files as with this patch alone.
- In 2.24 `calcdev.f` does not set the sum back to zero between the components, so the residual of vy contains vx and so on, also with one thread. In 2.22 each component had its own sum. I did not change this, because it changes the number of iterations with one thread.
