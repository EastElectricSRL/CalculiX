# Prescribed displacements of truss nodes in a later step

[Issue 13](https://github.com/Dhondtguido/CalculiX/issues/13) (part)

**Needs.** No other patch.

**Symptom.** A changed support value goes to another node or is lost, without a message.

**Cause.** `src/gen3dtruss.f` overwrites the index of an unrelated boundary condition. Its hidden condition is also removed by `*BOUNDARY, OP=NEW`.

**Change.** `gen3dtruss.f` only: the wrong line is removed and the hidden condition gets the type of the other generated ones.

**How the code works.** `gen3dtruss.f` calls `bounadd.f`, which adds the hidden condition and sorts it into `ikboun` and `ilboun`. Nothing more has to be stored.

- The removed line was `ilboun(id)=nboun`. `gen3dboun.f` has the same line, but there `id` was found in `ikboun`. In `gen3dtruss.f` the last search was in `ikmpc`, so `id` is a position in another list.
- Type `M` instead of `B`: `boundarys.f` deletes all conditions of type `B` for `OP=NEW`. `gen3dsurf.f`, `gen3dconnect.f` and `gen3dfrom2d.f` use type `M` for conditions which the program generates.

**Check.** `truss_supports.inp`, step 2, all supports move by 0.001. By hand, node 3: U1 = 0.001, U2 = 0.000663. ccx 2.22 gives 0.0005 and 0.000163; patched: right.
