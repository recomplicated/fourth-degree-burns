/*
 * Speeds in km/h, distances in km and metres: the mod metric_units
 * (config/mods.ini), off by default.
 *
 * The game has both sets of units and picks one by its language (0x475CAC):
 * UK and US English get MPH, miles and feet, every other language KPH, km and
 * metres, the numbers converted too. The US game always sets US English. The
 * functions that read the language only for units see another one for the call;
 * text and online play keep the real one. How it was found: docs/mods.md.
 */
#include <stdio.h>
#include <stdint.h>

#include "recomp_types.h"
#include "xr_mods.h"
#include "platform/host_log.h"

#define LANGUAGE    0x475CACu   /* 0 UK English, 1 US English, 2 and up others */
#define NOT_ENGLISH 2u

void bo4_metric_units(void (*game)(void))
{
    static int on = -1;
    uint32_t language;

    if (on < 0) {
        on = xr_mod_on("metric_units");
        if (on) {
            xbox_HostLog("[UNITS] km/h, km and metres (language %u)\n",
                         MEM32(LANGUAGE));
        }
    }
    if (!on) {
        game();
        return;
    }
    language = MEM32(LANGUAGE);
    MEM32(LANGUAGE) = NOT_ENGLISH;
    game();
    MEM32(LANGUAGE) = language;
}
