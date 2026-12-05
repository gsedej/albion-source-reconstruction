#!/bin/bash
# Link ALBION.EXE (original MAKEFILE recipe) via a wlink response file.
export WATCOM=/home/ocuser/watcom
export PATH=$WATCOM/binl64:$PATH
export LIB="$WATCOM/lib386/dos:$WATCOM/lib386"
ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT" || exit 1

# Objects compiled from source. ZOOMFUNC excluded: ZOOMFUNC.C references
# asm/data companions (ZOOMFUNC_DESTCLIP*, _ZOOM_BLOCK_) whose source was
# never archived, so the original pre-built ZOOMFUNC.LIB is linked instead.
OBJS=$(ls build/obj/*.obj | grep -v '/ZOOMFUNC.obj')

{
  echo "system dos4g"
  echo "debug all"
  echo "op caseexact"
  echo "op stack=16k"
  echo "op cache"
  echo "file {"
  for o in $OBJS; do echo "  $o"; done
  echo "}"
  echo "library {"
  echo "  $ROOT/LIB/3DM.LIB"
  echo "  $ROOT/LIB/PCBASE.LIB"
  echo "  $ROOT/LIB/BBMEM.LIB"
  echo "  $ROOT/LIB/ZOOMFUNC.LIB"
  # [RECONSTRUCTION CHANGE 2026-12-05] audio is not supported: ail_stub.c
  # (compiled into build/obj above) satisfies the audio API references.
  echo "}"
  echo "name build/ALBION.EXE"
} > build/albion.lk

wlink @build/albion.lk
echo "wlink exit: $?"
ls -la build/ALBION.EXE 2>/dev/null && echo "=== ALBION.EXE LINKED ==="
