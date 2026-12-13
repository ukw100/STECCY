/*-------------------------------------------------------------------------------------------------------------------------------------------
 * lxsound.h - sound (SDL2 audio), used by the Linux and SDL2 versions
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
#ifndef LXSOUND_H
#define LXSOUND_H

#include <stdint.h>

extern void     sound_init (void);
extern void     sound_reset (void);                                         // Z80 reset
extern void     sound_ay_write (uint8_t value, uint32_t tstate);            // AY register write at T-state of current slice
extern void     sound_speaker (uint8_t level, uint32_t tstate);             // speaker bit written at T-state of current 10ms slice
extern void     sound_slice_end (uint32_t slice_tstates, uint8_t mute);     // called every 10 msec of emulated time
extern void     sound_deinit (void);

#endif
