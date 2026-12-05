/************
 * NAME     : AIL.H  (RECONSTRUCTED)
 * PROJECT  : Albion
 *
 * NOTE (reconstruction): The original third-party AIL 3.03 (Miles Design
 * Audio Interface Library) headers were NOT present in the historical
 * archive -- only the pre-built AIL.LIB was archived. This header was
 * reconstructed from:
 *   - the exported symbol names in AIL/AIL.LIB (verified present), and
 *   - the actual call sites in SRC/MAIN.C, SRC/MUSIC.C and SRC/SOUND.C.
 *
 * Function prototypes use the cdecl calling convention, matching the
 * pre-built AIL.LIB (a third-party library built with the Watcom default
 * of the era) and the explicit `void cdecl` timer callback in MAIN.C.
 * Handle types are opaque pointers, matching how the game code compares
 * them against 0. Constant values are placeholders sufficient to compile
 * and link; they do not affect symbol resolution against AIL.LIB.
 *
 * UPDATE 2026-11-29: official Miles MSS headers (direct descendants of
 * AIL.H V3.02) are preserved in tools/mss-headers/; constants in this
 * header carry [MSS-CHECK 2026-11-29] verdicts where header + AIL.LIB
 * disassembly + measurement agree. Never adopt a header value alone: the
 * MSS 4.0+ era renamed things (AIL_error -> AIL_last_error) that our
 * 3.03 binary does not have.
 ************/

#ifndef _AIL_H
#define _AIL_H

/* Boolean constants used with AIL_set_preference() */
#ifndef YES
#define YES 1
#endif
#ifndef NO
#define NO  0
#endif

/* AIL SDK integer type aliases used by the game's casts */
#ifndef AIL_LONG_DEFINED
#define AIL_LONG_DEFINED
typedef long          LONG;
typedef unsigned long ULONG;
#endif

/* Opaque driver types (the game holds MDI_DRIVER* / DIG_DRIVER*) */
typedef struct AIL_MDI_DRIVER MDI_DRIVER;
typedef struct AIL_DIG_DRIVER DIG_DRIVER;

/* Opaque handle types */
typedef void * HTIMER;
typedef void * HSEQUENCE;
typedef void * HSAMPLE;
typedef void * HWAVE;

/* install_*_INI return status codes */
#define AIL_NO_ERROR      0
#define AIL_INIT_SUCCESS  0
#define AIL_NO_INI_FILE   1
/* [RECONSTRUCTION ADDITION 2026-11-25] Value confirmed by disassembly of
 * AIL.LIB ailxmidi.c.obj _AIL_API_install_MDI_INI: when the driver file
 * named by the INI fails to install, the function returns 2. NOTE the
 * different convention of AIL_install_*_driver_file(): it returns the
 * driver HANDLE (non-zero) on success and 0 on failure. */
#define AIL_DRIVER_NOT_FOUND 2
/* [MSS-CHECK 2026-11-29] official name for the value 2 is AIL_INIT_FAILURE
 * ("Driver could not be initialized", mss_ja2.h line 592); 0/1/2 all match
 * the official .INI installation result codes. Alias kept for our code. */
#define AIL_INIT_FAILURE     2

/* AIL_set_preference() selectors
 * [MSS-CHECK 2026-11-29 FIXED] The old values 0..3 were guesses and were
 * WRONG: AIL 3.03 reads its preference array at byte offsets +0x2c..+0x44
 * (= indices 11..17: d_ailxdig.o.asm 0A67, d_ailxmidi.o.asm 1501/1D13/...)
 * which matches the official MSS header numbering (tools/mss-headers/
 * mss_ja2.h ~line 811: DIG_SERVICE_RATE 10 ... DIG_SS_LOCK 17). With the
 * guessed values the game's four AIL_set_preference calls (SOUND.C 1082..
 * 1085, MUSIC.C 833..836) wrote the wrong slots entirely: index 1 is
 * DIG_MIXER_CHANNELS (set to 1!), 2 is DIG_DEFAULT_VOLUME (set to 1), 3 is
 * MDI_SERVICE_RATE (set to 11000). The four selectors Albion uses, now
 * documented + disassembly-confirmed: */
#define DIG_HARDWARE_SAMPLE_RATE  11
#define DIG_LATENCY               13
#define DIG_USE_STEREO            14
#define DIG_USE_16_BITS           15

/* Sequence / sample status codes
 * [MSS-CHECK 2026-11-29 FIXED] These are BIT FLAGS, not sequential numbers.
 * Triple-confirmed: (a) mss_ja2.h lines 545..572 (SMP_/SEQ_ flags), (b) our
 * own AIL.LIB disassembly writes exactly 1/2/4/8 to the status field
 * [seq+4] (d_ailxmidi.o.asm 2468/24A2/2891/28CF/2A2B), (c) measurement:
 * AIL_sequence_status returned 4 while a song audibly played (2026-11-29
 * game poll). The old guess SEQ_DONE=4 meant the original game code
 * (MUSIC.C 1083, SOUND.C 1368: `AIL_sequence_status(...) == SEQ_DONE`)
 * detected "done" while the jingle was still PLAYING, and SMP_DONE=0 made
 * the sample-finished checks (MUSIC.C 2278/2936, SOUND.C 2708/3367) never
 * fire. _AIL_API_sequence_status just returns dword [seq+4] (2B40). */
