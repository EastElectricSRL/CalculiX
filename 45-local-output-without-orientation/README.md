# Local output of elements without orientation

[Issue 368](https://github.com/Dhondtguido/CalculiX/issues/368) by sandervdbroek

**Credits.** sandervdbroek found the cause and proposed the repair of `extrapolate.f` first; FEA-eng confirmed the problem. I wrote it as a separate flag, for the reason below, and changed the two sister routines in the same way. Thank you.

**Needs.** No other patch. It applies before or after the others of this list.

**Symptom.** `*EL FILE, GLOBAL=NO` in a deck with an `*ORIENTATION`, even one that is not used. Elements without an orientation get wrong nodal values: zeros, INF, NaN, or the values of another element. The job ends as usual, without a message. New in 2.24; 2.23 was right according to the issue.

The wrong values can look correct. If an oriented element has a lower number, the element without orientation simply repeats its values. In 2.24 the forces of `*SECTION PRINT, SOF` are wrong too; in master they are not.

**Cause.** `extrapolate.f` first asks whether local output is requested, and inside this test whether the element has an orientation. The part for the global system belongs to the outer test only. An element without an orientation reaches neither part, so nothing is stored for it, but its nodes are written all the same.

**Change.** A flag `ilocal` says whether this element has its own system. If not, the global system is used, as section 7.52 of the manual says and as it was before commit 428d10e. The flag is set in separate steps because the array of the orientations does not exist in a deck without `*ORIENTATION`, and Fortran does not promise to skip the second half of a combined condition.

`extrapolate_se.f` (sensitivity) and `extrapolatefem.f` (CFD with finite elements) have the same test. In the first the case cannot occur today, because all its callers ask for the global system.

**Check.** Two cubes in a row, uniaxial stress 1. The left one has an orientation, for which S11 is 0.64 from theory.

| S11 | left cube | common nodes | right cube |
|---|---|---|---|
| theory | 0.64 | 0.82 | 1 |
| 2.22 | 0.640 | 0.820 | 1.000 |
| `oriented_first.inp`, 2.24 and master | 0.640 | **0.640** | **0.640** |
| `oriented_last.inp`, 2.24 and master | 0.640 | **0.320** | **0** |
| both decks, patched | 0.640 | 0.820 | 1.000 |

In `oriented_last.inp` the wrong values come from memory which was not set. They can be different on your computer; the issue shows INF and NaN.

`section_print.inp`, force on the end of the right cube, theory 1, 0, 0:

| | force |
|---|---|
| 2.24 | **0.640, -0.480, 0** |
| master, and both patched | 1.000, 0, 0 |

**Limits.**

- The change in `extrapolatefem.f` is compiled but not run; I have no deck for it.
- In 2.24 `*SECTION PRINT, SOF` on an oriented element with `GLOBAL=NO` still uses the local stress (seen in the code, not run); in master it does not.
- Only `*EL FILE` and what uses its nodal values are concerned. `*EL PRINT` does not go through these routines; I did not test it.

**Tested.** Alone, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0. 22 small decks with 1 and 4 threads: nine types of solid elements, shells, composites, trusses, beams, heat flux, and decks where nothing may change. The values are those of 2.22 within 1e-4. The B32R beam deck was only checked for NaN. The two shell decks and the composite one are right without the patch as well.

The full test suite with 1 and 4 threads on 2.24 and with 1 thread on master: with 1 thread no `.dat` file changed. With 4 threads seven `*CFD` decks (`coucylcent`, `couette1`, `couette2`, `couette5`, `couseg`, `cousegcomp`, `slant`) differ by at most 0.003, not more than between 1 and 4 threads without the patch; see patch 28. The suite has no deck with `GLOBAL=NO` on `*EL FILE`. The five restart decks (`beamread`, `beamread2`, `beamread3`, `beamread4`, `beamhtfc2`) need the restart file of another deck; I ran them separately with that file; they agree with the reference files of the suite. `poi2dturb` with 4 threads could not be judged, it changes from run to run without the patch as well. Together with the other patches I only checked that it applies.

There is no warranty; check the results for your own models.
