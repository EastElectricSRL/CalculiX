# Nonlinear springs in *STATIC without NLGEOM

[Issue 335](https://github.com/Dhondtguido/CalculiX/issues/335)

**Symptom.** The step is solved once with the first slope of the spring table. Force and load are not in equilibrium. There is no message.

**Cause.** `src/statics.f` does not start the nonlinear procedure for these springs.

**Change.** `statics.f` starts it and `steps.f` resets it for the next step. `CalculiX.c` corrects the start value of the energy. `checkconvergence.c` no longer accepts a solution that is not finite.

**SPRING1 and SPRING2 also need [pull request 357](https://github.com/Dhondtguido/CalculiX/pull/357)** by JayMirzaei. I tested both together.

**Check.** `spring_two_steps.inp`, by hand: u1 = 2, force 50. ccx 2.22, 2.24 and master give 1.25 and 42.5; patched with 357: 2 and 50.

**Limits.** A load above the end of the table now stops with an error; with NLGEOM and a solid next to the spring it can still give a huge value. `*VISCO` and `*COMPLEX FREQUENCY` are not tested.
