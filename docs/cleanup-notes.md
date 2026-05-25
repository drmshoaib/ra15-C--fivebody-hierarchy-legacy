# Cleanup Notes

This clean repository was created from:

`C:\DropBox Safridi\Dropbox\Research\Integrators\GeneralHierstability\Hierchange5body`

The original archive was left untouched.

## Kept

- Main C++ application source and Visual Studio 6 project files.
- Fortran RA15 integrator and five-body force routine.
- The nested `5bodyint` Visual Studio 6 DLL project files.
- README, spreadsheet, MATLAB/Mathematica helper files, and sample input files.
- `5Body/S4BP-out1.txt` as a historical/example output file referenced by the README.
- One top-level copy of `5bodyintrest2.dll`, because the application imports the `rest2` integrator symbol and the README documents the pre-compiled DLL as part of the legacy archive.

## Excluded

- `Debug/` and `Release/` directories.
- Duplicate copies of `5bodyintrest2.dll`.
- Other generated binaries and build products: `*.exe`, `*.obj`, `*.lib`, `*.exp`, `*.ilk`, `*.pdb`, `*.PDB`, `*.pch`, `*.idb`.
- Visual Studio user/cache/build-log files: `*.ncb`, `*.opt`, `*.plg`.
- Generated batch output files such as `out*.txt`, `ki.txt`, and `stares.txt`.

## Source Alignment Notes

- `5Body/FiveBODY.CPP` imports `fnMy5BodyIntegratorrest2`, while the checked source in `5BodyIntegrator/5BodyIntegrator.cpp` exports `fnMy5BodyIntegrator`.
- The original `FiveBODY.dsp` links to an absolute path for `5bodyintrest2.lib`, but that import library was not present in this folder.
- The retained `5bodyintrest2.dll` is therefore an archival binary dependency rather than a fully rebuildable target from the checked source.
- The README describes the operational `rest2` workflow. The checked DLL wrapper source may represent a related non-`rest2` variant.
