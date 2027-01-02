# Patches for CalculiX, by chapter

**Version 1.2, 2 January 2027, 14:41 (UTC+2).** The [patch manual](MANUAL.md) and the [guide with pictures](ELEMENTS-AND-MATERIALS.md) always have the same version. What changed: [What is new](#what-is-new).

Look for your kind of model, then for the symptom. Each patch that is available here has its own page with the cause, a small deck, the right value and the limits.

**These patches are not part of the official [CalculiX](https://github.com/Dhondtguido/CalculiX) release.** They are corrections to its source code, for 2.24 and for the master of 18 December 2026.

What each element and each material model does, with pictures: [Elements and material models](ELEMENTS-AND-MATERIALS.md).

[CalculiX](https://www.calculix.de) is the work of Guido Dhondt and Klaus Wittig, who give it to everybody for free. Thank you.

**What the status means**

| status | meaning |
|---|---|
| available here | compiled and tested, you can download the patch from this page; see its page for what was tested |
| not yet available | written, but not yet checked, compiled and tested completely. It may still change or be dropped |
| planned | not written yet; some are studied, others only noted. "Reported" means that I have not seen it myself. No promise and no date |

**Numbers.** 01 to 54: number of an available patch (51 and 52 are reserved). W and a number: working number of a patch that is not yet available. A W number only reserves a name: it is possible that no good solution is found. Then it stays in the list of [closed working numbers](#closed-working-numbers) at the end of this page, crossed out, with the reason. It gets its final number when it is published here. Some of these corrections already exist as pull requests by other people. They have a W number here for now, only because they have not yet gone through my own checks. This says nothing about their quality. The pull request is linked in the line of the patch. A working number is never given to another patch, so you can use it in the forum. To link to one line, add `#p15` or `#w17` to the address of this page.

Questions and reports: [CalculiX forum](https://calculix.discourse.group), [CalculiX issues](https://github.com/Dhondtguido/CalculiX/issues). All patches: [list with test notes](README.md), [folders](https://github.com/EastElectricSRL/CalculiX/tree/patches).

There is no warranty. Check the results for your own models. The licence is GPL version 2, as for CalculiX. The patches and texts were written with the help of AI (Claude).

## Contents

- [What is new](#what-is-new)
- [Which patch for my element](#which-patch-for-my-element)
- [Which patch for my material](#which-patch-for-my-material)
- [1. Shells](#1-shells)
- [2. Beams and trusses](#2-beams-and-trusses)
- [3. Plane, axisymmetric and solid elements](#3-plane-axisymmetric-and-solid-elements)
- [4. Springs, dashpots, gaps and masses](#4-springs-dashpots-gaps-and-masses)
- [5. Rigid bodies, couplings, equations and ties](#5-rigid-bodies-couplings-equations-and-ties)
- [6. Contact and friction](#6-contact-and-friction)
- [7. Materials: elasticity, rubber and foam](#7-materials-elasticity-rubber-and-foam)
- [8. Materials: plasticity, creep, soil and damage](#8-materials-plasticity-creep-soil-and-damage)
- [9. Loads, initial conditions and sets](#9-loads-initial-conditions-and-sets)
- [10. Frequencies, buckling and complex frequencies](#10-frequencies-buckling-and-complex-frequencies)
- [11. Dynamics and restart](#11-dynamics-and-restart)
- [12. Fluid networks, CFD and magnetism](#12-fluid-networks-cfd-and-magnetism)
- [13. Solvers, memory and files](#13-solvers-memory-and-files)
- [14. New elements](#14-new-elements)
- [15. New material models](#15-new-material-models)
- [Closed working numbers](#closed-working-numbers)
- [How to apply the patches](#how-to-apply-the-patches)
- [Credits](#credits)

## What is new

The newest version is at the top. This page is the same in the [patch manual](MANUAL.md) and in the [guide with pictures](ELEMENTS-AND-MATERIALS.md).

- The version number changes with every change of the content, in either document. If the number is the same, nothing has changed.
- For every version the page says which patches are new, corrected or dropped, and which numbers changed from W to a final one.
- If a patch that you already use was corrected, it is named here with the reason.

### Version 1.2, 2 January 2027, 14:41 (UTC+2)

- The six new material models have working numbers, W247 to W252. They are planned, nothing is written yet. The guide with pictures now explains for each one the theory, what it is good for, what not, which tests it needs and the planned cards.
- Eight planned topics now have a patch that waits for its verification, with the same names and W numbers: `transform-knot-rotation`, `membrane-composite`, `kinematic-unused-rotation`, `explicit-spring-increment`, `mpc-without-nlgeom`, `element-volume-deformed`, `velocity-print`, `free-shell-beam-dynamics`. No published patch has changed.
- Seven planned topics need no patch of their own and are closed: W125, W127, W132, W133, W134, W153 and W181. Small models with a value from theory give the right result with the patches that exist, or already with 2.24 (W125). Their numbers are not used again.
- New topic: `end-of-input-file` (W204), written and waiting for its verification.
- Four more planned topics now have a patch that waits for its verification: `kinematic-default-directions` (W151), `node-to-surface-pressure` (W155), `contact-points-triangle` (W157) and `radiation-output` (W167).
- Two more planned topics now have a patch that waits for its verification: `transform-shell-midplane` (W126) and `base-motion-knot` (W179). W180 is closed, because W179 also repairs it.
- New in the lines of the patch manual: "Needed by" names the patches which do not work without this one, "Useful with" those which give a better result with it. The pages of the patches say it, too.
- Four more planned topics now have a patch that waits for its verification: `us3-steady-state` (W129), `dashpot-reaction` (W142), `spring-beyond-table` (W143) and `steady-state-labels` (W183). New topic: `steady-state-velocity` (W205).
- Two planned topics need no patch and are closed: W138, because C3D27 cannot be used in CalculiX, and W195, because patch 07 already repairs it. Their numbers are not used again.
- Five more planned topics now have a patch that waits for its verification: `umat-time-increment` (W162), `mohr-coulomb-several-materials` (W164), `set-name-length` (W165), `eigenvalue-order` (W169) and `frd-all-nodes` (W196). New topics: `spring-node-stress` (W206), written, and `umat-more-fields` (W207), planned.
- Three more planned topics now have a patch that waits for its verification: `distribution-on-shells` (W131), `distributing-transform` (W148) and `matrixstorage-shells` (W194).
- W149 and W154 are closed: a cylindrical system in `*DISTRIBUTING` already works (W148 adds a message for the case on the axis), and shell and beam nodes in `*RIGID BODY` gave the same results as the model without rigid body. Their numbers are not used again.
- Two more planned topics now have a patch that waits for its verification: `model-change-first-step` (W122) and `transform-prescribed-rotation` (W146). New topic, written: `point-load-transform` (W208).
- Seven more planned topics now have a patch that waits for its verification: `us3-buckling` (W130), `node-to-surface-reaction` (W156), `input-checks` (W166), `pastix-threads` (W189), `pastix-massless` (W190), `spooles-singular-cutback` (W193) and `umat-more-fields` (W207). New topics, written: `removed-element-constraints` (W209) and `composite-reaction-forces` (W210).
- Two new topics, both found with own small models and written: `shell-offset-loads` (W211) and `dload-surface-check` (W212). `buckling-start-value` (W170) is written, too.
- Closed working numbers now stay visible, crossed out and with the reason, in a list at the end of the patch manual.
- Two new planned topics from issues of the last days: `c3d8i-temperature-gradient` (W253) and `keyword-block-links` (W254, very long decks). The pages of C3D8I now say that a temperature gradient inside an element is ignored.
- New topic: `contact-pressure-at-nodes` (W256), contact pressure in the `.frd` file with surface-to-surface contact. It is written and not tested yet.
- GAPUNI without NLGEOM is described more exactly: it acts as a linear spring and also pulls (W21). This concerns the "compression only" support of PrePoMax.

### Version 1.1, 31 December 2026, 13:55 (UTC+2)

- Authors added in the manual: oursland and gebab88 at [W55](#w55), mishal0488, 3rav and fgr at the new elements. No patch has changed.

### Version 1.0, 31 December 2026, 13:29 (UTC+2)

- First version of the manual and of the guide.
- New patch: [54](#p54), slope of nonlinear SPRING1 and SPRING2 (pull request 357 by JayMirzaei). Patch [02](#p02) needs it; before, its page pointed to the pull request.
- Available: 52 patches, 01 to 50, 53 and 54. In preparation: the numbers W01 to W203; 83 of them are only planned.

## Which patch for my element

From my own small models with known results, most of them run on 2.22, many also on 2.24 and master `ca981bc`. "Good" means: no error in these models, not a guarantee. Loads, couplings and the kind of step can bring other errors, see the chapters.

| element | what to watch for without the patches | available here | not yet available |
|---|---|---|---|
| S3 | too stiff in bending | [15](#p15), [14](#p14), [20](#p20) | [W01](#w01) s3-bending |
| S4 | problems only at held rotations, moments and temperature gradients | [15](#p15), [14](#p14), [20](#p20) | [W08](#w08) PR 269 |
| S4R | incorrect stiffness in bending: use S4 or S8R there | [15](#p15), [14](#p14), [20](#p20) | [W123](#w123) s4r-bending |
| S6, S8 | good; see the patches for rotations, moments, explicit dynamics | [14](#p14), [15](#p15), [19](#p19), [20](#p20), [24](#p24) |  |
| S8R | as S6 and S8; composite shells can stop | [14](#p14), [15](#p15), [19](#p19), [20](#p20), [24](#p24), [03](#p03) | [W02](#w02) composite-nodes, [W42](#w42) line-search-resold |
| M3D3, M3D4, M3D4R | good in static steps; explicit dynamics needs the patch | [20](#p20) | [W07](#w07) membrane-pressure |
| M3D6, M3D8, M3D8R | loads and supports at single nodes | [20](#p20) | [W10](#w10) quadratic-1d2d |
| B31, B21 | good, apart from rotations | [14](#p14), [16](#p16), [30](#p30) | [W08](#w08) PR 269 |
| B31R | too soft in bending, torsion and buckling. Use B31 |  |  |
| B32, B32R | rotations; force at the end node. Round sections: patch [53](#p53) | [14](#p14), [16](#p16), [30](#p30), [53](#p53) | [W10](#w10) quadratic-1d2d |
| T3D2, T2D2 | heat transfer, supports, buckling after NLGEOM | [11](#p11), [12](#p12) |  |
| T3D3 | as T3D2; force at the end node | [11](#p11), [12](#p12) | [W10](#w10) quadratic-1d2d |
| CPS, CPE, CAX | mass, ties, rotations; buckling factor twice too large for some | [10](#p10), [18](#p18), [22](#p22), [37](#p37) | [W14](#w14) plane-buckling |
| C3D8I | good, apart from a temperature gradient over few layers of elements |  | c3d8i-temperature-gradient nodal-tables |
| C3D8, C3D20, C3D20R, C3D4, C3D10, C3D10T, C3D15 | good in all my models |  | [W17](#w17) nodal-tables (small, only values at nodes) |
| C3D6 | good; for the stresses at the nodes see the patch |  | [W17](#w17) nodal-tables |
| C3D8R | good with `*ELASTIC`; rubber and plasticity too stiff | [18](#p18), [48](#p48) | [W15](#w15) hourglass |
| F3D4, F3D6, F3D8 | good with one thread in two flows | [28](#p28) | [W106](#w106) cfd-residual-sum |
| D (network) | good in seven networks | [34](#p34), [35](#p35), [36](#p36) | [W102](#w102) network-label, [W104](#w104) network-tables |
| SPRING1, SPRING2, SPRINGA | nonlinear springs; buckling | [02](#p02), [54](#p54) | [W27](#w27) buckle-springs, [W21](#w21) nonlinear-springs |
| GAPUNI | acts as a linear spring in `*STATIC` without NLGEOM |  | [W21](#w21) nonlinear-springs |
| DASHPOTA | moving supports |  | [W22](#w22) dashpot-velocity |
| MASS | single masses, gravity in modal dynamics |  | [W23](#w23) point-mass, [W24](#w24) mass-body-load |
| DCOUP3D | forces exact; a moment at the reference node has no effect: use `*COUPLING` |  | [W40](#w40) moment-without-effect |
| U1, US3, US45 | several open points; compare with a hand calculation | [43](#p43) | [W120](#w120) u1-shear-sign, [W13](#w13) u1, [W03](#w03) us3, [W04](#w04) us45 |
| substructure | one linear static step or frequencies are right; more steps are not |  | [W99](#w99) superelement |

## Which patch for my material

From my own small models with known results, most of them run on 2.22, many also on 2.24 and master `ca981bc`. "Good" means: no error in these models, not a guarantee.

| material | what to watch for without the patches | available here | not yet available |
|---|---|---|---|
| `*ELASTIC` (isotropic, orthotropic, anisotropic, fiber) | good | [21](#p21), [29](#p29), [39](#p39), [40](#p40), [45](#p45) |  |
| `*EXPANSION` | good | [42](#p42) |  |
| `*CONDUCTIVITY`, `*SPECIFIC HEAT`, `*DENSITY` | good; a missing card gives a value that is not set |  | [W52](#w52) missing-properties |
| `*HYPERELASTIC` (polynomial forms) | good; frequency steps can stop |  | [W49](#w49) hyperelastic-order, [W50](#w50) nonlinear-elastic-modes |
| `*HYPERELASTIC, OGDEN`; `*HYPERFOAM` | good at large strain; small strain and frequency steps need the patch |  | [W48](#w48) ogden-hyperfoam, [W50](#w50) nonlinear-elastic-modes |
| `*DEFORMATION PLASTICITY` | good; frequency steps stop |  | [W50](#w50) nonlinear-elastic-modes |
| `*PLASTIC` | isotropic hardening good; kinematic and combined need the patch without NLGEOM |  | [W54](#w54) kinematic-hardening-linear, [W62](#w62) hardening-curve-200-points, [W63](#w63) change-plastic, [W83](#w83) buckle-state, [W85](#w85) linear-steps |
| Johnson-Cook | good; long names are mixed up |  | [W53](#w53) long-material-names |
| `*CREEP` | good in MPa with small increments |  | [W56](#w56) norton-creep, [W64](#w64) default-step-period |
| orthotropic plasticity and creep | good, except with `*ORIENTATION` and NLGEOM together, or with initial stresses without `*ORIENTATION` |  | [W57](#w57) ortho-nlgeom-orientation, [W58](#w58) orthotropic-initial-stress, [W59](#w59) anisotropic-creep-cetol |
| `*MOHR COULOMB` | only for simple loading | [31](#p31) | [W55](#w55) mohr-coulomb-return |
| `*DAMAGE INITIATION` | the value is right, deleting elements stops |  | [W60](#w60) damage-deletion, [W61](#w61) damage-restart |
| ideal gas | good at small volume change; large volume change needs the patch |  | [W51](#w51) ideal-gas |
| single crystal | good, partly checked |  |  |
| Ciarlet, linear with NLGEOM undone, corotational, tension only, compression only | good |  |  |
| `*USER MATERIAL`, Abaqus UMAT | works in static, frequency and buckling steps; some others crash. Own subroutines not checked | [38](#p38) | [W85](#w85) linear-steps |

## 1. Shells

Shell elements S3 to S8R are expanded into solids. Most problems are at the place where the shell node is tied to the expanded nodes.

| no. | patch | symptom | status | reference |
|---|---|---|---|---|
| <a id="p15"></a>15 | [shell-rotations](15-shell-rotations/README.md) | Inclined shell too stiff if two rotations are held. Needs [03](#p03), [09](#p09), [10](#p10), [12](#p12), [14](#p14); add [17](#p17) for new moments in NLGEOM.<br>**Needed by** [16](#p16), [30](#p30), [53](#p53). **Useful with** [10](#p10). | available here: [2.24](15-shell-rotations/v2.24.patch), [master](15-shell-rotations/master-ca981bc.patch) | [issue 64](https://github.com/Dhondtguido/CalculiX/issues/64) |
| <a id="p14"></a>14 | [rotations-in-several-steps](14-rotations-in-several-steps/README.md) | Rotation or moment on beams and shells lost after `OP=NEW`. Needs [09](#p09), [10](#p10); add [17](#p17) for new moments in NLGEOM.<br>**Needed by** [12](#p12), [15](#p15), [16](#p16), [23](#p23), [24](#p24), [30](#p30), [53](#p53). | available here: [2.24](14-rotations-in-several-steps/v2.24.patch), [master](14-rotations-in-several-steps/master-ca981bc.patch) | [issue 13](https://github.com/Dhondtguido/CalculiX/issues/13), [forum 1352](https://calculix.discourse.group/t/1352) |
| <a id="p24"></a>24 | [force-on-quadratic-shells-explicit](24-force-on-quadratic-shells-explicit/README.md) | Force on S6, S8 or S8R in explicit dynamics: incorrect mass. Needs [03](#p03), [09](#p09), [10](#p10), [12](#p12), [14](#p14), [18](#p18), [19](#p19), [20](#p20). | available here: [2.24](24-force-on-quadratic-shells-explicit/v2.24.patch), [master](24-force-on-quadratic-shells-explicit/master-ca981bc.patch) | none |
| <a id="p39"></a>39 | [composite-layer-orientation](39-composite-layer-orientation/README.md) | Composite shell: a layer without orientation takes the one of the layer before | available here: [2.24](39-composite-layer-orientation/v2.24.patch), [master](39-composite-layer-orientation/master-ca981bc.patch) | [pull request 236](https://github.com/Dhondtguido/CalculiX/pull/236) |
| <a id="p42"></a>42 | [initial-temperature-shells](42-initial-temperature-shells/README.md) | Initial temperature on shells, beams and plane elements: additional thermal stress from step 2 on | available here: [2.24](42-initial-temperature-shells/v2.24.patch), [master](42-initial-temperature-shells/master-ca981bc.patch) | [pull request 270](https://github.com/Dhondtguido/CalculiX/pull/270) |
| <a id="p09"></a>09 | [coupling-on-edges](09-coupling-on-edges/README.md) | `*COUPLING` on the edge of shells and plane elements: force lost or incorrect nodes<br>**Needed by** [12](#p12), [14](#p14), [15](#p15), [16](#p16), [20](#p20), [23](#p23), [24](#p24), [30](#p30), [53](#p53). | available here: [2.24](09-coupling-on-edges/v2.24.patch), [master](09-coupling-on-edges/master-ca981bc.patch) | [issue 207](https://github.com/Dhondtguido/CalculiX/issues/207), [forum 2654](https://calculix.discourse.group/t/2654) |
| <a id="p10"></a>10 | [tie-on-2d-and-1d-elements](10-tie-on-2d-and-1d-elements/README.md) | `*TIE` on plane, axisymmetric, shell or beam elements: nodes stay free<br>**Needed by** [12](#p12), [14](#p14), [15](#p15), [16](#p16), [19](#p19), [20](#p20), [23](#p23), [24](#p24), [26](#p26), [30](#p30), [53](#p53), [W36](#w36) tie-plane-warning. | available here: [2.24](10-tie-on-2d-and-1d-elements/v2.24.patch), [master](10-tie-on-2d-and-1d-elements/master-ca981bc.patch) | [174](https://github.com/Dhondtguido/CalculiX/issues/174), [34](https://github.com/Dhondtguido/CalculiX/issues/34), [forum topic 1660](https://calculix.discourse.group/t/1660) |
| <a id="p52"></a>52 | thin-shells | Very thin shells: incorrect displacements although the solver reports no problem | not yet available |  |
| <a id="w01"></a>W01 | s3-bending | S3 is too stiff in bending | not yet available |  |
| <a id="w02"></a>W02 | composite-nodes | Composite shells: not enough memory for the nodes of the layers, stop | not yet available | [#341](https://github.com/Dhondtguido/CalculiX/issues/341) |
| <a id="w03"></a>W03, <a id="w04"></a>W04 | us3, us45 | User shells US3 and US45: pressure, gravity, temperature, warped elements, reactions<br>**Needed by** [W04](#w04) us45. | not yet available |  |
| <a id="w05"></a>W05 | shell-body-force | Body forces BX, BY, BZ on shells act as a pressure, no message | not yet available | [PR 253](https://github.com/Dhondtguido/CalculiX/pull/253) by sandervdbroek, [#227](https://github.com/Dhondtguido/CalculiX/issues/227) |
| <a id="w06"></a>W06 | shell-beam-offset-temperature | Temperature gradient in shells and beams with OFFSET, composite shells, round beams | not yet available | [PR 271](https://github.com/Dhondtguido/CalculiX/pull/271) by sandervdbroek, [#261](https://github.com/Dhondtguido/CalculiX/issues/261) |
| <a id="w07"></a>W07 | membrane-pressure | M3D3 and M3D4 with the load label P: crash | not yet available | [PR 241](https://github.com/Dhondtguido/CalculiX/pull/241) by sandervdbroek, [#216](https://github.com/Dhondtguido/CalculiX/issues/216) |
| <a id="w08"></a>W08 | temperature gradient | S4 and B31 with a temperature gradient | not yet available | [PR 269](https://github.com/Dhondtguido/CalculiX/pull/269) by sandervdbroek |
| <a id="w126"></a>W126 | transform-shell-midplane | S6, S8 or S8R with `*TRANSFORM` or `*EQUATION` at a corner node: the node in the middle of the thickness is left free, the shell is a little too soft there, no message | not yet available | [#43](https://github.com/Dhondtguido/CalculiX/issues/43), [PR 48](https://github.com/Dhondtguido/CalculiX/pull/48) by victorkemp |
| <a id="w129"></a>W129 | us3-steady-state | US3 and US45: stresses in `*STEADY STATE DYNAMICS` and `*MODAL DYNAMIC` stop the program with a memory error; with output for sets only, the stresses in the `.dat` file are zero, and the rotations of user elements are missing in these steps, so that their stresses are far too large | not yet available | [#68](https://github.com/Dhondtguido/CalculiX/issues/68) |
| <a id="w146"></a>W146 | transform-prescribed-rotation | US3, US45: a rotation prescribed in a node with `*TRANSFORM` is applied about the global instead of the local axes, without a message; local output of the rotations is refused. Now both follow the local axes | not yet available |  |
| <a id="w131"></a>W131 | distribution-on-shells | `*DISTRIBUTION` with shells, membranes and beams: every element gets the default system of the distribution, no message; now also for composite layers | not yet available |  |
| <a id="w130"></a>W130 | us3-buckling | US3 in `*BUCKLE` stopped the program; the geometric stiffness is by davidosterberg (), here it is also turned into the global axes, so that the factor does not depend on the plane of the shell | not yet available | [PR 384](https://github.com/Dhondtguido/CalculiX/pull/384) |
| <a id="w211"></a>W211 | shell-offset-loads | Shells and beams with OFFSET: forces, supports and `*EQUATION` in the nodes act in the middle of the section instead of in the reference surface, no message; an axial force gives no bending. Now they act at the position of the node, and the displacements printed for the node belong to this position, too | not yet available |  |
| <a id="w213"></a>W213 | composite-nodal-thickness | Composite shells: `*SHELL SECTION, COMPOSITE, NODAL THICKNESS` stops; with the patch the layers share the thickness of the node in the given proportion | not yet available |  |
| <a id="w210"></a>W210 | composite-reaction-forces | Composite shells: the reaction forces in the `.frd` file are zero, no message; those in the `.dat` file are right | not yet available |  |
| <a id="w124"></a>W124 | membrane-composite | `*MEMBRANE SECTION, COMPOSITE` stops for every element (to be used together with `quadratic-1d2d`) | not yet available | [#293](https://github.com/Dhondtguido/CalculiX/issues/293), [forum 4263](https://calculix.discourse.group/t/4263) |
| <a id="w121"></a>W121 | composite-output | Composite shells: the error estimator (`ERR`, `ZZS`) is not available | planned |  |
| <a id="w123"></a>W123 | s4r-bending | S4R: the stiffness in bending depends on the mesh and on the version; a better formulation | planned |  |
| <a id="w128"></a>W128 | shell-full-turn | A strip that is rolled up by one full turn at a rigid body or shell joint: no convergence close to 360 degrees. A first version was withdrawn: it disturbed a dynamic model of the test suite | planned | [#79](https://github.com/Dhondtguido/CalculiX/issues/79) |

## 2. Beams and trusses

Beams are expanded into solids, too. The user beam U1 and the new beams are not expanded.

| no. | patch | symptom | status | reference |
|---|---|---|---|---|
| <a id="p53"></a>53 | [round-beam-section](53-round-beam-section/README.md) | Round or elliptic beam: a held rotation makes it too stiff, a prescribed one arrives only by 75 %, no message. Needs [03](#p03), [09](#p09), [10](#p10), [12](#p12), [14](#p14), [15](#p15), [16](#p16), [30](#p30); add [17](#p17)<br>**Needed by** [W232](#w232) held-rotation-poisson. | available here: [2.24](53-round-beam-section/v2.24.patch), [master](53-round-beam-section/master-ca981bc.patch) | [topic 1286](https://calculix.discourse.group/t/1286) |
| <a id="p16"></a>16 | [beam-section-rotation](16-beam-section-rotation/README.md) | Beam with a turned section: incorrect bending. Needs [03](#p03), [09](#p09), [10](#p10), [12](#p12), [14](#p14), [15](#p15); add [17](#p17) for new moments in NLGEOM, and [30](#p30) for `*DYNAMIC` after a static step.<br>**Needed by** [53](#p53). | available here: [2.24](16-beam-section-rotation/v2.24.patch), [master](16-beam-section-rotation/master-ca981bc.patch) | [issue 124](https://github.com/Dhondtguido/CalculiX/issues/124), [forum 1286](https://calculix.discourse.group/t/1286) |
| <a id="p17"></a>17 | [mean-rotation-memory](17-mean-rotation-memory/README.md) | Crash with a moment on a beam or shell, also in `*MODAL DYNAMIC`<br>**Needed by** [25](#p25). **Useful with** [14](#p14), [15](#p15), [16](#p16), [23](#p23), [53](#p53). | available here: [2.24](17-mean-rotation-memory/v2.24.patch), [master](17-mean-rotation-memory/master-ca981bc.patch) | [issue 299](https://github.com/Dhondtguido/CalculiX/issues/299) (part), [forum 1156](https://calculix.discourse.group/t/1156) |
| <a id="p30"></a>30 | [dynamic-after-static](30-dynamic-after-static/README.md) | `*DYNAMIC` with a held rotation or a moment on beams and shells: stop, crash or NaN, above all after a static step; beam joints with an offset: incorrect motion. Needs [03](#p03), [09](#p09), [10](#p10), [12](#p12), [14](#p14), [15](#p15).<br>**Needed by** [53](#p53). **Useful with** [16](#p16), [20](#p20). | available here: [2.24](30-dynamic-after-static/v2.24.patch), [master](30-dynamic-after-static/master-ca981bc.patch) | [289](https://github.com/Dhondtguido/CalculiX/issues/289), [287](https://github.com/Dhondtguido/CalculiX/issues/287) |
| <a id="p11"></a>11 | [truss-support-values](11-truss-support-values/README.md) | Truss supports: a changed value goes to the incorrect node | available here: [2.24](11-truss-support-values/v2.24.patch), [master](11-truss-support-values/master-ca981bc.patch) | [164](https://github.com/Dhondtguido/CalculiX/issues/164), [13](https://github.com/Dhondtguido/CalculiX/issues/13) (part) |
| <a id="p03"></a>03 | [rigid-body-mpc](03-rigid-body-mpc/README.md) | Zero reactions, lost `*TIE` or incorrect `*EQUATION` on a rigid body; NLGEOM stops with a beam moment and a held displacement<br>**Needed by** [12](#p12), [15](#p15), [16](#p16), [20](#p20), [23](#p23), [24](#p24), [30](#p30), [53](#p53). | available here: [2.24](03-rigid-body-mpc/v2.24.patch), [master](03-rigid-body-mpc/master-ca981bc.patch) | [387](https://github.com/Dhondtguido/CalculiX/issues/387), [311](https://github.com/Dhondtguido/CalculiX/issues/311), [83](https://github.com/Dhondtguido/CalculiX/issues/83), [339](https://github.com/Dhondtguido/CalculiX/issues/339), [forum 2236](https://calculix.discourse.group/t/2236) |
| <a id="w09"></a>W09 | beam-section-forces-later-steps | `SECTION FORCES` of beams: incorrect in every linear step after the first | not yet available | [#362](https://github.com/Dhondtguido/CalculiX/issues/362) |
| <a id="w10"></a>W10 | quadratic-1d2d | B32, B32R and T3D3: a force at the end of a beam goes only into the corners of the section<br>**Needed by** [W124](#w124) membrane-composite. | not yet available | [#15](https://github.com/Dhondtguido/CalculiX/issues/15) |
| <a id="w11"></a>W11, <a id="w12"></a>W12 | one-rotation-routine, rotation-in-equation | One common routine for all rotations of beam and shell nodes, also in `*EQUATION` and `*KINEMATIC` | not yet available |  |
| <a id="w120"></a>W120 | u1-shear-sign | User beam U1: incorrect sign of the shear, incorrect forces at the nodes<br>**Needed by** [W13](#w13) u1. | not yet available | [PR 244](https://github.com/Dhondtguido/CalculiX/pull/244) by sandervdbroek, [#246](https://github.com/Dhondtguido/CalculiX/issues/246), [#214](https://github.com/Dhondtguido/CalculiX/issues/214), [forum 4187](https://calculix.discourse.group/t/4187/3) |
| <a id="w13"></a>W13 | u1 | User beam U1, too few checks and other incorrect terms. Needs the patch in the line above<br>Needs [W120](#w120) u1-shear-sign. | not yet available |  |
| <a id="w135"></a>W135 | velocity-print | V and A of beam and shell nodes in the `.dat` file stay at the start value; A is refused without contact | not yet available | [#17](https://github.com/Dhondtguido/CalculiX/issues/17), [#223](https://github.com/Dhondtguido/CalculiX/issues/223) |
| <a id="w136"></a>W136 | tie-quadratic-1d | `*TIE` on the loaded end section of T3D3 and B32: weights at the middle nodes | planned |  |
| <a id="w137"></a>W137 | quadratic-1d2d-explicit | M3D6, M3D8, T3D3 and B32 in explicit dynamics: equation of the middle node | planned |  |

## 3. Plane, axisymmetric and solid elements

| no. | patch | symptom | status | reference |
|---|---|---|---|---|
| <a id="p22"></a>22 | [mass-plane-axisymmetric](22-mass-plane-axisymmetric/README.md) | Plane and axisymmetric elements: half the mass in implicit dynamics | available here: [2.24](22-mass-plane-axisymmetric/v2.24.patch), [master](22-mass-plane-axisymmetric/master-ca981bc.patch) | [issue 306](https://github.com/Dhondtguido/CalculiX/issues/306) |
| <a id="p37"></a>37 | [rotation-on-plane-elements](37-rotation-on-plane-elements/README.md) | Rotation or moment on plane and axisymmetric elements: crash or unneeded stop<br>**Needed by** [W231](#w231) plane-rotation-nonzero. | available here: [2.24](37-rotation-on-plane-elements/v2.24.patch), [master](37-rotation-on-plane-elements/master-ca981bc.patch) | [pull request 200](https://github.com/Dhondtguido/CalculiX/pull/200) |
| <a id="p18"></a>18 | [dynamic-reduced-elements](18-dynamic-reduced-elements/README.md) | `*DYNAMIC` with reduced elements reads outside a field<br>**Needed by** [19](#p19), [20](#p20), [24](#p24). **Useful with** [48](#p48). | available here: [2.24](18-dynamic-reduced-elements/v2.24.patch), [master](18-dynamic-reduced-elements/master-ca981bc.patch) | [issue 358](https://github.com/Dhondtguido/CalculiX/issues/358) |
| <a id="w14"></a>W14 | plane-buckling | `*BUCKLE` with CPE8R, CPS8R, CAX8R, CPE4, CPS4, CAX4: the factor is twice too large, no message | not yet available |  |
| <a id="w15"></a>W15 | hourglass | C3D8R: hourglass control too stiff with rubber, plasticity and creep | not yet available | [#282](https://github.com/Dhondtguido/CalculiX/issues/282), [#376](https://github.com/Dhondtguido/CalculiX/issues/376) |
| <a id="w16"></a>W16 | axisymmetric-reaction | Radial reaction of CAX elements contains a part of the hoop force | not yet available | [PR 255](https://github.com/Dhondtguido/CalculiX/pull/255) by sandervdbroek, [#229](https://github.com/Dhondtguido/CalculiX/issues/229) |
| <a id="w17"></a>W17 | nodal-tables | Stresses at the nodes of C3D6, S3 and composite S6 are incorrect, those at the integration points are right; also more digits for the other elements | not yet available | [#319](https://github.com/Dhondtguido/CalculiX/issues/319) |
| <a id="w18"></a>W18 | reduced-brick-initial-acceleration | C3D8R: stiffness in one point only at the start of a dynamic step (limit of patch [48](#p48)) | not yet available |  |
| <a id="w19"></a>W19 | error-estimator-wedges | Error estimator of S3, CPS6, CPE6 and CAX6 uses the formula of another element; the stresses are not affected | not yet available |  |
| <a id="w139"></a>W139 | element-volume-deformed | EVOL gives the volume before the deformation, also with NLGEOM | not yet available | [#73](https://github.com/Dhondtguido/CalculiX/issues/73) |
| <a id="w253"></a>W253 | c3d8i-temperature-gradient | C3D8I: a temperature gradient inside the element is ignored; 100 % error in bending with one layer, 25 % with two (found by ArthurJKorn) | planned | [#250](https://github.com/Dhondtguido/CalculiX/issues/250), [forum 4210](https://calculix.discourse.group/t/4210) |

## 4. Springs, dashpots, gaps and masses

| no. | patch | symptom | status | reference |
|---|---|---|---|---|
| <a id="p02"></a>02 | [nonlinear-springs](02-nonlinear-springs/README.md) | Nonlinear springs in `*STATIC` without NLGEOM: no equilibrium. Needs [54](#p54)<br>**Needed by** [54](#p54). | available here: [2.24](02-nonlinear-springs/v2.24.patch), [master](02-nonlinear-springs/master-ca981bc.patch) | [issue 335](https://github.com/Dhondtguido/CalculiX/issues/335) |
| <a id="p54"></a>54 | [spring1-spring2-tangent](54-spring1-spring2-tangent/README.md) | Nonlinear SPRING1 and SPRING2: the slope is always taken at zero elongation, many iterations or a stop with NLGEOM. Needs [02](#p02) for steps without NLGEOM<br>**Needed by** [02](#p02). | available here: [2.24](54-spring1-spring2-tangent/v2.24.patch), [master](54-spring1-spring2-tangent/master-ca981bc.patch) | [pull request 357](https://github.com/Dhondtguido/CalculiX/pull/357), [topic 4349](https://calculix.discourse.group/t/4349) |
| <a id="w20"></a>W20 | spring-energy-table | Energy of a nonlinear spring counted from the first table point instead of from zero | not yet available | [#336](https://github.com/Dhondtguido/CalculiX/issues/336) |
| <a id="w21"></a>W21 | nonlinear-springs | GAPUNI (`*GAP`) and nonlinear springs in `*STATIC` without NLGEOM: the gap acts as a linear spring and also pulls, no message. This is also what the "compression only" support of PrePoMax writes; with NLGEOM it works (joined with patch [02](#p02)) | not yet available |  |
| <a id="w22"></a>W22 | dashpot-velocity | DASHPOTA: no damping force from a node moved by `*BOUNDARY` | not yet available | [#280](https://github.com/Dhondtguido/CalculiX/issues/280) |
| <a id="w23"></a>W23, <a id="w24"></a>W24 | point-mass, mass-body-load | MASS on a node without other elements is left out; gravity on MASS is ignored in modal dynamics | not yet available | [#279](https://github.com/Dhondtguido/CalculiX/issues/279) |
| <a id="w25"></a>W25 | linear-spring-prescribed-displacement | SPRING1 and SPRING2 in linear `*STATIC`: no force from a node moved by `*BOUNDARY`, no message | not yet available | [#313](https://github.com/Dhondtguido/CalculiX/issues/313) |
| <a id="w26"></a>W26 | spring-dof-check | SPRING1 or SPRING2 on a rotation has no effect, no message; now an error | not yet available | [#342](https://github.com/Dhondtguido/CalculiX/issues/342) |
| <a id="w27"></a>W27 | buckle-springs | `*BUCKLE` with springs, gaps or substructures: their stiffness counts twice | not yet available |  |
| <a id="w142"></a>W142 | dashpot-reaction | DASHPOTA: its force is not contained in RF; now added in implicit, modal and steady state dynamics<br>Needs [W205](#w205) steady-state-velocity. | not yet available |  |
| <a id="w143"></a>W143 | spring-beyond-table | Nonlinear springs beyond the end of the table: the force stays constant and there may be no equilibrium; now a warning with the element and its elongation | not yet available |  |
| <a id="w206"></a>W206 | spring-node-stress | SPRINGA, SPRING2, GAPUNI and DASHPOTA at a node of a solid: the stress in the `.frd` file is too small at this node (half of it with one spring), no message<br>**Needed by** [W196](#w196) frd-all-nodes. | not yet available |  |
| <a id="w144"></a>W144 | explicit-spring-increment | `*DYNAMIC, EXPLICIT`: springs are not counted in the stable time increment, a stiff spring makes the solution grow | not yet available | [#307](https://github.com/Dhondtguido/CalculiX/issues/307), [forum 4286](https://calculix.discourse.group/t/4286) |

## 5. Rigid bodies, couplings, equations and ties

Here an incorrect result often comes without a message: always compare the sum of the reactions with the load.

| no. | patch | symptom | status | reference |
|---|---|---|---|---|
| 03 | [rigid-body-mpc](03-rigid-body-mpc/README.md) | Zero reactions, lost `*TIE` or incorrect `*EQUATION` on a rigid body; NLGEOM stops with a beam moment and a held displacement<br>**Needed by** [12](#p12), [15](#p15), [16](#p16), [20](#p20), [23](#p23), [24](#p24), [30](#p30), [53](#p53). | available here: [2.24](03-rigid-body-mpc/v2.24.patch), [master](03-rigid-body-mpc/master-ca981bc.patch) | [387](https://github.com/Dhondtguido/CalculiX/issues/387), [311](https://github.com/Dhondtguido/CalculiX/issues/311), [83](https://github.com/Dhondtguido/CalculiX/issues/83), [339](https://github.com/Dhondtguido/CalculiX/issues/339), [forum 2236](https://calculix.discourse.group/t/2236) |
| 09 | [coupling-on-edges](09-coupling-on-edges/README.md) | `*COUPLING` on the edge of shells and plane elements: force lost or incorrect nodes<br>**Needed by** [12](#p12), [14](#p14), [15](#p15), [16](#p16), [20](#p20), [23](#p23), [24](#p24), [30](#p30), [53](#p53). | available here: [2.24](09-coupling-on-edges/v2.24.patch), [master](09-coupling-on-edges/master-ca981bc.patch) | [issue 207](https://github.com/Dhondtguido/CalculiX/issues/207), [forum 2654](https://calculix.discourse.group/t/2654) |
| 10 | [tie-on-2d-and-1d-elements](10-tie-on-2d-and-1d-elements/README.md) | `*TIE` on plane, axisymmetric, shell or beam elements: nodes stay free<br>**Needed by** [12](#p12), [14](#p14), [15](#p15), [16](#p16), [19](#p19), [20](#p20), [23](#p23), [24](#p24), [26](#p26), [30](#p30), [53](#p53), [W36](#w36) tie-plane-warning. | available here: [2.24](10-tie-on-2d-and-1d-elements/v2.24.patch), [master](10-tie-on-2d-and-1d-elements/master-ca981bc.patch) | [174](https://github.com/Dhondtguido/CalculiX/issues/174), [34](https://github.com/Dhondtguido/CalculiX/issues/34), [forum topic 1660](https://calculix.discourse.group/t/1660) |
| <a id="p26"></a>26 | [tie-with-common-nodes](26-tie-with-common-nodes/README.md) | `*TIE` with common nodes, or given twice: ccx never ends. Needs [10](#p10).<br>**Needed by** [W36](#w36) tie-plane-warning, [W227](#w227) tie-same-faces. | available here: [2.24](26-tie-with-common-nodes/v2.24.patch), [master](26-tie-with-common-nodes/master-ca981bc.patch) | [issue 288](https://github.com/Dhondtguido/CalculiX/issues/288) |
| <a id="p04"></a>04 | [mpc-memory](04-mpc-memory/README.md) | Abort in a linear or frequency step with MPCs | available here: [2.24](04-mpc-memory/v2.24.patch), [master](04-mpc-memory/master-ca981bc.patch) | none |
| <a id="p12"></a>12 | [mpc-between-steps](12-mpc-between-steps/README.md) | Incorrect frequencies after NLGEOM, or a stop, with rigid bodies and equations. Needs [03](#p03), [09](#p09), [10](#p10), [14](#p14).<br>**Needed by** [15](#p15), [16](#p16), [23](#p23), [24](#p24), [30](#p30), [53](#p53), [W229](#w229) explicit-kinematic. | available here: [2.24](12-mpc-between-steps/v2.24.patch), [master](12-mpc-between-steps/master-ca981bc.patch) | [226](https://github.com/Dhondtguido/CalculiX/issues/226), [325](https://github.com/Dhondtguido/CalculiX/issues/325) |
| <a id="p13"></a>13 | [mpc-endless-loop](13-mpc-endless-loop/README.md) | ccx never ends, warning repeated until the disk is full | available here: [2.24](13-mpc-endless-loop/v2.24.patch), [master](13-mpc-endless-loop/master-ca981bc.patch) | [issue 288](https://github.com/Dhondtguido/CalculiX/issues/288), [issue 231](https://github.com/Dhondtguido/CalculiX/issues/231) (part) |
| <a id="p41"></a>41 | [dynamic-first-step-equations](41-dynamic-first-step-equations/README.md) | First implicit `*DYNAMIC` step with `*KINEMATIC` or MEANROT: nothing moves, no message | available here: [2.24](41-dynamic-first-step-equations/v2.24.patch), [master](41-dynamic-first-step-equations/master-ca981bc.patch) | [pull request 258](https://github.com/Dhondtguido/CalculiX/pull/258) |
| <a id="p25"></a>25 | [equations-in-modal-dynamics](25-equations-in-modal-dynamics/README.md) | `*MODAL DYNAMIC` crashes with equations or rigid bodies on shells with beams. Needs [17](#p17). | available here: [2.24](25-equations-in-modal-dynamics/v2.24.patch), [master](25-equations-in-modal-dynamics/master-ca981bc.patch) | [issue 299](https://github.com/Dhondtguido/CalculiX/issues/299) |
| <a id="w28"></a>W28 | same-dof-twice-in-equation | `*EQUATION` or `*TIE` that uses a degree of freedom twice: incorrect stiffness and mass, no message | not yet available | [PR 245](https://github.com/Dhondtguido/CalculiX/pull/245) by sandervdbroek, [#212](https://github.com/Dhondtguido/CalculiX/issues/212), [#381](https://github.com/Dhondtguido/CalculiX/issues/381) |
| <a id="w29"></a>W29 | tie-separate-search | Several `*TIE` cards: a node is tied to the surface of another tie, incorrect default tolerance, no message | not yet available | [#361](https://github.com/Dhondtguido/CalculiX/issues/361) |
| <a id="w30"></a>W30 | tie-past-convex-edge | `*TIE` around a convex edge ties nodes far beyond the edge, no message | not yet available | [#360](https://github.com/Dhondtguido/CalculiX/issues/360) |
| <a id="w31"></a>W31 | kinematic-same-reference-node | Two `*KINEMATIC` couplings on one reference node turn independently, no message | not yet available | [#281](https://github.com/Dhondtguido/CalculiX/issues/281) |
| <a id="w32"></a>W32 | reaction-with-equation | RF is zero at a support loaded through `*EQUATION` | not yet available | [#248](https://github.com/Dhondtguido/CalculiX/issues/248) |
| <a id="w33"></a>W33 | mpc-undefined-set | `*MPC` with an undefined set is ignored; now an error | not yet available | [PR 240](https://github.com/Dhondtguido/CalculiX/pull/240) by sandervdbroek, [#213](https://github.com/Dhondtguido/CalculiX/issues/213) |
| <a id="w182"></a>W182 | free-shell-beam-dynamics | Free C3D8I, S4 and B31 in implicit dynamics: motion too large; effective modal mass larger than the mass of the model. The frequencies of high modes on a coarse mesh rise | not yet available |  |
| <a id="w34"></a>W34 | explicit-mpc-mass | `*DYNAMIC, EXPLICIT` with `*TIE`, distributing coupling or equations of three or more terms: incorrect mass<br>**Needed by** [W229](#w229) explicit-kinematic. | not yet available |  |
| <a id="w35"></a>W35 | tie-several-pairs | `*TIE` with more than one line: only the first pair is tied | not yet available |  |
| <a id="w36"></a>W36 | tie-plane-warning | `*TIE` on plane elements: warning for a node on both surfaces (limit of patch [26](#p26))<br>Needs [10](#p10). | not yet available |  |
| <a id="w37"></a>W37 | boundary-op-new-kinematic | `*BOUNDARY, OP=NEW` stops with `*KINEMATIC` and `*TRANSFORM` | not yet available | [#338](https://github.com/Dhondtguido/CalculiX/issues/338) |
| <a id="w38"></a>W38 | rigid-body-plane-surface | `*RIGID BODY` on plane elements stops with a node surface | not yet available | [#294](https://github.com/Dhondtguido/CalculiX/issues/294) |
| <a id="w39"></a>W39 | rigid-body-collinear-warning | `*RIGID BODY` with all nodes on one line: now a warning | not yet available | [#230](https://github.com/Dhondtguido/CalculiX/issues/230) |
| <a id="w40"></a>W40 | moment-without-effect | DCOUP3D: warning for a moment at the reference node, which has no effect | not yet available |  |
| <a id="w147"></a>W147 | transform-knot-rotation | `*TRANSFORM` is ignored for rotations at shell knots, at reference nodes of `*KINEMATIC` and in `*EQUATION` | not yet available | [#312](https://github.com/Dhondtguido/CalculiX/issues/312), [forum 4292](https://calculix.discourse.group/t/4292) |
| <a id="w152"></a>W152 | mpc-without-nlgeom | Step without NLGEOM that is iterated: rigid bodies, `*KINEMATIC` and mean rotations change with the deformation | not yet available | [#310](https://github.com/Dhondtguido/CalculiX/issues/310), [forum 4290](https://calculix.discourse.group/t/4290) |
| <a id="w150"></a>W150 | kinematic-unused-rotation | `*KINEMATIC` for one direction: the unused rotation stops SPOOLES without a message | not yet available | [#290](https://github.com/Dhondtguido/CalculiX/issues/290), [forum 4259](https://calculix.discourse.group/t/4259) |
| <a id="w148"></a>W148 | distributing-transform | `*DISTRIBUTING` with `*TRANSFORM` in a node of the surface stops the program; now the loads are turned into the local directions. A cylindrical `ORIENTATION` works, too; if the reference node is on its axis, the program stops with a message | not yet available |  |
| <a id="w212"></a>W212 | dload-surface-check | Loading elements (`*ELEMENT, DLOAD`) which reach no face of the model, or which have another load label than I: the load is lost without a message; now a warning or an error | not yet available |  |
| <a id="w208"></a>W208 | point-load-transform | `*CFLUX` in a node with `*TRANSFORM`: the heat flux is lost without a message; moments (`*CLOAD`, directions 4 to 6) in such a node of a user element use memory outside the matrix | not yet available |  |
| <a id="w209"></a>W209 | removed-element-constraints | Elements removed with `*MODEL CHANGE`: beams, shells, membranes and trusses which are joined at an angle leave unknowns without stiffness; SPOOLES stops, PaStiX continues without a message<br>**Needed by** [W122](#w122) model-change-first-step. | not yet available |  |
| <a id="w122"></a>W122 | model-change-first-step | Shells, beams, membranes, trusses and plane elements can be removed with `*MODEL CHANGE` in the first step already and added again later; so far a first step doing nothing was needed. This also allows a change of the thickness: two element sets on the same nodes, one of them removed<br>Needs [W209](#w209) removed-element-constraints. | not yet available |  |
| <a id="w151"></a>W151 | kinematic-default-directions | `*KINEMATIC` without a list of directions made no coupling, no message; now the three translations are coupled | not yet available | [PR 105](https://github.com/Dhondtguido/CalculiX/pull/105) by costerwi |

## 6. Contact and friction

| no. | patch | symptom | status | reference |
|---|---|---|---|---|
| <a id="p01"></a>01 | [friction-stick-slope](01-friction-stick-slope/README.md) | `*FRICTION` without a stick slope: no friction, no message<br>**Needed by** [W225](#w225) later-penalty-stick-slope. | available here: [2.24](01-friction-stick-slope/v2.24.patch), [master](01-friction-stick-slope/master-ca981bc.patch) | [issue 359](https://github.com/Dhondtguido/CalculiX/issues/359) |
| <a id="p46"></a>46 | [contact-time-increment](46-contact-time-increment/README.md) | Implicit `*DYNAMIC` with contact: increment stays at the minimum with an open gap or tied contact in tension; in master also incorrect contact energy | available here: [2.24](46-contact-time-increment/v2.24.patch), [master](46-contact-time-increment/master-ca981bc.patch) | [issue 378](https://github.com/Dhondtguido/CalculiX/issues/378), [forum 4383](https://calculix.discourse.group/t/4383), [forum 4392](https://calculix.discourse.group/t/4392) |
| <a id="p47"></a>47 | [tabular-contact](47-tabular-contact/README.md) | Surface-to-surface contact: `TABULAR` gives no force, contact too soft within the first step, long `*GAP CONDUCTANCE` tables, bent slave faces | available here: [2.24](47-tabular-contact/v2.24.patch), [master](47-tabular-contact/master-ca981bc.patch) | [pull request 205](https://github.com/Dhondtguido/CalculiX/pull/205), [issue 316](https://github.com/Dhondtguido/CalculiX/issues/316) (part), [topic 200](https://calculix.discourse.group/t/200), [forum 1423](https://calculix.discourse.group/t/1423) |
| <a id="w41"></a>W41 | contact-print-no-contact | `*CONTACT PRINT` in a buckling or steady state step: crash | not yet available | [#323](https://github.com/Dhondtguido/CalculiX/issues/323) |
| <a id="w42"></a>W42 | line-search-resold | A residual of the previous iteration used in the line search | not yet available | [#392](https://github.com/Dhondtguido/CalculiX/issues/392) |
| <a id="w43"></a>W43 | contact-damping-tabular | `*CONTACT DAMPING` after a tabular pressure law: the contact force disappears, no message | not yet available |  |
| <a id="w44"></a>W44 | contact-slave-array-size | A slave surface with many faces overflows memory: incorrect forces or a crash<br>**Needed by** [W215](#w215) node-surface-area. | not yet available | [#317](https://github.com/Dhondtguido/CalculiX/issues/317) |
| <a id="w157"></a>W157 | contact-points-triangle | Surface-to-surface and mortar contact, one triangle below a face with 8 nodes: memory too small, crash | not yet available |  |
| <a id="w155"></a>W155 | node-to-surface-pressure | Node-to-surface contact: `*GAP CONDUCTANCE` was taken at another contact pressure with the linear and the tabular law | not yet available | [#316](https://github.com/Dhondtguido/CalculiX/issues/316), [forum 4296](https://calculix.discourse.group/t/4296) |
| <a id="w156"></a>W156 | node-to-surface-reaction | A slave surface made of nodes on plane or axisymmetric elements: the interference is larger than given, or the program stops; `ADJUST` with a node set is ignored for plane elements, no message | not yet available | [#98](https://github.com/Dhondtguido/CalculiX/issues/98) |
| <a id="w45"></a>W45 | contact-pair-one-type | Contact pairs of different types: now an error | not yet available | [#343](https://github.com/Dhondtguido/CalculiX/issues/343) |
| <a id="w46"></a>W46 | axisymmetric-contact-output | Axisymmetric contact with stresses and `*CONTACT FILE` can crash | not yet available | [#322](https://github.com/Dhondtguido/CalculiX/issues/322) |
| <a id="w47"></a>W47 | massless-contact-mass-scaling | Massless contact: mass scaling starts although it is not allowed; now a stop with a message | not yet available |  |
| <a id="w215"></a>W215 | node-surface-area | Slave surface with `TYPE=NODE`: the contact area of the nodes is larger than the area of the surface | planned |  |
| <a id="w255"></a>W255 | contact-face-on-both-sides | Contact: the same element face on the slave and on the master surface, as some programs write it for parts that touch: no message, the calculation does not converge | planned |  |
| <a id="w256"></a>W256 | contact-pressure-at-nodes | Surface-to-surface contact: `CPRESS`, shear and opening in the `.frd` file are zero or too small at some nodes when the pressure is uniform; the `.dat` file is correct (cause and repair proposed by Matej, [forum 4462](https://calculix.discourse.group/t/4462)) | planned |  |
| <a id="w158"></a>W158 | massless-nonlinear | Massless contact with large rotations | planned |  |
| <a id="w238"></a>W238 | default-stick-slope | Default stick slope of `*FRICTION`: taken from the first material of the input deck, and it depends on the units | planned |  |
| <a id="w159"></a>W159 | mortar-small-elements | Mortar contact: convergence depends on the units | planned | [#162](https://github.com/Dhondtguido/CalculiX/issues/162) |
| <a id="w160"></a>W160 | mortar-other-steps | Mortar contact outside `*STATIC`, and together with penalty contact (large work) | planned |  |

## 7. Materials: elasticity, rubber and foam

| no. | patch | symptom | status | reference |
|---|---|---|---|---|
| <a id="p40"></a>40 | [orientation-distribution-angle](40-orientation-distribution-angle/README.md) | `*ORIENTATION` with `*DISTRIBUTION`: additional rotation angle lost | available here: [2.24](40-orientation-distribution-angle/v2.24.patch), [master](40-orientation-distribution-angle/master-ca981bc.patch) | [pull request 237](https://github.com/Dhondtguido/CalculiX/pull/237) |
| <a id="p45"></a>45 | [local-output-without-orientation](45-local-output-without-orientation/README.md) | `*EL FILE, GLOBAL=NO`: incorrect values or NaN on elements without orientation (new in 2.24) | available here: [2.24](45-local-output-without-orientation/v2.24.patch), [master](45-local-output-without-orientation/master-ca981bc.patch) | [issue 368](https://github.com/Dhondtguido/CalculiX/issues/368) |
| <a id="p21"></a>21 | [orthotropic-flux](21-orthotropic-flux/README.md) | `*SECTION PRINT, FLUX` stops with orthotropic conductivity<br>**Needed by** [W226](#w226) composite-anisotropic-flux. | available here: [2.24](21-orthotropic-flux/v2.24.patch), [master](21-orthotropic-flux/master-ca981bc.patch) | [issue 70](https://github.com/Dhondtguido/CalculiX/issues/70), [forum 1528](https://calculix.discourse.group/t/1528) |
| <a id="w48"></a>W48 | ogden-hyperfoam | `*HYPERELASTIC, OGDEN` and `*HYPERFOAM`: incorrect stiffness at small strain and in frequency steps | not yet available | [PR 267](https://github.com/Dhondtguido/CalculiX/pull/267) by sandervdbroek, [PR 268](https://github.com/Dhondtguido/CalculiX/pull/268) by sandervdbroek |
| <a id="w49"></a>W49 | hyperelastic-order | `*HYPERELASTIC` with `N=` written before the name of the law | not yet available | [#363](https://github.com/Dhondtguido/CalculiX/issues/363) |
| <a id="w50"></a>W50 | nonlinear-elastic-modes | Rubber, foam and deformation plasticity: stop after a frequency step<br>Needs [W85](#w85) linear-steps. | not yet available | [#292](https://github.com/Dhondtguido/CalculiX/issues/292), [forum 4262](https://calculix.discourse.group/t/4262) |
| <a id="w51"></a>W51 | ideal-gas | Material `IDEAL_GAS`: pressure incorrect by the square of the volume ratio, incorrect sign in the stiffness | not yet available |  |
| <a id="w52"></a>W52 | missing-properties | A missing `*DENSITY`, `*SPECIFIC HEAT` or `*CONDUCTIVITY` gives the value of the previous element | not yet available | [#228](https://github.com/Dhondtguido/CalculiX/issues/228) |
| <a id="w53"></a>W53 | long-material-names | Materials whose names have the same first letters are mixed up | not yet available | [#364](https://github.com/Dhondtguido/CalculiX/issues/364) |

## 8. Materials: plasticity, creep, soil and damage

| no. | patch | symptom | status | reference |
|---|---|---|---|---|
| <a id="p31"></a>31 | [mohr-coulomb-zero-dilatancy](31-mohr-coulomb-zero-dilatancy/README.md) | `*MOHR COULOMB` with dilatancy angle 0: unneeded stop, "too many cutbacks" | available here: [2.24](31-mohr-coulomb-zero-dilatancy/v2.24.patch), [master](31-mohr-coulomb-zero-dilatancy/master-ca981bc.patch) | [pull request 184](https://github.com/Dhondtguido/CalculiX/pull/184) |
| <a id="p38"></a>38 | [sdv-output-linear-static](38-sdv-output-linear-static/README.md) | SDV on `*EL FILE` in linear steps: crash. Two files | available here: [2.24](38-sdv-output-linear-static/v2.24.patch), [master](38-sdv-output-linear-static/master-ca981bc.patch) | [pull request 234](https://github.com/Dhondtguido/CalculiX/pull/234) |
| <a id="w54"></a>W54 | kinematic-hardening-linear | `*PLASTIC, HARDENING=KINEMATIC` or `COMBINED` without NLGEOM: incorrect stresses | not yet available | [#315](https://github.com/Dhondtguido/CalculiX/issues/315) |
| <a id="w55"></a>W55 | mohr-coulomb-return | `*MOHR COULOMB`: unloading, hardening, uniaxial loading, the apex and friction angle 0 | not yet available | [PR 184](https://github.com/Dhondtguido/CalculiX/pull/184) by oursland, [PR 350](https://github.com/Dhondtguido/CalculiX/pull/350) by gebab88 |
| <a id="w164"></a>W164 | mohr-coulomb-several-materials | 2.24 only: with several `*MOHR COULOMB` materials the data go to the last one, no message; already in master | not yet available | [PR 347](https://github.com/Dhondtguido/CalculiX/pull/347) by dgiljohann, [#346](https://github.com/Dhondtguido/CalculiX/issues/346) |
| <a id="w162"></a>W162 | umat-time-increment | Abaqus UMAT: a smaller time increment asked for with `pnewdt` is not used in a reliable way | not yet available |  |
| <a id="w207"></a>W207 | umat-more-fields | Abaqus UMAT: the element length `celent`, the layer number and the section point are now given; the fields which CalculiX does not calculate are zero instead of undefined | not yet available |  |
| <a id="w56"></a>W56 | norton-creep | `*CREEP`: incorrect with units of Pa, stop with large increments | not yet available | [#314](https://github.com/Dhondtguido/CalculiX/issues/314), [#324](https://github.com/Dhondtguido/CalculiX/issues/324), [forum 4304](https://calculix.discourse.group/t/4304) |
| <a id="w57"></a>W57 | ortho-nlgeom-orientation | Orthotropic plasticity with `*ORIENTATION` and NLGEOM: rotated twice | not yet available |  |
| <a id="w58"></a>W58 | orthotropic-initial-stress | Orthotropic plasticity or creep with initial stresses and without `*ORIENTATION`: stop, "too many cutbacks" | not yet available |  |
| <a id="w59"></a>W59 | anisotropic-creep-cetol | `*VISCO, CETOL=`: not used for orthotropic materials | not yet available |  |
| W52 | missing-properties | Thermal steps without density, specific heat or conductivity: value not set | not yet available | [PR 254](https://github.com/Dhondtguido/CalculiX/pull/254) by sandervdbroek |
| <a id="w60"></a>W60, <a id="w61"></a>W61 | damage-deletion, damage-restart | `*DAMAGE INITIATION`: stop when an element is deleted, and after a restart | not yet available | [PR 393](https://github.com/Dhondtguido/CalculiX/pull/393) by Durbul, [#222](https://github.com/Dhondtguido/CalculiX/issues/222), [#355](https://github.com/Dhondtguido/CalculiX/issues/355), [forum 4194](https://calculix.discourse.group/t/4194) |
| <a id="w62"></a>W62 | hardening-curve-200-points | Isotropic curve with more than 200 points, beside a material with kinematic hardening: incorrect stresses, no message | not yet available |  |
| <a id="w63"></a>W63 | change-plastic | `*CHANGE PLASTIC` with another type of hardening: the old curve stays active, no message. Also more points and combined hardening | not yet available |  |
| <a id="w64"></a>W64 | default-step-period | Empty time period in `*VISCO` and the thermal steps | not yet available | [#295](https://github.com/Dhondtguido/CalculiX/issues/295) |
| <a id="w161"></a>W161 | plastic-heat | Heat from plastic work in coupled steps, as a property of the material (`*INELASTIC HEAT FRACTION`) | planned |  |
| <a id="w237"></a>W237 | several-body-fluxes | Two different body fluxes (`BF` and `BFNU`) on the same element: only one of them is used | planned |  |
| <a id="w163"></a>W163 | mohr-coulomb-nonassociated | `*MOHR COULOMB` with hardening and different friction and dilation angles: stops under a force | planned |  |

## 9. Loads, initial conditions and sets

| no. | patch | symptom | status | reference |
|---|---|---|---|---|
| <a id="p19"></a>19 | [initial-velocity](19-initial-velocity/README.md) | Initial velocity on shells, beams and plane elements ignored. Needs [10](#p10), [18](#p18).<br>**Needed by** [20](#p20), [24](#p24). | available here: [2.24](19-initial-velocity/v2.24.patch), [master](19-initial-velocity/master-ca981bc.patch) | [issue 63](https://github.com/Dhondtguido/CalculiX/issues/63), [forum 710](https://calculix.discourse.group/t/710), [forum 1910](https://calculix.discourse.group/t/1910/5) |
| <a id="p33"></a>33 | [elset-generate-end](33-elset-generate-end/README.md) | `*ELSET, GENERATE` with an end value after the last element: elements missing in the set, or abort | available here: [2.24](33-elset-generate-end/v2.24.patch), [master](33-elset-generate-end/master-ca981bc.patch) | [pull request 189](https://github.com/Dhondtguido/CalculiX/pull/189) |
| <a id="p32"></a>32 | [missing-result-file](32-missing-result-file/README.md) | Result file for `*TEMPERATURE, FILE=` missing: job ends as usual with 1.2357 degrees; for `*SUBMODEL` a misleading memory message | available here: [2.24](32-missing-result-file/v2.24.patch), [master](32-missing-result-file/master-ca981bc.patch) | [pull request 186](https://github.com/Dhondtguido/CalculiX/pull/186) |
| <a id="w65"></a>W65 | load-line-after-surface | `*DLOAD`, `*DFLUX`, `*FILM` and others: an element set after a surface line gets the load on an incorrect place or not at all | not yet available | [#278](https://github.com/Dhondtguido/CalculiX/issues/278) |
| <a id="w66"></a>W66 | temperature-amplitude-next-step | `*TEMPERATURE` with an amplitude: in the next step all nodes except one return to the full value | not yet available | [#284](https://github.com/Dhondtguido/CalculiX/issues/284) |
| <a id="w67"></a>W67 | boundary-dof-8-structure | `*BOUNDARY` with degree of freedom 8 in a structure holds a rotation; now an error, idea of | not yet available | [PR 238](https://github.com/Dhondtguido/CalculiX/pull/238) by sandervdbroek, [#219](https://github.com/Dhondtguido/CalculiX/issues/219), [forum 4191](https://calculix.discourse.group/t/4191) |
| <a id="w68"></a>W68 | boundary-range | `*BOUNDARY` with a range over 8 or 11, or in reverse order, is ignored; now an error | not yet available | [#369](https://github.com/Dhondtguido/CalculiX/issues/369) |
| <a id="w69"></a>W69 | film-radiate-surface-label | `*FILM` and `*RADIATE` on a surface: the label without face number, as in the manual | not yet available | [#298](https://github.com/Dhondtguido/CalculiX/issues/298), [forum 1753](https://calculix.discourse.group/t/1753/6) |
| <a id="w70"></a>W70 | transform-boundary-op-new | `*BOUNDARY, OP=NEW` at a `*TRANSFORM` node deletes its equations and ties, no message | not yet available | [#332](https://github.com/Dhondtguido/CalculiX/issues/332) |
| <a id="w71"></a>W71 | model-change-state | `*MODEL CHANGE`: a second REMOVE adds the element again, sets with GENERATE are misread | not yet available | [#318](https://github.com/Dhondtguido/CalculiX/issues/318) |
| <a id="w72"></a>W72 | local-boundary-start-value | New `*BOUNDARY` in a `*TRANSFORM` system starts from the global displacement | not yet available | [#333](https://github.com/Dhondtguido/CalculiX/issues/333) |
| <a id="w73"></a>W73 | orientation-axis | `*ORIENTATION`: a missing axis number means no rotation, without message; now an error | not yet available | [#328](https://github.com/Dhondtguido/CalculiX/issues/328) |
| <a id="w74"></a>W74 | cload-op-new-heat-flux | `*CLOAD, OP=NEW` also removes the `*CFLUX` loads | not yet available | [#365](https://github.com/Dhondtguido/CalculiX/issues/365) |
| <a id="w75"></a>W75 | two-centrif | Two centrifugal loads on the same elements: only one counts, no message | not yet available |  |
| <a id="w76"></a>W76 | film-body-loads | Body loads given to the film user subroutine in the incorrect order | not yet available |  |
| <a id="w77"></a>W77 | nset-generate-end | `GENERATE`: the end value gets into the set even if the increment does not reach it | not yet available |  |
| <a id="w78"></a>W78 | load-time-delay-reuse | Two loads with the same amplitude and the same TIME DELAY stop | not yet available | [#291](https://github.com/Dhondtguido/CalculiX/issues/291) |
| <a id="w79"></a>W79 | body-load-amplitudes | Two GRAV or CENTRIF loads with different amplitudes: the last amplitude is used for the sum, no message; now an error | not yet available |  |
| <a id="w80"></a>W80 | submodel-required-parameters | `*SUBMODEL` without INPUT crashes; now an error | not yet available | [#330](https://github.com/Dhondtguido/CalculiX/issues/330) |
| <a id="w166"></a>W166 | input-checks | Clear error messages for incomplete or damaged input files, which so far crash or are accepted | not yet available | [PR 189](https://github.com/Dhondtguido/CalculiX/pull/189), [PR 190](https://github.com/Dhondtguido/CalculiX/pull/190), [PR 191](https://github.com/Dhondtguido/CalculiX/pull/191), [PR 193](https://github.com/Dhondtguido/CalculiX/pull/193), [PR 194](https://github.com/Dhondtguido/CalculiX/pull/194), [PR 195](https://github.com/Dhondtguido/CalculiX/pull/195) by oursland |
| <a id="w81"></a>W81 | temperature-step-missing | `*TEMPERATURE, FILE=, BSTEP=` with a step that is not in the file: 1.2357 degrees | not yet available |  |
| <a id="w239"></a>W239 | refinement-other-steps | `*REFINE MESH` in a deck with several steps: loads and supports of the other steps can be lost | planned |  |
| <a id="w240"></a>W240 | creep-in-static | `*CREEP` in a `*STATIC` step is not active, and there is no message | planned |  |
| <a id="w241"></a>W241 | transformed-amplitudes | Nodes with `*TRANSFORM` and different amplitudes per direction: the last amplitude is used for all directions | planned |  |
| <a id="w242"></a>W242 | temperature-file-order | `*TEMPERATURE, FILE=` replaces temperatures given later in the deck | planned |  |
| <a id="w243"></a>W243 | submodel-stress-ramp | `*DSLOAD, SUBMODEL`: the stresses are applied at once, also in a `*STATIC` step | planned |  |
| <a id="w244"></a>W244 | rigid-body-reference-reaction | `*RIGID BODY`: reaction force at a reference node that belongs to the body | planned |  |
| <a id="w245"></a>W245 | initial-conditions-frequency | `*FREQUENCY` and `*MODAL DYNAMIC` in one deck: the initial displacements and velocities are removed | planned |  |
| <a id="w246"></a>W246 | energy-later-step | `ENER` requested for the first time in a later nonlinear step: the energy of the earlier steps is missing | planned |  |

## 10. Frequencies, buckling and complex frequencies

Check the number of eigenvalues, not only their values.

| no. | patch | symptom | status | reference |
|---|---|---|---|---|
| <a id="p27"></a>27 | [frequency-eigenvalue-check](27-frequency-eigenvalue-check/README.md) | `*FREQUENCY`: missing or incorrect eigenvalues, no message.<br>**Needed by** [W193](#w193) spooles-singular-cutback, [51](#p51) buckling-factor-check. | available here: [2.24](27-frequency-eigenvalue-check/v2.24.patch), [master](27-frequency-eigenvalue-check/master-ca981bc.patch) | [topic 4428](https://calculix.discourse.group/t/4428), [forum 1073](https://calculix.discourse.group/t/1073), [forum 4201](https://calculix.discourse.group/t/4201/13) |
| <a id="p08"></a>08 | [complex-frequency-coriolis](08-complex-frequency-coriolis/README.md) | `*COMPLEX FREQUENCY, CORIOLIS`: incorrect or missing values | available here: [2.24](08-complex-frequency-coriolis/v2.24.patch), [master](08-complex-frequency-coriolis/master-ca981bc.patch) | [topic 4424](https://calculix.discourse.group/t/4424) |
| <a id="p44"></a>44 | [buckling-after-heating](44-buckling-after-heating/README.md) | `*BUCKLE` with `PERTURBATION` after a heated step: incorrect factors, no message<br>**Needed by** [51](#p51) buckling-factor-check, [W173](#w173) heated-lengths. | available here: [2.24](44-buckling-after-heating/v2.24.patch), [master](44-buckling-after-heating/master-ca981bc.patch) | [issue 296](https://github.com/Dhondtguido/CalculiX/issues/296) |
| <a id="w82"></a>W82 | reference-state-after-buckling | A step after `*BUCKLE` starts from incorrect displacements,  (buckling part) | not yet available | [#283](https://github.com/Dhondtguido/CalculiX/issues/283) |
| <a id="w170"></a>W170 | buckling-start-value | `*BUCKLE` with one factor and the default accuracy: large factors can be up to 10 % too high under shear, no message; until then ask for two factors or give the accuracy 1.e-8; a better default was asked for in | not yet available | [#57](https://github.com/Dhondtguido/CalculiX/issues/57) |
| <a id="p51"></a>51 | buckling-factor-check | `*BUCKLE`: missing or incorrect factors, no message<br>Needs [27](#p27), [44](#p44). | not yet available |  |
| <a id="w83"></a>W83 | buckle-state | `*BUCKLE` after `*PLASTIC`, `*CREEP` or `*MOHR COULOMB`: crash; cause found by sandervdbroek | not yet available | [#285](https://github.com/Dhondtguido/CalculiX/issues/285) |
| <a id="w84"></a>W84 | loads-after-buckling | Static step after `*BUCKLE`: incorrect loads | not yet available | [PR 256](https://github.com/Dhondtguido/CalculiX/pull/256) by sandervdbroek |
| <a id="w85"></a>W85 | linear-steps | A linear or modal step after `*PLASTIC` or `*CREEP`: crash; `*STATIC` after `*FREQUENCY` with a nonlinear material: incorrect<br>**Needed by** [W50](#w50) nonlinear-elastic-modes. | not yet available | [#285](https://github.com/Dhondtguido/CalculiX/issues/285), [#309](https://github.com/Dhondtguido/CalculiX/issues/309) |
| <a id="w86"></a>W86 | eigenvalues-with-heat-transfer | `*HEAT TRANSFER` followed by `*FREQUENCY` or `*BUCKLE`: plane, axisymmetric and truss models lose their supports<br>Needs [48](#p48). | not yet available | [#334](https://github.com/Dhondtguido/CalculiX/issues/334) |
| <a id="w87"></a>W87 | buckle-few-unknowns | `*BUCKLE` with very few unknowns gives factors 0 | not yet available | [#277](https://github.com/Dhondtguido/CalculiX/issues/277) |
| <a id="w88"></a>W88 | buckle-stress-lifetime | `*BUCKLE` uses memory that was already released | not yet available | [PR 385](https://github.com/Dhondtguido/CalculiX/pull/385) by davidosterberg |
| <a id="w89"></a>W89 | complex-frequency-single-precision | Single precision numbers in the complex eigenvalue solver | not yet available |  |
| <a id="w169"></a>W169 | eigenvalue-order | Eigenvalues of nonsymmetric frequency steps are now in ascending order | not yet available | [PR 372](https://github.com/Dhondtguido/CalculiX/pull/372) by Durbul |
| <a id="w168"></a>W168 | small-mass-frequency | `*FREQUENCY` with a very small mass on a very soft spring (correction of patch [27](#p27)) | planned |  |
| <a id="w171"></a>W171 | buckling-range | Search of buckling factors in a range given by the user | planned | [#57](https://github.com/Dhondtguido/CalculiX/issues/57) |
| <a id="w172"></a>W172 | buckling-singular-stiffness | Shell buckling with a singular stiffness matrix gives factors near 1 (study) | planned |  |
| <a id="w173"></a>W173 | heated-lengths | `*BUCKLE` and `*FREQUENCY` after heating: factor too high by about alpha times dT (limit of patch [44](#p44)) | planned |  |
| <a id="w221"></a>W221 | refinement-midside-loads | Mesh refinement with C3D10: point loads and boundary conditions in middle nodes do not act on the refined mesh | planned |  |
| <a id="w222"></a>W222 | reduced-brick-control | C3D20R and S8R, one row of elements: motions without stiffness, displacements and buckling factors not defined | planned |  |
| <a id="w225"></a>W225 | later-penalty-stick-slope | A contact pair switched from mortar or massless to penalty contact in a later step: default stick slope not set | planned |  |
| <a id="w226"></a>W226 | composite-anisotropic-flux | `*SECTION PRINT, FLUX` on composite shells: the conductivity of the first layer is used for all layers; with anisotropic layers there is a stop with a message | planned |  |
| <a id="w227"></a>W227 | tie-same-faces | `*TIE` of the same faces under two surface names is not recognized | planned |  |
| <a id="w228"></a>W228 | wave-speed-message | Explicit dynamics, anisotropic material: the printed wave speed is the one of the last element | planned |  |
| <a id="w229"></a>W229 | explicit-kinematic | `*DYNAMIC, EXPLICIT` with `*KINEMATIC` or MEANROT: the mass matrix is not updated in large rotations | planned |  |
| <a id="w231"></a>W231 | plane-rotation-nonzero | A prescribed rotation different from zero on a plane element is ignored with a warning | planned |  |
| <a id="w232"></a>W232 | held-rotation-poisson | B32, B32R with a Poisson ratio: a held rotation makes the beam too stiff, issue 326 | planned |  |
| <a id="w233"></a>W233 | temperature-before-buckle | `*TEMPERATURE` before `*BUCKLE` in the same step is ignored without a message | planned |  |
| <a id="w234"></a>W234 | contact-energy-print | `CELS` in the `.dat` file: 0 if only a part of the contact points touches | planned |  |
| <a id="w235"></a>W235 | contact-beyond-table | Contact beyond the last point of the pressure table has no stiffness, no message | planned |  |
| <a id="w236"></a>W236 | round-section-inertia | Round beam section: moment of inertia 2.3 % below that of the circle | planned |  |
| <a id="w224"></a>W224 | include-file-blanks | `*INCLUDE`: blanks in the file name are removed, also between quotes | planned |  |
| <a id="w223"></a>W223 | default-contact-stiffness | Contact without a given stiffness: the default is taken from the first material of the input deck and depends on the units | planned |  |
| <a id="w220"></a>W220 | mortar-transformed-boundary | Mortar contact: a boundary condition in a transformed coordinate system on a slave node stops the calculation with a message about a master node | planned |  |
| <a id="w219"></a>W219 | steady-state-coriolis | `*STEADY STATE DYNAMICS` with centrifugal loads: the Coriolis matrix is used as if it were symmetric; the result depends on the order of the nodes | planned |  |
| <a id="w174"></a>W174 | cyclic-coriolis | Coriolis forces in cyclic symmetric steady state dynamics | planned |  |
| <a id="w214"></a>W214 | multistage-static-displacements | Static step in a multistage model: the displacements have a jump at the connection of stages with a different number of sectors | planned |  |
| <a id="w175"></a>W175 | multistage-static-frequency | Static and frequency step in one multistage model | planned |  |
| <a id="w176"></a>W176 | submodel-frequency | Submodel in a frequency step with preload or cyclic symmetry | planned |  |
| <a id="w177"></a>W177 | second-eigenvalue-solver | An alternative eigenvalue solver besides ARPACK (study) | planned |  |

## 11. Dynamics and restart

| no. | patch | symptom | status | reference |
|---|---|---|---|---|
| 30 | [dynamic-after-static](30-dynamic-after-static/README.md) | `*DYNAMIC` with a held rotation or a moment on beams and shells: stop, crash or NaN, above all after a static step; beam joints with an offset: incorrect motion. Needs [03](#p03), [09](#p09), [10](#p10), [12](#p12), [14](#p14), [15](#p15).<br>**Needed by** [53](#p53). **Useful with** [16](#p16), [20](#p20). | available here: [2.24](30-dynamic-after-static/v2.24.patch), [master](30-dynamic-after-static/master-ca981bc.patch) | [289](https://github.com/Dhondtguido/CalculiX/issues/289), [287](https://github.com/Dhondtguido/CalculiX/issues/287) |
| <a id="p48"></a>48 | [dynamic-after-restart](48-dynamic-after-restart/README.md) | Incorrect start of `*DYNAMIC` or `*COUPLED TEMPERATURE-DISPLACEMENT` after `*RESTART, READ` from a static step, with C3D8R, C3D20R, C3D4 and elements expanded into C3D8R (S4R and others)<br>**Needed by** [W86](#w86) eigenvalues-with-heat-transfer. | available here: [2.24](48-dynamic-after-restart/v2.24.patch), [master](48-dynamic-after-restart/master-ca981bc.patch) | related: [issue 358](https://github.com/Dhondtguido/CalculiX/issues/358), [forum 623](https://calculix.discourse.group/t/623) |
| <a id="p23"></a>23 | [restart-moments-axisymmetric](23-restart-moments-axisymmetric/README.md) | Restart: lost moments, axisymmetric forces 180 times too large. Needs [03](#p03), [09](#p09), [10](#p10), [12](#p12), [14](#p14); add [17](#p17) for new moments in NLGEOM. | available here: [2.24](23-restart-moments-axisymmetric/v2.24.patch), [master](23-restart-moments-axisymmetric/master-ca981bc.patch) | none |
| <a id="p20"></a>20 | [rigid-body-explicit](20-rigid-body-explicit/README.md) | `*RIGID BODY` on shells and beams stops in explicit dynamics. Needs [03](#p03), [09](#p09), [10](#p10), [18](#p18), [19](#p19); add [30](#p30) (and with it [12](#p12), [14](#p14), [15](#p15)) for `*DYNAMIC` after a static step.<br>**Needed by** [24](#p24). | available here: [2.24](20-rigid-body-explicit/v2.24.patch), [master](20-rigid-body-explicit/master-ca981bc.patch) | [59](https://github.com/Dhondtguido/CalculiX/issues/59), [367](https://github.com/Dhondtguido/CalculiX/issues/367) |
| <a id="p29"></a>29 | [explicit-anisotropic-wave-speed](29-explicit-anisotropic-wave-speed/README.md) | `*DYNAMIC, EXPLICIT` with orthotropic or anisotropic material: incorrect time increment, possibly NaN with exit code 0 | available here: [2.24](29-explicit-anisotropic-wave-speed/v2.24.patch), [master](29-explicit-anisotropic-wave-speed/master-ca981bc.patch) | none |
| <a id="w179"></a>W179 | base-motion-knot | `*BASE MOTION` with a rigid body, or with shells and beams joined at a node: the structure does not move, or it turns, no message | not yet available | [#366](https://github.com/Dhondtguido/CalculiX/issues/366), [#125](https://github.com/Dhondtguido/CalculiX/issues/125) |
| <a id="w205"></a>W205 | steady-state-velocity | `*STEADY STATE DYNAMICS`: the imaginary part of V is zero, and V of nodes moved by `*BOUNDARY` has the phase of the displacement, no message<br>**Needed by** [W142](#w142) dashpot-reaction. | not yet available |  |
| <a id="w183"></a>W183 | steady-state-labels | `*STEADY STATE DYNAMICS`: the real and the imaginary part are named in the `.dat` file | not yet available | [PR 373](https://github.com/Dhondtguido/CalculiX/pull/373) by Durbul |
| <a id="w90"></a>W90 | modal-dashpot-next-step | `*MODAL DYNAMIC` with dashpots: incorrect results from the second step on, no message | not yet available |  |
| <a id="w91"></a>W91 | initial-energy-dynamic | Internal energy counted twice at the start of a `*DYNAMIC` step | not yet available | [PR 257](https://github.com/Dhondtguido/CalculiX/pull/257) by sandervdbroek, [#232](https://github.com/Dhondtguido/CalculiX/issues/232) |
| <a id="w92"></a>W92 | energy-after-frequency | Internal energy after `*FREQUENCY` is the one of the last mode | not yet available | [PR 260](https://github.com/Dhondtguido/CalculiX/pull/260) by sandervdbroek, [#249](https://github.com/Dhondtguido/CalculiX/issues/249) |
| <a id="w93"></a>W93 | modal-damping-table | `*MODAL DAMPING` in more than one step, or after a restart: writes outside its table | not yet available | [#308](https://github.com/Dhondtguido/CalculiX/issues/308) |
| <a id="w94"></a>W94 | newton-explicit | NEWTON gravity in explicit dynamics: crash | not yet available |  |
| <a id="w95"></a>W95 | pastix-modal-dynamic | `SOLVER=PASTIX` is not recognized in `*MODAL DYNAMIC` | not yet available |  |
| <a id="w96"></a>W96 | stress-recovery-cutoff | A single precision number in the stress recovery | not yet available |  |
| <a id="w97"></a>W97 | explicit-increment-curved | Explicit dynamics with round beams: time increment too large, NaN | not yet available | [PR 243](https://github.com/Dhondtguido/CalculiX/pull/243) by sandervdbroek, [#217](https://github.com/Dhondtguido/CalculiX/issues/217) |
| <a id="w98"></a>W98, <a id="w99"></a>W99 | substructure-cyclic, superelement | Substructures: cyclic symmetry, second step, reactions, several threads | not yet available | [#329](https://github.com/Dhondtguido/CalculiX/issues/329) |
| <a id="w178"></a>W178 | cyclic-prescribed-motion | Prescribed motion and dashpots in cyclic symmetric dynamics | planned |  |

## 12. Fluid networks, CFD and magnetism

| no. | patch | symptom | status | reference |
|---|---|---|---|---|
| <a id="p34"></a>34 | [network-labels](34-network-labels/README.md) | Networks: unneeded stop for liquids with `GENERATE`; crash with branches | available here: [2.24](34-network-labels/v2.24.patch), [master](34-network-labels/master-ca981bc.patch) | [pull request 192](https://github.com/Dhondtguido/CalculiX/pull/192) |
| <a id="p35"></a>35 | [generic-network-elements](35-generic-network-elements/README.md) | Networks with elements with and without `TYPE`: unneeded stop or NaN (new in 2.24) | available here: [2.24](35-generic-network-elements/v2.24.patch), [master](35-generic-network-elements/master-ca981bc.patch) | [pull request 196](https://github.com/Dhondtguido/CalculiX/pull/196) |
| <a id="p36"></a>36 | [pressure-at-inlet](36-pressure-at-inlet/README.md) | Network with given mass flow and no pressure at the inlet: unneeded stop. Two files | available here: [2.24](36-pressure-at-inlet/v2.24.patch), [master](36-pressure-at-inlet/master-ca981bc.patch) | [pull request 199](https://github.com/Dhondtguido/CalculiX/pull/199) |
| <a id="p28"></a>28 | [cfd-several-threads](28-cfd-several-threads/README.md) | `*CFD` with several threads: results change from run to run, in compressible flow also incorrect<br>**Needed by** [W106](#w106) cfd-residual-sum. | available here: [2.24](28-cfd-several-threads/v2.24.patch), [master](28-cfd-several-threads/master-ca981bc.patch) | none |
| <a id="w100"></a>W100 | labyrinth-fin-count | Stepped labyrinth seals: the flow used the diameter in place of the number of fins, no message | not yet available |  |
| <a id="w101"></a>W101 | labyrinth-table-edge | Stepped labyrinth seals: incorrect flow at the edge of the correction table, no message | not yet available | [PR 202](https://github.com/Dhondtguido/CalculiX/pull/202) by oursland |
| <a id="w102"></a>W102 | network-label | `TYPE=DASHPOT2` read as a network element | not yet available | [#297](https://github.com/Dhondtguido/CalculiX/issues/297) |
| <a id="w103"></a>W103 | generic-network-node | A generic element at a node: unneeded request for an initial pressure (limit of patch [35](#p35)) | not yet available |  |
| <a id="w104"></a>W104 | network-tables | Pump and characteristic: up to 100 and 99 pairs; the order of all points is checked | not yet available |  |
| <a id="w105"></a>W105 | two-phase-pipe | Pipe with two-phase flow (air and oil): an argument is missing, value not set | not yet available |  |
| <a id="w106"></a>W106 | cfd-residual-sum | `*CFD`: the residual of one velocity component contains the others (limit of patch [28](#p28)) | not yet available |  |
| <a id="w107"></a>W107 | cfd-fem-user-loads | Missing arguments for user loads when CFD and structure are coupled | not yet available |  |
| <a id="w184"></a>W184 | free-convection | Free convection and heat conduction in the fluid of networks | planned |  |
| <a id="w185"></a>W185 | cfd-2d-quadratic | CFD with plane and quadratic elements (large work) | planned |  |
| <a id="w186"></a>W186 | ferromagnetic-materials | Permeability that depends on the field | planned |  |

## 13. Solvers, memory and files

| no. | patch | symptom | status | reference |
|---|---|---|---|---|
| <a id="p05"></a>05 | [pastix-unsymmetric](05-pastix-unsymmetric/README.md) | PaStiX: stop or incorrect force with `*UNCOUPLED TEMPERATURE-DISPLACEMENT` | available here: [2.24](05-pastix-unsymmetric/v2.24.patch), [master](05-pastix-unsymmetric/master-ca981bc.patch) | [topic 4430](https://calculix.discourse.group/t/4430) |
| <a id="p06"></a>06 | [pastix-memory-leaks](06-pastix-memory-leaks/README.md) | PaStiX: two memory leaks | available here: [2.24](06-pastix-memory-leaks/v2.24.patch), [master](06-pastix-memory-leaks/master-ca981bc.patch) | [pull request 352](https://github.com/Dhondtguido/CalculiX/pull/352) |
| <a id="p49"></a>49 | [matrixstorage-memory](49-matrixstorage-memory/README.md) | `SOLVER=MATRIXSTORAGE`: one field of memory not freed. No effect on results; a ccx built with AddressSanitizer stops with an error | available here: [2.24](49-matrixstorage-memory/v2.24.patch), [master](49-matrixstorage-memory/master-ca981bc.patch) | no earlier report found |
| <a id="p50"></a>50 | [matrixstorage-local-axes](50-matrixstorage-local-axes/README.md) | `SOLVER=MATRIXSTORAGE, GLOBAL=NO` with local axes at some of the nodes: the mass matrix was written in global axes, the stiffness matrix in local axes, without a message<br>**Needed by** [W112](#w112) matrixstorage-global-flag. | available here: [2.24](50-matrixstorage-local-axes/v2.24.patch), [master](50-matrixstorage-local-axes/master-ca981bc.patch) | no earlier report found |
| <a id="p07"></a>07 | [blanks-in-job-name](07-blanks-in-job-name/README.md) | Blank in the job name: results in the incorrect file | available here: [2.24](07-blanks-in-job-name/v2.24.patch), [master](07-blanks-in-job-name/master-ca981bc.patch) | [topic 4431](https://calculix.discourse.group/t/4431), [forum 4222](https://calculix.discourse.group/t/4222) |
| <a id="p43"></a>43 | [user-elements-beside-beams-shells](43-user-elements-beside-beams-shells/README.md) | User elements beside beams or shells: unneeded stop. Two files | available here: [2.24](43-user-elements-beside-beams-shells/v2.24.patch), [master](43-user-elements-beside-beams-shells/master-ca981bc.patch) | [pull request 348](https://github.com/Dhondtguido/CalculiX/pull/348), [forum 2911](https://calculix.discourse.group/t/2911) |
| <a id="w193"></a>W193 | spooles-singular-cutback | SPOOLES: a singular matrix in one increment stops the program; now the increment is repeated with a smaller step, and the program stops with a message only if this does not help<br>Needs [27](#p27). | not yet available |  |
| <a id="w189"></a>W189 | pastix-threads | PaStiX 6.4.0: accuracy, threads and memory | not yet available | [PR 352](https://github.com/Dhondtguido/CalculiX/pull/352) by gebab88 |
| <a id="w190"></a>W190 | pastix-massless | 2.24 only: PaStiX with massless contact; already in master | not yet available | [PR 353](https://github.com/Dhondtguido/CalculiX/pull/353) by gebab88 |
| <a id="w108"></a>W108 | section-print-frequency | `*SECTION PRINT`: FREQUENCY and FREQUENCYF have no effect | not yet available | [#320](https://github.com/Dhondtguido/CalculiX/issues/320) |
| <a id="w109"></a>W109 | pardiso-uncoupled-thermal | PARDISO, uncoupled thermal step: incorrect column pointers | not yet available | [PR 390](https://github.com/Dhondtguido/CalculiX/pull/390) by SuchConnec, [#374](https://github.com/Dhondtguido/CalculiX/issues/374) |
| <a id="w110"></a>W110 | umat-only-arguments | TENSION_ONLY and COMPRESSION_ONLY are called with two arguments missing; no effect on results | not yet available |  |
| <a id="w111"></a>W111 | keyword-name-length | Keyword names are read behind their end; no effect on results | not yet available |  |
| <a id="w194"></a>W194 | matrixstorage-shells | `SOLVER=MATRIXSTORAGE`: with `*HEAT TRANSFER` and `*TRANSFORM` the stored matrices are zero, no message; for shells and beams several rows have the same name in the `.dof` file, now the nodes of `OUTPUT=3D` are used | not yet available |  |
| <a id="w112"></a>W112 | matrixstorage-global-flag | `SOLVER=MATRIXSTORAGE` in `*BUCKLE` with one factor: local axes are ignored (needs patch [50](#p50)) | not yet available |  |
| <a id="w113"></a>W113 | refined-mesh-as-input | An input deck written by the mesh refinement (`*ELEMENT, PARENT=`) writes outside its memory | not yet available |  |
| <a id="w167"></a>W167 | radiation-output | Heat flow RFL at shell and beam nodes (`OUTPUT=2D`) is zero in the `.frd` file unless it is also printed | not yet available | [#135](https://github.com/Dhondtguido/CalculiX/issues/135) |
| <a id="w204"></a>W204 | end-of-input-file | An input deck whose last step is not closed by `*END STEP` ends with "Job finished", although this step is not calculated. The same message appears after an error in the last lines, or the program stops responding for some seconds and crashes. Now it stops with an error message | not yet available |  |
| <a id="w165"></a>W165 | set-name-length | Names with exactly 80 characters: contact pairs are not found, and the titles in the `.dat` file have no name | not yet available | [#4](https://github.com/Dhondtguido/CalculiX/issues/4) |
| <a id="w196"></a>W196 | frd-all-nodes | Nodes with only a mass or a SPRING1 are missing in the `.frd` file<br>Needs [W206](#w206) spring-node-stress. | not yet available |  |
| <a id="w114"></a>W114 | kinetic-energy-linear-step | `ELKE` in a linear static or buckling step: crash | not yet available | [#321](https://github.com/Dhondtguido/CalculiX/issues/321) |
| <a id="w115"></a>W115 | no-analysis-after-step | `*NO ANALYSIS` after a calculated step: crash or incorrect output | not yet available | [#286](https://github.com/Dhondtguido/CalculiX/issues/286) |
| <a id="w116"></a>W116 | sensitivity-displacement-bound | Single precision number in the displacement bound of design variables | not yet available |  |
| <a id="w187"></a>W187 | solver-interface | A solver interface with a check of every solution, and plug-ins for other solvers | planned |  |
| <a id="w188"></a>W188 | pastix-single-precision | PaStiX in mixed precision: slender beams and thin shells | planned | [#51](https://github.com/Dhondtguido/CalculiX/issues/51), [#104](https://github.com/Dhondtguido/CalculiX/issues/104) |
| <a id="w191"></a>W191 | pastix-single-precision-crash | PaStiX in mixed precision can crash with one thread, place not found yet | planned |  |
| <a id="w192"></a>W192 | pardiso-out-of-core | PARDISO with the matrix on disk | planned |  |
| <a id="w197"></a>W197 | shell-beam-sensitivity | Sensitivity analysis with shells and beams (large work) | planned |  |
| <a id="w254"></a>W254 | keyword-block-links | Decks with more than 100,000 alternating groups of keyword cards can stop at random while they are read (found by shevron) | planned | [#395](https://github.com/Dhondtguido/CalculiX/issues/395) |

## 14. New elements

These are additions, not corrections. The existing elements stay as they are, so old models give the same results. None is available yet. The code of C3D8B, C3D10H, US4, B31TW, UBUSH and UMASS is written and compiles, but it has not been run yet; for the others there is only a study.

| no. | element | for |
|---|---|---|
| <a id="w117"></a>W117 | C3D8B | brick for nearly incompressible materials (mean dilatation) |
| [W117](#w117) (C3D10H), <a id="w198"></a>W198 (C3D4H) | C3D10H, C3D4H | tetrahedra with pressure, for rubber |
| <a id="w118"></a>W118 | US4 | 4-node shell, not expanded |
| <a id="w199"></a>W199 (B31T), [W118](#w118) (B31TW) | B31T, B31TW | beams with profiles; B31T is from [PR 345](https://github.com/Dhondtguido/CalculiX/pull/345) by mishal0488, B31TW adds warping |
| <a id="w119"></a>W119 | UBUSH | elastic connection with 6 stiffnesses |
| [W119](#w119) | UMASS | mass with rotary inertia |
| <a id="w200"></a>W200 | USC8 | solid-like shell with layers |
| <a id="w201"></a>W201 | C3D5, C3D13 | pyramids, names as in [PR 130](https://github.com/Dhondtguido/CalculiX/pull/130) by 3rav, after fgr |
| <a id="w202"></a>W202 | UINF8 | infinite element |
| <a id="w203"></a>W203 | UGK8 | gasket |

## 15. New material models

Apart from UCZM, which is the work of James_G, these are planned, but not written and not yet decided in detail. The W number only reserves the name. If you need one of them, tell me what for and whether you have measured curves.

| no. | material | for |
|---|---|---|
| <a id="w247"></a>W247 | Chaboche hardening | repeated bending, low cycle fatigue |
| <a id="w248"></a>W248 | Hill 48 | rolled sheet and copper bars |
| <a id="w249"></a>W249 | Prony viscoelasticity | seals, rubber, plastics, relaxation |
| <a id="w250"></a>W250 | grey cast iron | different strength in tension and compression |
| <a id="w251"></a>W251 | Drucker-Prager | soil, powder, simple concrete |
| <a id="w252"></a>W252 | concrete with damage | foundations, anchors |
|  | UCZM | cohesive zone model for glued and delaminating joints, by James_G, who also chose the name: [forum topic 4449](https://calculix.discourse.group/t/4449). The code is not published yet |

## Closed working numbers

Nothing was lost: these W numbers are crossed out because the subject was solved in another way, turned out not to be an error, or became a patch with a final number. They are not used again.

| no. | name | symptom | why it is closed | reference |
|---|---|---|---|---|
| <a id="w125"></a>~~W125~~ | ~~contact-elements-composite~~ | ~~Composite shells do not move when CONTACT ELEMENTS is requested in `*NODE FILE`~~ | I cannot reproduce it in 2.24 and master, also not with the model of the report | [#56](https://github.com/Dhondtguido/CalculiX/issues/56) |
| <a id="w127"></a>~~W127~~ | ~~shell-contact-force~~ | ~~External forces of a shell are zero when the model has contact elsewhere~~ | Right with the patches that are already available here | [#97](https://github.com/Dhondtguido/CalculiX/issues/97) |
| <a id="w132"></a>~~W132~~ | ~~beam-rotation-next-element~~ | ~~A rotation of a B31 node arrives too small or too large at the next beam~~ | Right with other patches of this list that are written but not yet available | [#42](https://github.com/Dhondtguido/CalculiX/issues/42) |
| <a id="w133"></a>~~W133~~ | ~~beam-single-rotation~~ | ~~A beam held in one rotation only moves differently from the same beam with one more element~~ | Right with the patches for rotations that are already available here | [#69](https://github.com/Dhondtguido/CalculiX/issues/69) |
| <a id="w134"></a>~~W134~~ | ~~truss-shell-connection~~ | ~~A truss connected to a shell also holds the rotation of the shell~~ | Right with the patches 01 to 28 | [#11](https://github.com/Dhondtguido/CalculiX/issues/11) |
| <a id="w138"></a>~~W138~~ | ~~c3d27-extrapolation~~ | ~~C3D27: exact extrapolation table~~ | Not needed: CalculiX cannot read this element, and the table is not used |  |
| <a id="w140"></a>~~W140~~ | ~~change-solid-section~~ | ~~`*CHANGE SOLID SECTION` cannot change the thickness of plane elements~~ | There is another way: two sets of elements on the same nodes, exchanged with `*MODEL CHANGE` |  |
| <a id="w141"></a>~~W141~~ | ~~refinement-midside-nodes~~ | ~~Mesh refinement with middle nodes~~ | It already works in 2.24 and master |  |
| <a id="w145"></a>~~W145~~ | ~~kinematic-reference-reaction~~ | ~~Reaction forces at the reference node of `*KINEMATIC`~~ | The forces are right. For the moment use `*RIGID BODY` with `ROT NODE`: there it is printed as a reaction |  |
| <a id="w149"></a>~~W149~~ | ~~distributing-cylindrical~~ | ~~Cylindrical system in `*DISTRIBUTING`~~ | It already works |  |
| <a id="w153"></a>~~W153~~ | ~~rigid-body-shell-nlgeom~~ | ~~`*RIGID BODY` on shells with NLGEOM does not converge~~ | Solved by patch [03](#p03) | [#389](https://github.com/Dhondtguido/CalculiX/issues/389) |
| <a id="w154"></a>~~W154~~ | ~~rigid-body-expanded-nodes~~ | ~~Shell and beam nodes in `*RIGID BODY`: check in every kind of step~~ | Checked with 42 models: no error found |  |
| <a id="w180"></a>~~W180~~ | ~~base-motion-rigid-body~~ | ~~`*BASE MOTION` with `*RIGID BODY` in `*STEADY STATE DYNAMICS`~~ | Same cause as [W179](#w179), solved there | [#125](https://github.com/Dhondtguido/CalculiX/issues/125) |
| <a id="w181"></a>~~W181~~ | ~~static-then-dynamic-rotation~~ | ~~Rotation of a beam node held in a static and then in a dynamic step: stop, singular matrix~~ | Solved by patch [30](#p30) |  |
| <a id="w195"></a>~~W195~~ | ~~contact-file-name~~ | ~~Long job names are cut in the name of the `.cel` file~~ | Solved by patch [07](#p07) | [#54](https://github.com/Dhondtguido/CalculiX/issues/54) |
| <a id="w216"></a>~~W216~~ | ~~beam-support-reaction~~ | ~~Support reaction of clamped B31 and B32 beams~~ | Right with the patches that are already available here |  |
| <a id="w217"></a>~~W217~~ | ~~with-strain-shells~~ | ~~A shell that is added again with `ADD=WITH STRAIN` is not connected at a joint~~ | Solved by [W122](#w122) |  |
| <a id="w218"></a>~~W218~~ | ~~error-estimator-duplicate~~ | ~~Error estimator at wedge elements~~ | The same subject as [W19](#w19) |  |
| <a id="w230"></a>~~W230~~ | ~~extrapolation-constants~~ | ~~Constants of the extrapolation to the nodes~~ | The same subject as [W17](#w17) |  |

## How to apply the patches

In the CalculiX source folder (the one with `src` and `test`):

    git apply --check path/to/01-friction-stick-slope/v2.24.patch
    git apply path/to/01-friction-stick-slope/v2.24.patch

[Download all patches as a zip file](https://github.com/EastElectricSRL/CalculiX/archive/refs/heads/patches.zip), or one patch from its line above. Use `v2.24.patch` for 2.24 (commit [`57a4e71`](https://github.com/Dhondtguido/CalculiX/commit/57a4e71)) or `master-ca981bc.patch` for master of 18 December 2026 (commit [`ca981bc`](https://github.com/Dhondtguido/CalculiX/commit/ca981bc)). Then compile as usual. "Needs" in the tables names the patches which must be applied before. "Needed by" is the other direction: the patches which do not work without this one. "Useful with" names patches which run without it, but give a better result with it in some models. All available patches together: apply them in the order of their numbers.

## Credits

Many of these problems were found, and often solved first, by others, above all by sandervdbroek in the [CalculiX issue tracker](https://github.com/Dhondtguido/CalculiX/issues). Each page says who found the cause and who proposed the fix.
