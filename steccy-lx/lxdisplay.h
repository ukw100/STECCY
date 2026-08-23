/*-------------------------------------------------------------------------------------------------------------------------------------------
 * lxdisplay.h - ZX display emulation
 *-------------------------------------------------------------------------------------------------------------------------------------------
 * MIT License
 *
 * Copyright (c) 2020-2021 Frank Meyer - frank(at)fli4l.de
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
#ifndef LXDISPLAY_H
#define LXDISPLAY_H

#define COLOR_BLACK             0x00000000                                      // black
#define COLOR_BLUE              0x000000F0                                      // blue
#define COLOR_RED               0x00F00000                                      // red
#define COLOR_MAGENTA           0x00F000F0                                      // magenta
#define COLOR_GREEN             0x0000F000                                      // green
#define COLOR_CYAN              0x0000F0F0                                      // cyan
#define COLOR_YELLOW            0x00F0F000                                      // yellow
#define COLOR_WHITE             0x00F0F0F0                                      // white
#define COLOR_GRAY              0x00909090                                      // gray

extern uint_fast8_t             z80_display_cached;
extern unsigned int             zx_display_width;
extern unsigned int             zx_display_height;
extern void                     z80_update_display (void);
extern void                     lxdisplay_init (unsigned int, unsigned int);

#endif
