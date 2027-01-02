# `*DYNAMIC` after `*RESTART, READ` from a static step

Related: [issue 358](https://github.com/Dhondtguido/CalculiX/issues/358) by sandervdbroek

**Credits.** sandervdbroek found the same kind of error in decks without restart, explained it and gave the repair (issue 358, [patch 18](../18-dynamic-reduced-elements/README.md)). The cause for a restart and the repair here are mine. I found no earlier report of it. [Topic 623](https://calculix.discourse.group/t/623) by vollmerb is about another error: the accelerations are not in the restart file, so a restart from a `*DYNAMIC` step differs a little from the continuous calculation. This patch does not change that.

**Needs.** No other patch. It applies before or after the others of this list. For shells, plane elements and B31R add patch 18, too.

**Needed by.** eigenvalues-with-heat-transfer (not yet available, see the [manual](../MANUAL.md)).

**Symptom.** A static step writes a restart file. A second run reads it and starts with an implicit `*DYNAMIC` step. With C3D8R, C3D20R and C3D4, and with elements which are expanded into them (for example S4R), the start of the step is wrong. There is no message. ccx 2.22 on Windows crashes. A `*COUPLED TEMPERATURE-DISPLACEMENT` step after a static step has the same error.

**Cause.** `mi(1)` is the number of integration points per element for which there is memory. After a static step the restart file has the number for the stiffness. The mass matrix for the initial accelerations (`intscheme=1` in `e_c3d.f`) needs more:

| element in the restart file | static step | initial accelerations |
|---|---|---|
| C3D8R | 1 | 8 |
| C3D20R | 8 | 27 |
| C3D4 | 1 | 4 |

The second deck has no `*ELEMENT` card, so `allocation.f` does not see the element types and takes `mi(1)` from the file. Then `materialdata_me.f` reads `xstiff(j,iint,iel)` for `iint` larger than `mi(1)`: this is a point of one of the next elements or, at the end of the field, foreign memory. With `NLGEOM`, `e_c3d.f` does the same with `sti`.

**Change.**

- `restartshort.f` reads the element labels, too, and returns `ipdyn`, the number of points for a dynamic step.
- `allocation.f` uses it for `*DYNAMIC` and for coupled temperature-displacement steps. Other steps keep the number of the file.
- `restartread.f` keeps the larger number of points. The new subroutine `restartreadgp` reads the fields with integration points.
- `readinput.c`, `CalculiX.h`: the new argument.

**How the code works.** The file has m points per element, the program M >= m. Value i of point j of element k of `sti(6,M,ne)` is at position `i+6*(j-1)+6*M*(k-1)`; in the file there is m instead of M. So for k > 1 the positions are different. `restartreadgp` puts the points 1 to m of each element in their place. The points m+1 to M stay zero, as in a run without restart. For M = m nothing changes.

`restartshort.f` reads `ialset` record by record. For an entry which is in no set it did not read the record; now it does. Otherwise the labels would be taken from the wrong record.

**Check.** Run `restart_static.inp`, copy `restart_static.rout` to `restart_dynamic.rin`, then run `restart_dynamic.inp`. A bar of C3D8R elements is pulled by a sudden force. Seven more elements are separate and fixed, so their modulus must not matter. `two_steps.inp` has the same two steps in one deck. U1 of node 11 in mm, the same on 2.24 and master with 1 and 4 threads:

| increment | restart, without the patch | restart, with the patch | two steps in one deck, with and without the patch |
|---|---|---|---|
| 1 | **2.806056E-4** | 4.049273E-4 | 4.049273E-4 |
| 20 | **9.140119E-3** | 9.198092E-3 | 9.198092E-3 |

From theory for the end of the step: stress 100 MPa, u = 100 t/(density · wave speed) = 9.524E-3 mm for a bar without discretization error; ten elements give a little less.

2.22 gives 4.034120E-4 and 9.197753E-3 with `two_steps.inp`. A separate small program for this bar gives the same. 2.24 and master differ from this by 0.4 % in the first increment, also without restart: see the first point of "Limits".

**Limits.**

- With a restart you get what you get without restart, not more. In 2.24 and master a static step computes the stiffness of C3D8R only in one point. The other seven are zero in the mass matrix for the initial accelerations, where a small part of the stiffness is added. This is the difference to 2.22 above. It is not repaired here.
- A restart file with `*DAMAGE INITIATION` data is not covered: `restartread.f` and `skip.f` have `write(15)` there instead of `read(15)`. This is another error.
- With contact I compared only one or two increments.
- Not tested: `*UNCOUPLED TEMPERATURE-DISPLACEMENT` (the same change applies), composite elements, a 2.24 built for Windows.
- Windows: a ccx made with gfortran can lose the decimals of the numbers in the deck after `*RESTART, READ`, if Windows uses a decimal comma: `1.9e-07` is read as 1. This is an error of the GCC runtime library ([bug 121759](https://gcc.gnu.org/bugzilla/show_bug.cgi?id=121759)), not of CalculiX. I saw it with 2.22. Numbers without a decimal point, as in `restart_dynamic.inp`, are read correctly.

**Tested.** Together with patch 18, on 2.24 (`57a4e71`) and master (`ca981bc`), Linux aarch64, PaStiX 6.4.0:

- 29 restarts into `*DYNAMIC`, each compared with the same steps in one deck, and one into `*STATIC`: C3D8R, C3D20R, C3D4 and S4R, with and without `NLGEOM`, plasticity, contact, initial stresses, `STEP=`, a second restart, and C3D8 and S4 as a control; 1 and 4 threads. The displacements are the same as without restart.
- With AddressSanitizer (2.24 built with SPOOLES, 1 thread): no wrong access with the patch, 17 decks with wrong access without it.
- The full test suite with 1 and 4 threads on both versions: with 1 thread nothing changes. With 4 threads some `*CFD` decks differ, as they do from run to run without this patch (see patch 28); the largest difference on master is 0.004 in `cousegcomp`. `poi2dturb` on 2.24 could not be judged for the same reason.

On Linux x86_64 with PaStiX 6.5 through our own solver interface and 1 thread, also this patch alone: the restart decks, and `*COUPLED TEMPERATURE-DISPLACEMENT` after a static step (without the patch the displacements are wrong by 3 to 5 %).

Together with the other patches I only checked that it applies.

There is no warranty; check the results for your own models.
