ALBION reconstruction - MINIMAL build (albion-minimal)
======================================================

What this is
------------
A faithful reconstruction of the original 1995 Blue Byte DOS game ALBION,
built from the source snapshot Blue Byte engineer Jurie Horneman published
at https://github.com/jhorneman/albion (engine v0.76, snapshot 051195 with
later files merged per PROVENANCE.md). This "minimal" build keeps the
original code as untouched as possible: the engine sources are byte-identical
to the archive except for a small, documented set of compile fixes (see
PROVENANCE.md / MINIMAL-PLAN.md in the source tree). It runs SILENT: the
original `quiet` command-line switch disables all sound (this is original
engine behaviour). Audio is not supported in this build.

It is compiled with Open Watcom 2 (debug-mode flags mirroring the original
makefile) and runs in DOSBox-X.

Rights
------
ALBION and all game data are property of Ubisoft. This is an unofficial,
non-commercial reconstruction of already-published source code; the game
data itself is NOT included in this bundle beyond what Jurie's archive and
your own legally acquired copy provide. If you are the rights holder and
want anything removed, just ask (see the source repository).

How to run
----------
Requires DOSBox-X (https://dosbox-x.com).

  Linux:   ./run-albion.sh
  DOS/Win: start DOSBox-X with albion.conf, then RUN-ALBION.BAT

No CD or ISO is needed: the game directory carries a read-only ALBION.EX_
marker and C: is mounted with volume label ALBION, so the original,
unmodified CD check passes on the HDD install.

Inside the game: the mouse works WITHOUT capturing the DOSBox-X window,
and also while captured (Ctrl+F10). The original engine moved its cursor
only from Int33 relative mickeys, which DOSBox-X never delivers to this
game's mouse callback; a minimal, documented change in BBSYSTEM.C falls
back to the absolute Int33 position (from the same poll that reads the
buttons) whenever no mickeys arrive. On a real DOS mouse driver the
untouched original relative path keeps full control.

Bundle contents
---------------
  HDD\ALBION.EXE      the reconstructed engine (this project)
  HDD\DOS4GW.EXE      the period-correct DOS4GW extender (from the CD)
  HDD\XLDLIBS\        game data
  HDD\SETUP.INI       engine setup (SOURCE_PATH=.\, LANGUAGE=2 English)
  HDD\ALBION.EX_      read-only marker for the original CD check
  HDD\SAVES\          two test saves made with this engine
  albion.conf         DOSBox-X configuration
  run-albion.sh       Linux launcher
  RUN-ALBION.BAT      launcher for use inside DOSBox-X

Building from source
--------------------
  ./make_bundle.sh <output-dir>     (Open Watcom 2 needed; see BUILD.md)

Status and known issues: see KNOWN-ISSUES.txt.
