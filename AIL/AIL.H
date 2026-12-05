/************
 * NAME     : AIL.H  (RECONSTRUCTED)
 * PROJECT  : Albion
 *
 * NOTE (reconstruction): The game sources include <AIL.H> for the audio
 * API, but no such header was present in the historical archive. This
 * header was reconstructed from the actual call sites in SRC/MAIN.C,
 * SRC/MUSIC.C and SRC/SOUND.C.
 *
 * Function prototypes use the cdecl calling convention, matching the
 * explicit `void cdecl` timer callback in MAIN.C. Handle types are opaque
 * pointers, matching how the game code compares them against 0.
 *
 * Audio is not supported in this build: the declarations exist so the
 * original sound code compiles unchanged, and are implemented by the
 * independently written no-op stub ail_stub.c.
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
/* [RECONSTRUCTION ADDITION 2026-11-25] Installation result codes: when the
 * driver file named by the INI fails to install, the install_*_INI() forms
 * return 2. NOTE the different convention of AIL_install_*_driver_file():
 * it returns the driver HANDLE (non-zero) on success and 0 on failure. */
#define AIL_DRIVER_NOT_FOUND 2
/* Alias kept for our code. */
#define AIL_INIT_FAILURE     2

/* AIL_set_preference() selectors
 * [RECONSTRUCTION CHANGE 2026-11-29] Measured indices: the audio library
 * keeps its preference array at indices 11..17. The four selectors Albion
 * uses (SOUND.C, MUSIC.C) are the ones defined below; the earlier guessed
 * values 0..3 wrote the wrong slots entirely. */
#define DIG_HARDWARE_SAMPLE_RATE  11
#define DIG_LATENCY               13
#define DIG_USE_STEREO            14
#define DIG_USE_16_BITS           15

/* Sequence / sample status codes
 * [RECONSTRUCTION CHANGE 2026-11-29] These are BIT FLAGS, not sequential
 * numbers (measured: AIL_sequence_status returns 4 while a sequence is
 * playing). The original game code tests the status against SEQ_DONE /
 * SMP_DONE, so the flag values matter for the music/sound poll loops. */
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
/* [RECONSTRUCTION FIX 2026-11-23] AIL_error is a DATA symbol (a char buffer
 * holding the last error message), not a function. Proof: the original
 * SRC/SOUND.C (SOUND_Print_error) and SRC/MUSIC.C pass `(UNCHAR *) AIL_error`
 * straight to _bprintf as the `%s` argument, i.e. they take the address of the
 * message buffer. The earlier reconstructed declaration as
 * `char * _cdecl AIL_error(void)` made any *call* to it jump into data and die
 * with DOS/4GW exception 06 (invalid opcode). */
extern char AIL_error[];
void       _cdecl AIL_set_GTL_filename_prefix(char *prefix);
/* [RECONSTRUCTION NOTE 2026-11-29] returns the OLD value (S32). */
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
/* [RECONSTRUCTION ADDITION 2026-11-23] by-file driver installers. Albion
 * itself only used the *_INI() forms; see the fallback in SRC/SOUND.C for
 * why. */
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
/* [RECONSTRUCTION NOTE 2026-11-29] the third argument is the SEQUENCE NUMBER
 * within a multi-song file, not a length; Albion passes 0 = first song. */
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
