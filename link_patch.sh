#!/bin/bash
# [RECONSTRUCTION LINK] Links the game together with the original PCLIB32 sources
# we compile ourselves (build/obj2/*.obj, see build_obj2.sh) placed AHEAD of the
# closed PCBASE.LIB / BBMEM.LIB, so our definitions win over the library
# members. Currently that is:
#   - the memory grabber modules (the prebuilt BBMEM.LIB denies every request)
#   - BBSYSTEM.C, which contains Mouse_handler - needed for the mouse-speed fix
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
  echo "  $ROOT/AIL/AILP.LIB"
  echo "}"
  echo "name build/ALBIONPP.EXE"
} > build/albion_dbg.lk

wlink @build/albion_dbg.lk
echo "wlink exit: $?"
ls -la build/ALBIONP.EXE 2>/dev/null && echo "=== ALBION.EXE LINKED (instrumented) ==="
