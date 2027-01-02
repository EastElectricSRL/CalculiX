# Heat flux through a face with orthotropic conductivity

[Issue 70](https://github.com/Dhondtguido/CalculiX/issues/70) by 3rav; first reported by cmcclellan in [forum topic 1528](https://calculix.discourse.group/t/1528) (2023).

**Needs.** No other patch.

**Needed by.** composite-anisotropic-flux (not yet available, see the [manual](../MANUAL.md)).

**Symptom.** `*SECTION PRINT` with `FLUX` stops if the conductivity is not isotropic.

**Cause.** `src/printoutface.f` calls the routine for fluids.

**Change.** The flux is computed with the full conductivity and the orientation.

**How the code works.** `materialdata_cond.f` is still called for all other materials. For 3 or 6 constants the new block in `printoutface.f`

- interpolates the constants in temperature, as `materialdata_th.f` does;
- takes the local axes from `transformatrix.f` at the integration point in the undeformed structure, as `resultstherm.f` does;
- replaces the temperature gradient `vkl(0,*)` by K grad T and sets `cond=1`. The lines after it then need no change.

I do not call `thermmodel.f`, because it also writes to `xstiff`. `seven` is a variable because `ident2.f` is called like this in the other routines. The three new arguments come from `resultsprint.f`, the only caller. The prototype in `CalculiX.h` was out of date before; no C routine uses it.

**Check.** `flux_orthotropic.inp`, theory -1.5359, -12.268 and 60. ccx 2.22 and 2.24 stop; patched: right.

**Limits.** A composite shell with anisotropic layers stops with a message.
