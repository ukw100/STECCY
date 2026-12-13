/*-------------------------------------------------------------------------------------------------------------------------------------------
 * lxsdl.c - STECCY SDL2 routines (Windows and Linux)
 *-------------------------------------------------------------------------------------------------------------------------------------------
 * The SDL2 version is compiled with -DX11. The emulator core (../src) and the menu, display and keyboard modules (../steccy-lx) are used
 * unchanged. This file implements the functions declared in ../steccy-lx/lxx11.h:
 *
 *   x11_init(), x11_event(), x11_flush(), x11_deinit(), fill_rectangle(), draw_rectangle()
 *
 * Drawing is done into a pixel buffer, which is copied to the window by x11_event() and x11_flush().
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
#include <stdint.h>
#include <stdlib.h>
#include <SDL.h>

#include "z80.h"
#include "lxmenu.h"
#include "scancodes.h"
#include "lxmapkey.h"
#include "lxdisplay.h"
#include "lxx11.h"

#define MINIMAL_WIDTH       800
#define MINIMAL_HEIGHT      480
#define MAXIMAL_WIDTH       4096
#define MAXIMAL_HEIGHT      4096
#define PRESENT_MSEC        15                                                      // minimum time between two window updates
#define STICK_THRESHOLD     16000                                                   // analog stick: -32768 ... 32767

static SDL_Window *         window;
static SDL_Renderer *       renderer;
static SDL_Texture *        texture;
static SDL_GameController * controller;

static uint32_t *           pixels;
static int                  screen_width;
static int                  screen_height;
static uint8_t              screen_dirty;
static uint32_t             last_present;

static uint16_t             held_keys[SDL_NUM_SCANCODES];                           // scancode sent to the emulator for a pressed key

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * mapping of SDL scancodes (physical key positions) to STECCY scancodes, German keyboard layout (Y and Z swapped)
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static const uint16_t       sdl_to_scancode[SDL_NUM_SCANCODES] =
{
    [SDL_SCANCODE_ESCAPE]       = SCANCODE_ESC,
    [SDL_SCANCODE_F1]           = SCANCODE_F1,
    [SDL_SCANCODE_F2]           = SCANCODE_F2,
    [SDL_SCANCODE_F3]           = SCANCODE_F3,
    [SDL_SCANCODE_F4]           = SCANCODE_F4,
    [SDL_SCANCODE_F5]           = SCANCODE_F5,
    [SDL_SCANCODE_F6]           = SCANCODE_F6,
    [SDL_SCANCODE_F7]           = SCANCODE_F7,
    [SDL_SCANCODE_F8]           = SCANCODE_F8,
    [SDL_SCANCODE_F9]           = SCANCODE_F9,
    [SDL_SCANCODE_F10]          = SCANCODE_F10,
    [SDL_SCANCODE_F11]          = SCANCODE_F11,
    [SDL_SCANCODE_F12]          = SCANCODE_F12,

    [SDL_SCANCODE_GRAVE]        = SCANCODE_CIRCUMFLEX,
    [SDL_SCANCODE_1]            = SCANCODE_1,
    [SDL_SCANCODE_2]            = SCANCODE_2,
    [SDL_SCANCODE_3]            = SCANCODE_3,
    [SDL_SCANCODE_4]            = SCANCODE_4,
    [SDL_SCANCODE_5]            = SCANCODE_5,
    [SDL_SCANCODE_6]            = SCANCODE_6,
    [SDL_SCANCODE_7]            = SCANCODE_7,
    [SDL_SCANCODE_8]            = SCANCODE_8,
    [SDL_SCANCODE_9]            = SCANCODE_9,
    [SDL_SCANCODE_0]            = SCANCODE_0,
    [SDL_SCANCODE_MINUS]        = SCANCODE_SHARP_S,
    [SDL_SCANCODE_EQUALS]       = SCANCODE_ACCENT,
    [SDL_SCANCODE_BACKSPACE]    = SCANCODE_BACKSPACE,

    [SDL_SCANCODE_TAB]          = SCANCODE_TAB,
    [SDL_SCANCODE_Q]            = SCANCODE_Q,
    [SDL_SCANCODE_W]            = SCANCODE_W,
    [SDL_SCANCODE_E]            = SCANCODE_E,
    [SDL_SCANCODE_R]            = SCANCODE_R,
    [SDL_SCANCODE_T]            = SCANCODE_T,
    [SDL_SCANCODE_Y]            = SCANCODE_Z,
    [SDL_SCANCODE_U]            = SCANCODE_U,
    [SDL_SCANCODE_I]            = SCANCODE_I,
    [SDL_SCANCODE_O]            = SCANCODE_O,
    [SDL_SCANCODE_P]            = SCANCODE_P,
    [SDL_SCANCODE_RIGHTBRACKET] = SCANCODE_PLUS,
    [SDL_SCANCODE_RETURN]       = SCANCODE_ENTER,

    [SDL_SCANCODE_A]            = SCANCODE_A,
    [SDL_SCANCODE_S]            = SCANCODE_S,
    [SDL_SCANCODE_D]            = SCANCODE_D,
    [SDL_SCANCODE_F]            = SCANCODE_F,
    [SDL_SCANCODE_G]            = SCANCODE_G,
    [SDL_SCANCODE_H]            = SCANCODE_H,
    [SDL_SCANCODE_J]            = SCANCODE_J,
    [SDL_SCANCODE_K]            = SCANCODE_K,
    [SDL_SCANCODE_L]            = SCANCODE_L,
    [SDL_SCANCODE_BACKSLASH]    = SCANCODE_HASH,
    [SDL_SCANCODE_NONUSHASH]    = SCANCODE_HASH,

    [SDL_SCANCODE_LSHIFT]       = SCANCODE_LSHIFT,
    [SDL_SCANCODE_NONUSBACKSLASH] = SCANCODE_LESS,
    [SDL_SCANCODE_Z]            = SCANCODE_Y,
    [SDL_SCANCODE_X]            = SCANCODE_X,
    [SDL_SCANCODE_C]            = SCANCODE_C,
    [SDL_SCANCODE_V]            = SCANCODE_V,
    [SDL_SCANCODE_B]            = SCANCODE_B,
    [SDL_SCANCODE_N]            = SCANCODE_N,
    [SDL_SCANCODE_M]            = SCANCODE_M,
    [SDL_SCANCODE_COMMA]        = SCANCODE_COMMA,
    [SDL_SCANCODE_PERIOD]       = SCANCODE_DOT,
    [SDL_SCANCODE_SLASH]        = SCANCODE_MINUS,
    [SDL_SCANCODE_RSHIFT]       = SCANCODE_RSHIFT,

    [SDL_SCANCODE_LCTRL]        = SCANCODE_LCTRL,
    [SDL_SCANCODE_LALT]         = SCANCODE_LALT,
    [SDL_SCANCODE_SPACE]        = SCANCODE_SPACE,
    [SDL_SCANCODE_RALT]         = SCANCODE_RALT,
    [SDL_SCANCODE_APPLICATION]  = SCANCODE_MENU,
    [SDL_SCANCODE_RCTRL]        = SCANCODE_RCTRL,

    [SDL_SCANCODE_SCROLLLOCK]   = SCANCODE_SCROLL,
    [SDL_SCANCODE_PAUSE]        = SCANCODE_PAUSE,
    [SDL_SCANCODE_INSERT]       = SCANCODE_INSERT,
    [SDL_SCANCODE_HOME]         = SCANCODE_HOME,
    [SDL_SCANCODE_PAGEUP]       = SCANCODE_PAGE_UP,
    [SDL_SCANCODE_DELETE]       = SCANCODE_DELETE,
    [SDL_SCANCODE_END]          = SCANCODE_END,
    [SDL_SCANCODE_PAGEDOWN]     = SCANCODE_PAGE_DOWN,
    [SDL_SCANCODE_RIGHT]        = SCANCODE_R_ARROW,
    [SDL_SCANCODE_LEFT]         = SCANCODE_L_ARROW,
    [SDL_SCANCODE_DOWN]         = SCANCODE_D_ARROW,
    [SDL_SCANCODE_UP]           = SCANCODE_U_ARROW,

    [SDL_SCANCODE_NUMLOCKCLEAR] = SCANCODE_KEYPAD_PF1,
    [SDL_SCANCODE_KP_DIVIDE]    = SCANCODE_KEYPAD_PF2,
    [SDL_SCANCODE_KP_MULTIPLY]  = SCANCODE_KEYPAD_PF3,
    [SDL_SCANCODE_KP_MINUS]     = SCANCODE_KEYPAD_PF4,
    [SDL_SCANCODE_KP_PLUS]      = SCANCODE_KEYPAD_PLUS,
    [SDL_SCANCODE_KP_ENTER]     = SCANCODE_KEYPAD_ENTER,
    [SDL_SCANCODE_KP_1]         = SCANCODE_KEYPAD_1,
    [SDL_SCANCODE_KP_2]         = SCANCODE_KEYPAD_2,
    [SDL_SCANCODE_KP_3]         = SCANCODE_KEYPAD_3,
    [SDL_SCANCODE_KP_4]         = SCANCODE_KEYPAD_4,
    [SDL_SCANCODE_KP_5]         = SCANCODE_KEYPAD_5,
    [SDL_SCANCODE_KP_6]         = SCANCODE_KEYPAD_6,
    [SDL_SCANCODE_KP_7]         = SCANCODE_KEYPAD_7,
    [SDL_SCANCODE_KP_8]         = SCANCODE_KEYPAD_8,
    [SDL_SCANCODE_KP_9]         = SCANCODE_KEYPAD_9,
    [SDL_SCANCODE_KP_0]         = SCANCODE_KEYPAD_0,
    [SDL_SCANCODE_KP_PERIOD]    = SCANCODE_KEYPAD_COMMA,
};

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * present () - copy pixel buffer to window
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
present (void)
{
    SDL_UpdateTexture (texture, NULL, pixels, screen_width * (int) sizeof (uint32_t));
    SDL_RenderClear (renderer);
    SDL_RenderCopy (renderer, texture, NULL, NULL);
    SDL_RenderPresent (renderer);

    screen_dirty    = 0;
    last_present    = SDL_GetTicks ();
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * release_all_keys () - release all keys which are still pressed (focus lost, menu opened)
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
release_all_keys (void)
{
    int     i;

    for (i = 0; i < SDL_NUM_SCANCODES; i++)
    {
        if (held_keys[i])
        {
            lxkeyrelease (held_keys[i]);
            held_keys[i] = SCANCODE_NONE;
        }
    }
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * key_event () - handle press or release of a key
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
key_event (int idx, uint16_t scancode, int pressed, int repeated)
{
    if (pressed)
    {
        if (lxmapkey_menu_enabled)
        {
            lxmapkey_menu_scancode = scancode;                                      // key repeat is welcome in the menu
        }
        else if (! repeated)
        {
            held_keys[idx] = scancode;
            lxkeypress (scancode);

            if (lxmapkey_menu_enabled)                                              // this key opened the menu
            {
                release_all_keys ();
            }
        }

        if (scancode == SCANCODE_F12)
        {
            steccy_exit = 1;
        }
    }
    else if (held_keys[idx])
    {
        lxkeyrelease (held_keys[idx]);
        held_keys[idx] = SCANCODE_NONE;
    }
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * gamepad: D-pad or left stick = joystick (mapped to the keypad keys), A = fire, Start = menu
 * in the menu: D-pad = cursor keys, A = Enter, B = Escape
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
typedef struct
{
    uint16_t    game_scancode;
    uint16_t    menu_scancode;
} PAD_KEY;

enum { PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT, PAD_FIRE, PAD_BACK, PAD_MENU, N_PAD_KEYS };

static const PAD_KEY        pad_keys[N_PAD_KEYS] =
{
    [PAD_UP]    = { SCANCODE_KEYPAD_8,  SCANCODE_U_ARROW    },
    [PAD_DOWN]  = { SCANCODE_KEYPAD_2,  SCANCODE_D_ARROW    },
    [PAD_LEFT]  = { SCANCODE_KEYPAD_4,  SCANCODE_L_ARROW    },
    [PAD_RIGHT] = { SCANCODE_KEYPAD_6,  SCANCODE_R_ARROW    },
    [PAD_FIRE]  = { SCANCODE_KEYPAD_0,  SCANCODE_ENTER      },
    [PAD_BACK]  = { SCANCODE_NONE,      SCANCODE_ESC        },
    [PAD_MENU]  = { SCANCODE_TAB,       SCANCODE_ESC        },
};

static uint8_t              pad_state[N_PAD_KEYS];
static uint16_t             pad_held[N_PAD_KEYS];

static void
pad_update (void)
{
    uint8_t     state[N_PAD_KEYS];
    int         x;
    int         y;
    int         i;

    if (! controller)
    {
        return;
    }

    x = SDL_GameControllerGetAxis (controller, SDL_CONTROLLER_AXIS_LEFTX);
    y = SDL_GameControllerGetAxis (controller, SDL_CONTROLLER_AXIS_LEFTY);

    state[PAD_UP]       = y < -STICK_THRESHOLD || SDL_GameControllerGetButton (controller, SDL_CONTROLLER_BUTTON_DPAD_UP);
    state[PAD_DOWN]     = y >  STICK_THRESHOLD || SDL_GameControllerGetButton (controller, SDL_CONTROLLER_BUTTON_DPAD_DOWN);
    state[PAD_LEFT]     = x < -STICK_THRESHOLD || SDL_GameControllerGetButton (controller, SDL_CONTROLLER_BUTTON_DPAD_LEFT);
    state[PAD_RIGHT]    = x >  STICK_THRESHOLD || SDL_GameControllerGetButton (controller, SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
    state[PAD_FIRE]     = SDL_GameControllerGetButton (controller, SDL_CONTROLLER_BUTTON_A);
    state[PAD_BACK]     = SDL_GameControllerGetButton (controller, SDL_CONTROLLER_BUTTON_B);
    state[PAD_MENU]     = SDL_GameControllerGetButton (controller, SDL_CONTROLLER_BUTTON_START);

    for (i = 0; i < N_PAD_KEYS; i++)
    {
        if (state[i] == pad_state[i])
        {
            continue;
        }

        pad_state[i] = state[i];

        if (state[i])
        {
            if (lxmapkey_menu_enabled)
            {
                lxmapkey_menu_scancode = pad_keys[i].menu_scancode;
            }
            else if (pad_keys[i].game_scancode != SCANCODE_NONE)
            {
                pad_held[i] = pad_keys[i].game_scancode;
                lxkeypress (pad_held[i]);
            }
        }
        else if (pad_held[i])
        {
            lxkeyrelease (pad_held[i]);
            pad_held[i] = SCANCODE_NONE;
        }
    }
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * x11_init () - open window
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
int
x11_init (char * geometry)
{
    int     width   = MINIMAL_WIDTH;                                                // default width
    int     height  = MINIMAL_HEIGHT;                                               // default height

    if (geometry)
    {
        width = atoi (geometry);

        while (*geometry && *geometry != 'x')
        {
            geometry++;
        }

        if (*geometry == 'x')
        {
            height = atoi (geometry + 1);
        }

        if (width < MINIMAL_WIDTH)
        {
            width = MINIMAL_WIDTH;
        }
        else if (width > MAXIMAL_WIDTH)
        {
            width = MAXIMAL_WIDTH;
        }

        if (height < MINIMAL_HEIGHT)
        {
            height = MINIMAL_HEIGHT;
        }
        else if (height > MAXIMAL_HEIGHT)
        {
            height = MAXIMAL_HEIGHT;
        }
    }

    if (SDL_Init (SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) < 0)
    {
        fprintf (stderr, "SDL_Init: %s\n", SDL_GetError ());
        return -1;
    }

    screen_width    = width;
    screen_height   = height;
    pixels          = calloc ((size_t) width * height, sizeof (uint32_t));

    window = SDL_CreateWindow ("STECCY", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_RESIZABLE);

    if (window)
    {
        renderer = SDL_CreateRenderer (window, -1, 0);
    }

    if (renderer)
    {
        SDL_RenderSetLogicalSize (renderer, width, height);                         // scale picture if window is resized
        texture = SDL_CreateTexture (renderer, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_STREAMING, width, height);
    }

    if (! pixels || ! texture)
    {
        fprintf (stderr, "cannot create window: %s\n", SDL_GetError ());
        x11_deinit ();
        return -1;
    }

    lxdisplay_init (width, height);
    present ();

    return 0;
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * x11_event () - handle events; delivers at most one key per call, like the X11 version
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
void
x11_event (void)
{
    SDL_Event   event;

    while (SDL_PollEvent (&event))
    {
        if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP)
        {
            int         idx = event.key.keysym.scancode;
            uint16_t    scancode;

            if (idx < 0 || idx >= SDL_NUM_SCANCODES)
            {
                continue;
            }

            scancode = sdl_to_scancode[idx];

            if (scancode != SCANCODE_NONE)
            {
                key_event (idx, scancode, event.type == SDL_KEYDOWN, event.key.repeat);
                break;
            }
        }
        else if (event.type == SDL_QUIT)
        {
            steccy_exit = 1;

            if (lxmapkey_menu_enabled)
            {
                lxmapkey_menu_scancode = SCANCODE_ESC;                              // leave the menu
            }
        }
        else if (event.type == SDL_WINDOWEVENT)
        {
            if (event.window.event == SDL_WINDOWEVENT_FOCUS_LOST)
            {
                release_all_keys ();
            }
            else if (event.window.event == SDL_WINDOWEVENT_EXPOSED || event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
            {
                screen_dirty = 1;
            }
        }
        else if (event.type == SDL_CONTROLLERDEVICEADDED)
        {
            if (! controller)
            {
                controller = SDL_GameControllerOpen (event.cdevice.which);
            }
        }
        else if (event.type == SDL_CONTROLLERDEVICEREMOVED)
        {
            if (controller && SDL_JoystickInstanceID (SDL_GameControllerGetJoystick (controller)) == event.cdevice.which)
            {
                SDL_GameControllerClose (controller);
                controller = NULL;
                release_all_keys ();
            }
        }
    }

    pad_update ();

    if (screen_dirty && SDL_GetTicks () - last_present >= PRESENT_MSEC)
    {
        present ();
    }
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * fill_rectangle () - fill rectangle, coordinates are inclusive
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
void
fill_rectangle (uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint32_t color)
{
    int     x;
    int     y;

    if (! pixels)
    {
        return;
    }

    for (y = y1; y <= y2 && y < screen_height; y++)
    {
        uint32_t *  line = pixels + (size_t) y * screen_width;

        for (x = x1; x <= x2 && x < screen_width; x++)
        {
            line[x] = color;
        }
    }

    screen_dirty = 1;
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * draw_rectangle () - draw frame of a rectangle
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
void
draw_rectangle (uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint32_t color)
{
    fill_rectangle (x1, y1, x2, y1, color);
    fill_rectangle (x1, y2, x2, y2, color);
    fill_rectangle (x1, y1, x1, y2, color);
    fill_rectangle (x2, y1, x2, y2, color);
}

void
x11_flush (void)
{
    if (screen_dirty && SDL_GetTicks () - last_present >= PRESENT_MSEC)
    {
        present ();
    }
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * x11_deinit () - close window
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
void
x11_deinit (void)
{
    if (controller)
    {
        SDL_GameControllerClose (controller);
        controller = NULL;
    }

    if (texture)
    {
        SDL_DestroyTexture (texture);
        texture = NULL;
    }

    if (renderer)
    {
        SDL_DestroyRenderer (renderer);
        renderer = NULL;
    }

    if (window)
    {
        SDL_DestroyWindow (window);
        window = NULL;
    }

    free (pixels);
    pixels = NULL;

    SDL_Quit ();
}
