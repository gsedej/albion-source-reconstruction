/* [RECONSTRUCTION ADDITION 2026-11-23] Debug logging shim (not original code).
 *
 * PURPOSE: Albion's normal console output (printf) is written by the Watcom
 * runtime straight to video memory, which DOSBox/DOSBox-X cannot redirect to a
 * terminal. File I/O (fopen/fprintf), however, writes real files that appear on
 * the host through the DOSBox mount. This shim appends diagnostics to DEBUG.TXT
 * so the memory-initialisation path can be diagnosed from the host.
 *
 * To disable all debug logging, comment out the DBGLOG_ENABLE define below and
 * rebuild. All DBGLOG()/DBGLOG1()/DBGLOG2() calls then compile to nothing.
 */
#ifndef DBGLOG_H
#define DBGLOG_H

/* [RECONSTRUCTION CHANGE 2026-12-01] minimal release: logging compiled OUT by
   default (all DBGLOG* macros become no-ops). Uncomment to re-enable; the
   minimal build links PORTSHIM/DBGLOG.C only so recon_glue.c still compiles. */
/* #define DBGLOG_ENABLE */

/* [RECONSTRUCTION ADDITION 2026-11-23] Verbose logging (memory allocator spam)
 * is compiled OUT by default so DEBUG.TXT stays small and readable. Define
 * DBGLOG_VERBOSE (e.g. add -dDBGLOG_VERBOSE to the compile) to re-enable it. */
/* #define DBGLOG_VERBOSE */

#ifdef DBGLOG_ENABLE
void DBGLOG(const char *msg);
void DBGLOG1(const char *fmt, unsigned long a);
void DBGLOG2(const char *fmt, unsigned long a, unsigned long b);
/* [RECONSTRUCTION ADDITION 2026-11-23] three-argument variant */
void DBGLOG3(const char *fmt, unsigned long a, unsigned long b, unsigned long c);
/* [RECONSTRUCTION ADDITION 2026-11-27] four-argument variant */
void DBGLOG4(const char *fmt, unsigned long a, unsigned long b, unsigned long c, unsigned long d);
/* [RECONSTRUCTION ADDITION 2026-11-27] five-argument variant */
void DBGLOG5(const char *fmt, unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e);
#else
#define DBGLOG(m)        ((void)0)
#define DBGLOG1(f,a)     ((void)0)
#define DBGLOG2(f,a,b)   ((void)0)
#define DBGLOG3(f,a,b,c) ((void)0)
#define DBGLOG4(f,a,b,c,d) ((void)0)
#define DBGLOG5(f,a,b,c,d,e) ((void)0)
#endif

/* [RECONSTRUCTION CHANGE 2026-11-25] The verbose family is now what the HOT
 * paths use: the per-second mouse dump in BBSYSTEM.C and the file-load tracing
 * in XFTYPES.C. They used to be plain DBGLOG(), which made one play session
 * write 600000+ lines of DEBUG.TXT, each line costing an open/write/close -
 * the user measured the game as noticeably slower than the retail engine.
 * Verbose logging is compiled OUT unless DBGLOG_VERBOSE is defined. */
#ifdef DBGLOG_VERBOSE
#define DBGLOGV(m)       DBGLOG(m)
#define DBGLOGV1(f,a)    DBGLOG1(f,a)
#define DBGLOGV2(f,a,b)  DBGLOG2(f,a,b)
#define DBGLOGV3(f,a,b,c) DBGLOG3(f,a,b,c)
#else
#define DBGLOGV(m)       ((void)0)
#define DBGLOGV1(f,a)    ((void)0)
#define DBGLOGV2(f,a,b)  ((void)0)
#define DBGLOGV3(f,a,b,c) ((void)0)
#endif

#endif /* DBGLOG_H */
