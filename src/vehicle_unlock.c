/*
 * The Burnout 3 car and the Madden van without those games' saves: the mod
 * bonus_vehicles (config/mods.ini), off by default.
 *
 * When a profile is made, the game looks for a Burnout 3 and a Madden save
 * and sets one flag for each in the profile (+0x4C4 and +0x4C5).
 * sub_0003BB10 (eax = the profile) works out everything the profile has
 * unlocked, these two vehicles from those flags. It also runs when a profile
 * is loaded, so setting the flags before it covers old profiles too. The
 * game saves the flags with the profile, as when it finds the saves itself.
 */
#include <stdio.h>
#include <stdint.h>

#include "recomp_types.h"
#include "xr_mods.h"
#include "platform/host_log.h"

#define FOUND_BURNOUT3 0x4C4u   /* byte, profile + this */
#define FOUND_MADDEN   0x4C5u

extern void sub_0003BB10_gen(void);

void bo4_unlock_vehicles(void)
{
    static int on = -1, logged;

    if (on < 0)
        on = xr_mod_on("bonus_vehicles");
    if (on && g_eax) {
        if (!logged) {
            logged = 1;
            xbox_HostLog("[UNLOCK] Burnout 3 save flag %d -> 1, Madden %d -> 1\n",
                         MEM8(g_eax + FOUND_BURNOUT3), MEM8(g_eax + FOUND_MADDEN));
        }
        MEM8(g_eax + FOUND_BURNOUT3) = 1;
        MEM8(g_eax + FOUND_MADDEN) = 1;
    }
    sub_0003BB10_gen();
}
