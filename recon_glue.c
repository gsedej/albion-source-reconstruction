/************
 * NAME     : recon_glue.c  (RECONSTRUCTION -- NOT original Albion source)
 * PROJECT  : Albion reconstruction
 *
 * PURPOSE:
 *   The pre-built AIL.LIB (Miles Design Audio Interface Library 3.03) calls
 *   into an application-provided "host interface" layer for memory, memory
 *   locking and file access. Albion implemented this layer in a module whose
 *   SOURCE was never present in the historical archive (only AIL.LIB was).
 *   Likewise MEM_use_malloc()/MEM_use_free() (Albion's allocator-registration
 *   hooks, called from MAIN.C) had no archived source.
 *
 *   This file supplies those symbols so the executable LINKS. The
 *   implementations are best-effort reconstructions using the standard C
 *   runtime:
 *     - Memory locking is a no-op: Albion is a DOS/4GW flat-model program,
 *       so linear addresses never move and do not need locking.
 *     - Allocation maps to malloc()/free().
 *     - File access maps to the C run-time file helpers.
 *   These are sufficient to link and to exercise the program; they are NOT
 *   byte-for-byte the original Blue Byte implementation.
 *
 * Calling convention: the AIL host functions are called by AIL.LIB using the
 * cdecl convention, so they are declared _cdecl here (this also yields the
 * leading-underscore symbol names AIL.LIB references, e.g. _VMM_lock_range).
 * MEM_use_malloc/_free are Albion's own routines, called with the project's
 * default (register) convention, so they are left undecorated-by-cdecl.
 ************/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <i86.h>		/* [RECONSTRUCTION ADDITION 2026-11-29] int386 for DPMI */
#include <DBGLOG.H>		/* [RECONSTRUCTION ADDITION 2026-11-27] */
#include <fcntl.h>
#include <io.h>
#include <sys/stat.h>

/* ---- Albion allocator-registration hooks (called from MAIN.C) ---------- */
static void *(*g_malloc_fn)(size_t);
static void   (*g_free_fn)(void *);

void MEM_use_malloc(void *(*fn)(size_t)) { g_malloc_fn = fn; }
void MEM_use_free(void (*fn)(void *))    { g_free_fn = fn; }

/* ---- AIL host interface: memory --------------------------------------- */
/* [RECONSTRUCTION DIAGNOSTIC 2026-11-28] ring log of every allocation AIL
 * makes through this host layer. MDI_PatchSpin scans ONLY these blocks to
 * find the loaded driver image: the old blind 0x10000..0x8000000 scan took
 * ~5 s and polluted the EIP-sample window around AIL_init_sequence. */
#define RECON_ALLOC_LOG 64
void *        recon_alloc_ptr [RECON_ALLOC_LOG];
unsigned long recon_alloc_size[RECON_ALLOC_LOG];
unsigned      recon_alloc_ctr = 0;

/* [DIAG 2026-11-28] guard/slack bookkeeping (see recon_alloc_guarded below) */
#define RECON_GUARD 0xAAu
#define RECON_SLACK 8192
static unsigned char *recon_guard_ptr[RECON_ALLOC_LOG];
static unsigned long  recon_guard_off[RECON_ALLOC_LOG];
static unsigned long  recon_guard_sz [RECON_ALLOC_LOG];

static void recon_log_alloc(void *p, unsigned long sz)
{
	unsigned i = (recon_alloc_ctr++) % RECON_ALLOC_LOG;
	recon_alloc_ptr [i] = p;
	recon_alloc_size[i] = sz;
	/* [DIAG 2026-11-28] this slot has no guard (plain block): clear it so
	 * recon_guard_check never inspects a stale pointer for this slot. */
	recon_guard_ptr[i] = 0;
	recon_guard_sz [i] = 0;
}

/* [DIAG 2026-11-28] OVERRUN SLACK + GUARD. The sample's install wedge happens
 * immediately after MEM_alloc_lock(44) and MEM_alloc_DOS(1034) return, and
 * the hang-window EIP samples around the game's hang showed the Watcom heap
 * code (__MemAllocator/__brk_/MiniHeapRover). Theory: AIL writes a little past
 * the block it asked for - harmless for Blue Byte's original host layer (DOS
 * allocation granularity / their own pool), fatal for malloc() because it
 * trims the heap's own bookkeeping. So: give every block 8 KB of slack filled
 * with a guard pattern, and on the NEXT call check whether AIL wrote into it
 * (and how far). If the install suddenly works, the overrun was the bug. */
