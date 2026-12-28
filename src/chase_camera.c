/*
 * Chase camera height, distance and tilt: the mod chase_camera
 * (config/mods.ini), off by default; its values "height", "distance" and
 * "tilt" (the Mods tab) are added to the car's own.
 *
 * The camera behind the car is placed by sub_001527B0 (its first frame) and
 * sub_00152CC0 (every frame after). ecx is the camera, and [ecx + 0x14] the
 * "Camera/Follow" values of the car it follows: the offset from the car (y up,
 * z negative behind) and the angle it looks down, in degrees. Each car has its
 * own, and other cameras read them too (crashes), so they are changed for the
 * call only. How they were found: docs/mods.md.
 */
#include <stdio.h>
#include <stdint.h>

#include "recomp_types.h"
#include "xr_mods.h"
#include "platform/host_log.h"

#define FOLLOW 0x14u        /* pointer, camera + this */
#define OFFSET_Y 0x04u      /* floats, follow values + these */
#define OFFSET_Z 0x08u
#define DOWN_ANGLE 0x30u

extern void sub_001527B0_gen(void);
extern void sub_00152CC0_gen(void);

static void with_offsets(void (*place)(void))
{
    static int on = -1;
    static int logged;
    uint32_t follow;
    float y, z, angle;

    if (on < 0)
        on = xr_mod_on("chase_camera");
    follow = on && g_ecx ? MEM32(g_ecx + FOLLOW) : 0;
    if (!follow) {
        place();
        return;
    }
    y = MEMF(follow + OFFSET_Y);
    z = MEMF(follow + OFFSET_Z);
    angle = MEMF(follow + DOWN_ANGLE);
    MEMF(follow + OFFSET_Y) = y + (float)xr_mod_value("chase_camera", "height");
    MEMF(follow + OFFSET_Z) = z - (float)xr_mod_value("chase_camera", "distance");
    MEMF(follow + DOWN_ANGLE) = angle + (float)xr_mod_value("chase_camera", "tilt");
    if (!logged) {
        logged = 1;
        xbox_HostLog("[CAMERA] height %g -> %g, distance %g -> %g, tilt %g -> %g\n",
                     y, MEMF(follow + OFFSET_Y), -z, -MEMF(follow + OFFSET_Z),
                     angle, MEMF(follow + DOWN_ANGLE));
    }
    place();
    MEMF(follow + OFFSET_Y) = y;
    MEMF(follow + OFFSET_Z) = z;
    MEMF(follow + DOWN_ANGLE) = angle;
}

void bo4_camera_start(void) { with_offsets(sub_001527B0_gen); }

void bo4_camera_follow(void) { with_offsets(sub_00152CC0_gen); }
