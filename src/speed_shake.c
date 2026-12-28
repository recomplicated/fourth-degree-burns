/*
 * No camera shake at high speed: the mod no_speed_shake (config/mods.ini),
 * off by default.
 *
 * sub_00155340 (edx = the car) runs every frame. After three seconds of
 * boost, above a share of the car's top speed (0.75, at 0x42B8C4), it builds
 * up shake type 11 of the camera's shake effect over five seconds. The share
 * is raised out of reach for the call and put back after, so the build-up
 * stays at zero. The other shakes (crashes, the kick as a boost starts) are
 * started elsewhere. How it was found: docs/mods.md.
 */
#include <stdio.h>
#include <stdint.h>

#include "recomp_types.h"
#include "xr_mods.h"
#include "platform/host_log.h"

#define SPEED_SHARE 0x42B8C4u   /* float, of the car's top speed */

extern void sub_00155340_gen(void);

void bo4_speed_shake(void)
{
    static int on = -1;
    float saved;

    if (on < 0) {
        on = xr_mod_on("no_speed_shake");
        if (on) {
            xbox_HostLog("[SHAKE] high-speed camera shake off (share %g)\n",
                         MEMF(SPEED_SHARE));
        }
    }
    if (!on) {
        sub_00155340_gen();
        return;
    }
    saved = MEMF(SPEED_SHARE);
    MEMF(SPEED_SHARE) = 1000.0f;
    sub_00155340_gen();
    MEMF(SPEED_SHARE) = saved;
}
