#!/bin/bash
# [RECONSTRUCTION BUNDLE BUILDER]
#
# Assembles a runnable DOS bundle:
#   - ALBION.EXE      from this source tree (full rebuild, minimal link)
#   - data            from the FULL retail 1.38 CD image copy
#   - scripts/conf    from bundle-template/
#
# Data source, and why:
#   Albion-original-game/CD/ALBION   == "Albion full version 1.38 English"
#   (VERSION.TXT). Verified byte-identical to the archive.org CD backup in
#   release-versions/archive-org-backup for the libraries sampled
#   (MAPTEXT3.XLD, MAPDATA2.XLD, EVNTTXT0.XLD).
#
#   Albion-original-game/XLDLIBS (560K, only CURRENT/INITIAL/PALETTE*) is NOT a
#   usable data set, and release-versions/demo/... is the shareware demo.
#   Neither is used here.
#
# usage: ./make_bundle.sh <output-dir>
set -e
cd "$(dirname "$0")" || exit 1
ROOT="$PWD"
OUT="${1:?usage: make_bundle.sh <output-dir>}"

DATA="$ROOT/../Albion-original-game/CD/ALBION"
VIDEO_HIST="$ROOT/../albion-historical/albion/Albion-backup-2/Albion-backup-2/VERSIONS/OLDALIAS/FULL.E/ALBION/VIDEO"
TEMPLATE="$ROOT/bundle-template"

[ -d "$DATA/XLDLIBS" ] || { echo "missing data: $DATA"; exit 1; }

echo "=== 1/4 full rebuild ==="
bash build.sh | tail -3
echo "=== 2/4 obj2 overrides (memory modules) ==="
bash build_obj2.sh | tail -3
echo "=== 3/4 link ==="
bash link_dbg.sh | tail -2

echo "=== 4/4 assembling $OUT ==="
mkdir -p "$OUT/HDD"
H="$OUT/HDD"

# --- retail data -----------------------------------------------------------
cp -r "$DATA/XLDLIBS" "$H/"
# [RECONSTRUCTION CHANGE 2026-12-05] audio is not supported in this build,
# so no sound drivers are copied to the bundle: the engine runs with
# `quiet` and never loads them.
cp    "$DATA/DOS4GW.EXE" "$H/"
mkdir -p "$H/VIDEO"
cp "$DATA/VIDEO/CREDITS.SMK" "$DATA/VIDEO/SMACKPLY.EXE" "$H/VIDEO/" 2>/dev/null || true
# The CD copy of INTRO.SMK is a 580-byte stub; the historical archive has the
# real one. Still skipped at runtime with "skipintro".
[ -f "$VIDEO_HIST/INTRO.SMK" ] && cp "$VIDEO_HIST/INTRO.SMK" "$H/VIDEO/"

# --- our build -------------------------------------------------------------
cp build/ALBION.EXE "$H/ALBION.EXE"

# --- writable state --------------------------------------------------------
# XLDLIBS\CURRENT must exist and be writable: "New game" copies INITIAL into it.
rm -rf "$H/XLDLIBS/CURRENT" 2>/dev/null || true
cp -r "$H/XLDLIBS/INITIAL" "$H/XLDLIBS/CURRENT"
mkdir -p "$H/SAVES"
# [RECONSTRUCTION ADDITION 2026-11-25] Ship the test save games so they do not
# have to be copied into every bundle by hand. Source of truth is
# bundle-saves/ (SAVE.001 "aaa" and SAVE.100, made with this engine).
if [ -d "$ROOT/bundle-saves" ]; then
    cp "$ROOT"/bundle-saves/SAVE.* "$H/SAVES/" 2>/dev/null || true
fi

# Albion's own setup file. SOURCE_PATH=.\ makes the game directory the second
# data path; together with the read-only ALBION.EX_ marker below and the
# volume label ALBION that albion.conf/run-albion.sh mount gives to C:, the
# ORIGINAL, unmodified CD check in XFTYPES.C passes:
#   Search_second_data_path(): chdir(.\) ok, XLDLIBS\ exists,
#     open("ALBION.EX_", O_WRONLY) -> EACCES (read-only marker) -> accepted
#   Check_CD(): findfirst("ALBION", _A_VOLID) -> volume label matches
# Measured 2026-12-03: the real 1.38 ISO cannot satisfy this check (it ships
# neither an ALBION\ subfolder nor ALBION.EX_, and DOSBox-X's ISO 9660
# opendir() fails Directory_exists), which is why retail 1.38 itself only
# checks the volume label. This keeps XFTYPES.C 100% original AND needs no
# CD/ISO at all. LANGUAGE=2 is English (read in BBMAIN).
cat > "$H/SETUP.INI" <<'INI'
[SYSTEM]
VESA=N
FPU=Y
SOURCE_PATH=.\
LANGUAGE=2
[ALBION]
MIDI_VOLUME=127
DIGI_VOLUME=127
3D_WINDOW_SIZE=100
COMBAT_DETAIL_LEVEL=5
COMBAT_MESSAGE_SPEED=8
SAVED_GAME_NR=100
INI

# The CD-check marker (see SETUP.INI comment): a read-only ALBION.EX_.
# DOSBox-X maps the host write permission to the DOS read-only attribute,
# so open(O_WRONLY) returns EACCES exactly like a real CD.
chmod 644 "$H/ALBION.EX_" 2>/dev/null || true
printf 'Albion reconstruction: read-only marker so the original CD check passes on the HDD install.\r\n' > "$H/ALBION.EX_"
chmod 444 "$H/ALBION.EX_"

# [RECONSTRUCTION CHANGE 2026-12-01] minimal release: no DIG.INI/MDI.INI, no
# MIDI presets, no AILSAMP test binaries. The engine runs with the original
# `quiet` switch, so AIL is never initialised and the AIL .INI files are not
# read (the retail CD ships driver FILES only; the .INI files were written by
# SETSOUND.EXE during installation).

# --- launchers -------------------------------------------------------------
cp "$TEMPLATE/albion.conf" "$TEMPLATE/run-albion.sh" "$OUT/"
cp "$TEMPLATE/RUN-ALBION.BAT" "$OUT/" 2>/dev/null || true
chmod +x "$OUT/run-albion.sh" 2>/dev/null || true
[ -f "$TEMPLATE/README.txt" ] && cp "$TEMPLATE/README.txt" "$OUT/"
[ -f "$TEMPLATE/KNOWN-ISSUES.txt" ] && cp "$TEMPLATE/KNOWN-ISSUES.txt" "$OUT/"

# [RECONSTRUCTION CHANGE 2026-11-29] release cleanliness: do NOT ship
# pre-created DEBUG.TXT/ERROR.LOG; the game creates them when it needs them.
echo
echo "done: $OUT"
du -sh "$H"
