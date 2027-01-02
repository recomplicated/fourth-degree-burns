/*
 * The race HUD in its own shape in widescreen, not stretched with the picture.
 *
 * The game draws its HUD 640 wide whatever the picture's shape. sub_0006C9A0
 * (ebx = the HUD) draws a tree of parts for each player; each part hangs from
 * one of a few anchors, near the left edge, the middle or the right edge. For
 * the call each anchor is drawn 3/4 as wide, about the middle or its edge of
 * what the overscan crop leaves, and then put back. How it was found:
 * docs/mods.md.
 *
 * On when the console's widescreen setting is.
 */
#include <stdio.h>
#include <stdint.h>

#include "recomp_types.h"
#include "kernel.h"                /* the console's widescreen setting */
#include "platform/host_log.h"

#define NARROW       0.75f         /* 4:3 over 16:9 */
#define WIDTH        640.0f
#define MAX_ANCHORS  64

#define HUD_SCREENS  0x288u        /* one for each player */
#define HUD_COUNT    0x5D4u
#define SCREEN_SIZE  0x2E8u
#define SCREEN_ROOT  0x14u
#define PART_X       0x0u          /* a part: place and scale in its parent */
#define PART_SCALE_X 0x8u
#define PART_CHILD   0x44u         /* a list: the next one, then at + 8 the part */

extern void sub_0006C9A0_gen(void);
extern unsigned nv2a_vk_present_overscan_is(void);   /* the toolkit's nv2a_vk_present.h: per mille */

static float edge(float x)
{
    float crop = WIDTH * (float)nv2a_vk_present_overscan_is() / 1000.0f;

    return x < WIDTH / 3 ? crop : x > WIDTH * 2 / 3 ? WIDTH - crop : WIDTH / 2;
}

void bo4_hud_widescreen(void)
{
    static int on = -1;
    struct { uint32_t part; float x, scale; } was[MAX_ANCHORS];
    uint32_t i, node;
    int n = 0;

    if (on < 0) {
        on = xbox_VideoWidescreen();
        if (on)
            xbox_HostLog("[HUD] widescreen: drawn in its own shape\n");
    }
    for (i = 0; on && i < MEM32(g_ebx + HUD_COUNT); i++) {
        uint32_t root = MEM32(g_ebx + HUD_SCREENS + i * SCREEN_SIZE + SCREEN_ROOT);

        for (node = MEM32(root + PART_CHILD); node && n < MAX_ANCHORS; node = MEM32(node)) {
            uint32_t part = node + 8;
            float x = MEMF(part + PART_X), e = edge(x);

            if (MEMF(part + PART_SCALE_X) >= WIDTH)
                continue;          /* covers a player's whole half in split screen */
            was[n].part = part;
            was[n].x = x;
            was[n++].scale = MEMF(part + PART_SCALE_X);
            MEMF(part + PART_X) = e + (x - e) * NARROW;
            MEMF(part + PART_SCALE_X) *= NARROW;
        }
    }
    sub_0006C9A0_gen();
    while (n--) {
        MEMF(was[n].part + PART_X) = was[n].x;
        MEMF(was[n].part + PART_SCALE_X) = was[n].scale;
    }
}
