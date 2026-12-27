# Endless loop in cascade.c

[Issue 288](https://github.com/Dhondtguido/CalculiX/issues/288) (part), [issue 231](https://github.com/Dhondtguido/CalculiX/issues/231) (part), both found by sandervdbroek

**Needs.** No other patch.

**Symptom.** ccx never ends and repeats a warning until the disk is full.

**Cause.** If the dependent coefficient of an equation vanishes and the smallest other one is below 1e-5, `src/cascade.c` checks the same term again and again.

**Change.** The next term is checked. sandervdbroek proposed another remedy in issue 288: stop with an error.

**How the code works.** The new lines are the same two as in the `else` branch below: `index1old=index1` and `index1=nodempc[3*index1-1]`. Both are needed. `index1old==0` means "this is the dependent term"; without the first line the next term would be treated as the dependent one, too. The end of the equation is found by the existing test `index1==0`. The new coefficient, 1e-5 times the smallest one, is not changed.

**Check.** `cascadeloop.inp`: without the patch it does not end, and the output grows by gigabytes in seconds. Patched it finishes, U1(7) = -1e-6 U1(6).

**Limits.** Only the endless loop ends. For the cause of issue 288 use [26-tie-with-common-nodes](../26-tie-with-common-nodes/README.md).