static void recon_guard_check(void)
{
	/* Only the most recent entries matter: an overrun happens right after
	 * the allocation that is being overrun. Scanning all 64 x 8 KB on every
	 * allocation would cost more than the driver load itself. */
	unsigned first = (recon_alloc_ctr > 8) ? (recon_alloc_ctr - 8) : 0;
	unsigned i, j;
	for (i = first; i < recon_alloc_ctr; i++)
	{
		unsigned       k = i % RECON_ALLOC_LOG;
		unsigned char *g = recon_guard_ptr[k];
		if (!g) continue;
		for (j = 0; j < recon_guard_sz[k]; j++)
			if (g[j] != RECON_GUARD)
			{
				DBGLOG3("GLUE: !! OVERRUN past block %lu by %lu bytes (wrote %02x)",
				        (unsigned long)(unsigned long)(g - RECON_SLACK),
				        (unsigned long)j, (unsigned long)g[j]);
				recon_guard_sz[k] = 0;	/* report once */
				break;
			}
	}
}

static void *recon_alloc_guarded(unsigned long size)
{
	unsigned char *p = (unsigned char *)malloc((size_t)(size + RECON_SLACK));
	unsigned       i;
	if (!p)
		return 0;
	memset(p + size, RECON_GUARD, RECON_SLACK);
	i = (recon_alloc_ctr++) % RECON_ALLOC_LOG;
	recon_alloc_ptr [i] = p;
	recon_alloc_size[i] = size;
	recon_guard_ptr [i] = p + size;
	recon_guard_off [i] = size;
	recon_guard_sz  [i] = RECON_SLACK;
	return p;
}

/* [RECONSTRUCTION FIX 2026-11-29] THE contract, read out of AIL.LIB itself.
 * _AIL_API_install_driver (ail.o, ail_main.asm 045A..0541) does:
 *
 *   push 0x2c; call _MEM_alloc_lock          -> 44 BYTES, pointer in EAX
 *   ...
 *   push (image_size+15)>>4                  <- PARAGRAPH COUNT (16541 -> 1034)
 *   push &desc[8]                            <- where the host must store it
 *   push desc                                <- host bookkeeping slot
 *   push &desc[4]                            <- host bookkeeping slot
 *   call _MEM_alloc_DOS ; add esp,10h        <- cdecl, 4 args
 *   test eax,eax / jne ok                    <- NULL means failure
 *   mov  eax,[desc+8]                        <- and THIS is the buffer it uses:
 *   call memmove                             <- it copies the driver image there
 *   strnicmp([desc+8], "AIL3DIG"/"AIL3MDI")  <- the magic check
 *
 * Our old version took the first argument as BYTES and returned the pointer in
 * EAX only. So AIL got a 1034-byte block for a 16541-byte driver AND, because
 * we never wrote [desc+8], it memmove'd the whole image to whatever garbage
 * was in the freshly malloc'd descriptor - heap corruption, the install wedge,
 * and (once the heap survived) "Invalid driver type" because the magic check
 * read from that same garbage pointer.
 * The free side matches: L$39 pushes desc[8], desc[0], desc[4] and calls
 * _MEM_free_DOS, i.e. three arguments, first one the pointer. */
