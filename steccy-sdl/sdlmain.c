/*-------------------------------------------------------------------------------------------------------------------------------------------
 * sdlmain.c - main function of the SDL2 version
 *-------------------------------------------------------------------------------------------------------------------------------------------
 * Usage: steccy [-g WIDTHxHEIGHT]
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
#include <stdlib.h>
#include <string.h>
#include <SDL.h>                                                                    // Windows: renames main() to SDL_main()

#ifdef _WIN32
#include <fcntl.h>
#endif

#include "z80.h"
#include "lxx11.h"
#include "lxsound.h"

int
main (int argc, char ** argv)
{
    char *  geometry = (char *) "800x480";

#ifdef _WIN32
    _fmode = _O_BINARY;                                                             // fopen() "r" like on Linux (POK files use ftell/fseek)
#endif

    if (argc == 3 && ! strcmp (argv[1], "-g"))
    {
        geometry = argv[2];
    }

    if (x11_init (geometry) < 0)
    {
        return 1;
    }

    sound_init ();
    zx_spectrum ();
    sound_deinit ();
    x11_deinit ();
    return 0;
}
