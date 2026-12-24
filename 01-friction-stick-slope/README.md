# *FRICTION without a stick slope

[Issue 359](https://github.com/Dhondtguido/CalculiX/issues/359)

**Symptom.** Penalty contact has no friction if the stick slope is left out. There is no message. TIED contact slides.

**Cause.** `src/frictions.f` sets the default only if the contact type is known, but `*FRICTION` is read before `*CONTACT PAIR`.

**Change.** `src/contactpairs.f` sets the default of the manual (first elastic constant of the first material, divided by 2) and writes a warning.

**Check.** `friction4.inp`, tangential force by hand: 10.5 in step 2, 20 in step 3.

| | step 2 | step 3 |
|---|---|---|
| 2.22 | 10.5 | 20 |
| 2.24, master | 0 | 0 |
| patched | 10.5 | 20 |

**Limits.** Not changed: a mortar or massless pair that is switched to penalty contact later, and a restart file written without the patch. Without the patch, give the stick slope in the deck.
