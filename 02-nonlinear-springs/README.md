# Nonlinear springs in *STATIC without NLGEOM

[Issue 335](https://github.com/Dhondtguido/CalculiX/issues/335)

**Symptom.** The step is solved once with the first slope of the spring table. Force and load are not in equilibrium. There is no message.

**Cause.** Nothing starts the nonlinear procedure for these springs, so the step is solved once. Found and explained by sandervdbroek in issue 335.

**Change.** The main idea is his proposal in that issue: raise `iperturb(1)`, so that the step is iterated without nonlinear strains. He suggested `springs.f` and the value 2. I do it in `statics.f` with the value 4, so that `steps.f` can reset it for the next step. My additions: `CalculiX.c` and `CalculiXstep.c` (the main program for calls from other programs) correct the start value of the energy, and `checkconvergence.c` no longer accepts a solution that is not finite.

**Needed by.** [54-spring1-spring2-tangent](../54-spring1-spring2-tangent/README.md).

**Needed by.** [54-spring1-spring2-tangent](../54-spring1-spring2-tangent/README.md).

**How the code works.**

- `statics.f` gets `matname` as a new argument. `springs.f` stores a nonlinear spring as material `SPRING` with `nelcon(1,*)=-51`. Surface interactions and plastic materials can also have -51, so the name is needed. The test stands before the data line is read, because that part depends on `iperturb(1)`.
- `iperturb(1)=4` starts the iterations, like 2 or 3. No other routine sets 4, so `steps.f` can recognize it and set it back to 0.
- `CalculiX.c` and `CalculiXstep.c` set `sti` and `eme` to zero: the energy is summed from there.
- `checkconvergence.c` also sets `uam` to 0. `nonlingeo.c` keeps the largest correction in it. This is a precaution: `prediction.c` sets `uam` back to 0 at the start of each attempt, except for massless contact.

**SPRING1 and SPRING2 also need patch [54](../54-spring1-spring2-tangent/README.md)**: the repair by JayMirzaei from [pull request 357](https://github.com/Dhondtguido/CalculiX/pull/357), thank you. I tested both together. Without 54 the tangent of these springs is wrong: the deck below gives u1 = 1.989 in step 1 and stops with an error in step 2.

**Check.** `spring_two_steps.inp`, from theory: u1 = 2, force 50. ccx 2.22, 2.24 and master give 1.25 and 42.5; patched with 54: 2 and 50. The deck follows the pattern of the deck by sandervdbroek in issue 335.

**Limits.** The change in `CalculiXstep.c` has no test. A load above the end of the table now stops with an error; with NLGEOM and a solid next to the spring it can still give a huge value. `*VISCO` and `*COMPLEX FREQUENCY` are not tested.
