/*
 * Detailed cars and traffic farther away: the mod car_detail
 * (config/mods.ini), off by default; its value "distance" (3 by default, the
 * Mods tab) is the factor.
 *
 * The game picks a vehicle's model by its distance from the camera:
 * sub_00197670 one of four for a race car, sub_001A70D0 one of three for
 * traffic, wrecks included. The distances are five floats that sub_00015980
 * sets when a race loads; they are multiplied right after, so a new factor
 * takes effect from the next race. The first two
 * also fade the finer shading in. Traffic's farthest distance (275, at
 * 0x6C1E50) is left alone.
 */
#include <stdio.h>
#include <stdint.h>

#include "recomp_types.h"
#include "xr_mods.h"
#include "platform/host_log.h"

extern void sub_00015980_gen(void);

static const struct { uint32_t va; float stock; } distances[] = {
    { 0x556E08u, 15.0f }, { 0x556E0Cu, 30.0f }, { 0x556E10u, 60.0f }, /* race cars */
    { 0x556E14u, 20.0f }, { 0x556E18u, 80.0f },                       /* traffic */
};

void bo4_car_detail(void)
{
    static int on = -1;
    static float logged;
    int i, changed = 0;
    float factor;

    sub_00015980_gen();
    if (on < 0)
        on = xr_mod_on("car_detail");
    if (!on)
        return;
    factor = (float)xr_mod_value("car_detail", "distance");
    /* Only the game's own values: it can return without setting them again. */
    for (i = 0; i < 5; i++)
        if (MEMF(distances[i].va) == distances[i].stock) {
            MEMF(distances[i].va) = distances[i].stock * factor;
            changed++;
        }
    if (changed && factor != logged) {
        logged = factor;
        xbox_HostLog("[DETAIL] %d model distances x %g\n", changed, factor);
    }
}