/* [RECONSTRUCTION FIX 2026-11-29] THE DRIVER-ADDRESS CONTRACT.
 * AIL 3.03 MDI/DIG drivers (AIL3MDI/AIL3DIG images, e.g. DRIVERS/OPL3.MDI)
 * are 16-bit REAL-MODE code. _AIL_API_call_driver (aila.o 069F) dispatches
 * into them with DPMI int 31h function 0300h (SIMULATE REAL MODE INTERRUPT,
 * BL=66h: the install wrapper hooks real-mode INT 66h to image+device[0x34]
 * first, ail_dis.asm 05AF..05D3) and enters VM86 with the handler at IF=0.
 * AIL also stores and recomputes the image pointer as a real seg:off pair
 * (ail.o 0731: `shr ecx,0x10; shl ecx,4; and eax,0xffff; add eax,ecx`). So
 * the block we hand back from MEM_alloc_DOS MUST be addressable in real
 * mode - below 1 MB. malloc() under DOSX returns flat memory ABOVE 1 MB
 * (measured ptr=1998904), so the VM86 call executed wrapped garbage with
 * IF=0: the install wedge, identical for every driver, invisible to the PM
 * EIP sampler. Fix: allocate a REAL DOS block (DPMI 0100h, conventional
 * memory) and return its linear address (seg<<4). This is what Blue Byte's
 * 1995 host layer got for free - their malloc WAS conventional memory.
 * [RECONSTRUCTION FIX 2026-11-29] DPMITEST v2 (tools/dpmirm) proved raw
 * int31 works under BOTH the retail DOS4GW and DOS32A, and pinned the real
 * spec: 0100h: BX = paragraphs -> AX = real-mode segment, DX = block
 * descriptor. The old code passed the size in CX and returned DX<<4, so AIL
 * asked for 0 paragraphs and got a SELECTOR shifted as an address - the
 * driver image landed at ~0x1C00 on top of live DOS memory. That, not a
 * dead int31, is why every driver wedged identically after the magic check:
 * the VM86 INT-66h entry executed a half-overwritten image. Free side:
 * 0101h takes the block descriptor in DX (spec), obtained via 0002h.
 * [RECONSTRUCTION FIX 2026-11-29] THE desc[0]/desc[4] CONTRACT - the actual
 * install wedge. Zeroing the two "bookkeeping slots" was WRONG:
 *  - ail_main.asm 05C1..05D3: the INT-66h hook vector = desc[0] + word[image
 *    +0x34], passed to _AIL_API_set_real_vect (aila.wdis 035D), which splits
 *    it as CX = HIGH 16 bits (segment), DX = low 16 bits (offset) for DPMI
 *    0201h. So desc[0] must be the real-mode segment << 16 (packed seg:off,
 *    the same convention _AIL_API_get_real_vect returns: shl ecx,16; cx=dx).
 *    With desc[0]=0 the hook went to 0000:0132 - inside the IVT - and the
 *    simulated INT 66h executed BIOS-data-area garbage with IF=0: the wedge,
 *    driver-independent, invisible to every PM sampler. Measured proof: the
 *    IRET66 stub at image+0x260 never beaconed because the hook was 0+0x260.
 *  - desc[4] is handed back as MEM_free_DOS arg3 (L$39 pushes desc[8],
 *    desc[0], desc[4]); we store the DPMI 0100h block descriptor there so
 *    the free needs no 0002h lookup.
 * [MSS-CHECK 2026-11-29] CONFIRMED by the official headers: this function
 * is the documented AIL_mem_alloc_DOS(U32 n_paras, void **protected_ptr,
 * U32 *segment_far_ptr, U32 *selector) / AIL_mem_free_DOS(ptr, seg, sel)
 * (tools/mss-headers/mss_ja2.h). Our arg2/arg3/arg4 = protected_ptr /
 * segment_far_ptr / selector. */
static unsigned long recon_dos_alloc(unsigned long paras, unsigned *seg,
                                     unsigned *hdl)
{
	union REGS r;
	r.x.eax = 0x00000100;
	r.x.ebx = paras + 0x100UL;	/* a little slack, cheap in low memory */
	int386(0x31, &r, &r);
	if (r.w.cflag)		/* carry set = error (Watcom exposes CF as w.cflag) */
		return 0;
	if (seg)
		*seg = (unsigned)(r.x.eax & 0xffffUL);
	if (hdl)
		*hdl = (unsigned)(r.x.edx & 0xffffUL);
	return (unsigned long)(r.x.eax & 0xffffUL) << 4;
}

static void recon_dos_free(unsigned long linear)
{
	union REGS r;
	unsigned short sel;
	r.x.eax = 0x00000002;		/* segment -> descriptor */
	r.x.ebx = (unsigned long)(unsigned short)(linear >> 4);
	int386(0x31, &r, &r);
	if (r.w.cflag)
		return;
	sel = (unsigned short)(r.x.eax & 0xffffUL);
	r.x.eax = 0x00000101;		/* free DOS memory block, DX = descriptor */
	r.x.edx = sel;
	int386(0x31, &r, &r);
}

