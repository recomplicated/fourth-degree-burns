/*
 * Stronger aftertouch: the mod aftertouch (config/mods.ini), off by default;
 * its value "strength" (2 by default, the Mods tab) is the factor.
 *
 * sub_00100990 steers a wreck from the stick (eax = the car). It pushes the
 * wreck by stick direction x 0.04 x a strength, and limits its turn to
 * 0.4 / (1 + [car + 0x14F4]) x the same strength. The strength, at car +
 * 0x138C, is the car's "Physics/Aftertouch / Maximum Value" (1.0), copied
 * from its physics block by sub_001172A0; nothing else reads it. It is
 * multiplied by the factor for the call and put back after. How it was
 * found: docs/mods.md.
 */
#include <stdio.h>
#include <stdint.h>

#include "recomp_types.h"
#include "xr_mods.h"
#include "platform/host_log.h"

#define STRENGTH 0x138Cu    /* float, car + this */

extern void sub_00100990_gen(void);

void bo4_aftertouch_steer(void)
{
    static int on = -1;
    static float logged;
    uint32_t car = g_eax;
    float saved, factor;

    if (on < 0)
        on = xr_mod_on("aftertouch");
    if (!on || !car) {
        sub_00100990_gen();
        return;
    }
    saved = MEMF(car + STRENGTH);
    factor = (float)xr_mod_value("aftertouch", "strength");
    if (factor != logged) {
        logged = factor;
        xbox_HostLog("[AFTERTOUCH] strength %g x %g while steering\n", saved, factor);
    }
    MEMF(car + STRENGTH) = saved * factor;
    sub_00100990_gen();
    MEMF(car + STRENGTH) = saved;
}
