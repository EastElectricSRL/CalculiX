# Blanks in the job name or its folder

[Forum topic 4431](https://calculix.discourse.group/t/4431), [issue 54](https://github.com/Dhondtguido/CalculiX/issues/54) by victorkemp (length of the `.cel` file name). A file list by fgr in [forum topic 4222](https://calculix.discourse.group/t/4222), opened by Disla, already showed the split names.

**Symptom.** For `my bar.inp` the results go to `my.dat`, `my.sta` and `my.cvg`. An existing `my.frd` is deleted. The exit code is 0.

**Cause.** 18 Fortran routines, for example `src/openfile.f`, end the name at the first blank.

**Change.** They use `len_trim`. The name of the `.cel` file can be as long as the others.

**How the code works.** The C code gives `jobnamef` to Fortran, padded with blanks by `strcpy1`. `index(name,' ')-1`, or a loop which does the same, stops at the first blank, `len_trim(name)` at the last character that is not blank. Without blanks in the name both give the same length.

- `readsen.f` and `writesen.f` use `len_trim(...)+1`, because there `i` is the first position after the name.
- `gencontelem_f2f.f` and `gencontelem_n2f.f`: `cfile` had 33 characters, now 132 like `jobnamef`.
- `getglobalresults.c` has two kinds of callers. With `*irefine==1` the name is `jobname.urf.frd` and ends with `'\0'`, so it is copied whole with `strcpy2`. A file name from the deck is still cut at the first blank.

**Check.** Put a file `my.frd` next to `my bar.inp` and run `ccx -i "my bar"`. Elongation from theory: 0.005.

- 2.22, 2.24, master: `my.dat` is written, `my.frd` is gone.
- patched: `my bar.dat` is written, `my.frd` stays.

**Limits.** The patched program is not tested on Windows and macOS. Blanks in file names inside the deck (`*INCLUDE`) are not solved.
