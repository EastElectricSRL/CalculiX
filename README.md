# Patches for CalculiX CrunchiX

Small corrections for ccx that are not in the official source. Each folder has a patch for v2.24 (commit `57a4e71`) and one for master (commit `ca981bc`, 18 December 2026), a short page and, where I have one, a small deck with the right value. The list is at the end of this page.

Every patch here was compiled and run on both versions, on Linux (01 to 08 and 27 one by one; 09 to 26 only together, with 03; then all together; 01 to 28 on aarch64, 29 only on x86_64, 30 alone on both). The list says on which version the full test suite was run. The patches are not reviewed by the CalculiX authors. If one of these problems is solved in the official source, use that.

## Credits

Most of these problems were found by other people, and for many of them the fix was also proposed by others first: above all by sandervdbroek in the CalculiX issue tracker, and by gebab88, JayMirzaei, Durbul, victorkemp, FEA-eng, Disla, Guido Dhondt and the others named on the pages. Each page says who found the cause and who proposed the fix. Where a fix was already published, my part is at most the code, the additions named on the page, the tests and the patch file. If I missed someone, please tell me and I will correct the page.

## Apply

In the CalculiX source folder (the one with `src` and `test`):

    git apply --check path/to/01-friction-stick-slope/v2.24.patch
    git apply path/to/01-friction-stick-slope/v2.24.patch

Then compile as usual. Some patches need others; the list and the page of the patch say which. The others apply alone. All of them also apply together, in the order of the list below. I tested 01 to 08 and 27 one by one, 09 to 26 together with 03, and all 27 together with pull requests 352 and 357 (on 2.24 also 353). I tested 28 alone; together with 01 to 27 I compiled it and ran the `*CFD` decks. I tested 29 alone and together with 01 to 27, only on x86_64, and 30 alone on both and together with 01 to 27 on x86_64 (see their pages). I did not compile or test every smaller combination. With all 27 together the full test suite was run with one thread on both versions, and the decks in these folders with 1 and 4 threads, except `my bar.inp` of patch 07. Compared with 03 and 09 to 26 alone, eight decks of the suite give another `.dat` file. Six have a `*FREQUENCY` step (patch 27): `beam_sens_freq_coord2`, `beam_sens_freq_coord3`, `segmentbeam`, `segmenttet` and `fullseg` get other eigenvalues, `beamfsh1` only a message. In `rotor` and `rotor2` (patch 08) the real parts of the complex frequencies change in the seventh digit, except the first value of `rotor2` (-1.335 before, 0.725 now); the imaginary parts change too.

The patched values and reference files of 09 to 26 are from the set of 03 and 09 to 26; the safest choice is to apply these together.

## PaStiX 6.4.0 with several threads

