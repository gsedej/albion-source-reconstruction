/************
 * NAME     : ail_stub.c  (RECONSTRUCTION -- NOT original Albion source)
 * PROJECT  : Albion reconstruction
 * DATE     : 2026-12-05
 *
 * PURPOSE:
 *   Audio is not supported in this build. The game sources call the audio
 *   API declared in AIL/AIL.H; this file provides an independently written
 *   implementation of those entry points as safe no-ops that return
 *   failure, so the executable links and runs without any audio backend:
 *     - handles/pointers      -> 0 (NULL = allocation/install failure)
 *     - install_*_INI         -> AIL_NO_INI_FILE
 *     - status queries        -> SMP_DONE / SEQ_DONE ("finished"), so any
 *                                polling loop terminates instead of hanging
 *     - AIL_error             -> a static message buffer
 *
 *   In the shipped configuration the engine runs with its original
 *   `quiet` switch, which sets No_AIL = TRUE (SRC/MAIN.C Main_commands)
 *   and gates every audio call in the game code before it reaches this
 *   file.
 *
 *   Calling convention: cdecl, matching the AIL/AIL.H prototypes the
 *   engine objects were compiled against (leading-underscore symbol names,
 *   e.g. _AIL_startup).
 ************/

#include <stddef.h>
#include <AIL.H>

/* AIL_error is a DATA symbol (a char buffer holding the last error
 * message); the engine prints it with %s. */
char AIL_error[] = "audio not supported: stub build";

/* ---- System ------------------------------------------------------------ */

void _cdecl AIL_startup(void)                    { }
void _cdecl AIL_shutdown(void)                   { }
void _cdecl AIL_set_GTL_filename_prefix(char *prefix) { (void)prefix; }

long _cdecl AIL_set_preference(long preference, long value)
{
	(void)preference; (void)value;
	return 0;                                   /* old value: none */
}

/* ---- Timers -------------------------------------------------------------- */

HTIMER _cdecl AIL_register_timer(void (_cdecl *call_back)(void))
{
	(void)call_back;
	return 0;                                   /* NULL = failure */
}

void _cdecl AIL_set_timer_frequency(HTIMER timer, unsigned long frequency)
{
	(void)timer; (void)frequency;
}

void _cdecl AIL_start_timer(HTIMER timer)        { (void)timer; }
void _cdecl AIL_stop_timer(HTIMER timer)         { (void)timer; }
void _cdecl AIL_release_timer_handle(HTIMER timer) { (void)timer; }

/* ---- Drivers -------------------------------------------------------------- */

long _cdecl AIL_install_MDI_INI(MDI_DRIVER **driver)
{
	(void)driver;
	return AIL_NO_INI_FILE;
}

long _cdecl AIL_install_DIG_INI(DIG_DRIVER **driver)
{
	(void)driver;
	return AIL_NO_INI_FILE;
}

long _cdecl AIL_install_MDI_driver_file(char *driver_file_name, MDI_DRIVER **driver)
{
	(void)driver_file_name; (void)driver;
	return 0;                                   /* 0 = failure */
}

long _cdecl AIL_install_DIG_driver_file(char *driver_file_name, DIG_DRIVER **driver)
{
	(void)driver_file_name; (void)driver;
	return 0;
}

void _cdecl AIL_uninstall_MDI_driver(MDI_DRIVER *driver) { (void)driver; }
void _cdecl AIL_uninstall_DIG_driver(DIG_DRIVER *driver) { (void)driver; }

void _cdecl AIL_set_digital_master_volume(DIG_DRIVER *driver, long volume)
{
	(void)driver; (void)volume;
}

/* ---- Sequences (MIDI) ------------------------------------------------------ */

HSEQUENCE _cdecl AIL_allocate_sequence_handle(MDI_DRIVER *driver)
{
	(void)driver;
	return 0;                                   /* NULL = failure */
}

void _cdecl AIL_release_sequence_handle(HSEQUENCE sequence) { (void)sequence; }

long _cdecl AIL_init_sequence(HSEQUENCE sequence, void *data, long sequence_num)
{
	(void)sequence; (void)data; (void)sequence_num;
	return 0;                                   /* 0 = failure */
}

void _cdecl AIL_start_sequence(HSEQUENCE sequence)  { (void)sequence; }
void _cdecl AIL_stop_sequence(HSEQUENCE sequence)   { (void)sequence; }
void _cdecl AIL_resume_sequence(HSEQUENCE sequence) { (void)sequence; }
void _cdecl AIL_end_sequence(HSEQUENCE sequence)    { (void)sequence; }

long _cdecl AIL_sequence_status(HSEQUENCE sequence)
{
	(void)sequence;
	return SEQ_DONE;      /* pretend "finished": poll loops terminate */
}

void _cdecl AIL_set_sequence_volume(HSEQUENCE sequence, long volume, long time)
{
	(void)sequence; (void)volume; (void)time;
}

void _cdecl AIL_set_sequence_loop_count(HSEQUENCE sequence, long count)
{
	(void)sequence; (void)count;
}

/* ---- Samples (digital audio) ----------------------------------------------- */

HSAMPLE _cdecl AIL_allocate_sample_handle(DIG_DRIVER *driver)
{
	(void)driver;
	return 0;                                   /* NULL = failure */
}

void _cdecl AIL_release_sample_handle(HSAMPLE sample) { (void)sample; }
void _cdecl AIL_init_sample(HSAMPLE sample)           { (void)sample; }

void _cdecl AIL_set_sample_address(HSAMPLE sample, void *address, unsigned long length)
{
	(void)sample; (void)address; (void)length;
}

void _cdecl AIL_set_sample_volume(HSAMPLE sample, long volume)
{
	(void)sample; (void)volume;
}

void _cdecl AIL_set_sample_pan(HSAMPLE sample, long pan)
{
	(void)sample; (void)pan;
}

void _cdecl AIL_set_sample_playback_rate(HSAMPLE sample, long rate)
{
	(void)sample; (void)rate;
}

void _cdecl AIL_set_sample_loop_count(HSAMPLE sample, long count)
{
	(void)sample; (void)count;
}

void _cdecl AIL_start_sample(HSAMPLE sample) { (void)sample; }
void _cdecl AIL_end_sample(HSAMPLE sample)   { (void)sample; }

long _cdecl AIL_sample_status(HSAMPLE sample)
{
	(void)sample;
	return SMP_DONE;      /* pretend "finished": poll loops terminate */
}

/* ---- Wave synthesizer -------------------------------------------------------- */

HWAVE _cdecl AIL_create_wave_synthesizer(DIG_DRIVER *dig, MDI_DRIVER *mdi,
                                         void *buffer, long channels)
{
	(void)dig; (void)mdi; (void)buffer; (void)channels;
	return 0;                                   /* NULL = failure */
}

void _cdecl AIL_destroy_wave_synthesizer(HWAVE wave) { (void)wave; }
