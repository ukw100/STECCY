/*-------------------------------------------------------------------------------------------------------------------------------------------
 * delay.c - delay functions
 *-------------------------------------------------------------------------------------------------------------------------------------------
 * MIT License
 *
 * Copyright (c) 2014-2026 Frank Meyer - frank(at)fli4l.de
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
#include <stdint.h>
#include "delay.h"

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * The delay functions use the DWT cycle counter of the Cortex-M core instead of a periodic SysTick interrupt:
 *
 *  - no interrupt load (a SysTick every 5 usec cost several percent of the CPU time of the Z80 emulation)
 *  - can be used in interrupt service routines, too, and by several contexts at the same time (no shared counter)
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
/*-------------------------------------------------------------------------------------------------------------------------------------------
 * DWT (Data Watchpoint and Trace) registers of Cortex-M3/M4 - not defined in the CMSIS version used here
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
#define DELAY_DWT_CTRL              (*((volatile uint32_t *) 0xE0001000))               // DWT control register
#define DELAY_DWT_CYCCNT            (*((volatile uint32_t *) 0xE0001004))               // DWT cycle counter register
#define DELAY_DWT_CYCCNTENA         (1UL << 0)                                          // enable cycle counter

static uint32_t             cycles_per_usec = 168;                              // CPU cycles per usec, set by delay_init()
static uint32_t             cycles_per_msec = 168000;                           // CPU cycles per msec, set by delay_init()

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * delay_enable_cycle_counter() - enable DWT cycle counter
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
delay_enable_cycle_counter (void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;                             // enable trace and debug blocks
    DELAY_DWT_CYCCNT = 0;
    DELAY_DWT_CTRL |= DELAY_DWT_CYCCNTENA;                                        // enable cycle counter
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * delay_cycles() - busy wait for n CPU cycles (n must be < 2^31), wrap around safe
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
delay_cycles (uint32_t cycles)
{
    uint32_t    start;

    if (! (DELAY_DWT_CTRL & DELAY_DWT_CYCCNTENA))                                 // delay_init() not called yet
    {
        delay_enable_cycle_counter ();
    }

    start = DELAY_DWT_CYCCNT;

    while ((uint32_t) (DELAY_DWT_CYCCNT - start) < cycles)
    {
        ;
    }
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * delay_usec() - delay n microseconds (usec)
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
void
delay_usec (uint32_t usec)
{
    while (usec > 1000)                                                         // avoid overflow of 32 bit cycle value
    {
        delay_cycles (cycles_per_msec);
        usec -= 1000;
    }

    delay_cycles (usec * cycles_per_usec);
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * delay_msec() - delay n milliseconds (msec)
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
void
delay_msec (uint32_t msec)
{
    while (msec--)
    {
        delay_cycles (cycles_per_msec);
    }
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * delay_sec() - delay n seconds (sec)
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
void
delay_sec (uint32_t sec)
{
    while (sec--)
    {
        delay_msec (1000);
    }
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * delay_init() - init delay functions
 *
 * The parameter (resolution) is not used anymore, it is only kept for compatibility. Call after SystemCoreClockUpdate().
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
void
delay_init (uint_fast8_t res)
{
    (void) res;

    cycles_per_usec = SystemCoreClock / 1000000;
    cycles_per_msec = SystemCoreClock / 1000;
    delay_enable_cycle_counter ();
}