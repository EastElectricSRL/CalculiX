# CalculiX elements and material models, with pictures

**Version 1.2, 2 January 2027, 14:41 (UTC+2).** The [patch manual](MANUAL.md) and the [guide with pictures](ELEMENTS-AND-MATERIALS.md) always have the same version. What changed: [What is new](#what-is-new).

To read or print it in one piece: [this guide as PDF](ELEMENTS-AND-MATERIALS.pdf).

What each element and each material model does, when to use it and when not, and what to watch for. The corrections are in the [patch manual](MANUAL.md).

[CalculiX](https://www.calculix.de) is the work of Guido Dhondt and Klaus Wittig, who give it to everybody for free. Thank you.

The pictures are my own. Nodes and integration points are placed with the shape functions and the Gauss points read from the source code. The theory is explained in my own words, after the [CalculiX manual](https://www.dhondt.de) and the code.

**How to read it**

| sign | meaning |
|---|---|
| blue dot | node |
| red cross | integration point: the stress is calculated here |
| green | directions, axes, hinges |
| ✅ | good in my models |
| ℹ️ | good; there is a note for some uses |
| 🔧 | read the note before you use it; a correction is there or in preparation, or another element is the better choice |

"In the official version" is about CalculiX without the patches, up to master of 18 December 2026 (`ca981bc`). Most values are measured with 2.22 on small models of my own, many also with 2.24 and master. A patch number leads to its line in the manual. A number with W is a patch that is **not yet available**. A W number only reserves a name: it is possible that no good solution is found. Then the line will say so. Some of these corrections already exist as pull requests by other people. They have a W number here for now, only because they have not yet gone through my own checks. This says nothing about their quality.

There is no warranty. Check the results for your own models. The licence is GPL version 2, as for CalculiX. Texts and pictures were made with the help of AI (Claude).

## Contents

- [What is new](#what-is-new)
- [The common idea](#the-common-idea)
- [What "becomes" means](#what-becomes-means)
- [Solid elements](#solid-elements)
- [Shells](#shells)
- [Membranes](#membranes)
- [Plane and axisymmetric elements](#plane-and-axisymmetric-elements)
- [Beams](#beams)
- [Trusses](#trusses)
- [Springs, dashpots, masses and connections](#springs-dashpots-masses-and-connections)
- [User elements with own rotations](#user-elements-with-own-rotations)
- [New elements](#new-elements)
- [Material models](#material-models)
- [New material models](#new-material-models)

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

- Authors added in the manual: oursland and gebab88 at [W55](MANUAL.md#w55), mishal0488, 3rav and fgr at the new elements. No patch has changed.

### Version 1.0, 31 December 2026, 13:29 (UTC+2)

- First version of the manual and of the guide.
- New patch: [54](MANUAL.md#p54), slope of nonlinear SPRING1 and SPRING2 (pull request 357 by JayMirzaei). Patch [02](MANUAL.md#p02) needs it; before, its page pointed to the pull request.
- Available: 52 patches, 01 to 50, 53 and 54. In preparation: the numbers W01 to W203; 83 of them are only planned.

## The common idea

<b>1. Motion.</b> The program only finds the displacements of the nodes. Between the nodes the displacement is interpolated: <i>u = Σ N<sub>i</sub> u<sub>i</sub></i>. The shape function <i>N<sub>i</sub></i> is 1 at its own node and 0 at all others. With 2 nodes on an edge the variation is linear, with 3 nodes it is a parabola.

<b>2. Strain and stress.</b> Strain is the slope of the displacement: <i>ε = B u</i>. Stress comes from the material: <i>σ = D ε</i>.

<b>3. Stiffness.</b> <i>K = ∫ B<sup>T</sup> D B dV</i>. The integral is a weighted sum over a few points, the integration points. Then <i>K u = F</i> is solved.

Almost all limits of elements, in every program, come from two places: <b>the motion is too simple</b> (the element is too stiff) or <b>there are too few points</b> (the element can deform without resistance).

<table>
<tr>
<td align="center" width="25%"><b>Real bending</b><br><img src="images/th-real-bending.svg" width="190" alt="Real bending"><br>The edges curve and the sections stay perpendicular to them.</td>
<td align="center" width="25%"><b>The same with C3D8</b><br><img src="images/th-the-same-with-c3d8.svg" width="190" alt="The same with C3D8"><br>The edges stay straight. A shear appears that does not exist: <b>shear locking</b>, too stiff.</td>
<td align="center" width="25%"><b>False modes</b><br><img src="images/th-false-modes.svg" width="190" alt="False modes"><br>The point in the centre feels no strain although the shape changed: <b>hourglassing</b>, too soft.</td>
<td align="center" width="25%"><b>Bubble function</b><br><img src="images/th-bubble-function.svg" width="190" alt="Bubble function"><br>Zero at the nodes, not zero between them. It lets C3D8I curve.</td>
</tr>
</table>

The third problem is <b>volumetric locking</b>. Rubber, and metal that yields, hardly change their volume. If constant volume is required at every integration point, the element has too many conditions and becomes rigid.

## What "becomes" means

Many cards say, for example, <b>T3D3 becomes C3D20</b>. You draw a line with 3 nodes, but the program does not calculate a line. It builds a solid around it, solves the solid and brings the results back to your nodes. For T3D3:

1. <b>You give</b> a line with 3 nodes and the area <i>A</i> of the section.
2. <b>The program builds</b> a bar with a square section, side <i>√A</i>, around the line: one C3D20 with 20 nodes.
3. <b>It ties the solid to your nodes</b> with equations. For a truss the mean displacement of the 4 corners at an end equals the displacement of your node. That is the hinge: the end can turn.
4. <b>It solves</b> the solid, with the same routines as for any other solid.
5. <b>It gives back</b> the displacements at your nodes. In the <code>.frd</code> file you see the solid; with <code>OUTPUT=2D</code> you see your line.

Plane elements, shells, membranes and beams work in the same way. Only the shape that is built and the equations differ.

<b>Why it is done.</b> One set of routines for materials, large deformation, contact and heat serves all elements. <b>What it costs.</b> There are more unknowns: T3D3 has 9, C3D20 has 60. The solid brings its own limits along. And many notes in this guide are not about the solid but about the equations that tie it to your nodes. Springs, masses and the user elements U1, US3 and US45 are not expanded.

## Solid elements

Each node has 3 displacements and no rotation. The strain has all 6 components, so nothing is assumed about the shape or the stress.

### C3D8

<table><tr><td width="280" align="center">
<img src="images/c3d8.svg" width="260" alt="C3D8">
</td><td>
<b>Motion.</b> linear along each edge; inside also the products <i>ξη, ηζ, ζξ, ξηζ</i>. 24 unknowns.<br><br><b>Integration.</b> 2×2×2 = 8 points, full. No false mode.<br><br><b>What follows.</b> the edges stay straight, so it is too stiff in bending. It locks with incompressible or plastic material. Good in tension and compression.<br><br>✅ <b>In the official version.</b> good, with the limits that the manual gives.<br><br><b>Patches.</b> for rubber and plasticity see the new element C3D8B below.
</td></tr></table>

### C3D8R

<table><tr><td width="280" align="center">
<img src="images/c3d8r.svg" width="260" alt="C3D8R">
</td><td>
<b>Motion.</b> as C3D8, but the strain is the mean over the whole volume (Flanagan and Belytschko).<br><br><b>Integration.</b> 1 point in the centre. 12 false modes remain; a small artificial stiffness holds them.<br><br><b>What follows.</b> no locking, but in bending the centre point sees no strain. With a single layer over the thickness the bending resistance comes only from the artificial stiffness.<br><br>ℹ️ <b>In the official version.</b> good with <code>*ELASTIC</code>. The artificial stiffness is too large with plasticity (<a href="https://github.com/Dhondtguido/CalculiX/issues/282">#282</a>) and rubber (<a href="https://github.com/Dhondtguido/CalculiX/issues/376">#376</a>).<br><br><b>Patches.</b> start of <code>*DYNAMIC</code>: <a href="MANUAL.md#p18">patch 18</a> and <a href="MANUAL.md#p48">patch 48</a>. Artificial stiffness: <a href="MANUAL.md#w15">W15</a>, not yet available.
</td></tr></table>

### C3D8I

<table><tr><td width="280" align="center">
<img src="images/c3d8i.svg" width="260" alt="C3D8I">
</td><td>
<b>Motion.</b> C3D8 plus three bubble functions: <i>1−ξ², 1−η², 1−ζ²</i>. They add 9 unknowns, kept in 3 hidden nodes in the centre (green circle).<br><br><b>Integration.</b> 2×2×2, as C3D8.<br><br><b>What follows.</b> the edges can curve, so shear locking disappears and volumetric locking becomes much smaller. Neighbours no longer fit exactly along an edge, but this error goes away when the mesh is refined. Weak in torsion.<br><br>✅ <b>In the official version.</b> good. A temperature gradient inside an element is ignored: free plate with a linear gradient, one layer of elements: no bending at all; two layers: 75 % of it; four: 94 % (<a href="https://github.com/Dhondtguido/CalculiX/issues/250">#250</a>). C3D20R is exact.<br><br><b>Patches.</b> <a href="MANUAL.md#w253">W253</a>, not yet available.
</td></tr></table>

### C3D20

<table><tr><td width="280" align="center">
<img src="images/c3d20.svg" width="260" alt="C3D20">
</td><td>
<b>Motion.</b> parabolic along each edge. 60 unknowns.<br><br><b>Integration.</b> 3×3×3 = 27 points. No false mode.<br><br><b>What follows.</b> describes simple bending exactly and can have curved edges. The points are near the surface, so stress peaks are caught well. Less good for plasticity and for very thin parts.<br><br>✅ <b>In the official version.</b> good.<br><br><b>Patches.</b> No patch needed.
</td></tr></table>

### C3D20R

<table><tr><td width="280" align="center">
<img src="images/c3d20r.svg" width="260" alt="C3D20R">
</td><td>
<b>Motion.</b> as C3D20.<br><br><b>Integration.</b> 2×2×2 = 8 points. A single element has 6 false modes, which normally do not pass to the neighbours.<br><br><b>What follows.</b> the 8 points are the places where the stress is most accurate. No locking in bending or at constant volume. The points are farther from the surface, so a stress peak needs a fine mesh.<br><br>✅ <b>In the official version.</b> good. The element recommended by the manual.<br><br><b>Patches.</b> No patch needed.
</td></tr></table>

### C3D4

<table><tr><td width="280" align="center">
<img src="images/c3d4.svg" width="260" alt="C3D4">
</td><td>
<b>Motion.</b> linear. 12 unknowns.<br><br><b>Integration.</b> 1 point. That is enough, the strain is constant in the element.<br><br><b>What follows.</b> a constant strain cannot describe bending: too stiff, needs very many elements.<br><br>✅ <b>In the official version.</b> as the manual says: use C3D10 instead.<br><br><b>Patches.</b> No patch needed.
</td></tr></table>

### C3D10 and C3D10T

<table><tr><td width="280" align="center">
<img src="images/c3d10-and-c3d10t.svg" width="260" alt="C3D10 and C3D10T">
</td><td>
<b>Motion.</b> parabolic; the strain varies linearly. 30 unknowns.<br><br><b>Integration.</b> 4 points. No false mode.<br><br><b>What follows.</b> good for almost everything and easy to mesh automatically. <b>C3D10T</b> is the same element but takes the initial temperature as linear. Otherwise the expansion would be parabolic and the strain linear, and the stress would show a checkerboard.<br><br>✅ <b>In the official version.</b> good.<br><br><b>Patches.</b> No patch needed.
</td></tr></table>

### C3D6

<table><tr><td width="280" align="center">
<img src="images/c3d6.svg" width="260" alt="C3D6">
</td><td>
<b>Motion.</b> linear in the triangle and over the height. 18 unknowns.<br><br><b>Integration.</b> 2 points, one above the other. A single element has 1 false mode (computed from the matrix B).<br><br><b>What follows.</b> constant strain in the plane of the triangle, so too stiff. Used to fill gaps between bricks.<br><br>ℹ️ <b>In the official version.</b> good at the integration points; the stresses written at the nodes are not (<a href="https://github.com/Dhondtguido/CalculiX/issues/319">#319</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#w17">W17</a>, not yet available.
</td></tr></table>

### C3D15

<table><tr><td width="280" align="center">
<img src="images/c3d15.svg" width="260" alt="C3D15">
</td><td>
<b>Motion.</b> parabolic. 45 unknowns.<br><br><b>Integration.</b> 9 points: 3 in the triangle × 3 over the height. No false mode.<br><br><b>What follows.</b> good for general use, mostly beside C3D20.<br><br>✅ <b>In the official version.</b> good.<br><br><b>Patches.</b> No patch needed.
</td></tr></table>

### F3D4, F3D6 and F3D8

<table><tr><td width="280" align="center">
<img src="images/f3d4-f3d6-and-f3d8.svg" width="260" alt="F3D4, F3D6 and F3D8">
</td><td>
<b>Unknowns.</b> velocity, pressure and temperature of the fluid, not displacements. The nodes are as in C3D4, C3D6 and C3D8.<br><br><b>Method.</b> the flow equations are solved in separate steps (the CBS method): first the velocity without pressure, then the pressure, then the corrected velocity.<br><br>ℹ️ <b>In the official version.</b> good with one thread in the two flows that I checked. With several threads every run gave other values.<br><br><b>Patches.</b> <a href="MANUAL.md#p28">patch 28</a>. Residual of one velocity component: <a href="MANUAL.md#w106">W106</a>, not yet available.
</td></tr></table>

## Shells

<b>How shells are represented in CalculiX.</b> A shell is calculated as a solid. Each node is doubled or tripled along the normal, at the distance <i>t/2</i>, and the shell becomes one layer of solid elements. In each picture the upper drawing is what you write, the lower one what is calculated. A rotation is not an unknown: it follows from the difference between the top and the bottom displacement. Where different normals or thicknesses meet in a node, its nodes are tied like a rigid body, a knot.

<b>For all shells.</b> Moments and rotations in several steps: <a href="MANUAL.md#p14">patch 14</a>. Two held rotations on an inclined shell also block the third one: <a href="MANUAL.md#p15">patch 15</a>. Initial velocity: <a href="MANUAL.md#p19">patch 19</a>. <code>*RIGID BODY</code> in explicit dynamics: <a href="MANUAL.md#p20">patch 20</a>. Dynamics after a static step: <a href="MANUAL.md#p30">patch 30</a>. Very thin shells: <a href="MANUAL.md#p52">patch 52</a>, not yet available. One common routine for all rotations: <a href="MANUAL.md#w11">W11</a>, not yet available.

### S3

<table><tr><td width="280" align="center">
<img src="images/s3.svg" width="260" alt="S3">
</td><td>
<b>Becomes.</b> C3D6 with 2 points.<br><br><b>Motion.</b> linear in the plane and over the thickness.<br><br><b>What follows.</b> in bending the stretched face becomes thinner and the compressed one thicker. A linear motion over the thickness cannot describe this. The deflection tends to <i>(1−2ν)/(1−ν)²</i> of the right one: 0.82 for ν = 0.3 and 0.33 for ν = 0.45, however fine the mesh is.<br><br>🔧 <b>In the official version.</b> too stiff in bending.<br><br><b>Patches.</b> <a href="MANUAL.md#w01">W01</a>, not yet available: one internal unknown per element lets the thickness strain vary linearly, as in S4.
</td></tr></table>

### S4

<table><tr><td width="280" align="center">
<img src="images/s4.svg" width="260" alt="S4">
</td><td>
<b>Becomes.</b> C3D8I with 8 points.<br><br><b>Motion.</b> linear, plus the bubble functions. The one over the thickness repairs exactly what S3 lacks.<br><br><b>What follows.</b> good in bending.<br><br>ℹ️ <b>In the official version.</b> good. A temperature gradient over the thickness is ignored, because the mean temperature is used (<a href="https://github.com/Dhondtguido/CalculiX/issues/250">#250</a>).<br><br><b>Patches.</b> <a href="https://github.com/Dhondtguido/CalculiX/pull/269">PR 269</a> by sandervdbroek, <a href="MANUAL.md#w08">W08</a>, not yet available.
</td></tr></table>

### S4R

<table><tr><td width="280" align="center">
<img src="images/s4r.svg" width="260" alt="S4R">
</td><td>
<b>Becomes.</b> C3D8R with 1 point.<br><br><b>Motion.</b> linear.<br><br><b>What follows.</b> the only point lies in the middle plane, where bending gives no strain. The shell resists bending only through the artificial stiffness.<br><br>🔧 <b>In the official version.</b> the deflection in bending is incorrect: depending on the mesh and the version it was from 5 times too small to 32 times too large in my models. Use S4 or S8R there.<br><br><b>Patches.</b> start of <code>*DYNAMIC</code>: <a href="MANUAL.md#p18">patch 18</a> and <a href="MANUAL.md#p48">patch 48</a>. The bending comes from the formulation and stays as it is; a warning or a better variant: <a href="MANUAL.md#w123">W123</a>, not yet available.
</td></tr></table>

### S6

<table><tr><td width="280" align="center">
<img src="images/s6.svg" width="260" alt="S6">
</td><td>
<b>Becomes.</b> C3D15 with 9 points: 3 in the triangle × 3 over the thickness.<br><br><b>Motion.</b> parabolic in the plane. Over the thickness parabolic at the corners, which have 3 nodes, and linear at the middle of the edges.<br><br><b>What follows.</b> describes bending correctly, also the thinner and the thicker face.<br><br>ℹ️ <b>In the official version.</b> good in static steps (0.99 to 1.00 of the theory). In explicit dynamics a force at a corner node does not act as it should.<br><br><b>Patches.</b> <a href="MANUAL.md#p24">patch 24</a>.
</td></tr></table>

### S8

<table><tr><td width="280" align="center">
<img src="images/s8.svg" width="260" alt="S8">
</td><td>
<b>Becomes.</b> C3D20 with 27 points.<br><br><b>Motion.</b> as S6, on a quadrilateral.<br><br><b>What follows.</b> good in general. Too stiff for very thin shells; S8R is better there.<br><br>ℹ️ <b>In the official version.</b> as S6.<br><br><b>Patches.</b> <a href="MANUAL.md#p24">patch 24</a>.
</td></tr></table>

### S8R

<table><tr><td width="280" align="center">
<img src="images/s8r.svg" width="260" alt="S8R">
</td><td>
<b>Becomes.</b> C3D20R with 8 points. Composite shells have 2 points over the thickness of each layer.<br><br><b>Motion.</b> as S8.<br><br><b>What follows.</b> does not lock when the shell is thin. Single forces can start false modes: zigzag displacements with good stresses.<br><br>ℹ️ <b>In the official version.</b> good in static steps (0.99 to 1.00). Explicit dynamics as S8. Problems with composite shells (<a href="https://github.com/Dhondtguido/CalculiX/issues/341">#341</a>) and contact at edges (<a href="https://github.com/Dhondtguido/CalculiX/issues/392">#392</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#p24">patch 24</a>. Composite shells: <a href="MANUAL.md#w02">W02</a>, not yet available. Contact at edges: <a href="MANUAL.md#w42">W42</a>, not yet available.
</td></tr></table>

## Membranes

Membranes are the shells above, but with a <b>hinge</b> at the corner nodes (green circles): the mean of the top and the bottom displacement is tied to your node, <i>u<sub>top</sub> + u<sub>bottom</sub> = 2u</i>. The rotation stays free, so the element carries only tension and shear in its plane, no bending. For foils and stretched fabric.

<table>
<tr>
<td align="center" width="33%"><b>M3D3</b><br><img src="images/m3d3.svg" width="190" alt="M3D3"><br>Becomes C3D6, 2 points. ✅ Good in static steps.</td>
<td align="center" width="33%"><b>M3D4</b><br><img src="images/m3d4.svg" width="190" alt="M3D4"><br>Becomes C3D8, 8 points (not C3D8I as S4). ℹ️ Good in static steps; for explicit dynamics see <a href="https://github.com/Dhondtguido/CalculiX/issues/367">#367</a>.</td>
<td align="center" width="33%"><b>M3D4R</b><br><img src="images/m3d4r.svg" width="190" alt="M3D4R"><br>Becomes C3D8R, 1 point. ℹ️ As M3D4.</td>
</tr>
<tr>
<td align="center" width="33%"><b>M3D6</b><br><img src="images/m3d6.svg" width="190" alt="M3D6"><br>Becomes C3D15, 9 points. 🔧 The stresses in simple tension are not uniform (<a href="https://github.com/Dhondtguido/CalculiX/issues/215">#215</a>).</td>
<td align="center" width="33%"><b>M3D8</b><br><img src="images/m3d8.svg" width="190" alt="M3D8"><br>Becomes C3D20, 27 points. 🔧 As M3D6.</td>
<td align="center" width="33%"><b>M3D8R</b><br><img src="images/m3d8r.svg" width="190" alt="M3D8R"><br>Becomes C3D20R, 8 points. 🔧 As M3D6.</td>
</tr>
</table>

<b>What happens in M3D6, M3D8 and M3D8R.</b> A corner has three nodes over the thickness. The hinge ties only the top and the bottom one; the node in the middle (ringed) stays free and moves alone. A uniform tension is then no longer uniform. M3D8R also has a false mode.

<b>Patches.</b> Explicit dynamics of M3D4 and M3D4R: <a href="MANUAL.md#p20">patch 20</a>. Middle nodes: <a href="MANUAL.md#w10">W10</a>, not yet available (cause and idea: sandervdbroek). Load label P on M3D3 and M3D4: <a href="MANUAL.md#w07">W07</a>, not yet available.

## Plane and axisymmetric elements

You draw only the section, in the x-y plane. The program gives it a thickness and calculates it as a solid element. The three families have the same nodes; only the condition in the third direction differs.

### CPS: plane stress

<table><tr><td width="280" align="center">
<img src="images/cps.svg" width="260" alt="CPS: plane stress">
</td><td>
<b>Assumption.</b> the part is thin and loaded in its plane, so <i>σ<sub>z</sub> = 0</i>. The thickness can change freely.<br><br><b>How.</b> the middle plane does not move along z, and the faces have the same in-plane motion as the middle. Along z they are free, so the stress there is almost zero.<br><br><b>Where.</b> sheets, lugs, flat springs.<br><br>ℹ️ <b>In the official version.</b> good in static and thermal steps. <code>*TIE</code> on their edge does not tie (<a href="https://github.com/Dhondtguido/CalculiX/issues/174">#174</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#p10">patch 10</a> (idea: sandervdbroek).
</td></tr></table>

### CPE: plane strain

<table><tr><td width="280" align="center">
<img src="images/cpe.svg" width="260" alt="CPE: plane strain">
</td><td>
<b>Assumption.</b> a slice of a very long body, so <i>ε<sub>z</sub> = 0</i>. There is a stress along z: <i>σ<sub>z</sub> = ν(σ<sub>x</sub>+σ<sub>y</sub>)</i> in the elastic range.<br><br><b>How.</b> no node moves along z.<br><br><b>Where.</b> dams, long profiles, pipes.<br><br>ℹ️ <b>In the official version.</b> as CPS.<br><br><b>Patches.</b> <a href="MANUAL.md#p10">patch 10</a>.
</td></tr></table>

### CAX: axisymmetric

<table><tr><td width="280" align="center">
<img src="images/cax.svg" width="260" alt="CAX: axisymmetric">
</td><td>
<b>Assumption.</b> shape and load are the same all around. x is the radius, y the axis. A radial displacement stretches the ring: <i>ε<sub>θ</sub> = u<sub>r</sub>/r</i>.<br><br><b>How.</b> the section is turned by ±1°, so a sector of 2° is calculated. Forces are given for the full circumference.<br><br><b>Where.</b> flanges, bushings, pressure vessels.<br><br>ℹ️ <b>In the official version.</b> good in static and thermal steps. The radial reaction contains a part of the hoop force (<a href="https://github.com/Dhondtguido/CalculiX/issues/229">#229</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#w16">W16</a>, not yet available, from <a href="https://github.com/Dhondtguido/CalculiX/pull/255">PR 255</a> by sandervdbroek. <code>*TIE</code>: <a href="MANUAL.md#p10">patch 10</a>.
</td></tr></table>
<table>
<tr>
<td align="center" width="16%"><b>CPS3</b><br><img src="images/cps3.svg" width="125" alt="CPS3"><br>C3D6, 2 points: constant strain in the plane, too stiff.</td>
<td align="center" width="16%"><b>CPS4</b><br><img src="images/cps4.svg" width="125" alt="CPS4"><br>C3D8, 4 points: straight edges, too stiff in bending.</td>
<td align="center" width="16%"><b>CPS4R</b><br><img src="images/cps4r.svg" width="125" alt="CPS4R"><br>C3D8R, 1 point: no locking, but too soft in bending.</td>
<td align="center" width="16%"><b>CPS6</b><br><img src="images/cps6.svg" width="125" alt="CPS6"><br>C3D15, 9 points: parabolic, good.</td>
<td align="center" width="16%"><b>CPS8</b><br><img src="images/cps8.svg" width="125" alt="CPS8"><br>C3D20, 27 points: parabolic, very good in the elastic range.</td>
<td align="center" width="16%"><b>CPS8R</b><br><img src="images/cps8r.svg" width="125" alt="CPS8R"><br>C3D20R, 4 points: parabolic, recommended by the manual.</td>
</tr>
</table>

<table>
<tr>
<td align="center" width="16%"><b>CPE3</b><br><img src="images/cpe3.svg" width="125" alt="CPE3"><br>C3D6, 2 points: constant strain in the plane, too stiff.</td>
<td align="center" width="16%"><b>CPE4</b><br><img src="images/cpe4.svg" width="125" alt="CPE4"><br>C3D8, 4 points: straight edges, too stiff in bending.</td>
<td align="center" width="16%"><b>CPE4R</b><br><img src="images/cpe4r.svg" width="125" alt="CPE4R"><br>C3D8R, 1 point: no locking, but too soft in bending.</td>
<td align="center" width="16%"><b>CPE6</b><br><img src="images/cpe6.svg" width="125" alt="CPE6"><br>C3D15, 9 points: parabolic, good.</td>
<td align="center" width="16%"><b>CPE8</b><br><img src="images/cpe8.svg" width="125" alt="CPE8"><br>C3D20, 27 points: parabolic, very good in the elastic range.</td>
<td align="center" width="16%"><b>CPE8R</b><br><img src="images/cpe8r.svg" width="125" alt="CPE8R"><br>C3D20R, 4 points: parabolic, recommended by the manual.</td>
</tr>
</table>

<table>
<tr>
<td align="center" width="16%"><b>CAX3</b><br><img src="images/cax3.svg" width="125" alt="CAX3"><br>C3D6, 2 points: constant strain in the plane, too stiff.</td>
<td align="center" width="16%"><b>CAX4</b><br><img src="images/cax4.svg" width="125" alt="CAX4"><br>C3D8, 4 points: straight edges, too stiff in bending.</td>
<td align="center" width="16%"><b>CAX4R</b><br><img src="images/cax4r.svg" width="125" alt="CAX4R"><br>C3D8R, 1 point: no locking, but too soft in bending.</td>
<td align="center" width="16%"><b>CAX6</b><br><img src="images/cax6.svg" width="125" alt="CAX6"><br>C3D15, 9 points: parabolic, good.</td>
<td align="center" width="16%"><b>CAX8</b><br><img src="images/cax8.svg" width="125" alt="CAX8"><br>C3D20, 27 points: parabolic, very good in the elastic range.</td>
<td align="center" width="16%"><b>CAX8R</b><br><img src="images/cax8r.svg" width="125" alt="CAX8R"><br>C3D20R, 4 points: parabolic, recommended by the manual.</td>
</tr>
</table>

Blue: your nodes. Grey: nodes made by the program. For CAX the angle is drawn larger than the real 2°. Where there are 4 points, only half of the thickness is integrated and the other half is added by symmetry.

🔧 <b>CPS4, CPE4, CAX4, CPS8R, CPE8R and CAX8R:</b> this second half is missing in two cases. In implicit dynamics they have half of the mass (<a href="https://github.com/Dhondtguido/CalculiX/issues/306">#306</a>), and in buckling the factor is twice too large. ℹ️ <b>CPS4R, CPE4R and CAX4R:</b> <code>*DYNAMIC</code> starts with values that are not set (<a href="https://github.com/Dhondtguido/CalculiX/issues/358">#358</a>).

<b>Patches.</b> Mass: <a href="MANUAL.md#p22">patch 22</a>. Start of <code>*DYNAMIC</code>: <a href="MANUAL.md#p18">patch 18</a> (causes and fixes: sandervdbroek). Rotations and moments: <a href="MANUAL.md#p37">patch 37</a> (oursland). Buckling: <a href="MANUAL.md#w14">W14</a>, not yet available.

## Beams

You draw only the axis. At each node three directions are built: <i>t</i> along the beam, <i>n₁</i> and <i>n₂</i> in the section. With them a whole solid element with the real section is made. The displacement of your node is the mean of the nodes of the section, and its rotation is the mean rotation of the section.

<b>For all beams.</b> Section turned against the global axes: bending by a moment or a rotation (<a href="https://github.com/Dhondtguido/CalculiX/issues/124">#124</a>), <a href="MANUAL.md#p16">patch 16</a>. Moments and rotations in several steps: <a href="MANUAL.md#p14">patch 14</a> and <a href="MANUAL.md#p30">patch 30</a>. Section forces after the first linear step: <a href="MANUAL.md#w09">W09</a>, not yet available.

### B31 and B21

<table><tr><td width="280" align="center">
<img src="images/b31-and-b21.svg" width="260" alt="B31 and B21">
</td><td>
<b>Becomes.</b> C3D8I with 8 points. B21 is treated exactly as B31.<br><br><b>Motion.</b> linear along the beam, plus the bubble functions, which let it curve.<br><br><b>What follows.</b> good in bending, weak in torsion. Only rectangular sections: with a round section the program stops and asks for B32.<br><br>ℹ️ <b>In the official version.</b> good in bending. A temperature gradient is ignored (<a href="https://github.com/Dhondtguido/CalculiX/issues/250">#250</a>).<br><br><b>Patches.</b> <a href="https://github.com/Dhondtguido/CalculiX/pull/269">PR 269</a> by sandervdbroek, <a href="MANUAL.md#w08">W08</a>, not yet available.
</td></tr></table>

### B31R

<table><tr><td width="280" align="center">
<img src="images/b31r.svg" width="260" alt="B31R">
</td><td>
<b>Becomes.</b> C3D8R with 1 point.<br><br><b>What follows.</b> the point lies on the axis, where bending gives no strain. Only good in tension and compression.<br><br>🔧 <b>In the official version.</b> as the manual says: not for bending (7 to 8 times too soft in my models).<br><br><b>Patches.</b> none. Use B31 or B32R.
</td></tr></table>

### B32

<table><tr><td width="280" align="center">
<img src="images/b32.svg" width="260" alt="B32">
</td><td>
<b>Becomes.</b> C3D20 with 27 points.<br><br><b>Motion.</b> parabolic along the beam and in the section.<br><br><b>What follows.</b> catches bending and shear. In torsion a rectangular section warps out of its plane; one element over the section describes this only in part.<br><br>ℹ️ <b>In the official version.</b> good in bending. Torsion 0.85 of the right value for a rectangle (<a href="https://github.com/Dhondtguido/CalculiX/issues/239">#239</a>). The temperature enters only through the corners (<a href="https://github.com/Dhondtguido/CalculiX/issues/107">#107</a>). Too soft at the node with an axial force: below 1 % for slender elements, 6 to 27 % for a short beam.<br><br><b>Patches.</b> temperature and axial force: <a href="MANUAL.md#w10">W10</a>, not yet available. Torsion needs a new beam, see below.
</td></tr></table>

### B32R

<table><tr><td width="280" align="center">
<img src="images/b32r.svg" width="260" alt="B32R">
</td><td>
<b>Becomes.</b> C3D20R with other points: 2 along the beam × 25 in the section = 50. They hold the false modes.<br><br><b>Other sections.</b> a pipe has 16 points, a box 32. The nodes stay those of a rectangle; only the points move to where the material is.<br><br><b>What follows.</b> the recommended beam element, above all for slender beams.<br><br>ℹ️ <b>In the official version.</b> as B32. Torsion of a square box: 0.76 (<a href="https://github.com/Dhondtguido/CalculiX/issues/239">#239</a>).<br><br><b>Patches.</b> as B32.
</td></tr></table>

### B32 and B32R, round section (CIRC)

<table><tr><td width="280" align="center">
<img src="images/b32-circ.svg" width="260" alt="B32 and B32R, round section (CIRC)">
</td><td>
<b>Shape.</b> the corner nodes and the middle nodes all lie on the circle. The edges are parabolas very near to it.<br><br><b>Integration.</b> 27 points for B32. For B32R the code uses the 50 points also for the round section, although the manual says otherwise.<br><br>🔧 <b>In the official version.</b> affected when a rotation is held or prescribed: the deflection can be 12 % of the right one, and the buckling load 8.4 times too large.<br><br><b>Patches.</b> <a href="MANUAL.md#p53">patch 53</a>: the middle nodes are tied with the factor √2 of the circle.
</td></tr></table>

## Trusses

Trusses are the beams above with a <b>hinge</b> at the ends: the 4 corners of the section are tied to the node through their mean, <i>u<sub>1</sub>+u<sub>2</sub>+u<sub>3</sub>+u<sub>4</sub> = 4u</i>, and the rotation about the axis is set to zero. Only the axial force remains: <i>F = EA·ΔL/L</i>.

### T3D2 and T2D2

<table><tr><td width="280" align="center">
<img src="images/t3d2-and-t2d2.svg" width="260" alt="T3D2 and T2D2">
</td><td>
<b>Becomes.</b> C3D8I with hinges. T2D2 is treated exactly as T3D2.<br><br><b>What follows.</b> uniform stress, exact for forces at the nodes.<br><br>ℹ️ <b>In the official version.</b> good in tension. <code>*HEAT TRANSFER</code> stops. False force when it turns with NLGEOM (<a href="https://github.com/Dhondtguido/CalculiX/issues/340">#340</a>). Buckling after NLGEOM is affected.<br><br><b>Patches.</b> <a href="MANUAL.md#p11">patch 11</a> and <a href="MANUAL.md#p12">patch 12</a>.
</td></tr></table>

### T3D3

<table><tr><td width="280" align="center">
<img src="images/t3d3.svg" width="260" alt="T3D3">
</td><td>
<b>Becomes.</b> C3D20 with hinges at both ends.<br><br><b>What follows.</b> can be curved and can have a varying axial force.<br><br>🔧 <b>In the official version.</b> in heat conduction the end temperature was 17.7 % too high, and in tension the element is too soft (4 to 80 %), because force and temperature enter only through the corners.<br><br><b>Patches.</b> <a href="MANUAL.md#p11">patch 11</a> and <a href="MANUAL.md#p12">patch 12</a>. Corners: <a href="MANUAL.md#w10">W10</a>, not yet available.
</td></tr></table>

## Springs, dashpots, masses and connections

They have no volume and no integration points: they are direct relations between force and motion of the nodes.

### SPRING1

<table><tr><td width="280" align="center">
<img src="images/spring1.svg" width="260" alt="SPRING1">
</td><td>
<b>Law.</b> <i>F = K (u·n) n</i>. Ties one node to the ground, in a fixed direction <i>n</i>.<br><br><b>Nonlinear.</b> the force-elongation curve is given by points, with straight lines between them.<br><br>ℹ️ <b>In the official version.</b> good in linear static steps. A nonlinear spring without NLGEOM uses only its first slope (<a href="https://github.com/Dhondtguido/CalculiX/issues/335">#335</a>). In buckling its stiffness counts twice.<br><br><b>Patches.</b> nonlinear spring in <code>*STATIC</code> without NLGEOM: <a href="MANUAL.md#p02">patch 02</a>. Slope of SPRING1 and SPRING2: <a href="MANUAL.md#p54">patch 54</a> (JayMirzaei). Buckling: <a href="MANUAL.md#w27">W27</a>, not yet available. Energy: <a href="MANUAL.md#w20">W20</a>, not yet available. Force from a moved node: <a href="MANUAL.md#w25">W25</a>, not yet available.
</td></tr></table>

### SPRING2

<table><tr><td width="280" align="center">
<img src="images/spring2.svg" width="260" alt="SPRING2">
</td><td>
<b>Law.</b> <i>F₁ = K [(u₁·n₁) − (u₂·n₂)] n₁</i>; at node 2 the opposite force acts along <i>n₂</i>. Ties two nodes in fixed directions; where the nodes are does not matter.<br><br>ℹ️ <b>In the official version.</b> as SPRING1. On a rotation it has no effect and gives no message (<a href="https://github.com/Dhondtguido/CalculiX/issues/342">#342</a>).<br><br><b>Patches.</b> as SPRING1. Rotation: <a href="MANUAL.md#w26">W26</a>, not yet available. For a real rotational spring see UBUSH below.
</td></tr></table>

### SPRINGA

<table><tr><td width="280" align="center">
<img src="images/springa.svg" width="260" alt="SPRINGA">
</td><td>
<b>Law.</b> <i>F = k (L − L₀) n</i>, where <i>n</i> goes from node 1 to node 2. The direction is the line between the nodes.<br><br><b>With NLGEOM.</b> <i>n</i> turns with the nodes. A compressed spring that is not held sideways can turn over by 180°.<br><br>ℹ️ <b>In the official version.</b> as SPRING1.<br><br><b>Patches.</b> nonlinear spring in <code>*STATIC</code> without NLGEOM: <a href="MANUAL.md#p02">patch 02</a>. Slope of SPRING1 and SPRING2: <a href="MANUAL.md#p54">patch 54</a> (JayMirzaei). Buckling: <a href="MANUAL.md#w27">W27</a>, not yet available. Energy: <a href="MANUAL.md#w20">W20</a>, not yet available.
</td></tr></table>

### DASHPOTA

<table><tr><td width="280" align="center">
<img src="images/dashpota.svg" width="260" alt="DASHPOTA">
</td><td>
<b>Law.</b> <i>F₂ = −c [(v₂ − v₁)·n] n</i>. The force is proportional to the speed at which the nodes move apart, on the line between them. It takes energy out and does not store it.<br><br>ℹ️ <b>In the official version.</b> in implicit dynamics the velocity of a node moved by <code>*BOUNDARY</code> is ignored (<a href="https://github.com/Dhondtguido/CalculiX/issues/280">#280</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#w22">W22</a>, not yet available. Second step of <code>*MODAL DYNAMIC</code>: <a href="MANUAL.md#w90">W90</a>, not yet available. Reactions: <a href="MANUAL.md#w142">W142</a>, not yet available.
</td></tr></table>

### GAPUNI

<table><tr><td width="280" align="center">
<img src="images/gapuni.svg" width="260" alt="GAPUNI">
</td><td>
<b>Law.</b> <i>d + n·(u₂ − u₁) ≥ 0</i>. As long as the gap <i>d</i> is open the force is zero. After that the nodes push each other but never pull. <i>n</i> is a fixed direction.<br><br>ℹ️ <b>In the official version.</b> good with NLGEOM; in <code>*STATIC</code> without NLGEOM it acts as a linear spring and also pulls, no message. The "compression only" support of PrePoMax is made of these elements.<br><br><b>Patches.</b> <a href="MANUAL.md#w21">W21</a>, not yet available.
</td></tr></table>

### MASS

<table><tr><td width="280" align="center">
<img src="images/mass.svg" width="260" alt="MASS">
</td><td>
<b>Law.</b> <i>F = m a</i>, the same in all three directions. It has no stiffness and no rotary inertia.<br><br>ℹ️ <b>In the official version.</b> good on a node that belongs to another element. Alone on a node it does not move (<a href="https://github.com/Dhondtguido/CalculiX/issues/279">#279</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#w23">W23</a>, not yet available. Gravity in modal dynamics: <a href="MANUAL.md#w24">W24</a>, not yet available. Rotary inertia: UMASS below.
</td></tr></table>

### DCOUP3D

<table><tr><td width="280" align="center">
<img src="images/dcoup3d.svg" width="260" alt="DCOUP3D">
</td><td>
<b>Role.</b> marks the reference node of <code>*DISTRIBUTING COUPLING</code>. The force of the node is distributed over the surface with weights, without making it rigid. The other way round, the node follows the mean motion of the surface.<br><br>ℹ️ <b>In the official version.</b> forces exact. A moment at the reference node has no effect: use <code>*COUPLING</code> for it.<br><br><b>Patches.</b> a warning: <a href="MANUAL.md#w40">W40</a>, not yet available.
</td></tr></table>

### D (fluid network)

<table><tr><td width="280" align="center">
<img src="images/network-d.svg" width="260" alt="D (fluid network)">
</td><td>
<b>Unknowns.</b> temperature and pressure at the ends, mass flow <i>ṁ</i> at the middle node.<br><br><b>Equations.</b> mass is conserved at each node; the heat warms the fluid: <i>Q = ṁ c<sub>p</sub> (T₃ − T₁)</i>; and a relation between flow and pressure loss, depending on the type (pipe, orifice, seal).<br><br>ℹ️ <b>In the official version.</b> good in the seven networks that I checked.<br><br><b>Patches.</b> <a href="MANUAL.md#p34">patch 34</a>, <a href="MANUAL.md#p35">patch 35</a> and <a href="MANUAL.md#p36">patch 36</a>. Labels and tables: <a href="MANUAL.md#w102">W102</a>, not yet available; <a href="MANUAL.md#w104">W104</a>, not yet available.
</td></tr></table>

## User elements with own rotations

Here the rotations are real unknowns: 6 per node, three displacements (single arrow) and three rotations (double arrow). These elements are not expanded into solids. User elements beside beams and shells: <a href="MANUAL.md#p43">patch 43</a>.

### U1: Timoshenko beam

<table><tr><td width="280" align="center">
<img src="images/u1.svg" width="260" alt="U1: Timoshenko beam">
</td><td>
<b>Motion.</b> the shape functions solve the beam equation with shear exactly (after Luo, 2008), so one element gives the exact answer for forces at the nodes.<br><br><b>Stiffness.</b> <i>EA</i> in tension, <i>EI</i> in bending, <i>κGA</i> in shear, <i>G·I<sub>p</sub></i> in torsion. With <i>I<sub>p</sub></i> the torsion is right only for round sections; the manual says so.<br><br><b>Integration.</b> 2 points along the beam.<br><br>🔧 <b>In the official version.</b> the sign of the shear (<a href="https://github.com/Dhondtguido/CalculiX/issues/246">#246</a>) and the forces at the nodes (<a href="https://github.com/Dhondtguido/CalculiX/issues/214">#214</a>) are not right.<br><br><b>Patches.</b> <a href="MANUAL.md#w120">W120</a>, not yet available (<a href="https://github.com/Dhondtguido/CalculiX/pull/244">PR 244</a> by sandervdbroek), then <a href="MANUAL.md#w13">W13</a>, not yet available.
</td></tr></table>

### US3: triangular shell

<table><tr><td width="280" align="center">
<img src="images/us3.svg" width="260" alt="US3: triangular shell">
</td><td>
<b>Bending.</b> Mindlin theory, with shear. The CS-DSG method takes the shear from differences of deflection on sub-triangles, so that it does not lock.<br><br><b>In the plane.</b> the ANDES formulation: the strain is assumed, not derived, and also uses the rotation about the normal.<br><br><b>Integration.</b> 3 points over the thickness (Simpson).<br><br>🔧 <b>In the official version.</b> pressure always acts along the z axis, half of a temperature gradient is lost, and gravity is ignored.<br><br><b>Patches.</b> <a href="MANUAL.md#w03">W03</a>, not yet available. Buckling: <a href="https://github.com/Dhondtguido/CalculiX/pull/384">PR 384</a> by davidosterberg.
</td></tr></table>

### US45: quadrilateral shell

<table><tr><td width="280" align="center">
<img src="images/us45.svg" width="260" alt="US45: quadrilateral shell">
</td><td>
<b>Bending.</b> Mindlin theory. The shear is taken only at the middle of the edges (A, B, C, D) and interpolated, so that it does not lock.<br><br><b>Rotation about the normal.</b> has no stiffness of its own; a small artificial one is added.<br><br><b>Integration.</b> 2×2 in the plane × 3 over the thickness = 12 points.<br><br>🔧 <b>In the official version.</b> not in the manual. It uses the material of element 1 for all, the stiffness depends on the orientation, and pressure is ignored.<br><br><b>Patches.</b> <a href="MANUAL.md#w04">W04</a>, not yet available.
</td></tr></table>

### Substructure (superelement)

<table><tr><td width="280" align="center">
<img src="images/substructure.svg" width="260" alt="Substructure (superelement)">
</td><td>
<b>Idea.</b> a whole part is replaced by its matrices, read from a file: <i>K u = F</i>, optionally with the mass. They normally come from another calculation in which the inner nodes were eliminated: <i>K* = K<sub>bb</sub> − K<sub>bi</sub> K<sub>ii</sub><sup>−1</sup> K<sub>ib</sub></i>.<br><br><b>Limits.</b> linear, at most 256 nodes, only displacements. No stresses, because the inside is gone.<br><br>ℹ️ <b>In the official version.</b> right for one linear static step or for frequencies; more steps are not.<br><br><b>Patches.</b> <a href="MANUAL.md#w99">W99</a>, not yet available. Cyclic symmetry: <a href="MANUAL.md#w98">W98</a>, not yet available.
</td></tr></table>

## New elements

These elements do not exist in CalculiX. The existing ones stay as they are. <b>None of them can be used yet.</b> Where a W number is given, code is written and compiles, but it has not been run; for the others there is only a study. In CalculiX a name that begins with B or S is expanded into solids, so elements with own rotations begin with U.

<b>The test that shows the largest gap.</b> Cook's membrane in plane strain, 16 elements per side, ccx 2.22. Displacement of the tip divided by the one of a fine C3D20R mesh (1 = right):

| material | C3D4 | C3D8 | C3D8I | C3D8R | C3D10 | C3D20R |
|---|---|---|---|---|---|---|
| normal, ν = 0.3 | 0.87 | 0.96 | 0.99 | 1.00 | 0.99 | 1.00 |
| almost incompressible, ν = 0.4999 | **0.28** | **0.30** | 0.98 | 1.00 | 0.97 | 0.99 |

C3D4 and C3D8 stay locked however fine the mesh is: from 4 to 16 elements per side C3D8 only goes from 0.27 to 0.30.

### C3D8B: brick without volumetric locking

<table><tr><td width="280" align="center">
<img src="images/c3d8b.svg" width="260" alt="C3D8B: brick without volumetric locking">
</td><td>
<b>Theory.</b> at each point the volume part of the deformation is replaced by one common value of the element: <i>F̄ = (J₀/J)<sup>1/3</sup> F</i>. One volume condition remains instead of eight. For small strains this is the B-bar method.<br><br><b>For.</b> rubber, seals, parts that yield, crimping. It does not remove shear locking.<br><br><b>What exists.</b> C3D8I and C3D8R cover a part of it.<br><br><b>Patches.</b> <a href="MANUAL.md#w117">W117</a>, not yet available.
</td></tr></table>

### C3D4H and C3D10H: tetrahedra with pressure

<table><tr><td width="280" align="center">
<img src="images/c3d4h.svg" width="260" alt="C3D4H and C3D10H: tetrahedra with pressure">
</td><td>
<b>Theory.</b> the pressure becomes a separate unknown: <i>∫ q (div u + p/K) dV = 0</i> for every <i>q</i>. With infinite <i>K</i> the volume is constant without locking. The 4-node tetrahedron needs a stabilizing term.<br><br><b>For.</b> complicated rubber parts or large plasticity, with an automatic mesh.<br><br><b>What exists.</b> nothing. The manual says that hybrid elements are missing and that some compressibility must be left.<br><br><b>Patches.</b> C3D10H: <a href="MANUAL.md#w117">W117</a>, not yet available. C3D4H: <a href="MANUAL.md#w198">W198</a>, not yet available, study only.
</td></tr></table>

### B31T and B31TW: beam with profiles, calculated on its axis

<table><tr><td width="280" align="center">
<img src="images/b31t.svg" width="260" alt="B31T and B31TW: beam with profiles, calculated on its axis">
</td><td>
<b>Theory.</b> the stiffnesses <i>EA, EI₁, EI₂, GI<sub>t</sub></i> are calculated from the section, with the real <i>I<sub>t</sub></i>. B31TW has a seventh unknown for the warping of open sections.<br><br><b>For.</b> frames and welded structures of I, T and pipe profiles with few elements.<br><br><b>What exists.</b> <a href="https://github.com/Dhondtguido/CalculiX/pull/345">PR 345</a> by mishal0488 and P. Viguier: B31T with shear and B31E without, with profiles I, U, T, L, box and pipe, real torsion and hinges. Warping is missing there.<br><br><b>Patches.</b> B31T: <a href="MANUAL.md#w199">W199</a>, not yet available. B31TW: <a href="MANUAL.md#w118">W118</a>, not yet available.
</td></tr></table>

### US4: shell calculated on its middle plane

<table><tr><td width="280" align="center">
<img src="images/us4.svg" width="260" alt="US4: shell calculated on its middle plane">
</td><td>
<b>Theory.</b> unknowns on the middle plane, with rotations. The shear is taken from the middle of the edges (MITC), so that it does not lock.<br><br><b>For.</b> large thin sheets, very slender plates, equations between rotations without a knot.<br><br><b>What exists.</b> US3 and US45, see above.<br><br><b>Patches.</b> <a href="MANUAL.md#w118">W118</a>, not yet available.
</td></tr></table>

### UBUSH: elastic connection in 6 directions

<table><tr><td width="280" align="center">
<img src="images/ubush.svg" width="260" alt="UBUSH: elastic connection in 6 directions">
</td><td>
<b>Theory.</b> two nodes and a matrix <i>K</i> of 6×6 between their relative motions, rotations included: <i>[F, M] = K [Δu, Δθ]</i>.<br><br><b>For.</b> bearings, simplified bolts, rubber mounts, joints with a measured stiffness.<br><br><b>What exists.</b> SPRING1 and SPRING2, only for displacements.<br><br><b>Patches.</b> <a href="MANUAL.md#w119">W119</a>, not yet available.
</td></tr></table>

### UMASS: mass with rotary inertia

<table><tr><td width="280" align="center">
<img src="images/umass.svg" width="260" alt="UMASS: mass with rotary inertia">
</td><td>
<b>Theory.</b> besides <i>F = m a</i> also <i>M = J α + ω × (J ω)</i>. <i>J</i> is the inertia tensor of the replaced part.<br><br><b>For.</b> frequencies and dynamics of assemblies in which a motor or a flywheel is reduced to a point.<br><br><b>What exists.</b> MASS, only for displacements.<br><br><b>Patches.</b> <a href="MANUAL.md#w119">W119</a>, not yet available.
</td></tr></table>

### USC8: solid-like shell with layers

<table><tr><td width="280" align="center">
<img src="images/usc8.svg" width="260" alt="USC8: solid-like shell with layers">
</td><td>
<b>Theory.</b> 8 nodes, 4 on each face, only displacements. Shear and thickness strain are assumed, and an internal unknown repairs bending. Each layer has its own material and its own points.<br><br><b>For.</b> composites, sheets with contact on both faces, the step from solid to shell.<br><br><b>What exists.</b> S6 and S8R have layers; S3 and S4 do not. Asked for in <a href="https://calculix.discourse.group/t/1578">forum topic 1578</a>.<br><br><b>Patches.</b> <a href="MANUAL.md#w200">W200</a>, not yet available, study only.
</td></tr></table>

### C3D5 and C3D13: pyramids

<table><tr><td width="280" align="center">
<img src="images/c3d5.svg" width="260" alt="C3D5 and C3D13: pyramids">
</td><td>
<b>Theory.</b> quadrilateral base and triangular faces. The shape functions contain a fraction, <i>ξηζ/(1−ζ)</i>, so that they fit exactly to a brick and to a tetrahedron.<br><br><b>For.</b> the step from a brick mesh to a tetrahedral one, without <code>*TIE</code>.<br><br><b>What exists.</b> <a href="https://github.com/Dhondtguido/CalculiX/pull/130">PR 130</a> by 3rav, after the code of fgr in <a href="https://calculix.discourse.group/t/1881">forum topic 1881</a>.<br><br><b>Patches.</b> <a href="MANUAL.md#w201">W201</a>, not yet available, study only.
</td></tr></table>

### UINF8: infinite element

<table><tr><td width="280" align="center">
<img src="images/uinf8.svg" width="260" alt="UINF8: infinite element">
</td><td>
<b>Theory.</b> one side is sent to infinity by a change of coordinates, and the displacement falls to zero as <i>1/r</i>. In dynamics dampers on the boundary, <i>σ = ρ c v</i>, keep the waves from coming back.<br><br><b>For.</b> machine foundations, soil.<br><br><b>What exists.</b> nothing; a large mesh is used instead.<br><br><b>Patches.</b> <a href="MANUAL.md#w202">W202</a>, not yet available, study only.
</td></tr></table>

### UGK8: gasket

<table><tr><td width="280" align="center">
<img src="images/ugk8.svg" width="260" alt="UGK8: gasket">
</td><td>
<b>Theory.</b> the behaviour over the thickness comes from a measured pressure-closure curve, with unloading on another path. The other directions are separate.<br><br><b>For.</b> flanges and seals where the pressure left after tightening matters.<br><br><b>What exists.</b> contact with a TABULAR law, which does not remember the crushing.<br><br><b>Patches.</b> <a href="MANUAL.md#w203">W203</a>, not yet available, study only.
</td></tr></table>

## Material models

The curves are calculated from the formulas with simple example values; they show the kind of behaviour, not a real material. "Good" means: no error in my own small models with known results, not a guarantee.

### *ELASTIC

<table><tr><td width="280" align="center">
<img src="images/mat-elastic.svg" width="260" alt="*ELASTIC">
</td><td>
<b>Theory.</b> <i>σ = C ε</i>. ISO has 2 constants, ORTHO and ENGINEERING CONSTANTS have 9, ANISO has 21. With NLGEOM the same <i>C</i> ties the second Piola-Kirchhoff stress to the Green strain, so at large strain the answer moves away from <i>E·ε</i>. Constants are interpolated with the temperature and stay constant outside the table.<br><br><b>Good for.</b> metals below the yield stress; fibre laminates, wood, laminated cores; single crystals.<br><br><b>Not for.</b> stress above the yield stress (use <code>*PLASTIC</code>); elastic strain of more than a few percent (use <code>*HYPERELASTIC</code>).<br><br>✅ <b>In the official version.</b> good, in all orientations.<br><br><b>Patches.</b> around it: <a href="MANUAL.md#p21">patch 21</a>, <a href="MANUAL.md#p29">patch 29</a>, <a href="MANUAL.md#p39">patch 39</a>, <a href="MANUAL.md#p40">patch 40</a> and <a href="MANUAL.md#p45">patch 45</a>.
</td></tr></table>

### *EXPANSION

<table><tr><td width="280" align="center">
<img src="images/mat-expansion.svg" width="260" alt="*EXPANSION">
</td><td>
<b>Theory.</b> <i>ε = α(T)·(T − T<sub>zero</sub>) − α(T<sub>ini</sub>)·(T<sub>ini</sub> − T<sub>zero</sub>)</i>. <i>α</i> is the secant from ZERO, not the slope of the curve.<br><br><b>Good for.</b> stresses from heating, shrink fits, joints of different metals.<br><br><b>Not for.</b> tables of tangent <i>α</i>: convert them first. Phase changes with a jump in volume have no keyword.<br><br>✅ <b>In the official version.</b> good.<br><br><b>Patches.</b> initial temperature on shells and beams: <a href="MANUAL.md#p42">patch 42</a>.
</td></tr></table>

### *CONDUCTIVITY, *SPECIFIC HEAT, *DENSITY

<table><tr><td width="280" align="center">
<img src="images/mat-thermal.svg" width="260" alt="*CONDUCTIVITY, *SPECIFIC HEAT, *DENSITY">
</td><td>
<b>Theory.</b> heat flows down the slope of the temperature: <i>q = −k grad T</i>. <i>ρ c</i> decides how fast it warms up.<br><br><b>Good for.</b> steady and transient heating, also with different conductivity in each direction.<br><br><b>Not for.</b> melting: latent heat has no keyword. It can be written as a peak in <i>c(T)</i>, with small increments.<br><br>ℹ️ <b>In the official version.</b> good. A missing keyword gives a value that is not set, or the one of the previous element (<a href="https://github.com/Dhondtguido/CalculiX/issues/228">#228</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#w52">W52</a>, not yet available, from <a href="https://github.com/Dhondtguido/CalculiX/pull/254">PR 254</a> by sandervdbroek.
</td></tr></table>

### *HYPERELASTIC: Neo-Hooke, Mooney-Rivlin, Yeoh, Arruda-Boyce

<table><tr><td width="280" align="center">
<img src="images/mat-hyper.svg" width="260" alt="*HYPERELASTIC: Neo-Hooke, Mooney-Rivlin, Yeoh, Arruda-Boyce">
</td><td>
<b>Theory.</b> the stress comes from an energy <i>U(Ī₁, Ī₂, J)</i>. Change of shape and change of volume are separate; <i>D</i> controls the volume. Without <i>D</i> CalculiX takes a value that corresponds to ν ≈ 0.475.<br><br><b>Good for.</b> Neo-Hooke: a first seal calculation, one constant. Mooney-Rivlin: up to about 100 % strain. Yeoh: filled rubber when there is only a tension test. Arruda-Boyce: large stretch.<br><br><b>Not for.</b> softening in the first cycles (Mullins) and relaxation. C3D8 locks with small <i>D</i>: use C3D8I or C3D20R.<br><br>ℹ️ <b>In the official version.</b> good. A frequency step stops after the eigenvalues (<a href="https://github.com/Dhondtguido/CalculiX/issues/292">#292</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#w50">W50</a>, not yet available. Order of the parameters: <a href="MANUAL.md#w49">W49</a>, not yet available.
</td></tr></table>

### *HYPERELASTIC, OGDEN

<table><tr><td width="280" align="center">
<img src="images/mat-ogden.svg" width="260" alt="*HYPERELASTIC, OGDEN">
</td><td>
<b>Theory.</b> <i>U = Σ 2μ<sub>i</sub>/α<sub>i</sub>²·(λ̄₁<sup>α</sup> + λ̄₂<sup>α</sup> + λ̄₃<sup>α</sup> − 3)</i> plus the volume part. The exponents <i>α</i> bend the curve; the stiffness without load is <i>Σμ<sub>i</sub></i>.<br><br><b>Good for.</b> rubber and silicone at very large stretch, with tests in several directions.<br><br><b>Not for.</b> a single tension test: the constants are then not unique. Some programs write <i>μ/α</i> instead of <i>2μ/α²</i>: check the convention.<br><br>🔧 <b>In the official version.</b> good at large strain. Near zero strain the stiffness, and with it the frequencies without load, are not right (<a href="https://github.com/Dhondtguido/CalculiX/issues/263">#263</a>, <a href="https://github.com/Dhondtguido/CalculiX/issues/264">#264</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#w48">W48</a>, not yet available, from <a href="https://github.com/Dhondtguido/CalculiX/pull/267">PR 267</a> and <a href="https://github.com/Dhondtguido/CalculiX/pull/268">PR 268</a> by sandervdbroek.
</td></tr></table>

### *HYPERFOAM

<table><tr><td width="280" align="center">
<img src="images/mat-foam.svg" width="260" alt="*HYPERFOAM">
</td><td>
<b>Theory.</b> like Ogden, but the volume can change much: <i>β = ν/(1−2ν)</i> ties the volume to the stretch. The cells first buckle (flat part), then they are closed (steep part).<br><br><b>Good for.</b> foam pads, seats, soft seals, energy absorption that recovers.<br><br><b>Not for.</b> foam that stays crushed (metal foam, polystyrene). C3D8I stopped at 40 to 60 % compression of a bonded block; C3D8, C3D8R, C3D10 and C3D20 finished.<br><br>🔧 <b>In the official version.</b> good up to 70 % compression. Near zero strain and in frequency steps the shear stiffness is <i>2μ/α</i> instead of <i>μ</i>.<br><br><b>Patches.</b> <a href="MANUAL.md#w48">W48</a>, not yet available.
</td></tr></table>

### *DEFORMATION PLASTICITY

<table><tr><td width="280" align="center">
<img src="images/mat-defpl.svg" width="260" alt="*DEFORMATION PLASTICITY">
</td><td>
<b>Theory.</b> Ramberg-Osgood: <i>E ε = σ + α (|σ|/σ₀)<sup>n−1</sup> σ</i>. It is a nonlinear elastic law: unloading goes back on the same curve.<br><br><b>Good for.</b> fracture mechanics (J integral) with growing load; quick estimates with catalogue values.<br><br><b>Not for.</b> loading followed by unloading: no permanent strain remains. Use <code>*PLASTIC</code>.<br><br>ℹ️ <b>In the official version.</b> good. A frequency step stops after the eigenvalues (<a href="https://github.com/Dhondtguido/CalculiX/issues/292">#292</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#w50">W50</a>, not yet available.
</td></tr></table>

### *PLASTIC, isotropic hardening

<table><tr><td width="280" align="center">
<img src="images/mat-plastic.svg" width="260" alt="*PLASTIC, isotropic hardening">
</td><td>
<b>Theory.</b> von Mises: the metal is elastic until the stress reaches <i>σ<sub>y</sub></i>, then the strain is permanent. <i>σ<sub>y</sub></i> grows with the plastic strain. Unloading follows the elastic slope.<br><br><b>Good for.</b> bending, crimping, punching: force and springback; limit loads.<br><br><b>Not for.</b> many cycles; rolled sheet with different directions; near fracture (necking depends on the mesh).<br><br>✅ <b>In the official version.</b> good, with and without NLGEOM, up to 30 % strain.<br><br><b>Patches.</b> special cases: <a href="MANUAL.md#w62">W62</a>, not yet available; <a href="MANUAL.md#w63">W63</a>, not yet available; <a href="MANUAL.md#w83">W83</a>, not yet available; <a href="MANUAL.md#w85">W85</a>, not yet available.
</td></tr></table>

### *PLASTIC, HARDENING=KINEMATIC or COMBINED

<table><tr><td width="280" align="center">
<img src="images/mat-kin.svg" width="260" alt="*PLASTIC, HARDENING=KINEMATIC or COMBINED">
</td><td>
<b>Theory.</b> the elastic range does not grow but moves in the direction of yielding: <i>‖s − β‖ = √(2/3) σ<sub>y</sub></i>. After tension the metal yields earlier in compression (Bauschinger effect).<br><br><b>Good for.</b> a few load cycles that change sign.<br><br><b>Not for.</b> many cycles: one straight line does not describe the real loop.<br><br>🔧 <b>In the official version.</b> good with NLGEOM. Without NLGEOM the centre moves the other way: 212 instead of 382 MPa at 1 % strain (<a href="https://github.com/Dhondtguido/CalculiX/issues/315">#315</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#w54">W54</a>, not yet available (cause: sandervdbroek).
</td></tr></table>

### Johnson-Cook

<table><tr><td width="280" align="center">
<img src="images/mat-jc.svg" width="260" alt="Johnson-Cook">
</td><td>
<b>Theory.</b> <i>σ<sub>y</sub> = (A + B ε<sub>p</sub><sup>n</sup>)·(1 + C ln(ε̇/ε̇₀))·(1 − T*<sup>m</sup>)</i>: hardening × speed × heating.<br><br><b>Good for.</b> punching, cutting, impact, hot forming; many published constants.<br><br><b>Not for.</b> heat from plastic work does not come by itself. Cycles: the hardening is only isotropic.<br><br>ℹ️ <b>In the official version.</b> good. Two materials with the same first 9 letters are mixed up without a message (<a href="https://github.com/Dhondtguido/CalculiX/issues/364">#364</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#w53">W53</a>, not yet available.
</td></tr></table>

### *CREEP (Norton)

<table><tr><td width="280" align="center">
<img src="images/mat-creep.svg" width="260" alt="*CREEP (Norton)">
</td><td>
<b>Theory.</b> <i>ε̇<sub>c</sub> = A σ<sup>n</sup> t<sup>m</sup></i>. Under constant load the strain grows with time; at constant length the stress falls (relaxation).<br><br><b>Good for.</b> hot pipes, bolts and housings; loss of preload; solder and lead.<br><br><b>Not for.</b> the last stage before rupture; loads that change much; rubber that recovers.<br><br>🔧 <b>In the official version.</b> good in MPa with small increments. In Pa the law creeps 10 to 100 times too fast without a message (<a href="https://github.com/Dhondtguido/CalculiX/issues/314">#314</a>). A large increment stops (<a href="https://github.com/Dhondtguido/CalculiX/issues/324">#324</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#w56">W56</a>, not yet available (causes: sandervdbroek). Empty time period: <a href="MANUAL.md#w64">W64</a>, not yet available.
</td></tr></table>

### Orthotropic plasticity and creep

<table><tr><td width="280" align="center">
<img src="images/mat-orthopl.svg" width="260" alt="Orthotropic plasticity and creep">
</td><td>
<b>Theory.</b> the elastic part depends on the direction, yielding and creep stay von Mises. The figure shows two directions with different stiffness and the same yield stress.<br><br><b>Good for.</b> laminated cores, homogenized materials, turbine blades when hot.<br><br><b>Not for.</b> a yield stress that depends on the direction: see Hill 48 below.<br><br>🔧 <b>In the official version.</b> good, except with <code>*ORIENTATION</code> and NLGEOM together: the axes are turned twice. With initial stresses and without <code>*ORIENTATION</code> it stops.<br><br><b>Patches.</b> <a href="MANUAL.md#w57">W57</a>, not yet available; <a href="MANUAL.md#w58">W58</a>, not yet available; <a href="MANUAL.md#w59">W59</a>, not yet available.
</td></tr></table>

### *MOHR COULOMB

<table><tr><td width="280" align="center">
<img src="images/mat-mohr.svg" width="260" alt="*MOHR COULOMB">
</td><td>
<b>Theory.</b> soil carries more shear when it is pressed together: <i>τ = c + σ tan φ</i>. Yielding starts when the circle between <i>σ₃</i> and <i>σ₁</i> touches the line. <i>ψ</i> gives the change of volume while it yields. φ = 0 is the Tresca criterion.<br><br><b>Good for.</b> soil, foundations, slopes, excavations; rock and concrete in compression, as an estimate.<br><br><b>Not for.</b> concrete in tension: there is no tension limit.<br><br>🔧 <b>In the official version.</b> only for simple loading. The plastic strain is not remembered, so unloading and hardening are not right; uniaxial loading, the apex and φ = 0 can stop.<br><br><b>Patches.</b> dilatancy angle 0: <a href="MANUAL.md#p31">patch 31</a>. The rest: <a href="MANUAL.md#w55">W55</a>, not yet available.
</td></tr></table>

### *DAMAGE INITIATION

<table><tr><td width="280" align="center">
<img src="images/mat-damage.svg" width="260" alt="*DAMAGE INITIATION">
</td><td>
<b>Theory.</b> <i>ω = ∫ dε<sub>p</sub>/ε<sub>f</sub></i>. The strain at failure <i>ε<sub>f</sub></i> becomes smaller when the material is pulled in all directions (high triaxiality), as in a notch. At ω = 1 the element is deleted; there is no gradual softening.<br><br><b>Good for.</b> where and when a crack starts in punching, bending and crimping; comparing tools with the same mesh.<br><br><b>Not for.</b> the force after the crack has started: it depends on the element size. Fatigue.<br><br>🔧 <b>In the official version.</b> <i>ω</i> is right, but deleting an element stops the calculation (<a href="https://github.com/Dhondtguido/CalculiX/issues/222">#222</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#w60">W60</a>, not yet available. Restart: <a href="MANUAL.md#w61">W61</a>, not yet available.
</td></tr></table>

### Ideal gas

<table><tr><td width="280" align="center">
<img src="images/mat-gas.svg" width="260" alt="Ideal gas">
</td><td>
<b>Theory.</b> <i>p = ρ₀ r T / J</i>: half of the volume gives twice the pressure. Needs NLGEOM and <code>*PHYSICAL CONSTANTS</code>.<br><br><b>Good for.</b> air springs, closed cylinders, tyres, air enclosed in seals.<br><br><b>Not for.</b> flow and strong waves. For simple large volumes a pressure calculated by hand is cheaper.<br><br>🔧 <b>In the official version.</b> the pressure differs by the square of the volume ratio.<br><br><b>Patches.</b> <a href="MANUAL.md#w51">W51</a>, not yet available.
</td></tr></table>

### Single crystal

<table><tr><td width="280" align="center">
<img src="images/mat-crystal.svg" width="260" alt="Single crystal">
</td><td>
<b>Theory.</b> slip on the planes of the cubic crystal (12 octahedral and 6 cubic systems), with a Norton law on each.<br><br><b>Good for.</b> turbine blades cast as one crystal; studies of one grain.<br><br><b>Not for.</b> normal metals with many grains: <code>*PLASTIC</code> is simpler.<br><br>✅ <b>In the official version.</b> good, partly checked: isotropic hardening was not tested.<br><br><b>Patches.</b> No patch needed.
</td></tr></table>

### Special elastic laws: CIARLET_EL, LIN_EL_COROT, UNDO_NLGEOM

<table><tr><td width="280" align="center">
<img src="images/mat-ciarlet.svg" width="260" alt="Special elastic laws: CIARLET_EL, LIN_EL_COROT, UNDO_NLGEOM">
</td><td>
<b>Theory.</b> CIARLET_EL: elastic at large strain; under strong compression it becomes stiffer, while <code>*ELASTIC</code> with NLGEOM becomes softer and gives way (figure for ν = 0). LIN_EL_COROT: small strain in axes that turn with the element. UNDO_NLGEOM: linear strain in a step with NLGEOM.<br><br><b>Good for.</b> large compression; large rotations with small strain; a linear region in a model with contact.<br><br><b>Not for.</b> UNDO_NLGEOM with large rotations: false stresses. None of them yields.<br><br>✅ <b>In the official version.</b> good.<br><br><b>Patches.</b> No patch needed.
</td></tr></table>

### TENSION_ONLY and COMPRESSION_ONLY

<table><tr><td width="280" align="center">
<img src="images/mat-tonly.svg" width="260" alt="TENSION_ONLY and COMPRESSION_ONLY">
</td><td>
<b>Theory.</b> in the principal directions only the stress of one sign remains. The change is smoothed with an arctangent, with a parameter that you give.<br><br><b>Good for.</b> compression only: supports on soil, masonry. Tension only: fabric, belts, cables.<br><br><b>Not for.</b> damage is not remembered. A very small smoothing parameter makes convergence hard.<br><br>✅ <b>In the official version.</b> good.<br><br><b>Patches.</b> No patch needed.
</td></tr></table>

### Rubber with fibres (ELASTIC_FIBER)

<table><tr><td width="280" align="center">
<img src="images/mat-fiber.svg" width="260" alt="Rubber with fibres (ELASTIC_FIBER)">
</td><td>
<b>Theory.</b> a Neo-Hooke matrix with 1 to 4 families of fibres that work only in tension and become stiffer exponentially (Holzapfel).<br><br><b>Good for.</b> reinforced hoses and belts, tissue, vessel walls.<br><br><b>Not for.</b> stiff glass or carbon fibres in resin: use <code>*ELASTIC, TYPE=ORTHO</code>. Fibre rupture is not included.<br><br>✅ <b>In the official version.</b> good.<br><br><b>Patches.</b> No patch needed.
</td></tr></table>

### *USER MATERIAL and Abaqus UMAT

<table><tr><td width="280" align="center">
<img src="images/mat-user.svg" width="260" alt="*USER MATERIAL and Abaqus UMAT">
</td><td>
<b>Theory.</b> your routine gets the strain and returns the stress and its derivative. With names that begin with ABAQUSNL, CalculiX calculates the logarithmic strain and turns the result back.<br><br><b>Good for.</b> laws that are missing; a UMAT written for Abaqus; the MFront library.<br><br><b>Not for.</b> without the right derivative convergence is lost. The program must be compiled again.<br><br>ℹ️ <b>In the official version.</b> works in static, frequency and buckling steps; some others crash (<a href="https://github.com/Dhondtguido/CalculiX/issues/285">#285</a>).<br><br><b>Patches.</b> <a href="MANUAL.md#p38">patch 38</a>. Other steps: <a href="MANUAL.md#w85">W85</a>, not yet available.
</td></tr></table>

## New material models

Apart from UCZM, which is the work of James_G, these are planned, but not written and not yet decided in detail. The W number only reserves the name. The planned cards and the order of their data are the same as in Abaqus; what is not supported will stop the run with a message.

### Chaboche hardening

<table><tr><td width="280" align="center">
<img src="images/mat-chab.svg" width="260" alt="Chaboche hardening">
</td><td>
<b>Theory.</b> the centre of the elastic range moves with the plastic strain, as in kinematic hardening, but each term slows down and stops at C/γ: <i>dα<sub>k</sub> = (2/3) C<sub>k</sub> dε<sub>p</sub> − γ<sub>k</sub> α<sub>k</sub> dp</i>. Several terms added together give a loop with round corners. The size of the range can grow, too: <i>σ<sub>y</sub> = σ₀ + Q (1 − e<sup>−b p</sup>)</i>.<br><br><b>Good for.</b> parts that are bent back and forth: springback after several bends, crimping followed by load cycles, low cycle fatigue.<br><br><b>Not for.</b> a single loading without reversal: isotropic <code>*PLASTIC</code> is simpler. One term alone gives too much progressive strain when the load cycles around a mean value.<br><br><b>You need.</b> a stress-strain loop from a test with reversed load. A simple tension test is not enough.<br><br><b>Planned cards.</b> <code>*PLASTIC, HARDENING=COMBINED, DATA TYPE=PARAMETERS</code> and <code>*CYCLIC HARDENING, PARAMETERS</code>.<br><br><b>Patches.</b> <a href="MANUAL.md#w247">W247</a>, planned, not written yet.
</td></tr></table>

### Hill 48

<table><tr><td width="280" align="center">
<img src="images/mat-hill.svg" width="260" alt="Hill 48">
</td><td>
<b>Theory.</b> the yield limit depends on the direction. Each stress component gets its own weight: <i>q² = F(σ₂₂−σ₃₃)² + G(σ₃₃−σ₁₁)² + H(σ₁₁−σ₂₂)² + 2Lσ₂₃² + 2Mσ₃₁² + 2Nσ₁₂²</i>. You give six ratios R; with all ratios equal to 1 it is von Mises.<br><br><b>Good for.</b> rolled sheet and copper bars, deep drawing, bending along and across the rolling direction: thickness, force and springback.<br><br><b>Not for.</b> load that changes its sign (no Bauschinger effect), and some aluminium sheets, for which the ellipse does not fit well.<br><br><b>You need.</b> tension tests at 0°, 45° and 90° to the rolling direction, with the ratio r of width strain to thickness strain. The directions come from <code>*ORIENTATION</code>.<br><br><b>Planned cards.</b> <code>*PLASTIC</code> and <code>*POTENTIAL</code>.<br><br><b>Patches.</b> <a href="MANUAL.md#w248">W248</a>, planned, not written yet.
</td></tr></table>

### Prony viscoelasticity

<table><tr><td width="280" align="center">
<img src="images/mat-prony.svg" width="260" alt="Prony viscoelasticity">
</td><td>
<b>Theory.</b> springs and dampers in parallel. The stiffness falls with time: <i>G(t) = G₀ [1 − Σ g<sub>i</sub> (1 − e<sup>−t/τ<sub>i</sub></sup>)]</i>. Each term takes away the part g of the stiffness around its time τ. After unloading the part recovers slowly, and completely.<br><br><b>Good for.</b> seals, rubber, plastics and adhesives: how much clamping force is left after a day or a year, damping under slow cycles.<br><br><b>Not for.</b> strain that remains for ever, creep of metals (use <code>*CREEP</code>), and large changes of temperature, because the times τ then change, too.<br><br><b>You need.</b> a relaxation test: constant strain, force measured over time, for at least as long as you want to calculate.<br><br><b>Planned cards.</b> <code>*ELASTIC, MODULI=…</code> and <code>*VISCOELASTIC, TIME=PRONY</code>. It works in <code>*VISCO</code> and <code>*DYNAMIC</code>; in <code>*STATIC</code> there is no relaxation.<br><br><b>Patches.</b> <a href="MANUAL.md#w249">W249</a>, planned, not written yet.
</td></tr></table>

### Grey cast iron

<table><tr><td width="280" align="center">
<img src="images/mat-iron.svg" width="260" alt="Grey cast iron">
</td><td>
<b>Theory.</b> the graphite flakes act as small cracks: they open in tension and carry pressure in compression. So there are two limits: the largest principal stress in tension, and von Mises in compression. In tension the volume grows, which the plastic Poisson ratio describes (about 0.04).<br><br><b>Good for.</b> housings, machine beds, brake parts: where yielding begins at a notch in tension while the compressed side still carries more.<br><br><b>Not for.</b> load cycles, and ductile (nodular) cast iron, which behaves almost like steel. Rupture itself is not calculated.<br><br><b>You need.</b> one curve from a tension test and one from a compression test.<br><br><b>Planned cards.</b> <code>*CAST IRON PLASTICITY</code>, <code>*CAST IRON TENSION HARDENING</code> and <code>*CAST IRON COMPRESSION HARDENING</code>.<br><br><b>Patches.</b> <a href="MANUAL.md#w250">W250</a>, planned, not written yet.
</td></tr></table>

### Drucker-Prager

<table><tr><td width="280" align="center">
<img src="images/mat-dp.svg" width="260" alt="Drucker-Prager">
</td><td>
<b>Theory.</b> pressure makes the material stronger, as in Mohr-Coulomb, but the limit is a smooth cone: <i>q = d + p tan β</i>. Without edges the calculation converges more easily. The angle ψ gives the growth of volume while it yields.<br><br><b>Good for.</b> soil, sand, loose powder, simple concrete, some plastics that carry more in compression than in tension.<br><br><b>Not for.</b> clay or powder that is strongly compacted (the cone has no cap), cracks in tension. The angle β is not the friction angle φ of Mohr-Coulomb: from compression tests <i>tan β = 6 sin φ / (3 − sin φ)</i>.<br><br><b>You need.</b> two or more compression tests with different side pressure, or φ and c of the soil.<br><br><b>Planned cards.</b> <code>*DRUCKER PRAGER</code> and <code>*DRUCKER PRAGER HARDENING</code>.<br><br><b>Patches.</b> <a href="MANUAL.md#w251">W251</a>, planned, not written yet.
</td></tr></table>

### Concrete with damage

<table><tr><td width="280" align="center">
<img src="images/mat-conc.svg" width="260" alt="Concrete with damage">
</td><td>
<b>Theory.</b> two things happen together: strain that remains and loss of stiffness: <i>σ = (1−D) E (ε − ε<sub>p</sub>)</i>. In tension concrete cracks early, in compression it is crushed later. The energy needed to open a crack is given per area, so the result depends much less on the size of the elements.<br><br><b>Good for.</b> foundations of machines, anchors, slabs: where cracks start, how the load moves to other places, how much the part still carries.<br><br><b>Not for.</b> impact, very high pressure from all sides, and the exact width of each crack. Reinforcement must be modelled separately.<br><br><b>You need.</b> compression strength, tension strength, fracture energy, and the compression curve.<br><br><b>Planned cards.</b> <code>*CONCRETE DAMAGED PLASTICITY</code>, <code>*CONCRETE TENSION STIFFENING</code>, <code>*CONCRETE COMPRESSION HARDENING</code>, and two optional cards for the damage.<br><br><b>Patches.</b> <a href="MANUAL.md#w252">W252</a>, planned, not written yet.
</td></tr></table>

### UCZM: cohesive zone model, by James_G

<table><tr><td width="280" align="center">
<img src="images/mat-uczm.svg" width="260" alt="UCZM: cohesive zone model, by James_G">
</td><td>
<b>Theory.</b> two faces are glued. The traction depends on how far they are apart: <i>T = (1−D) K δ</i>. It grows, then falls to zero; the area below the curve is the fracture energy <i>G<sub>c</sub></i>.<br><br><b>For.</b> glued joints, delamination, cracks on a known path.<br><br><b>What exists.</b> announced in <a href="https://calculix.discourse.group/t/4449">forum topic 4449</a>. The code is not published yet. James_G also chose the name.
</td></tr></table>
