#!/bin/sh
# run-albion.sh - launcher for the MINIMAL Albion reconstruction build
#
# The engine runs silent: the original `quiet` command-line switch (MAIN.C
# Main_commands -> No_AIL = TRUE), so no sound driver is ever initialised.
#
# The mouse works WITHOUT capturing the DOSBox window (-M 1): a minimal
# change in BBSYSTEM.C maps the Int33 absolute position onto the game
# cursor whenever no mickeys arrive (uncaptured). Ctrl+F10 captures and the
# original relative-mickey path takes over unchanged.
#
# No CD/ISO is needed: the bundle carries a read-only ALBION.EX_ marker and
# C: is mounted with volume label ALBION, so the original, unmodified CD
# check in XFTYPES.C passes on the HDD install (see SETUP.INI).

dosbox-x -conf albion.conf -noautoexec \
  -c "mount c HDD -label ALBION" \
  -c "c:" \
  -c "ALBION.EXE skipintro quiet maxmem 6144"