void * _cdecl MEM_alloc_DOS(unsigned long paras, void **out, void *desc, unsigned long *extra)
{
	unsigned seg = 0, hdl = 0;
	unsigned long lin = recon_dos_alloc(paras, &seg, &hdl);
	void *p = (void *)lin;
	recon_guard_check();
	if (!p)
		/* [RECONSTRUCTION FALLBACK] no conventional memory available: fall
		 * back to the old malloc path so the game never regresses (the
		 * driver VM86 call would fail, but the menu/PM paths still work). */
		p = recon_alloc_guarded(paras * 16UL);
	if (!p)
	{
		DBGLOG1("GLUE: MEM_alloc_DOS FAILED paras=%lu", paras);
		if (out) *out = 0;
		if (desc) *(unsigned long *)desc = 0;
		if (extra) *extra = 0;
		return 0;
	}
	if (out)
		*out = p;
	/* [RECONSTRUCTION FIX 2026-11-29] desc[0] = packed real-mode base
	 * (segment << 16): AIL adds the image's entry offset and feeds the sum
	 * to DPMI 0201h as CX:DX. desc[4] = DPMI block descriptor for the
	 * paired free. On the malloc fallback both stay 0 (no real-mode
	 * address exists; free() handles it via the >= 1 MB test). */
	if (desc)
		*(unsigned long *)desc = ((unsigned long)seg << 16);
	if (extra)
		*extra = hdl;
	DBGLOG5("GLUE: MEM_alloc_DOS paras=%lu bytes=%lu ptr=%lu seg=%lu hdl=%lu",
	        paras, paras * 16UL, (unsigned long)p, (unsigned long)seg,
	        (unsigned long)hdl);
	return p;
}
void * _cdecl MEM_alloc_lock(unsigned long size)
{
	void *p;
	recon_guard_check();
	p = recon_alloc_guarded(size);
	DBGLOG2("GLUE: MEM_alloc_lock size=%lu ptr=%lu", size,
	        (unsigned long)(unsigned long)p);
	return p;
}
/* [RECONSTRUCTION FIX 2026-11-29] three arguments, see the alloc note: AIL
 * pushes desc[8] (the pointer), desc[0] and desc[4]. cdecl means the extra
 * ones were already harmless, but the prototype now matches the machine code. */
void   _cdecl MEM_free_DOS(void *ptr, void *b1, void *b2)
{
	(void)b1;
	DBGLOG3("GLUE: MEM_free_DOS %lu b1=%lu b2=%lu", (unsigned long)ptr,
	        (unsigned long)b1, (unsigned long)b2);
	/* [RECONSTRUCTION FIX 2026-11-29] paired with the DPMI 0100h block above.
	 * Conventional-memory blocks (linear < 1 MB) came from DPMI 0100h and are
	 * returned with DPMI 0110h; b2 carries the block descriptor we stored in
	 * desc[4] (fall back to a 0002h seg->desc lookup if it is missing).
	 * Anything above 1 MB is a malloc fallback block. */
	if ((unsigned long)ptr)
	{
		if ((unsigned long)ptr < 0x100000UL)
		{
			unsigned short hdl = (unsigned short)(unsigned long)b2;
			if (hdl)
			{
				union REGS r;
				r.x.eax = 0x00000110;
				r.x.edx = hdl;
				int386(0x31, &r, &r);
			}
			else
				recon_dos_free((unsigned long)ptr);
		}
		else
			free(ptr);
	}
}
void   _cdecl MEM_free_lock(void *ptr)            { DBGLOG1("GLUE: MEM_free_lock %lu", (unsigned long)(unsigned long)ptr); free(ptr); }

/* [RECONSTRUCTION CHANGE 2026-11-25] _MEM_free is NOT called as a function.
 * Disassembly of AIL.LIB (ailss.c.obj:1325 and ailxmidi.c.obj:21E5) shows
 *     call  dword ptr _MEM_free
 * i.e. an INDIRECT call through a pointer VARIABLE that the host layer must
 * define and point at its deallocator (cdecl: the argument is on the stack).
 * The previous definition as a plain function only satisfied the link and
 * would have jumped into garbage the first time it was used. */
