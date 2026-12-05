@ECHO OFF
REM RUN-ALBION.BAT - minimal reconstruction build, run INSIDE DOSBox-X.
REM
REM No CD is needed: C: must be mounted with volume label ALBION (albion.conf
REM does this) and ALBION.EX_ in this directory is the read-only marker that
REM lets the original CD check pass. Start DOSBox-X like:
REM   dosbox-x -conf albion.conf
REM or from the command line:
REM   dosbox-x -noautoexec -c "mount c HDD -label ALBION" -c "c:" -c "RUN-ALBION.BAT"
REM
REM "quiet" is the original engine switch that disables all sound (No_AIL).
REM Capture the mouse with Ctrl+F10 (original engine behaviour).
IF NOT EXIST ALBION.EX_ GOTO nomarker
ALBION.EXE skipintro quiet maxmem 6144
GOTO end
:nomarker
ECHO ALBION.EX_ marker missing - the CD check will fail. See README.txt.
:end
