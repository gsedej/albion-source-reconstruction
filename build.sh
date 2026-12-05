#!/bin/bash
# Albion reconstruction build harness (Linux cross-compile -> DOS, Open Watcom v2)
# Mirrors the original PROJECT/SWAPALIA/SRC/MAKEFILE recipe:
#   Compiler: wcc386 /w1 /d2 /od /5r   (debugging mode, register calling convention)
#   Linker:   wlink SYSTEM DOS4G ...
# Pre-built closed-source libs (PCBASE/BBMEM/3DM/AIL) are linked as-is, exactly
# as the original build did.

export WATCOM=/home/ocuser/watcom
export PATH=$WATCOM/binl64:$PATH

ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT" || exit 1

OBJ=build/obj
mkdir -p "$OBJ" build/lib

# Include search paths (original: WATCOM\H;PCLIB32\LIB;ALBION\LIB;AIL)
INCS="-i=$WATCOM/h -i=$ROOT/LIB -i=$ROOT/PCLIB32/LIB -i=$ROOT/PCLIB32/LIB/ASMINC -i=$ROOT/PORTSHIM -i=$ROOT/AIL"
# Game source subdirs also hold headers (e.g. SRC/TEXT/TEXTVAR.H)
for d in SRC SRC/EXTRA SRC/UI SRC/TEXT SRC/COMMAGIC SRC/COMBAT SRC/MAP SRC/ZOOMFUNC; do
  INCS="$INCS -i=$ROOT/$d"
done
COPT="-bt=dos -w1 -d2 -od -5r"
# [RECONSTRUCTION ADDITION 2026-11-23] The original SRC/MAKEFILE supplied the
# version number on the compiler command line:
#   albion-historical/.../051195/ALBION/SRC/MAKEFILE line 12-13:
#       Version_nr = 1 / Subversion_nr = 8
#   line 196: -dALBION_VERSION_NR=$(Version_nr) -dALBION_SUBVERSION_NR=$(Subversion_nr)
# Without them SRC/VERSION.C falls back to 0, which is why ERROR.LOG used to
# print "Albion v0.00". This does not affect save loading: SRC/SAVELOAD.C only
# rejects a save whose stored version is GREATER than the engine's.
COPT="$COPT -dALBION_VERSION_NR=1 -dALBION_SUBVERSION_NR=8"

compile_one() {
  local src="$1"
  local base
  base=$(basename "$src" .C)
  base=${base%.c}   # [RECONSTRUCTION CHANGE 2026-11-25] recon_glue.c is lowercase
  local out="$OBJ/$base.obj"
  if wcc386 $COPT $INCS "$src" -fo="$out" >"$OBJ/$base.log" 2>&1; then
    if grep -q "Error!" "$OBJ/$base.log"; then
      echo "FAIL  $src"
    else
      echo "ok    $src"
    fi
  else
    echo "FAIL  $src"
  fi
}

# Collect sources: SRC root + subdirs (TEXT, COMMAGIC, ZOOMFUNC included).
# COMMAG5.C is excluded: it is NOT in the original makefile (build uses COMMAG0-4 + COMMSUB).
# [RECONSTRUCTION CHANGE 2026-12-01] minimal release: the sound-debugging
# scaffolding (PORTSHIM/EXCATCH.C + PMEXC6.ASM, EIPSAM.C, LPTBEACON.C,
# MDIPATCH.C, PMEIP8.ASM, PMEXCN.ASM) is OUT of the build. Only two helper
# files remain: PORTSHIM/DBGLOG.C (inert logging shim, see DBGLOG.H switch,
# needed because recon_glue.c includes it) and recon_glue.c (the AIL host
# layer; never called at runtime because the game runs with the original
# `quiet` switch, No_AIL = TRUE).
# [RECONSTRUCTION ADDITION 2026-12-05] ail_stub.c: audio support stub -
# audio is not supported in this build (see the file header).
mapfile -t SOURCES < <( { find SRC -name "*.C" ! -name "COMMAG5.C"; echo PORTSHIM/DBGLOG.C; echo ail_stub.c; echo recon_glue.c; } | sort)

pass=0; fail=0
for s in "${SOURCES[@]}"; do
  if compile_one "$s"; then :; fi
done

echo ""
echo "=== Summary ==="
ok=$(grep -L "Error!" "$OBJ"/*.log 2>/dev/null | wc -l)
err=$(grep -l "Error!" "$OBJ"/*.log 2>/dev/null | wc -l)
echo "compiled clean: $ok"
echo "with errors:    $err"
# [RECONSTRUCTION CHANGE 2026-11-26] exit non-zero when any module failed:
# callers chain "build.sh && link.sh", and a silent compile error used to
# leave a STALE .obj in the link (measured 2026-11-26: a SAVELOAD.C error
# still produced a "successful" bundle without the change).
[ "$err" -eq 0 ] || exit 1
