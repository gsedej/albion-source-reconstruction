#!/bin/bash
# [RECONSTRUCTION LINK] Links the game together with the original PCLIB32 sources
# we compile ourselves (build/obj2/*.obj, see build_obj2.sh) placed AHEAD of the
# closed PCBASE.LIB / BBMEM.LIB, so our definitions win over the library
# members. Currently that is:
#   - the memory grabber modules (the prebuilt BBMEM.LIB denies every request)
#   - BBSYSTEM.C compiled from the original source with BB32_DOSAIL
# Normal builds use link.sh.
export WATCOM=/home/ocuser/watcom
export PATH=$WATCOM/binl64:$PATH
export LIB="$WATCOM/lib386/dos:$WATCOM/lib386"
ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT" || exit 1

OBJS=$(ls build/obj/*.obj | grep -v '/ZOOMFUNC.obj')
MOBJS=$(ls build/obj2/*.obj 2>/dev/null)

{
  echo "system dos4g"
  echo "debug all"
  # [RECONSTRUCTION ADDITION 2026-11-26] link map: needed to decode the
  # EXCATCH crash dumps (PORTSHIM/EXCATCH.C) against module addresses.
  echo "op map"
  echo "op caseexact"
  echo "op stack=16k"
  echo "op cache"
  echo "file {"
  # instrumented memory objects FIRST so they take precedence over the libs
  for o in $MOBJS; do echo "  $o"; done
  for o in $OBJS; do echo "  $o"; done
  echo "}"
  echo "library {"
  echo "  $ROOT/LIB/3DM.LIB"
  echo "  $ROOT/LIB/PCBASE.LIB"
  echo "  $ROOT/LIB/BBMEM.LIB"
  echo "  $ROOT/LIB/ZOOMFUNC.LIB"
  # [RECONSTRUCTION CHANGE 2026-12-05] audio is not supported in this
  # build: the engine's audio API references are satisfied by the
  # independently written ail_stub.c (build/obj/ail_stub.obj, in the file
  # list above) instead of a prebuilt audio library.
  echo "}"
  echo "name build/ALBION.EXE"
} > build/albion_dbg.lk

wlink @build/albion_dbg.lk
echo "wlink exit: $?"
ls -la build/ALBION.EXE 2>/dev/null && echo "=== ALBION.EXE LINKED ==="
