/*
 * Aftertouch five times as strong: the mod aftertouch_x5 (config/mods.ini), off
 * by default.
 *
 * sub_00100990 steers a wreck from the stick (eax = the car). It pushes the
 * wreck by stick direction x 0.04 x a strength, and limits its turn to
 * 0.4 / (1 + [car + 0x14F4]) x the same strength. The strength, at car +
 * 0x138C, is the car's "Physics/Aftertouch / Maximum Value" (1.0), copied
 * from its physics block by sub_001172A0; nothing else reads it. It is
 * multiplied by FACTOR for the call and put back after (5: plain to feel
 * while testing; to be tuned by playing). How it was found: docs/mods.md.
 */
#include <stdio.h>
#include <stdint.h>

#include "recomp_types.h"
#include "xr_mods.h"

#define STRENGTH 0x138Cu    /* float, car + this */
#define FACTOR   5.0f

extern void sub_00100990_gen(void);

void bo4_aftertouch_steer(void)
{
    static int on = -1, logged;
    uint32_t car = g_eax;
    float saved;

    if (on < 0)
        on = xr_mod_on("aftertouch_x5");
    if (!on || !car) {
        sub_00100990_gen();
        return;
    }
    saved = MEMF(car + STRENGTH);
    if (!logged) {
        logged = 1;
        fprintf(stderr, "[AFTERTOUCH] strength %g x %g while steering\n", saved, FACTOR);
        fflush(stderr);
    }
    MEMF(car + STRENGTH) = saved * FACTOR;
    sub_00100990_gen();
    MEMF(car + STRENGTH) = saved;
}
