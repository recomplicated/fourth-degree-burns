/*
 * A button skips the EA and Criterion logos: the mod skip_logos
 * (config/mods.ini), off by default.
 *
 * The game already lets a button skip the opening movie, but not the logos
 * before it. Each logo is a screen that plays one movie (sub_000923E0 EA,
 * sub_00092340 Criterion): a function called with an event, 4 each frame. When
 * its movie has ended, the frame event moves on to the next screen.
 *
 * So when a button is pressed while a logo plays, the mod says its movie has
 * ended. The game stops it and moves on the way it always does.
 * How it was found: docs/mods.md.
 */
#include <stdint.h>

#include "recomp_types.h"
#include "xr_mods.h"
#include "platform/host_log.h"

#define MOVIE 0x5D7A54u         /* the menus' movie: */
#define MOVIE_PLAYING 3u
#define MOVIE_ENDED 4u

#define EVENT_FRAME 4u

#define PADS 0x4EE4A4u          /* four of them */
#define PAD_SIZE 0x168u
#define PAD_PRESSED 0x14u       /* 16 bits, set for the frame a button goes down */
#define BUTTON_SIZE 0xCu

extern void sub_000923E0_gen(void);
extern void sub_00092340_gen(void);

static int button_pressed(void)
{
    /* Start, Back, A, B, X, Y: what skips the opening movie. */
    static const uint8_t buttons[] = { 0x0C, 0x0D, 0x10, 0x11, 0x12, 0x13 };
    uint32_t pad, i;

    for (pad = 0; pad < 4; pad++)
        for (i = 0; i < sizeof buttons; i++)
            if (MEM16(PADS + pad * PAD_SIZE + PAD_PRESSED + buttons[i] * BUTTON_SIZE))
                return 1;
    return 0;
}

static void logo(const char *name)
{
    static int on = -1;

    if (on < 0)
        on = xr_mod_on("skip_logos");
    if (!on || MEM32(g_esp + 4) != EVENT_FRAME || MEM32(MOVIE) != MOVIE_PLAYING
        || !button_pressed())
        return;
    MEM32(MOVIE) = MOVIE_ENDED;
    xbox_HostLog("[SKIP LOGOS] %s\n", name);
}

void bo4_ea_logo(void)
{
    logo("EA");
    sub_000923E0_gen();
}

void bo4_criterion_logo(void)
{
    logo("Criterion");
    sub_00092340_gen();
}