static void _cdecl recon_free_shim(void *ptr) { DBGLOG1("GLUE: MEM_free(var) %lu", (unsigned long)(unsigned long)ptr); free(ptr); }
void (_cdecl *MEM_free)(void *) = recon_free_shim;

/* ---- AIL host interface: memory locking (no-op under DOS/4GW) --------- */
/* [DIAG 2026-11-28] capped trace: locking is called per driver load, but a
 * cap keeps a chatty caller from flooding DEBUG.TXT (which is flushed per
 * line and therefore slows the guest down). */
static int recon_vmm_trace_left = 40;
#define VMMTRACE(fmt, a) \
	do { if (recon_vmm_trace_left > 0) { recon_vmm_trace_left--; DBGLOG1(fmt, (unsigned long)(a)); } } while (0)
void _cdecl VMM_lock(void *ptr)                     { VMMTRACE("GLUE: VMM_lock %lu", ptr);                     (void)ptr; }
void _cdecl VMM_unlock(void *ptr)                   { VMMTRACE("GLUE: VMM_unlock %lu", ptr);                   (void)ptr; }
void _cdecl VMM_lock_range(void *ptr, unsigned long size)   { VMMTRACE("GLUE: VMM_lock_range %lu", ptr);   (void)ptr; (void)size; }
void _cdecl VMM_unlock_range(void *ptr, unsigned long size) { VMMTRACE("GLUE: VMM_unlock_range %lu", ptr); (void)ptr; (void)size; }

/* ---- AIL host interface: file access ---------------------------------- */
/* [RECONSTRUCTION CHANGE 2026-11-25] Signatures corrected from disassembly
 * of AIL.LIB. The only callers are the two driver installers
 * (ailxdig.c.obj _AIL_API_install_DIG_driver_file and ailxmidi.c.obj
 * _AIL_API_install_MDI_driver_file), and both do:
 *     push 0; push filename;  call _FILE_read    -> eax = buffer or NULL
 *     push filename;          call _FILE_size    -> eax = file length
 *     push eax; push buffer;  call _AIL_install_driver
 *     ... later: call dword ptr _MEM_free(buffer)
 * So FILE_read(name, flag) must return a malloc'd block holding the WHOLE
 * file (NULL on failure - AIL then reports "Driver file not found"), and
 * FILE_size(name) takes the FILENAME, not a handle. The previous
 * handle-based version made every driver install fail with
 * "Driver file not found" - measured 2026-11-25 via AIL's own AIL_error
 * trace string - which is why no sound ever worked in this reconstruction.
 * [MSS-CHECK 2026-11-29] The official MSS headers (tools/mss-headers/)
 * document the second argument as a size, with the sentinel
 *     FILE_READ_WITH_SIZE = ((void FAR*)(S32)-1)
 * meaning "the caller already knows the size via AIL_file_size". Our
 * AIL 3.03 demonstrably pushes 0 instead of the sentinel (measured in the
 * GLUE trace), so accepting ANY non-buffer value (0 or -1) as "whole file"
 * is the correct, era-robust behaviour - which is what we do (the flag is
 * ignored). The same headers list MEM_alloc_DOS/VMM_lock_range as the old
 * names of AIL_mem_alloc_DOS/AIL_vmm_lock_range under
 * `#ifndef NO_OLD_SYS_FUNCTIONS`, confirming this whole host-layer naming
 * and the 4-arg alloc contract (n_paras, **protected_ptr, *segment_far_ptr,
 * *selector) exactly as recon_dos_alloc now implements it. */
/* [RECONSTRUCTION DIAGNOSTIC 2026-11-28] remember the buffer holding the
 * MDI driver image: AIL reads SBPRO2.MDI through THIS function, so we get
 * the exact pointer without scanning 134 MB in MDI_PatchSpin (that scan
 * took 20-40 s and polluted every EIP sample window - measured 2026-11-28). */
void *        AIL_mdi_image = 0;
unsigned long AIL_mdi_image_size = 0;

