# Nonlinear SPRING1 and SPRING2: the slope is always taken at zero elongation

[Pull request 357](https://github.com/Dhondtguido/CalculiX/pull/357) by JayMirzaei, [topic 4349](https://calculix.discourse.group/t/4349)

**Credits.** JayMirzaei found the cause and wrote the repair. The code here is the unchanged pull request. The decks and the tests on this page are mine. Thank you.

**Needs.** 02, if a `*STATIC` step has no NLGEOM, see Limits. Patch 02 needs this one, too: always apply both. They change different files, so the order does not matter. The text is the same for 2.24 and master.

**Needed by.** [02-nonlinear-springs](../02-nonlinear-springs/README.md).

**Symptom.** A nonlinear SPRING1 or SPRING2 in a step with NLGEOM. If the spring becomes softer, ccx needs many iterations and the result is a little off. If it becomes stiffer, ccx stops with an error, at any increment size. SPRINGA is not affected.

**Cause.** `springstiff_n2f.f` looks up the slope in the spring table with the elongation `val`, but in the branches of SPRING1 and SPRING2 `val` is never calculated. The slope is therefore always the one at zero elongation. The force is right, because `springforc_n2f.f` does calculate `val`.

Newton's method needs the slope at the current elongation. With a slope that is too large the steps are too small, and the calculation comes slowly nearer. With a slope that is too small each step goes too far, and it can move away from the solution.

**Change.** `val` is calculated in both branches with the same formula as in `springforc_n2f.f`:

- SPRING1: `u1.n`
- SPRING2: `u1.n1 - u2.n2`

**Check.** One spring, one free displacement, load 50. From theory u1 = 2 and force 50 in both decks.

| | `spring2_soft.inp` | `spring2_stiff.inp` |
|---|---|---|
| table | 40 at 1, 80 at 5 | 10 at 1, 250 at 7 |
| 2.22, 2.24 and master | **1.989**, force 49.889, 52 iterations | **stops** with an error, exit code 201 |
| patched | 2, force 50, 2 iterations | 2, force 50, 2 iterations |

SPRING1 gives the same displacements on 2.24 and master.

**Limits.** A `*STATIC` step without NLGEOM is solved once, also with a nonlinear spring ([issue 335](https://github.com/Dhondtguido/CalculiX/issues/335)). With this patch alone the second such step takes the slope from the end of the first one. Two steps with the same load give u1 = 1.25 and then 5, instead of 1.25 twice; right is 2. With patch 02 both steps are iterated and give 2.

**Tested.** 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, one thread. Alone: 62 small decks with springs. Together with 02: the same decks and the full test suite, where no `.dat` file changed. The suite has only one nonlinear spring (`spring2`), so it shows that nothing else changes; the small decks show that the repair works. I did not run the full suite with this patch alone.

There is no warranty; check the results for your own models.
