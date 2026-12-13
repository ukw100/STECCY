/*-------------------------------------------------------------------------------------------------------------------------------------------
 * lxay.c - AY-3-8912 sound chip of the ZX Spectrum 128K
 *-------------------------------------------------------------------------------------------------------------------------------------------
 * The chip is clocked with 1.7734 MHz. All generators are advanced in steps of 8 clock cycles ("ticks"):
 *
 *  tone     : output toggles every TP ticks         -> f = clock / (16 * TP)
 *  noise    : shift register every 2 * NP ticks     -> f = clock / (16 * NP)
 *  envelope : next of 16 levels every 2 * EP ticks  -> f = clock / (256 * EP)
 *
 * The chip advances in real time, so the pitch is correct.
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
#include <string.h>

#include "lxay.h"

#define TICKS_PER_SEC       221675                                              // 1773400 Hz / 8

#define REG_NOISE_PERIOD    6
#define REG_MIXER           7
#define REG_VOLUME_A        8
#define REG_ENV_FINE        11
#define REG_ENV_COARSE      12
#define REG_ENV_SHAPE       13

#define SHAPE_HOLD          0x01
#define SHAPE_ALTERNATE     0x02
#define SHAPE_ATTACK        0x04
#define SHAPE_CONTINUE      0x08

static const uint8_t    reg_mask[16] =                                          // unused bits read as 0
{
    0xFF, 0x0F, 0xFF, 0x0F, 0xFF, 0x0F, 0x1F, 0xFF, 0x1F, 0x1F, 0x1F, 0xFF, 0xFF, 0x0F, 0xFF, 0xFF
};

static const float      volume[16] =                                            // measured, logarithmic
{
    0.0000f, 0.0137f, 0.0205f, 0.0291f, 0.0423f, 0.0618f, 0.0847f, 0.1369f,
    0.1691f, 0.2647f, 0.3527f, 0.4499f, 0.5704f, 0.6873f, 0.8482f, 1.0000f
};

static uint8_t          regs[16];
static uint8_t          selected;

static uint32_t         tone_cnt[3];
static uint8_t          tone_out[3];
static uint32_t         noise_cnt;
static uint32_t         noise_rng = 1;                                          // 17 bit shift register
static uint32_t         env_cnt;
static int              env_step;                                               // 15 ... 0
static uint8_t          env_attack;                                             // 0: falling, 15: rising
static uint8_t          env_holding;

static uint32_t         tick_frac;

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * env_restart () - restart envelope (on every write of the shape register)
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
env_restart (void)
{
    env_cnt     = 0;
    env_step    = 15;
    env_holding = 0;
    env_attack  = (regs[REG_ENV_SHAPE] & SHAPE_ATTACK) ? 15 : 0;
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * env_next () - next envelope level
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static void
env_next (void)
{
    uint8_t shape = regs[REG_ENV_SHAPE];

    if (env_holding || --env_step >= 0)
    {
        return;
    }

    if (! (shape & SHAPE_CONTINUE))                                             // one cycle, then silence
    {
        env_holding = 1;
        env_attack  = 0;
        env_step    = 0;
    }
    else
    {
        if (shape & SHAPE_ALTERNATE)
        {
            env_attack ^= 15;
        }

        if (shape & SHAPE_HOLD)
        {
            env_holding = 1;
            env_step    = 0;
        }
        else
        {
            env_step = 15;
        }
    }
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * tick () - advance the generators by 8 clock cycles, returns sum of the 3 channels (0.0 - 3.0)
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
static float
tick (void)
{
    float       sum = 0.0f;
    uint32_t    period;
    int         ch;

    period = regs[REG_NOISE_PERIOD] ? regs[REG_NOISE_PERIOD] : 1;

    if (++noise_cnt >= 2 * period)
    {
        noise_cnt = 0;
        noise_rng = (noise_rng >> 1) | (((noise_rng ^ (noise_rng >> 3)) & 1) << 16);
    }

    period = regs[REG_ENV_FINE] | (regs[REG_ENV_COARSE] << 8);

    if (++env_cnt >= 2 * (period ? period : 1))
    {
        env_cnt = 0;
        env_next ();
    }

    for (ch = 0; ch < 3; ch++)
    {
        uint8_t mixer       = regs[REG_MIXER];
        uint8_t amplitude   = regs[REG_VOLUME_A + ch];
        uint8_t level;

        period = regs[2 * ch] | (regs[2 * ch + 1] << 8);

        if (++tone_cnt[ch] >= (period ? period : 1))
        {
            tone_cnt[ch]    = 0;
            tone_out[ch]   ^= 1;
        }

        level = (amplitude & 0x10) ? (env_step ^ env_attack) : (amplitude & 0x0F);

        if ((tone_out[ch] | ((mixer >> ch) & 1)) & ((noise_rng & 1) | ((mixer >> (ch + 3)) & 1)))
        {
            sum += volume[level];
        }
    }

    return sum;
}

/*-------------------------------------------------------------------------------------------------------------------------------------------
 * ay_sample () - next sample: average over the ticks within its time
 *-------------------------------------------------------------------------------------------------------------------------------------------
 */
float
ay_sample (uint32_t sample_rate)
{
    float       sum = 0.0f;
    uint32_t    n = 0;

    tick_frac += TICKS_PER_SEC;

    while (tick_frac >= sample_rate)
    {
        tick_frac -= sample_rate;
        sum += tick ();
        n++;
    }

    return n ? sum / (3.0f * (float) n) : 0.0f;
}

void
ay_reset (void)
{
    memset (regs, 0, sizeof (regs));
    selected = 0;
    env_restart ();
}

void
ay_select (uint8_t reg)
{
    selected = reg;
}

uint8_t
ay_selected (void)
{
    return selected;
}

void
ay_write (uint8_t value)
{
    if (selected < 16)
    {
        regs[selected] = value & reg_mask[selected];

        if (selected == REG_ENV_SHAPE)
        {
            env_restart ();
        }
    }
}

uint8_t
ay_read (void)
{
    return (selected < 16) ? regs[selected] : 0xFF;
}
