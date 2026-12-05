# BUILD.md - Building Albion from the reconstructed source

How the reconstruction is compiled and linked into a working DOS/4GW
`ALBION.EXE` using Open Watcom v2 cross-compiling on Linux.

## Result

* **104 game modules** (`SRC/**` + the reconstruction helpers
  `recon_glue.c`, `ail_stub.c`, `PORTSHIM/DBGLOG.C`) + **6 library override
  modules** (`PCLIB32/SRC/...` via `build_obj2.sh`) compile clean with
  `wcc386 -bt=dos -w1 -d2 -od -5r` - the original recipe from
  `PROJECT/SWAPALIA/SRC/MAKEFILE`.
* `ALBION.EXE` (~2.1 MB DOS/4GW LE) links against the original prebuilt
  libraries `LIB/PCBASE.LIB`, `LIB/BBMEM.LIB`, `LIB/3DM.LIB`,
  `LIB/ZOOMFUNC.LIB` - plus `ail_stub.c`, an audio support stub: audio is
  not supported in this build, and the engine runs with the original
  `quiet` switch.

## Prerequisites

* Open Watcom v2 at `$WATCOM` (Linux `binl64` tools used to cross-compile).
* The source tree as published here (CP850 + CRLF files - edit with care).

## Build steps

```sh
export WATCOM=/path/to/watcom
bash build.sh        # compiles SRC/**  -> build/obj/*.obj
bash build_obj2.sh   # compiles the PCLIB32 overrides -> build/obj2/*.obj
bash link_dbg.sh     # links build/ALBION.EXE
```

### Why `build_obj2.sh` exists

Two groups of original sources must be compiled from source and linked
**ahead of** the prebuilt libraries so their definitions win:

* the BBMEM memory-grabber modules - the shipped `BBMEM.LIB` in the archive
  denies every allocation request (mid-refactor snapshot state);
* `BBSYSTEM.C` - contains `Mouse_handler` and the documented mouse fallback.

`link.sh` (without the obj2 overrides) still exists for experiments.

## Run bundle

```sh
bash make_bundle.sh /path/to/output-dir
```

Assembles `HDD/` with: the freshly built `ALBION.EXE`, retail CD data
(your own copy of the game's `XLDLIBS`/`DOS4GW.EXE`), a
DOSBox-X config (`albion.conf`), and `run-albion.sh`. Audio is not
supported, so no sound drivers are needed or copied.

No CD or ISO is needed at runtime: the original, unmodified CD check in
`SRC/XFTYPES.C` passes because `C:` is mounted with volume label `ALBION`,
the game directory carries a read-only `ALBION.EX_` marker, and
`SETUP.INI` sets `SOURCE_PATH=.\`.

The engine is started as `ALBION.EXE skipintro quiet maxmem 6144`
(`quiet` is the original `No_AIL` switch - audio is never initialised).

## Notes

* Source files are CP850-encoded with CRLF line endings; the build does not
  touch them.
* `ERROR.LOG` in the game directory should stay empty during a healthy run.
* The shareware demo data set works with the same engine when `SETUP.INI`
  contains `DEMO=Y` (its `XLDLIBS` is flat, no `INITIAL/CURRENT` split).
