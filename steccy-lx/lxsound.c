/*-------------------------------------------------------------------------------------------------------------------------------------------
 * lxsound.c - sound: beeper and AY-3-8912, used by the Linux and SDL2 versions (only the audio part of SDL2 is needed)
 *-------------------------------------------------------------------------------------------------------------------------------------------
 * The emulator runs in slices of 10 msec. Every change of the speaker bit is reported with its T-state inside the current slice.
 * From this the samples are calculated: each sample is the average speaker level during its time, which reduces aliasing.
 * The samples are appended to the audio queue of SDL.
 *-------------------------------------------------------------------------------------------------------------------------------------------
 * MIT License
 *
 * Copyright (c) 2026 Frank Meyer - frank(at)fli4l.de
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
#include <stdio.h>
#include <string.h>
#include <SDL.h>

#include "lxsound.h"
#include "lxay.h"

#define SAMPLE_RATE         44100
#define TSTATES_PER_SEC     3358800                                             // 100 slices of 33588 T-states
#define VOLUME              8000.0f                                             // difference between speaker low and high
#define AY_VOLUME           12000.0f                                            // all 3 AY channels at full volume
#define DC_FACTOR           0.995f                                              // high pass filter: a constant level fades out
#define BUF_SAMPLES         512
#define SILENCE_SAMPLES     (SAMPLE_RATE / 33)                                  // 30 msec reserve against dropouts
#define MAX_QUEUED_BYTES    ((SAMPLE_RATE / 10) * sizeof (int16_t))             // 100 msec

static SDL_AudioDeviceID    device;
static int16_t              buf[BUF_SAMPLES];
static uint32_t             buf_len;
static uint32_t             done_tstate;                                        // samples are calculated up to here
static uint32_t             sample_len;                                         // current sample: elapsed time ...
static uint32_t             sample_high;                                        // ... and time with speaker high
static uint8_t              speaker_level;
static uint8_t              muted;
static float                last_in;
static float                last_out;

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * flush_buf () - append samples to the audio queue
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
flush_buf (void)
{
    if (buf_len)
    {
        uint32_t    queued = SDL_GetQueuedAudioSize (device);

        if (queued == 0)                                                        // start or dropout: build up a reserve
        {
            static const int16_t    silence[SILENCE_SAMPLES];

            SDL_QueueAudio (device, silence, sizeof (silence));
        }

        if (queued < MAX_QUEUED_BYTES)                                          // else: drop samples to limit the delay
        {
            SDL_QueueAudio (device, buf, buf_len * sizeof (int16_t));
        }

        buf_len = 0;
    }
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * render () - calculate samples up to given T-state
 *
 * Time is counted in units of 1 / (TSTATES_PER_SEC * SAMPLE_RATE) seconds: one T-state has SAMPLE_RATE units, one sample TSTATES_PER_SEC.
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
render (uint32_t tstate)
{
    uint64_t    units;

    if (tstate <= done_tstate)
    {
        return;
    }

    units       = (uint64_t) (tstate - done_tstate) * SAMPLE_RATE;
    done_tstate = tstate;

    while (units)
    {
        uint32_t    n = TSTATES_PER_SEC - sample_len;

        if (units < n)
        {
            n = (uint32_t) units;
        }

        sample_len += n;
        units      -= n;

        if (speaker_level)
        {
            sample_high += n;
        }

        if (sample_len == TSTATES_PER_SEC)
        {
            float   in  = VOLUME * (float) sample_high / (float) TSTATES_PER_SEC + AY_VOLUME * ay_sample (SAMPLE_RATE);
            float   out = in - last_in + DC_FACTOR * last_out;

            last_in     = in;
            last_out    = out;
            sample_len  = 0;
            sample_high = 0;

            buf[buf_len++] = (int16_t) out;

            if (buf_len == BUF_SAMPLES)
            {
                flush_buf ();
            }
        }
    }
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * sound_init () - open audio device, without one the emulator runs silently
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
void
sound_init (void)
{
    SDL_AudioSpec   spec;

    SDL_SetHint (SDL_HINT_NO_SIGNAL_HANDLERS, "1");                          // Ctrl-C must still terminate the program

    if (SDL_InitSubSystem (SDL_INIT_AUDIO) < 0)
    {
        fprintf (stderr, "no sound: %s\n", SDL_GetError ());
        return;
    }

    memset (&spec, 0, sizeof (spec));
    spec.freq       = SAMPLE_RATE;
    spec.format     = AUDIO_S16SYS;
    spec.channels   = 1;
    spec.samples    = BUF_SAMPLES;

    device = SDL_OpenAudioDevice (NULL, 0, &spec, NULL, 0);

    if (! device)
    {
        fprintf (stderr, "no sound: %s\n", SDL_GetError ());
        return;
    }

    SDL_PauseAudioDevice (device, 0);
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * sound_speaker () - speaker bit has been written
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
void
sound_speaker (uint8_t level, uint32_t tstate)
{
    if (level != speaker_level)
    {
        if (device && ! muted)
        {
            render (tstate);
        }

        speaker_level = level;
    }
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * sound_ay_write () - AY register is written: calculate samples with the old value first
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
void
sound_ay_write (uint8_t value, uint32_t tstate)
{
    if (device && ! muted)
    {
        render (tstate);
    }

    ay_write (value);
}

void
sound_reset (void)
{
    ay_reset ();
    speaker_level = 0;
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * sound_slice_end () - 10 msec of emulated time are over
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
void
sound_slice_end (uint32_t slice_tstates, uint8_t mute)
{
    if (! device)
    {
        return;
    }

    if (mute)                                                                   // turbo mode
    {
        if (! muted)
        {
            SDL_ClearQueuedAudio (device);
        }

        muted       = 1;
        done_tstate = 0;
        buf_len     = 0;
        return;
    }

    muted = 0;
    render (slice_tstates);
    flush_buf ();

    // after long block instructions the samples may already reach into the following slices
    done_tstate = (done_tstate > slice_tstates) ? done_tstate - slice_tstates : 0;
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * sound_deinit () - close audio device
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
void
sound_deinit (void)
{
    if (device)
    {
        SDL_CloseAudioDevice (device);
        SDL_QuitSubSystem (SDL_INIT_AUDIO);
        device = 0;
    }
}
