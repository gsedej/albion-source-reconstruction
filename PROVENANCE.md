# PROVENANCE.md - Source File Origins

Every source file in this reconstruction and the historical snapshot it matches.

All original code originates from the Blue Byte archive published at
[github.com/jhorneman/albion](https://github.com/jhorneman/albion).
Snapshot paths below are relative to a local clone of that repository;
run `verify_provenance.sh` to re-run this audit against your own clone.

Suffixes: **B** = full backup (incl. ALBION.EXE), **D** = data/assets only.

Comparison: all `0x1A` DOS EOF marker bytes stripped, trailing whitespace
and trailing blank lines normalized, MD5-hashed.

## Snapshot timeline (oldest -> newest)

| Date | Folder | Notes |
|------|--------|-------|
| 1994-07-20 | `200794` |  |
| 1994-08-09 | `090894` |  |
| 1994-08-29 | `290894` |  |
| 1994-09-09 | `090994` |  |
| 1994-09-09 | `090994B` | full backup |
| 1995-06-02 | `020695` |  |
| 1995-06-26 | `260695` |  |
| 1995-07-12 | `120795` |  |
| 1995-07-23 | `230795` |  |
| 1995-07-27 | `270795` |  |
| 1995-07-27 | `270795D` | data/assets |
| 1995-08-21 | `210895` |  |
| 1995-09-15 | `150995` |  |
| 1995-09-30 | `300995` |  |
| 1995-10-12 | `121095` |  |
| 1995-10-12 | `121095D` | data/assets |
| 1995-11-05 | `051195` |  |
| 1995-11-22 | `221195` |  |

## Summary (audit of 2026-12-05)

- **281** files byte-identical to an archive snapshot
- **18** files modified, each with a minimal tagged reason (table below)
- **665** files not present in the archive (build scripts, docs,
  bundle tooling, AIL link libraries) - categorized below

## Modified files

| File | Base snapshot | Change |
|------|---------------|--------|
| `LIB/BBOPM.H` | `221195` | 1-byte struct packing for struct OPM so our view matches the prebuilt PCBASE.LIB binaries (documented in-file) |
| `LIB/MAIN.H` | `221195` | extern No_AIL replaces No_sound_flag/No_video_flag (matches MAIN.C's actual variables) |
| `LIB/SCROLL.H` | `221195` | Init_scroll prototype matched to SCROLL.C's definition (archived header/source disagree; SCROLL.C unchanged) |
| `PCLIB32/LIB/PCLIB32.H` | `221195` | comment out BBTPACK.H/BBLBLOAD.H includes (files not in the archive) |
| `PCLIB32/SRC/BBDOS/BBDOS.C` | `221195` | flat include path; <sys\types.h>,<sys\stat.h> -> <dos.h>,<fcntl.h> |
| `PCLIB32/SRC/BBDSA/BBDSA.C` | `221195` | flat include path (1 line) |
| `PCLIB32/SRC/BBEVENT/BBEVENT.C` | `221195` | flat include paths (2 lines) |
| `PCLIB32/SRC/BBLBM/BBLBM.C` | `221195` | #define BYTEPIXEL + <PCBASE.H> include (needed by the archived sources) |
| `PCLIB32/SRC/BBLBM/BBTGA.C` | `221195` | include fixes (PCLIBHI.h not in archive -> LBMINTRN.H) |
| `PCLIB32/SRC/BBMEM/BBMEM.C` | `051195` | flat include path (1 line). NOTE: base is 051195, not 221195 - the 221195 version has a multi-area free-on-error rewrite the archive's own BBMEM.LIB was not built from |
| `PCLIB32/SRC/BBMEM/BBMEMALO.C` | `221195` | flat include path (1 line) |
| `PCLIB32/SRC/BBMEM/BBMEMCHK.C` | `221195` | flat include path (1 line) |
| `PCLIB32/SRC/BBMEM/BBMEMVAR.C` | `221195` | flat include path (1 line) |
| `PCLIB32/SRC/BBMTH/BBMTH.C` | `221195` | flat include path (1 line) |
| `PCLIB32/SRC/BBOPM/BBOPM.C` | `221195` | flat include paths (3 lines) |
| `PCLIB32/SRC/BBSYSTEM/BBSYSTEM.C` | `221195` | flat include paths (3 lines) + FUNCTIONAL: Int33 absolute-position mouse fallback for DOSBox, tagged [RECONSTRUCTION ADDITION 2026-12-05] |
| `PCLIB32/SRC/BBSYSTEM/STDMOUSP.C` | `221195` | flat include path (1 line) |
| `SRC/GAME.C` | `051195` | FUNCTIONAL: read LANGUAGE from SETUP.INI, tagged [RECONSTRUCTION ADDITION 2026-11-23] (+22 lines) |

## Files identical to a snapshot

| File | Snapshot |
|------|----------|
| `ALBION01.MAK` | `` |
| `ALBION02.MAK` | `` |
| `ALBION03.MAK` | `` |
| `ALBION04.MAK` | `` |
| `ALBION05.MAK` | `` |
| `ALBION06.MAK` | `` |
| `ALBION07.MAK` | `` |
| `ALBION08.MAK` | `` |
| `ALBION09.MAK` | `` |
| `ALBION10.MAK` | `` |
| `ALBION11.MAK` | `` |
| `ALBION12.MAK` | `` |
| `LIB/2D_COLL.H` | `221195` |
| `LIB/2D_DISPL.H` | `221195` |
| `LIB/2D_MAP.H` | `221195` |
| `LIB/2D_PATH.H` | `221195` |
| `LIB/3DCOMMON.H` | `221195` |
| `LIB/3DM.H` | `221195` |
| `LIB/3DM.LIB` | `121095` |
| `LIB/3D_MAP.H` | `221195` |
| `LIB/3D_MOVE.H` | `221195` |
| `LIB/3D_PREP.H` | `221195` |
| `LIB/3D_SEL.H` | `221195` |
| `LIB/AIL.LIB` | `` |
| `LIB/ALBION.H` | `221195` |
| `LIB/ANIMATE.H` | `221195` |
| `LIB/APRES.H` | `221195` |
| `LIB/AUTOMAP.H` | `221195` |
| `LIB/BATFORM.H` | `221195` |
| `LIB/BBBASMEM.H` | `221195` |
| `LIB/BBDEF.H` | `221195` |
| `LIB/BBDOS.H` | `221195` |
| `LIB/BBDSA.H` | `221195` |
| `LIB/BBERROR.H` | `221195` |
| `LIB/BBEVENT.H` | `221195` |
| `LIB/BBEXTRDF.H` | `221195` |
| `LIB/BBLBM.H` | `221195` |
| `LIB/BBMEM.H` | `221195` |
| `LIB/BBMEM.LIB` | `` |
| `LIB/BBMISC.H` | `221195` |
| `LIB/BBMTH.H` | `221195` |
| `LIB/BBSYSTEM.H` | `221195` |
| `LIB/BOOLREQ.H` | `221195` |
| `LIB/BUTTONS.H` | `221195` |
| `LIB/CAMP.H` | `221195` |
| `LIB/CHEST.H` | `221195` |
| `LIB/COLOURS.H` | `221195` |
| `LIB/COMACTS.H` | `221195` |
| `LIB/COMBAT.H` | `221195` |
| `LIB/COMBVAR.H` | `221195` |
| `LIB/COMMAGIC.H` | `221195` |
| `LIB/COMMSUB.H` | `221195` |
| `LIB/COMOBS.H` | `221195` |
| `LIB/COMSHOW.H` | `221195` |
| `LIB/CONTROL.H` | `221195` |
| `LIB/DIAGNOST.H` | `221195` |
| `LIB/DIALOGUE.H` | `221195` |
| `LIB/DOOR.H` | `221195` |
| `LIB/EVELOGIC.H` | `221195` |
| `LIB/EVENTS.H` | `221195` |
| `LIB/EXAMITEM.H` | `221195` |
| `LIB/FASTFLC.H` | `221195` |
| `LIB/FINDCOL.H` | `221195` |
| `LIB/FLC.H` | `221195` |
| `LIB/FLCVAR.H` | `221195` |
| `LIB/FONT.H` | `221195` |
| `LIB/GAME.H` | `221195` |
| `LIB/GAMETEXT.H` | `221195` |
| `LIB/GAMETIME.H` | `221195` |
| `LIB/GAMEVAR.H` | `221195` |
| `LIB/GFXFUNC.H` | `221195` |
| `LIB/GOLDFOOD.H` | `221195` |
| `LIB/GRAPHICS.H` | `221195` |
| `LIB/HDOB.H` | `221195` |
| `LIB/ICCHANGE.H` | `221195` |
| `LIB/INPUT.H` | `221195` |
| `LIB/INPUTNR.H` | `221195` |
| `LIB/INVENTO.H` | `221195` |
| `LIB/INVITEMS.H` | `221195` |
| `LIB/INVLEFT.H` | `221195` |
| `LIB/ITEMLIST.H` | `221195` |
| `LIB/ITEMSEL.H` | `221195` |
| `LIB/ITMLOGIC.H` | `221195` |
| `LIB/MAGIC.H` | `221195` |
| `LIB/MAINMENU.H` | `221195` |
| `LIB/MAP.H` | `221195` |
| `LIB/MAP_PUM.H` | `221195` |
| `LIB/MEMBRSEL.H` | `221195` |
| `LIB/MERCHANT.H` | `221195` |
| `LIB/MONDISP.H` | `300995` |
| `LIB/MONLOGIC.H` | `221195` |
| `LIB/MUSIC.H` | `121095` |
| `LIB/NPCS.H` | `221195` |
| `LIB/NPCSOUND.H` | `221195` |
| `LIB/PCBASE.H` | `221195` |
| `LIB/PCBASE.LIB` | `` |
| `LIB/PCLIB32.H` | `221195` |
| `LIB/PLACES.H` | `221195` |
| `LIB/POPUP.H` | `221195` |
| `LIB/PRTLOGIC.H` | `221195` |
| `LIB/QUERMOD.H` | `221195` |
| `LIB/SAVELOAD.H` | `221195` |
| `LIB/SCRIPT.H` | `221195` |
| `LIB/SCROLBAR.H` | `221195` |
| `LIB/SELWIN.H` | `221195` |
| `LIB/SORT.H` | `221195` |
| `LIB/SOUND.H` | `221195` |
| `LIB/SPECITEM.H` | `221195` |
| `LIB/SPELLS.H` | `221195` |
| `LIB/STATAREA.H` | `221195` |
| `LIB/TACTICAL.H` | `221195` |
| `LIB/TEXT.H` | `221195` |
| `LIB/TEXT.LIB` | `` |
| `LIB/TEXTWIN.H` | `221195` |
| `LIB/USERFACE.H` | `221195` |
| `LIB/VERSION.H` | `221195` |
| `LIB/XFTYPES.H` | `221195` |
| `LIB/XLOAD.H` | `221195` |
| `LIB/ZOOMFUNC.H` | `221195` |
| `LIB/ZOOMFUNC.LIB` | `121095` |
| `MAKEIT.BAT` | `` |
| `NOMAKEIT.BAT` | `` |
| `PCLIB32/LIB/ASMINC/BB_INL_A.H` | `221195` |
| `PCLIB32/LIB/BBBASMEM.H` | `051195` |
| `PCLIB32/LIB/BBDEF.H` | `221195` |
| `PCLIB32/LIB/BBDOS.H` | `221195` |
| `PCLIB32/LIB/BBDSA.H` | `221195` |
| `PCLIB32/LIB/BBERROR.H` | `221195` |
| `PCLIB32/LIB/BBEVENT.H` | `221195` |
| `PCLIB32/LIB/BBEXTRDF.H` | `221195` |
| `PCLIB32/LIB/BBLBM.H` | `221195` |
| `PCLIB32/LIB/BBMEM.H` | `051195` |
| `PCLIB32/LIB/BBMISC.H` | `221195` |
| `PCLIB32/LIB/BBMTH.H` | `221195` |
| `PCLIB32/LIB/BBOPM.H` | `221195` |
| `PCLIB32/LIB/BBSYSTEM.H` | `221195` |
| `PCLIB32/LIB/PCBASE.H` | `221195` |
| `PCLIB32/SRC/BBBASMEM/BBBASMEM.C` | `221195` |
| `PCLIB32/SRC/BBDOS/INCLUDE/DOSINTRN.H` | `221195` |
| `PCLIB32/SRC/BBDOS/MAKE.BAT` | `221195` |
| `PCLIB32/SRC/BBDOS/MAKEFILE` | `221195` |
| `PCLIB32/SRC/BBDOS/STATUS.ME` | `051195` |
| `PCLIB32/SRC/BBDSA/DSA_ARB.ASM` | `221195` |
| `PCLIB32/SRC/BBDSA/DSA_ASS.ASM` | `221195` |
| `PCLIB32/SRC/BBDSA/INCLUDE/DSAINTRN.H` | `221195` |
| `PCLIB32/SRC/BBDSA/MAKE.BAT` | `221195` |
| `PCLIB32/SRC/BBDSA/MAKEFILE` | `221195` |
| `PCLIB32/SRC/BBDSA/STATUS.ME` | `051195` |
| `PCLIB32/SRC/BBERROR/BBERROR.C` | `221195` |
| `PCLIB32/SRC/BBERROR/MAKE.BAT` | `221195` |
| `PCLIB32/SRC/BBERROR/MAKEFILE` | `221195` |
| `PCLIB32/SRC/BBERROR/STATUS.ME` | `051195` |
| `PCLIB32/SRC/BBEVENT/INCLUDE/BLVINTRN.H` | `221195` |
| `PCLIB32/SRC/BBEVENT/MAKE.BAT` | `221195` |
| `PCLIB32/SRC/BBEVENT/MAKEFILE` | `221195` |
| `PCLIB32/SRC/BBEVENT/STATUS.ME` | `051195` |
| `PCLIB32/SRC/BBLBM/BBTGA.ERR` | `051195` |
| `PCLIB32/SRC/BBLBM/INCLUDE/LBMINTRN.H` | `221195` |
| `PCLIB32/SRC/BBLBM/MAKE.BAT` | `221195` |
| `PCLIB32/SRC/BBLBM/MAKEFILE` | `221195` |
| `PCLIB32/SRC/BBLBM/MAKEFILE.HI` | `221195` |
| `PCLIB32/SRC/BBLBM/MAKEHI.BAT` | `221195` |
| `PCLIB32/SRC/BBLBM/STATUS.ME` | `051195` |
| `PCLIB32/SRC/BBMEM/INCLUDE/BBMEMVAR.H` | `221195` |
| `PCLIB32/SRC/BBMEM/MAKE.BAT` | `221195` |
| `PCLIB32/SRC/BBMEM/MAKEFILE` | `051195` |
| `PCLIB32/SRC/BBMEM/STATUS.ME` | `051195` |
| `PCLIB32/SRC/BBMTH/INCLUDE/MTHINTRN.H` | `221195` |
| `PCLIB32/SRC/BBMTH/MAKE.BAT` | `221195` |
| `PCLIB32/SRC/BBMTH/MAKEFILE` | `221195` |
| `PCLIB32/SRC/BBMTH/MAKEFILE.BAK` | `051195` |
| `PCLIB32/SRC/BBMTH/MTH_ASS.ASM` | `221195` |
| `PCLIB32/SRC/BBMTH/SINTAB.C` | `221195` |
| `PCLIB32/SRC/BBMTH/STATUS.ME` | `051195` |
| `PCLIB32/SRC/BBMTH/TANTAB.C` | `221195` |
| `PCLIB32/SRC/BBOPM/FNT_ASS.ASM` | `221195` |
| `PCLIB32/SRC/BBOPM/INCLUDE/FNTINTRN.H` | `221195` |
| `PCLIB32/SRC/BBOPM/INCLUDE/OPMINTRN.H` | `221195` |
| `PCLIB32/SRC/BBOPM/MAKE.BAT` | `221195` |
| `PCLIB32/SRC/BBOPM/MAKEFILE` | `221195` |
| `PCLIB32/SRC/BBOPM/OPM_ASS.ASM` | `221195` |
| `PCLIB32/SRC/BBOPM/OPM_ASS.TAB` | `221195` |
| `PCLIB32/SRC/BBOPM/STATUS.ME` | `051195` |
| `PCLIB32/SRC/BBSYSTEM/INCLUDE/SYSINTRN.BAK` | `051195` |
| `PCLIB32/SRC/BBSYSTEM/INCLUDE/SYSINTRN.H` | `221195` |
| `PCLIB32/SRC/BBSYSTEM/KEYINTRN.C` | `221195` |
| `SRC/ANIMATE.C` | `051195` |
| `SRC/APRES.C` | `051195` |
| `SRC/AUTOMAP.C` | `051195` |
| `SRC/BATFORM.C` | `051195` |
| `SRC/CAMP.C` | `051195` |
| `SRC/CHEST.C` | `051195` |
| `SRC/COMBAT/COMACTS.C` | `221195` |
| `SRC/COMBAT/COMBAT.C` | `221195` |
| `SRC/COMBAT/COMOBS.C` | `221195` |
| `SRC/COMBAT/COMSHOW.C` | `221195` |
| `SRC/COMBAT/MONLOGIC.C` | `221195` |
| `SRC/COMBAT/TACTICAL.C` | `221195` |
| `SRC/COMMAGIC/COMMAG0.C` | `221195` |
| `SRC/COMMAGIC/COMMAG1.C` | `221195` |
| `SRC/COMMAGIC/COMMAG2.C` | `221195` |
| `SRC/COMMAGIC/COMMAG3.C` | `221195` |
| `SRC/COMMAGIC/COMMAG4.C` | `221195` |
| `SRC/COMMAGIC/COMMAG5.C` | `300995` |
| `SRC/COMMAGIC/COMMSUB.C` | `221195` |
| `SRC/DIAGNOST.C` | `051195` |
| `SRC/DIALOGUE.C` | `051195` |
| `SRC/DOOR.C` | `051195` |
| `SRC/EVELOGIC.C` | `051195` |
| `SRC/EVENTS.C` | `051195` |
| `SRC/EXAMITEM.C` | `051195` |
| `SRC/EXTRA/FASTFLC.C` | `221195` |
| `SRC/EXTRA/FINDCOL.C` | `221195` |
| `SRC/EXTRA/FLC.C` | `221195` |
| `SRC/EXTRA/FLCVAR.C` | `221195` |
| `SRC/EXTRA/GFXFUNC.C` | `221195` |
| `SRC/EXTRA/HDOB.C` | `221195` |
| `SRC/EXTRA/SCROLL.C` | `221195` |
| `SRC/EXTRA/SORT.C` | `221195` |
| `SRC/EXTRA/XLOAD.C` | `221195` |
| `SRC/GAMETEXT.C` | `051195` |
| `SRC/GAMETIME.C` | `051195` |
| `SRC/GOLDFOOD.C` | `051195` |
| `SRC/GRAPHICS.C` | `051195` |
| `SRC/INVENTO.C` | `051195` |
| `SRC/INVITEMS.C` | `051195` |
| `SRC/INVLEFT.C` | `051195` |
| `SRC/ITMLOGIC.C` | `051195` |
| `SRC/MAGIC.C` | `051195` |
| `SRC/MAIN.C` | `051195` |
| `SRC/MAINMENU.C` | `051195` |
| `SRC/MAP/2D_COLL.C` | `221195` |
| `SRC/MAP/2D_DISPL.C` | `221195` |
| `SRC/MAP/2D_MAP.C` | `221195` |
| `SRC/MAP/2D_PATH.C` | `221195` |
| `SRC/MAP/3D_MAP.C` | `221195` |
| `SRC/MAP/3D_MOVE.C` | `221195` |
| `SRC/MAP/3D_PREP.C` | `221195` |
| `SRC/MAP/3D_SEL.C` | `221195` |
| `SRC/MAP/ICCHANGE.C` | `221195` |
| `SRC/MAP/MAP.C` | `221195` |
| `SRC/MAP/MAP_PUM.C` | `221195` |
| `SRC/MAP/SPECITEM.C` | `221195` |
| `SRC/MERCHANT.C` | `051195` |
| `SRC/MUSIC.C` | `121095` |
| `SRC/NPCS.C` | `051195` |
| `SRC/NPCSOUND.C` | `051195` |
| `SRC/PLACES.C` | `051195` |
| `SRC/PRTLOGIC.C` | `051195` |
| `SRC/QUERMOD.C` | `051195` |
| `SRC/SAVELOAD.C` | `051195` |
| `SRC/SCRIPT.C` | `051195` |
| `SRC/SOUND.C` | `051195` |
| `SRC/SPELLS.C` | `051195` |
| `SRC/STATAREA.C` | `051195` |
| `SRC/TEXT/TEXT.C` | `221195` |
| `SRC/TEXT/TEXTCOMM.C` | `221195` |
| `SRC/TEXT/TEXTDISP.C` | `221195` |
| `SRC/TEXT/TEXTGFX.C` | `221195` |
| `SRC/TEXT/TEXTMNG.C` | `221195` |
| `SRC/TEXT/TEXTPROC.C` | `221195` |
| `SRC/TEXT/TEXTVAR.C` | `221195` |
| `SRC/TEXT/TEXTVAR.H` | `221195` |
| `SRC/UI/BOOLREQ.C` | `221195` |
| `SRC/UI/BUTTONS.C` | `221195` |
| `SRC/UI/COLOURS.C` | `221195` |
| `SRC/UI/CONTROL.C` | `221195` |
| `SRC/UI/FONT.C` | `221195` |
| `SRC/UI/INPUT.C` | `221195` |
| `SRC/UI/INPUTNR.C` | `221195` |
| `SRC/UI/ITEMLIST.C` | `221195` |
| `SRC/UI/ITEMSEL.C` | `221195` |
| `SRC/UI/MEMBRSEL.C` | `221195` |
| `SRC/UI/POPUP.C` | `221195` |
| `SRC/UI/SCROLBAR.C` | `221195` |
| `SRC/UI/SELWIN.C` | `221195` |
| `SRC/UI/TEXTWIN.C` | `221195` |
| `SRC/UI/USERFACE.C` | `221195` |
| `SRC/VERSION.C` | `051195` |
| `SRC/XFTYPES.C` | `051195` |
| `SRC/ZOOMFUNC/ZOOMFUNC.C` | `221195` |

## New files (not in the archive)

### Build infrastructure (reconstruction-authored)

- `.gitignore`
- `build.sh`
- `build_obj2.sh`
- `link.sh`
- `link_dbg.sh`
- `link_patch.sh`

### Case-compatibility files (build infrastructure)

For every `.H` header, a lowercase `.h` symlink points at it (256 links
under `LIB/` and `PCLIB32/LIB/`). The original sources mix include
case (`<bbdef.h>`, `BBDEF.h`, ...) which worked on case-insensitive
DOS filesystems; the symlinks preserve the sources unmodified on
case-sensitive Linux build hosts.

`PCLIB32/LIB/PCLIB32.h` is a real file rather than a symlink: the
sources that include this spelling also need `<PCBASE.H>` first, which
the archived `PCLIB32.H` does not contain.
- `PCLIB32/LIB/PCLIB32.h`

### Runtime support for the closed-source AIL link libraries

- `PORTSHIM/DBGLOG.C`
- `PORTSHIM/DBGLOG.H`
- `PORTSHIM/sys\timeb.h`
- `PORTSHIM/sys\types.h`
- `recon_glue.c`

### Miles Audio (AIL) link libraries + headers, as the original project linked them

- `AIL/AIL.H`
- `AIL/AIL.LIB`
- `AIL/AILDRVR.LST`
- `AIL/AILP.LIB`
- `AIL/DLL.H`

### Bundle assembly (run scripts + DOSBox-X config template)

- `bundle-template/DRIVERS/DIG.INI.real-setsound`
- `bundle-template/KNOWN-ISSUES.txt`
- `bundle-template/README.txt`
- `bundle-template/RUN-ALBION.BAT`
- `bundle-template/albion.conf`
- `bundle-template/run-albion.sh`
- `make_bundle.sh`

### Documentation (reconstruction-authored)

- `BUILD.md`
- `DISCLAIMER.md`
- `PROVENANCE.md`
- `README.md`
- `verify_provenance.sh`

### Original project files kept for reference (makefiles)

- `MAKEFILE`
