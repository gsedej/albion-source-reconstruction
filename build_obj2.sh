#!/bin/bash
# [RECONSTRUCTION HELPER 2026-11-23]
#
# Builds the "obj2" override modules: original PCLIB32 sources that we compile
# ourselves and place AHEAD of the closed prebuilt libraries at link time (see
# link_dbg.sh). Watcom's linker takes the first definition it sees, so these
# win over the members of PCBASE.LIB / BBMEM.LIB.
#
# Why each module is here:
#   BBMEM/BBMEMVAR.C  \
#   BBMEM/BBMEMCHK.C   } memory grabber: the prebuilt BBMEM.LIB denies every
#   BBMEM/BBMEMALO.C   | request; the original sources work (diagnosed via
#   BBMEM/BBMEM.C     /  DEBUG.TXT).
#   BBBASMEM/BBBASMEM.C
#   BBSYSTEM/BBSYSTEM.C  compiled from the original 221195 source with the
#                        original BB32_DOSAIL switch (the AIL-enabled
#                        configuration the retail PCBASE.LIB was built with),
#                        so the library member's build config is not a guess.
#                        [RECONSTRUCTION CHANGE 2026-12-01] minimal release:
#                        the old mouse-speed override is gone - the file is
#                        now byte-original except include-path fixes.
#
# Mirrors build.sh's compiler options exactly (-bt=dos -w1 -d2 -od -5r).

export WATCOM=/home/ocuser/watcom
export PATH=$WATCOM/binl64:$PATH

ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT" || exit 1

OBJ2=build/obj2
mkdir -p "$OBJ2"

# Same include paths as build.sh, plus the BBMEM internal header dir.
INCS="-i=$WATCOM/h -i=$ROOT/LIB -i=$ROOT/PCLIB32/LIB -i=$ROOT/PCLIB32/LIB/ASMINC -i=$ROOT/PORTSHIM -i=$ROOT/AIL"
INCS="$INCS -i=$ROOT/PCLIB32/SRC/BBMEM/INCLUDE"
COPT="-bt=dos -w1 -d2 -od -5r"

SOURCES="
PCLIB32/SRC/BBMEM/BBMEMVAR.C
PCLIB32/SRC/BBMEM/BBMEMCHK.C
PCLIB32/SRC/BBMEM/BBMEMALO.C
PCLIB32/SRC/BBMEM/BBMEM.C
PCLIB32/SRC/BBBASMEM/BBBASMEM.C
PCLIB32/SRC/BBSYSTEM/BBSYSTEM.C
"

pass=0; fail=0
for src in $SOURCES; do
  base=$(basename "$src" .C)
  # [RECONSTRUCTION ADDITION 2026-11-27] BBSYSTEM compiles with the original
  # BB32_DOSAIL switch (see the #ifdef BB32_DOSAIL blocks in BBSYSTEM.C):
  # when AIL is active, AIL owns the hardware timer and SYSTEM_Init()/
  # SYSTEM_Exit() call Init_AIL_system()/Exit_AIL_system() themselves.
  # Without it AIL's timer was never started and AIL_init_sequence waited
  # forever (measured 2026-11-27: guest sleeping at 0.7% CPU inside the call).
  extra=""
  case "$base" in
    BBSYSTEM) extra="-DBB32_DOSAIL" ;;
  esac
  # Never leave a stale object behind: an old build/obj2/*.obj would be linked
  # silently and look like a successful rebuild.
  rm -f "$OBJ2/$base.obj"
  if wcc386 $COPT $INCS $extra "$src" -fo="$OBJ2/$base.obj" >"$OBJ2/$base.log" 2>&1 \
     && ! grep -q "Error!" "$OBJ2/$base.log"; then
    echo "ok    $src"
    pass=$((pass+1))
  else
    echo "FAIL  $src  (see $OBJ2/$base.log)"
    fail=$((fail+1))
  fi
done

echo ""
echo "=== obj2 summary: $pass ok, $fail failed ==="
[ "$fail" -eq 0 ]
