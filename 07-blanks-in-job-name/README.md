# Blanks in the job name or its folder

[Forum topic 4431](https://calculix.discourse.group/t/4431), [issue 54](https://github.com/Dhondtguido/CalculiX/issues/54) (length of the `.cel` file name)

**Symptom.** For `my bar.inp` the results go to `my.dat`, `my.sta` and `my.cvg`. An existing `my.frd` is deleted. The exit code is 0.

**Cause.** 18 Fortran routines, for example `src/openfile.f`, end the name at the first blank.

**Change.** They use `len_trim`. The name of the `.cel` file can be as long as the others.

**Check.** Put a file `my.frd` next to `my bar.inp` and run `ccx -i "my bar"`. Elongation by hand: 0.005.

- 2.22, 2.24, master: `my.dat` is written, `my.frd` is gone.
- patched: `my bar.dat` is written, `my.frd` stays.

**Limits.** The patched program is not tested on Windows and macOS. Blanks in file names inside the deck (`*INCLUDE`) are not solved.
