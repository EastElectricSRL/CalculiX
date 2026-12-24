# Patches for CalculiX CrunchiX

Small corrections for ccx that are not in the official source. Each folder has a patch for v2.24 (commit `57a4e71`) and one for master (commit `ca981bc`, 18 December 2026), a short page and, where I have one, a small deck with the right value. The list is at the end of this page.

Every patch here was compiled and run on both versions, on Linux aarch64. The list says on which version the full test suite was run. The patches are not reviewed by the CalculiX authors. If one of these problems is solved in the official source, use that.

## Apply

In the CalculiX source folder (the one with `src` and `test`):

    git apply --check path/to/01-friction-stick-slope/v2.24.patch
    git apply path/to/01-friction-stick-slope/v2.24.patch

Then compile as usual. Each patch applies alone. They also apply together, in the order of the list below. I have tested each one alone, not all of them together.

## Report a problem

Reply in the linked forum topic, or write to me on the [forum](https://calculix.discourse.group/u/octavianS). Please add the ccx version, the solver, the patches used and a small deck. For the official program use the [CalculiX repository](https://github.com/Dhondtguido/CalculiX) or the [forum](https://calculix.discourse.group).

## Warranty, licence, AI

There is no warranty. Check the results for your own models. The licence is GPL version 2, as for CalculiX (see `LICENSE`). The patches and texts were written with the help of AI (Claude).

## List of patches

| patch | symptom | link | full test suite run on |
|---|---|---|---|
| [01-friction-stick-slope](01-friction-stick-slope/README.md) | `*FRICTION` without a stick slope: no friction, no message | [issue 359](https://github.com/Dhondtguido/CalculiX/issues/359) | 2.24 and master |
| [02-nonlinear-springs](02-nonlinear-springs/README.md) | Nonlinear springs in `*STATIC` without NLGEOM: no equilibrium. Needs [PR 357](https://github.com/Dhondtguido/CalculiX/pull/357) | [issue 335](https://github.com/Dhondtguido/CalculiX/issues/335) | 2.24 and master, with PR 357 |
| [03-rigid-body-mpc](03-rigid-body-mpc/README.md) | Zero reactions, lost `*TIE` or wrong `*EQUATION` on a rigid body | [387](https://github.com/Dhondtguido/CalculiX/issues/387), [311](https://github.com/Dhondtguido/CalculiX/issues/311) | 2.24 and master |
| [04-mpc-memory](04-mpc-memory/README.md) | Abort in a linear or frequency step with MPCs | none | 2.24 and master |
| [05-pastix-unsymmetric](05-pastix-unsymmetric/README.md) | PaStiX: stop or wrong force with `*UNCOUPLED TEMPERATURE-DISPLACEMENT` | [topic 4430](https://calculix.discourse.group/t/4430) | master only |
| [06-pastix-memory-leaks](06-pastix-memory-leaks/README.md) | PaStiX: two memory leaks | none | 2.24 and master |
| [07-blanks-in-job-name](07-blanks-in-job-name/README.md) | Blank in the job name: results in the wrong file | [topic 4431](https://calculix.discourse.group/t/4431) | 2.24 and master |
| [08-complex-frequency-coriolis](08-complex-frequency-coriolis/README.md) | `*COMPLEX FREQUENCY, CORIOLIS`: wrong or missing values | [topic 4424](https://calculix.discourse.group/t/4424) | master only |
