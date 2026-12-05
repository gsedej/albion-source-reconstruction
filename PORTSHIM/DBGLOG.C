/* [RECONSTRUCTION ADDITION 2026-11-23] Debug logging shim implementation.
 * See DBGLOG.H for purpose. Writes to DEBUG.TXT in the current directory
 * (the Albion game dir, which is mounted in DOSBox -> visible on the host).
 *
 * Uses low-level DOS file I/O (open/write/close) so it works very early,
 * before any of Albion's own libraries are initialised.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <io.h>
#include <unistd.h>

#include "DBGLOG.H"

#ifdef DBGLOG_ENABLE

/* [RECONSTRUCTION ADDITION 2026-11-26] The log file name can be chosen at
   run time with the DOS environment variable ALBION_DBGLOG (e.g.
   "C:\DEBUG-T2.TXT"), so parallel/sequential test runs do not clobber each
   other and the file name can match the matching DOSBox log (out-t2.txt).
   Default remains C:\DEBUG.TXT. */
static const char *
DBGLOG_Path(void)
{
	static const char *Path = NULL;

	if (Path == NULL)
	{
		Path = getenv("ALBION_DBGLOG");
		if ((Path == NULL) || (*Path == 0))
			Path = "C:\\DEBUG.TXT";
	}
	return Path;
}

void DBGLOG(const char *msg)
{
	static int h = -2;
	unsigned len;
	/* [RECONSTRUCTION CHANGE 2026-11-23] Use an ABSOLUTE path (C:\ is the
	   mounted game dir). The original used the relative "DEBUG.TXT", but the
	   game calls Change_directory() during startup (data-path selection),
	   which moved the relative path outside the mount and silently stopped
	   logging. An absolute path keeps logging regardless of the current dir.
	   [RECONSTRUCTION CHANGE 2026-11-28] Keep ONE persistent handle instead
	   of open/write/close per line: if the game exhausts the file-handle
	   table, per-line open() fails silently and the log appears to stop
	   while the game keeps running (measured 2026-11-28: log died exactly
	   at the AIL_init_sequence call while EIP samples showed the main
	   thread alive and rendering). */
	if (h == -2)
		h = open(DBGLOG_Path(), O_WRONLY | O_CREAT | O_APPEND | O_BINARY, 0666);
	if (h < 0)
		return;
	len = (unsigned)strlen(msg);
	write(h, msg, len);
	write(h, "\r\n", 2);
}

void DBGLOG1(const char *fmt, unsigned long a)
{
	char buf[256];
	sprintf(buf, fmt, a);
	DBGLOG(buf);
}

void DBGLOG2(const char *fmt, unsigned long a, unsigned long b)
{
	char buf[256];
	sprintf(buf, fmt, a, b);
	DBGLOG(buf);
}

/* [RECONSTRUCTION ADDITION 2026-11-23] three-argument variant, same rules as
   above: the format string must contain exactly three %lu. */
void DBGLOG3(const char *fmt, unsigned long a, unsigned long b, unsigned long c)
{
	char buf[256];
	sprintf(buf, fmt, a, b, c);
	DBGLOG(buf);
}

/* [RECONSTRUCTION ADDITION 2026-11-27] four-argument variant, same rules:
   the format string must contain exactly four %lu. */
void DBGLOG4(const char *fmt, unsigned long a, unsigned long b, unsigned long c, unsigned long d)
{
	char buf[256];
	sprintf(buf, fmt, a, b, c, d);
	DBGLOG(buf);
}

/* [RECONSTRUCTION ADDITION 2026-11-27] five-argument variant, same rules:
   the format string must contain exactly five %lu. */
void DBGLOG5(const char *fmt, unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e)
{
	char buf[256];
	sprintf(buf, fmt, a, b, c, d, e);
	DBGLOG(buf);
}

#endif /* DBGLOG_ENABLE */