void * _cdecl FILE_read(const char *name, int flag)
{
	FILE *f;
	void *buf;
	long  size;

	(void)flag;   /* AIL always passes 0 here; meaning unknown, ignored */

	/* [RECONSTRUCTION DIAGNOSTIC 2026-11-28] the SBPRO2.MDI timbre load
	 * inside AIL_init_sequence loops forever headless; prove which file
	 * the driver asks for and whether the open succeeds. */
	DBGLOG1("GLUE: FILE_read name=%s", (unsigned long)(unsigned long)name);

	f = fopen(name, "rb");
	if (!f)
	{
		DBGLOG("GLUE: FILE_read FAILED open");
		return NULL;
	}

	if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
	size = ftell(f);
	DBGLOG1("GLUE: FILE_read ok size=%lu", (unsigned long)size);
	if (size < 0)                   { fclose(f); return NULL; }
	rewind(f);

	buf = malloc((size_t)(size ? size : 1));
	if (!buf)                       { fclose(f); return NULL; }

	if (size > 0 && fread(buf, 1, (size_t)size, f) != (size_t)size)
	{
		free(buf);
		fclose(f);
		return NULL;
	}

	fclose(f);
	/* [RECONSTRUCTION DIAGNOSTIC 2026-11-28] capture the MDI image pointer */
	{
		const char *dot = strrchr(name, '.');
		if (dot && stricmp(dot, ".MDI") == 0)
		{
			AIL_mdi_image      = buf;
			AIL_mdi_image_size = (unsigned long)size;
			DBGLOG2("GLUE: MDI image captured ptr=%lu size=%lu",
			        (unsigned long)(unsigned long)buf, (unsigned long)size);
			/* [DIAG 2026-11-28] put the FILE_read buffer in the alloc
			 * ring too: MDIPATCH's fast scan only searches the ring, and
			 * FILE_read used plain malloc, so the fast scan missed and
			 * the 134 MB fallback scan polluted every measurement. */
			recon_log_alloc(buf, (unsigned long)size);
			/* [RECONSTRUCTION CHANGE 2026-12-01] minimal release: the
			 * ALBION_MDI_PATCH_EARLY / ALBION_MDI_NOCLI driver-image
			 * patching doors (which called the sound-debugging
			 * PORTSHIM/MDIPATCH.C) are removed from this build. */
		}
	}
	return buf;
}

unsigned long _cdecl FILE_size(const char *name)
{
	struct stat st;
	/* [RECONSTRUCTION DIAGNOSTIC 2026-11-28] the main thread was sampled
	 * inside FILE_size during the AIL_init_sequence stall; find out which
	 * file the driver is stat()ing and how often (call counter). */
	static unsigned long fs_ctr = 0;
	fs_ctr++;
	DBGLOG2("GLUE: FILE_size #%lu name=%s", fs_ctr,
	        (unsigned long)(unsigned long)name);
	if (stat(name, &st) != 0)
	{
		DBGLOG1("GLUE: FILE_size #%lu FAIL", fs_ctr);	/* [DIAG 2026-11-28] */
		return 0;
	}
	DBGLOG2("GLUE: FILE_size ret=%lu ctr=%lu", (unsigned long)st.st_size,
	        fs_ctr);	/* [DIAG 2026-11-28] */
	return (unsigned long)st.st_size;
}

/* ---- AIL_init_sequence: wrapper re-analysis (correction) ---------------- *
 * [RECONSTRUCTION CORRECTION 2026-11-26] On 2026-11-25 this file defined a
 * forwarder overriding AIL_init_sequence, because the aildebug.c wrapper in
 * AIL.LIB appeared to read all three cdecl args from one stack slot
 * (three x "mov reg,0x18[esp]" each followed by a push).  That reading was
 * WRONG: every push shifts esp by 4, so the same displacement reads len,
 * then data, then sequence - the wrapper forwards correctly.  The retail
 * MAIN.EXE (where music works) contains the identical debug wrappers,
 * confirming this.  The forwarder was behaviourally identical to the
 * wrapper, so it is removed.  The real freeze is inside
 * AIL_API_init_sequence itself, called with valid arguments (still open). */
