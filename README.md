# Albion - Source Reconstruction (branch `Source-reconstruction`)

This branch contains a **compilable reconstruction** of the MS-DOS version of
Albion (Blue Byte, 1995).

**Source of all original code:** the historical Blue Byte archive published by
Jurie Horneman (a Blue Byte developer of Albion) at
**[github.com/jhorneman/albion](https://github.com/jhorneman/albion)** — the
snapshots under `MS-DOS/` there (the `main` branch of this repository when
viewed on a fork) are the sole origin of this tree. Nothing in `SRC/` or
`PCLIB32/` was written from scratch: [PROVENANCE.md](PROVENANCE.md) maps every
file to the exact archive snapshot it matches, and `./verify_provenance.sh`
re-checks that mapping against your own clone of the archive.

See [DISCLAIMER.md](DISCLAIMER.md) for rights information - the Albion rights
are held by Ubisoft Entertainment SA, and this material is published for
educational and historical purposes.

## What you get

* A source tree that **compiles end-to-end with Open Watcom v2** (Linux
  cross-compile -> DOS/4GW target) and produces a working `ALBION.EXE`.
* **The diff against the archive is the documentation.** 280 source files are
  byte-identical to their archive snapshot; 18 files carry minimal, tagged
  changes (build fixes + two functional changes). Every change is listed in
  [PROVENANCE.md](PROVENANCE.md) and marked in-place with
  `[RECONSTRUCTION ADDITION/CHANGE ...]` comments. Run
  `./verify_provenance.sh /path/to/archive` to re-audit.
* A **run bundle** for DOSBox-X (no CD/ISO needed - see below).

## The two functional changes

Everything else vs. the archive is a build fix (flat include paths, one
struct-packing fix, one prototype fix). Only two functional changes exist,
both tagged in place:

1. **Mouse fallback for DOSBox** (`PCLIB32/SRC/BBSYSTEM/BBSYSTEM.C`).
   Measured fact: DOSBox-X never delivers Int33 mickeys to the event
   callback this engine installs, captured or not, so the original relative
   mouse path never moves the cursor there. After 50 consecutive mickey-less
   callbacks, `SYSTEM_SystemTask` drives the cursor from the polled Int33
   absolute position instead, mapped onto the game's mouse clip area. The
   first callback carrying mickeys again (a real DOS mouse driver) hands
   control back to the untouched original path.
2. **Language from SETUP.INI** (`SRC/GAME.C`, +22 lines): reads
   `LANGUAGE=` from `SETUP.INI` instead of the hardcoded default.

## Building

See [BUILD.md](BUILD.md). Short version (Open Watcom v2 at `$WATCOM`):

```sh
bash build.sh && bash build_obj2.sh && bash link_dbg.sh   # -> build/ALBION.EXE
```

## Running

The engine needs game data (an `XLDLIBS\` tree from the retail CD or the
shareware demo). `make_bundle.sh` assembles a ready-to-run DOSBox-X bundle
(retail layout); a prebuilt bundle using the **shareware demo**
(`albion3-v1.37-demo`) is attached to the GitHub Releases of this repository.

Inside DOSBox-X the mouse works **without** window capture (see the fallback
above); `Ctrl+F10` capture also works. The engine runs with the original
`quiet` switch, so no sound device is touched.

## Audio

Audio is not supported in this build: the game runs silent, using the
engine's original `quiet` switch, and no audio backend is included.

## Known engine-version quirks

The newest archive snapshot (221195 = Nov 1995) predates the shipped 1.38
retail build. Visible consequences: the "New game" text still shows the demo
welcome text, and saves made with this engine are rejected by retail 1.38
("Illegal save game file"). These are engine-version differences, not build
problems.

## How this was made

The reconstruction work (build scripts, porting fixes, the mouse fallback,
documentation, testing) was carried out in 2026 by an **AI coding agent**
(OpenCode, model: Halogen Qwen3.8 Flash Next) working under human direction:
setting goals, verifying behaviour in DOSBox-X, and reviewing results. The
publisher of this repository wrote
none of the new code and nevertheless takes full responsibility for this
publication and its contents - rights holders should treat the contact named
via [DISCLAIMER.md](DISCLAIMER.md) as fully accountable.

The game source itself is the original Blue Byte code, unchanged wherever
possible - see [PROVENANCE.md](PROVENANCE.md).

## Layout

| Path | Meaning |
|------|---------|
| `SRC/`, `PCLIB32/SRC/` | game + library C sources (Watcom, CP850+CRLF) |
| `LIB/`, `PCLIB32/LIB/` | headers; `LIB/*.LIB` are the original prebuilt libraries |
| `AIL/` | reconstructed audio API headers (`AIL.H`, `DLL.H`) - audio is not supported in this build |
| `ail_stub.c` | audio support stub (safe no-ops; audio is not supported) |
| `build.sh`, `build_obj2.sh`, `link*.sh` | the reconstruction build |
| `make_bundle.sh`, `bundle-template/` | DOSBox-X run-bundle assembly |
| `PROVENANCE.md` | per-file archive provenance + change list |
| `verify_provenance.sh` | re-run the audit against an archive copy |
| `MAKEFILE`, `ALBION??.MAK`, `MAKEIT.BAT` | original project files (kept for reference) |