#define SEQ_FREE       0x0001
#define SEQ_DONE       0x0002
#define SEQ_PLAYING    0x0004
#define SEQ_STOPPED    0x0008
#define SEQ_PLAYINGBUTRELEASED 0x0010
#define SMP_FREE       0x0001
#define SMP_DONE       0x0002
#define SMP_PLAYING    0x0004
#define SMP_STOPPED    0x0008
#define SMP_PLAYINGBUTRELEASED 0x0010

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Albion allocator hooks (reconstruction note) --------------------
 * MAIN.C calls MEM_use_malloc()/MEM_use_free() to register Albion's
 * allocator with the AIL layer. Their original prototypes/definition were
 * in a PCLIB32 module that was not archived; declared here (and defined in
 * recon_glue.c) so MAIN.C's references resolve with the original
 * _MEM_use_malloc / _MEM_use_free decoration. */
void MEM_use_malloc(void *(*fn)(size_t));
void MEM_use_free(void (*fn)(void *));
/*----------------------------------------------------------------------*/

/* ---- System ---- */
void       _cdecl AIL_startup(void);void       _cdecl AIL_shutdown(void);
/* [RECONSTRUCTION FIX 2026-11-23] AIL_error is a DATA symbol in AIL.LIB (a char
 * buffer holding the last error message), not a function. Proof: the original
 * SRC/SOUND.C (SOUND_Print_error) and SRC/MUSIC.C pass `(UNCHAR *) AIL_error`
 * straight to _bprintf as the `%s` argument, i.e. they take the address of the
 * message buffer. The earlier reconstructed declaration as
 * `char * _cdecl AIL_error(void)` made any *call* to it jump into data and die
 * with DOS/4GW exception 06 (invalid opcode). */
extern char AIL_error[];
void       _cdecl AIL_set_GTL_filename_prefix(char *prefix);
/* [MSS-CHECK 2026-11-29] returns the OLD value (S32) - confirmed by
 * _AIL_API_set_preference disassembly (ail_main.asm 0441: mov eax,edx)
 * and the MSS header. */
long       _cdecl AIL_set_preference(long preference, long value);

/* ---- Timers ---- */
HTIMER     _cdecl AIL_register_timer(void (_cdecl *call_back)(void));
void       _cdecl AIL_set_timer_frequency(HTIMER timer, unsigned long frequency);
void       _cdecl AIL_start_timer(HTIMER timer);
void       _cdecl AIL_stop_timer(HTIMER timer);
void       _cdecl AIL_release_timer_handle(HTIMER timer);

/* ---- Drivers ---- */
long       _cdecl AIL_install_MDI_INI(MDI_DRIVER **driver);
long       _cdecl AIL_install_DIG_INI(DIG_DRIVER **driver);
/* [RECONSTRUCTION ADDITION 2026-11-23] AIL.LIB also exports the by-file driver
 * installers (verified present in AIL/AIL.LIB). Albion itself only used the
 * *_INI() forms; see the fallback in SRC/SOUND.C for why. */
long       _cdecl AIL_install_MDI_driver_file(char *driver_file_name, MDI_DRIVER **driver);
long       _cdecl AIL_install_DIG_driver_file(char *driver_file_name, DIG_DRIVER **driver);
void       _cdecl AIL_uninstall_MDI_driver(MDI_DRIVER *driver);
void       _cdecl AIL_uninstall_DIG_driver(DIG_DRIVER *driver);
void       _cdecl AIL_set_digital_master_volume(DIG_DRIVER *driver, long volume);

/* ---- Sequences (MIDI) ---- */
HSEQUENCE  _cdecl AIL_allocate_sequence_handle(MDI_DRIVER *driver);
void       _cdecl AIL_release_sequence_handle(HSEQUENCE sequence);
long       _cdecl AIL_init_sequence(HSEQUENCE sequence, void *data,
                                    long sequence_num);
/* [MSS-CHECK 2026-11-29] the third argument is the SEQUENCE NUMBER within a
 * multi-song file, not a length (mss_ja2.h: `S32 sequence_num`); Albion
 * passes 0 = first song, which is correct and documented. */
void       _cdecl AIL_start_sequence(HSEQUENCE sequence);
void       _cdecl AIL_stop_sequence(HSEQUENCE sequence);
void       _cdecl AIL_resume_sequence(HSEQUENCE sequence);
void       _cdecl AIL_end_sequence(HSEQUENCE sequence);
long       _cdecl AIL_sequence_status(HSEQUENCE sequence);
void       _cdecl AIL_set_sequence_volume(HSEQUENCE sequence, long volume, long time);
void       _cdecl AIL_set_sequence_loop_count(HSEQUENCE sequence, long count);

/* ---- Samples (digital audio) ---- */
HSAMPLE    _cdecl AIL_allocate_sample_handle(DIG_DRIVER *driver);
void       _cdecl AIL_release_sample_handle(HSAMPLE sample);
void       _cdecl AIL_init_sample(HSAMPLE sample);
void       _cdecl AIL_set_sample_address(HSAMPLE sample, void *address, unsigned long length);
void       _cdecl AIL_set_sample_volume(HSAMPLE sample, long volume);
void       _cdecl AIL_set_sample_pan(HSAMPLE sample, long pan);
void       _cdecl AIL_set_sample_playback_rate(HSAMPLE sample, long rate);
void       _cdecl AIL_set_sample_loop_count(HSAMPLE sample, long count);
void       _cdecl AIL_start_sample(HSAMPLE sample);
void       _cdecl AIL_end_sample(HSAMPLE sample);
long       _cdecl AIL_sample_status(HSAMPLE sample);

/* ---- Wave synthesizer ---- */
HWAVE      _cdecl AIL_create_wave_synthesizer(DIG_DRIVER *dig, MDI_DRIVER *mdi,
                                             void *buffer, long channels);
void       _cdecl AIL_destroy_wave_synthesizer(HWAVE wave);

#ifdef __cplusplus
}
#endif

#endif /* _AIL_H */
