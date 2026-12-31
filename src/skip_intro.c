/*
 * No logo movies at startup: the mod skip_intro (config/mods.ini), off by default.
 *
 * The game starts with three screens that each play one movie: EA
 * (sub_000923E0), Criterion (sub_00092340) and the opening movie
 * (sub_00092150). A screen is a function called with an event: 3 as it opens, 4
 * each frame, 5 for a button. When its movie has ended, the frame event sends
 * the screen its own "continue" button, and that opens the next one.
 *
 * So once a movie plays, the mod says it has ended. The game stops it and moves
 * on the way it always does. The opening movie is also what plays when the title
 * screen is left alone; only its first showing is skipped.
 * How it was found: docs/mods.md.
 */
#include <stdio.h>
#include <stdint.h>

#include "recomp_types.h"
#include "xr_mods.h"
#include "platform/host_log.h"

#define MOVIE 0x5D7A54u         /* the menus' movie: */
#define MOVIE_PLAYING 3u
#define MOVIE_ENDED 4u

#define EVENT_OPEN 3u
#define EVENT_FRAME 4u

extern void sub_000923E0_gen(void);
extern void sub_00092340_gen(void);
extern void sub_00092150_gen(void);

static void skip(const char *name)
{
    static int on = -1;

    if (on < 0)
        on = xr_mod_on("skip_intro");
    if (!on || MEM32(g_esp + 4) != EVENT_FRAME || MEM32(MOVIE) != MOVIE_PLAYING)
        return;
    MEM32(MOVIE) = MOVIE_ENDED;
    xbox_HostLog("[SKIP INTRO] %s movie skipped\n", name);
}

void bo4_ea_screen(void)
{
    skip("EA");
    sub_000923E0_gen();
}

void bo4_criterion_screen(void)
{
    skip("Criterion");
    sub_00092340_gen();
}

void bo4_opening_screen(void)
{
    static int shown;

    if (MEM32(g_esp + 4) == EVENT_OPEN)
        shown++;
    if (shown == 1)
        skip("opening");
    sub_00092150_gen();
}