The PaStiX 6.4.0 interface can leave solver threads behind after each solution, with or without the patches here. For this case add [pull request 352](https://github.com/Dhondtguido/CalculiX/pull/352) by gebab88: it releases the old PaStiX instance. Where the number of threads is limited (job queues, containers), ccx then stops making progress: with 4 threads and a limit of 256, `mass_plane.inp` of patch 22 hangs after 83 solutions, also without my patches. With one thread it finishes.

I tested pull request 352 on 2.24 and master (Linux aarch64), alone and together with patches 03 and 09 to 26: `mass_plane.inp` finishes with 1 to 4 threads, and no deck of the test suite hangs with 4 threads. With 4 threads and the limit above, 19 of the 645 decks did not finish within 90 s or stopped in 2.24 without it; with it two: `truss2`, which also stops with one thread, and `contact15lin` (see below). It applies together with patches 05 and 06, in any order.

## 2.24 with PaStiX and massless contact

In 2.24 `*CONTACT PAIR, TYPE=MASSLESS` with PaStiX gives wrong results: `contact15`, `contact16` and `contact17` of the test suite are 40 to 80 % off, and `contact15lin` can crash. This was found by gebab88 ([pull request 353](https://github.com/Dhondtguido/CalculiX/pull/353)) and is fixed in master. For 2.24 take the change from there; add it also when you use pull request 352, because `contact15lin` crashes more often with it. I tested 353 on 2.24, alone and together with 352 and patches 03 and 09 to 26, with 1 and 4 threads: these four decks finish and agree with their references. My patches do not touch this file.

## Report a problem

Reply in the linked forum topic, or write to me on the [forum](https://calculix.discourse.group/u/octavianS). Please add the ccx version, the solver, the patches used and a small deck. For the official program use the [CalculiX repository](https://github.com/Dhondtguido/CalculiX) or the [forum](https://calculix.discourse.group).

## Warranty, licence, AI

There is no warranty. Check the results for your own models. The licence is GPL version 2, as for CalculiX (see `LICENSE`). The patches and texts were written with the help of AI (Claude).

## List of patches

| patch | symptom | link | full test suite run on |
|---|---|---|---|
| [01-friction-stick-slope](01-friction-stick-slope/README.md) | `*FRICTION` without a stick slope: no friction, no message | [issue 359](https://github.com/Dhondtguido/CalculiX/issues/359) | 2.24 and master |
| [02-nonlinear-springs](02-nonlinear-springs/README.md) | Nonlinear springs in `*STATIC` without NLGEOM: no equilibrium. Needs [PR 357](https://github.com/Dhondtguido/CalculiX/pull/357) | [issue 335](https://github.com/Dhondtguido/CalculiX/issues/335) | 2.24 and master, with PR 357 |
| [03-rigid-body-mpc](03-rigid-body-mpc/README.md) | Zero reactions, lost `*TIE` or wrong `*EQUATION` on a rigid body; NLGEOM stops with a beam moment and a held displacement | [387](https://github.com/Dhondtguido/CalculiX/issues/387), [311](https://github.com/Dhondtguido/CalculiX/issues/311), [83](https://github.com/Dhondtguido/CalculiX/issues/83), [339](https://github.com/Dhondtguido/CalculiX/issues/339) | 2.24 and master |
| [04-mpc-memory](04-mpc-memory/README.md) | Abort in a linear or frequency step with MPCs | none | 2.24 and master |
| [05-pastix-unsymmetric](05-pastix-unsymmetric/README.md) | PaStiX: stop or wrong force with `*UNCOUPLED TEMPERATURE-DISPLACEMENT` | [topic 4430](https://calculix.discourse.group/t/4430) | master; 2.24 with all patches |
| [06-pastix-memory-leaks](06-pastix-memory-leaks/README.md) | PaStiX: two memory leaks | [pull request 352](https://github.com/Dhondtguido/CalculiX/pull/352) | 2.24 and master |
| [07-blanks-in-job-name](07-blanks-in-job-name/README.md) | Blank in the job name: results in the wrong file | [topic 4431](https://calculix.discourse.group/t/4431) | 2.24 and master |
| [08-complex-frequency-coriolis](08-complex-frequency-coriolis/README.md) | `*COMPLEX FREQUENCY, CORIOLIS`: wrong or missing values | [topic 4424](https://calculix.discourse.group/t/4424) | master; 2.24 with all patches |
| [09-coupling-on-edges](09-coupling-on-edges/README.md) | `*COUPLING` on the edge of shells and plane elements: force lost or wrong nodes | [issue 207](https://github.com/Dhondtguido/CalculiX/issues/207) | 2.24 and master, 03 and 09 to 23 together |
| [10-tie-on-2d-and-1d-elements](10-tie-on-2d-and-1d-elements/README.md) | `*TIE` on plane, axisymmetric, shell or beam elements: nodes stay free | [174](https://github.com/Dhondtguido/CalculiX/issues/174), [34](https://github.com/Dhondtguido/CalculiX/issues/34), [forum topic 1660](https://calculix.discourse.group/t/1660) | 2.24 and master, 03 and 09 to 23 together |
| [11-truss-support-values](11-truss-support-values/README.md) | Truss supports: a changed value goes to the wrong node | [164](https://github.com/Dhondtguido/CalculiX/issues/164), [13](https://github.com/Dhondtguido/CalculiX/issues/13) (part) | 2.24 and master, 03 and 09 to 23 together |
| [12-mpc-between-steps](12-mpc-between-steps/README.md) | Wrong frequencies after NLGEOM, or a stop, with rigid bodies and equations. Needs 03, 09, 10, 14. **Corrected on 28 December 2026: if you already use it, add `correction-dynamic-steps.patch` of the same folder** | [226](https://github.com/Dhondtguido/CalculiX/issues/226), [325](https://github.com/Dhondtguido/CalculiX/issues/325) | 2.24 and master, 03 and 09 to 23 together |
| [13-mpc-endless-loop](13-mpc-endless-loop/README.md) | ccx never ends, warning repeated until the disk is full | [issue 288](https://github.com/Dhondtguido/CalculiX/issues/288), [issue 231](https://github.com/Dhondtguido/CalculiX/issues/231) (part) | 2.24 and master, 03 and 09 to 23 together |
| [14-rotations-in-several-steps](14-rotations-in-several-steps/README.md) | Rotation or moment on beams and shells lost after `OP=NEW`. Needs 09, 10; add 17 for new moments in NLGEOM. | [issue 13](https://github.com/Dhondtguido/CalculiX/issues/13) | 2.24 and master, 03 and 09 to 23 together |
| [15-shell-rotations](15-shell-rotations/README.md) | Inclined shell much too stiff if two rotations are held. Needs 03, 09, 10, 12, 14; add 17 for new moments in NLGEOM. | [issue 64](https://github.com/Dhondtguido/CalculiX/issues/64) | 2.24 and master, 03 and 09 to 23 together |
| [16-beam-section-rotation](16-beam-section-rotation/README.md) | Beam with a turned section: wrong bending. Needs 03, 09, 10, 12, 14, 15; add 17 for new moments in NLGEOM, and 30 for `*DYNAMIC` after a static step. | [issue 124](https://github.com/Dhondtguido/CalculiX/issues/124) | 2.24 and master, 03 and 09 to 23 together |
| [17-mean-rotation-memory](17-mean-rotation-memory/README.md) | Crash with a moment on a beam or shell, also in `*MODAL DYNAMIC` | [issue 299](https://github.com/Dhondtguido/CalculiX/issues/299) (part) | 2.24 and master, 03 and 09 to 23 together |
| [18-dynamic-reduced-elements](18-dynamic-reduced-elements/README.md) | `*DYNAMIC` with reduced elements reads outside a field | [issue 358](https://github.com/Dhondtguido/CalculiX/issues/358) | 2.24 and master, 03 and 09 to 23 together |
| [19-initial-velocity](19-initial-velocity/README.md) | Initial velocity on shells, beams and plane elements ignored. Needs 10, 18. | [issue 63](https://github.com/Dhondtguido/CalculiX/issues/63) | 2.24 and master, 03 and 09 to 23 together |
| [20-rigid-body-explicit](20-rigid-body-explicit/README.md) | `*RIGID BODY` on shells and beams stops in explicit dynamics. Needs 03, 09, 10, 18, 19; add 30 (and with it 12, 14, 15) for `*DYNAMIC` after a static step. **Corrected on 28 December 2026: if you already use it, add `correction-explicit-not-finite.patch` of the same folder** | [59](https://github.com/Dhondtguido/CalculiX/issues/59), [367](https://github.com/Dhondtguido/CalculiX/issues/367) | 2.24 and master, 03 and 09 to 23 together |
| [21-orthotropic-flux](21-orthotropic-flux/README.md) | `*SECTION PRINT, FLUX` stops with orthotropic conductivity | [issue 70](https://github.com/Dhondtguido/CalculiX/issues/70) | 2.24 and master, 03 and 09 to 23 together |
| [22-mass-plane-axisymmetric](22-mass-plane-axisymmetric/README.md) | Plane and axisymmetric elements: half the mass in implicit dynamics | [issue 306](https://github.com/Dhondtguido/CalculiX/issues/306) | 2.24 and master, 03 and 09 to 23 together |
| [23-restart-moments-axisymmetric](23-restart-moments-axisymmetric/README.md) | Restart: lost moments, axisymmetric forces 180 times too large. Needs 03, 09, 10, 12, 14; add 17 for new moments in NLGEOM. | none | 2.24 and master, 03 and 09 to 23 together |
| [24-force-on-quadratic-shells-explicit](24-force-on-quadratic-shells-explicit/README.md) | Force on S6, S8 or S8R in explicit dynamics: wrong mass. Needs 03, 09, 10, 12, 14, 18, 19, 20. | none | 2.24 and master, 03 and 09 to 26 together |
| [25-equations-in-modal-dynamics](25-equations-in-modal-dynamics/README.md) | `*MODAL DYNAMIC` crashes with equations or rigid bodies on shells with beams. Needs 17. | [issue 299](https://github.com/Dhondtguido/CalculiX/issues/299) | 2.24 and master, 03 and 09 to 26 together |
| [26-tie-with-common-nodes](26-tie-with-common-nodes/README.md) | `*TIE` with common nodes, or given twice: ccx never ends. Needs 10. | [issue 288](https://github.com/Dhondtguido/CalculiX/issues/288) | 2.24 and master, 03 and 09 to 26 together |
| [27-frequency-eigenvalue-check](27-frequency-eigenvalue-check/README.md) | `*FREQUENCY`: missing or wrong eigenvalues, no message. **Corrected on 28 December 2026: if you already use it, add `correction-eigencheck.patch` of the same folder** | [topic 4428](https://calculix.discourse.group/t/4428) | 2.24 and master, all patches together |
| [28-cfd-several-threads](28-cfd-several-threads/README.md) | `*CFD` with several threads: results change from run to run, in compressible flow also wrong | none | 2.24 and master, alone |
| [29-explicit-anisotropic-wave-speed](29-explicit-anisotropic-wave-speed/README.md) | `*DYNAMIC, EXPLICIT` with orthotropic or anisotropic material: wrong time increment, possibly NaN with exit code 0 | none | 2.24 and master, alone and with 01 to 27 |
| [30-dynamic-after-static](30-dynamic-after-static/README.md) | `*DYNAMIC` with a held rotation or a moment on beams and shells: stop, crash or NaN, above all after a static step; beam joints with an offset: wrong motion. Needs 03, 09, 10, 12, 14, 15. | [289](https://github.com/Dhondtguido/CalculiX/issues/289), [287](https://github.com/Dhondtguido/CalculiX/issues/287) | 2.24 and master, alone and with 01 to 27 |
