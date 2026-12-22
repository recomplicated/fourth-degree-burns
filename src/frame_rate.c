/*
 * 60 fps everywhere: the mod frame_rate_60 (config/mods.ini), off by default.
 *
 * The game drops to 30 fps in two ways:
 *
 * - sub_000201A0, called as the screen changes: with al set it runs at half
 *   the display's rate. It sets the step the game advances by each frame
 *   (0x4EDF78) and D3D's present interval (0x86DC7C) together, so the game
 *   keeps its speed at either rate. The menus and movies ask for half.
 * - a flag in the game's state, +0x5B297: sub_00015100 (esi = the state)
 *   reads it every frame and presents every second refresh while it is set.
 *   Split screen, takedown cameras and Crash events set it.
 *
 * The mod asks for the full rate in the first and clears the flag before the
 * second. How it was found: docs/mods.md.
 */
#include <stdio.h>
#include <stdint.h>

#include "recomp_types.h"
#include "xr_mods.h"

#define HALF_RATE_FLAG 0x5B297u   /* byte, in the game's state */

extern void sub_000201A0_gen(void);
extern void sub_00015100_gen(void);

static int mod_on(void)
{
    static int on = -1;

    if (on < 0) {
        on = xr_mod_on("frame_rate_60");
        if (on) {
            fprintf(stderr, "[FRAME RATE] 60 fps everywhere\n");
            fflush(stderr);
        }
    }
    return on;
}

void bo4_frame_rate(void)
{
    if (mod_on())
        g_eax &= ~0xFFu;
    sub_000201A0_gen();
}

void bo4_frame_present(void)
{
    if (mod_on() && g_esi)
        MEM8(g_esi + HALF_RATE_FLAG) = 0;
    sub_00015100_gen();
}
