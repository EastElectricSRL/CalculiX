# Beams and shells: `*DYNAMIC` with a held rotation or a moment, above all after a static step

[Issue 289](https://github.com/Dhondtguido/CalculiX/issues/289), [issue 287](https://github.com/Dhondtguido/CalculiX/issues/287)

**Needs.** [03-rigid-body-mpc](../03-rigid-body-mpc/README.md), [09-coupling-on-edges](../09-coupling-on-edges/README.md), [10-tie-on-2d-and-1d-elements](../10-tie-on-2d-and-1d-elements/README.md), [12-mpc-between-steps](../12-mpc-between-steps/README.md), [14-rotations-in-several-steps](../14-rotations-in-several-steps/README.md), [15-shell-rotations](../15-shell-rotations/README.md). Apply all in the order of their numbers, this one last.

**Symptom.** A beam or shell node has a held rotation (`*BOUNDARY`, DOF 4 to 6) or a moment (`*CLOAD`, DOF 4 to 6) in a `*DYNAMIC` step (with or without `NLGEOM`):

- After a static step ccx stops with "singular system of equations", or the iterations diverge.
- A moment on a beam stops ccx without a message, also in the first step. With `EXPLICIT` the displacements are NaN.
- With any `*AMPLITUDE` in the deck, also an unused one, ccx can crash at random when such a step begins, if it is not the first step.
- A rotation or moment that was already present in the static step and gets a new value in `*DYNAMIC` with the same card (no `OP=NEW`) keeps its old value. No message.
- A joint of two beams with an offset or with different sections: the iterations diverge, or the motion is wrong without a message. With `EXPLICIT` the displacements are NaN, and ccx ends with "Job finished". This happens without a held rotation or a moment, also in the first step.

**Who found it.** sandervdbroek reported the moment and the singular system in issue 289, and the crash with `*AMPLITUDE` in issue 287, all with the cause. The proposals for the repair are also from there: least squares in the plane of the section (289), and `iamboun` set to zero for the new boundary conditions (287, tested there in `gen3dboun.f`). FEA-eng confirmed both on Windows. Thanks to both. I added the angle without mass (cause 3 below), the old value (cause 4), the field `inotr`, the code and the tests. I found no earlier report of these three (28 December 2026).

**Cause.** In such a step the section of the node becomes a "knot": u = u_ref + (R·U − I)·(x − x_ref), with a rotation R and a stretch U of the section.

| | file | what happens |
|---|---|---|
| 1 | `gen3dboun.f`, `gen3dforc.f` | The start values come from the displacements of the section nodes, by a 3x3 system. The nodes lie in a plane, so the system is singular. |
| 2 | same | The start rotation is the mean of x × u. For bending of a square section by φ this gives asin(sin(φ)/2) instead of φ; for a moment without any rotation it is 0/0. If only the mean displacement is zero, a rotation is lost. |
| 3 | `nonlinmpc.f` | U is described by two principal stretches and their angle. If both are equal, the usual state, the angle is undefined and has no mass. |
| 4 | `gen3dboun.f`, `gen3dforc.f` | After a static step a new value of a rotation or moment is stored at another node (that of the mean rotation). The knot reads the old place. |
| 5 | `knotmpc.f` | The new boundary conditions of the knot get no amplitude number. `tempload.f` then reads outside the list of amplitudes. |

`gen3dforc.f` also writes to `inotr`, which is not allocated without `*TRANSFORM`.

**Change.**

- New routine `knotini.f` for the start values, called by both files. In the plane of the section least squares give the images F·e1 and F·e2 of the two section axes. Then U = (Fᵀ·F)^(1/2) and R = F·U⁻¹; the normal of the section is only rotated.
- In these steps U is described by its components: U = t t + u11 e1 e1 + u22 e2 e2 + u12 (e1 e2 + e2 e1). They are always defined and always have mass. The sixth character of the label (`KNOT2S`) marks this form.
- `gen3dboun.f` converts the knots that already exist, displacements and velocities.
- The present value of the rotation or moment is found with `ikboun`/`ilboun` and `ikforc`/`ilforc`.
- `iamboun` is zero (no amplitude) for the new boundary conditions.

**Needed by.** [53-round-beam-section](../53-round-beam-section/README.md). Useful with [16-beam-section-rotation](../16-beam-section-rotation/README.md), [20-rigid-body-explicit](../20-rigid-body-explicit/README.md).

**Needed by.** [53-round-beam-section](../53-round-beam-section/README.md). Useful with [16-beam-section-rotation](../16-beam-section-rotation/README.md), [20-rigid-body-explicit](../20-rigid-body-explicit/README.md).

**Check.** The expected values are explained in the decks (mm, N, s, tonne).

| deck | expected in `*DYNAMIC` | 2.24 and master | patched |
|---|---|---|---|
| `beam_moved_then_dynamic.inp` | all nodes stay at u1 = 1 | "singular system of equations" | 1.000000 |
| `beam_loaded_then_dynamic.inp` | tip stays at its static value; from theory 0.1916 | diverges | 0.1914 (static: 0.1914) |
| `beam_turned_in_dynamic.inp` | tip goes to u2 = 100 sin 0.2 = 19.8669 | segmentation fault | 19.8673 |
| `beam_offset_joint_dynamic.inp` | finite values | NaN, "Job finished" | finite, at most 0.0424 |
| `shell_static_dynamic_amplitude.inp` | tip stays at its static value 0.26146 | segmentation fault at random | 0.26146 |

I measured these values with this change alone in the official source (Linux aarch64, 1 and 4 threads), not together with the patches it needs; for those see "Further tests". 2.22 on Windows fails in the same way in all five decks.

The decks of issue 289, with PaStiX instead of SPOOLES, measured in the same way: `moment_dynamic` stops in 2.24 and master. Patched, the tip has u3 = −5.755496E-02 at the end; this is the value which the reporter expected from a comparison deck. `mx_dyn` and `frame_nl_dyn` stop with "singular system of equations"; patched they finish.

**Results change** where a knot has a plane section (beams) and is in motion:

- joints of beams with an offset, different sections or `*EXPANSION, TYPE=ORTHO`, in `*DYNAMIC` steps, also the first one;
- the same in transient `*COUPLED TEMPERATURE-DISPLACEMENT`, `*UNCOUPLED TEMPERATURE-DISPLACEMENT` and `*HEAT TRANSFER` steps (not `STEADY STATE`), and in static steps that follow such a step.

Static steps before the first step of this kind do not change.

To find out which result is right, I wrote the motion of the section without angle and stretch: u = u0 + g1 x1 + g2 x2, nine free unknowns, linear in them. 2.24 with this condition instead of the knot is the reference. Largest difference to it, relative to the largest displacement:

| two joined beams | 2.24 | patched |
|---|---|---|
| different widths, two `*DYNAMIC` steps | 2.4E-6 | 6.8E-7 |
| offset, one `*DYNAMIC` step | 4.4E-2 | 8.6E-5 |
| offset, two `*DYNAMIC` steps | 3.9E-2 | 1.2E-4 |
| offset, static, then one load removed | 2.0E-4 | 6.6E-8 |

These values are from x86_64 with one thread. On aarch64, and with 4 threads, 2.24 stops in the deck of the third row.

**Further tests.**

- This change alone in the official source, 2.24 and master, Linux aarch64: 145 small decks with 1 and 4 threads, all as expected. In the full test suite (one thread) two decks change: `equrem4` by 3E-8 of its largest value, and `beammix` by 6E-9 of its largest stress.
- On top of patches 01 to 27, Linux x86_64 only: in the full test suite only `equrem4` changes. This set had patch 12 before its correction of 28 December, pull request 357 (now patch 54) and one patch for round beams that is not published yet. I did not compile it together with 28 and 29; these change other files.
- AddressSanitizer, 139 small decks, this change alone in 2.24, aarch64: no memory error.

**Limits.**

- A rotation of the section at the start of the step can be at most 180°.
- With an offset and suddenly applied loads a difference of about 1E-4, at most 2E-3, to the reference remains. It disappears if the load is applied slowly.
- Beam with an offset and held translations: in a static step the node stands for the centre of the section, in a knot for its own position. The section jumps by this difference, as before.
- When a `*DYNAMIC` step follows a static one, a beam becomes a little stiffer, as before: by up to 3 % of the deflection in my tests with B31 elements. The static step holds the mean rotation of the section, the knot keeps the whole section plane.
- A rotation applied suddenly in one increment can still stop the iterations.
- If the knot is made after a `*DYNAMIC` step, the velocities of the section are not transferred to it. I did not test this. Not tested either: folded plates with a knot on the fold.
- The internal energy (ELSE) is doubled at the start of a `*DYNAMIC` step that follows a static one, as before. This is [issue 232](https://github.com/Dhondtguido/CalculiX/issues/232); the repair is in [pull request 257](https://github.com/Dhondtguido/CalculiX/pull/257), both by sandervdbroek. It is not part of this patch.
- A rotation prescribed at a joint of B31 beams still arrives too small at the end of the next beam, as before ([issue 42](https://github.com/Dhondtguido/CalculiX/issues/42) by victorkemp): 0.0055 instead of 0.01 with and without the patch.
