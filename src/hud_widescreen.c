/*
 * The race HUD, the menus and the song's card in their own shape in widescreen, not
 * stretched with the picture.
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

#define EA_TRAX      0x479130u     /* the song's card: a tree of its own, at the left */
#define PICTURE_WIDTH 0x556DB0u
#define FLYING_TEXTS 0x448290u
#define FLYING_TEXT_SIZE 0x1C0u

extern void sub_0006C9A0_gen(void);
extern void sub_001CE850_gen(void);
extern void sub_0026F5C0_gen(void);
extern void sub_0001C430_gen(void);
extern void sub_000C6200_gen(void);
extern void sub_002710C9(void);    /* ecx = an item, (box): measures it */
extern unsigned nv2a_vk_present_overscan_is(void);   /* the toolkit's nv2a_vk_present.h: per mille */

static float edge(float x)
{
    float crop = WIDTH * (float)nv2a_vk_present_overscan_is() / 1000.0f;

    return x < WIDTH / 3 ? crop : x > WIDTH * 2 / 3 ? WIDTH - crop : WIDTH / 2;
}

static int widescreen(void)
{
    static int on = -1;

    if (on < 0) {
        on = xbox_VideoWidescreen();
        if (on)
            xbox_HostLog("[HUD] widescreen: drawn in its own shape\n");
    }
    return on;
}

/* sub_001CE850 (ecx = a tree) draws any of them. The song's card has its root scaled to
 * the picture just before each call, so the root is what is narrowed. */
void bo4_trax_widescreen(void)
{
    uint32_t root;
    float x, scale;

    if (g_ecx != EA_TRAX || !widescreen()) {
        sub_001CE850_gen();
        return;
    }
    root = MEM32(EA_TRAX + SCREEN_ROOT);
    x = MEMF(root + PART_X);
    scale = MEMF(root + PART_SCALE_X);
    MEMF(root + PART_X) = x + edge(0.0f) * (1.0f - NARROW) * scale;
    MEMF(root + PART_SCALE_X) = scale * NARROW;
    sub_001CE850_gen();
    MEMF(root + PART_X) = x;
    MEMF(root + PART_SCALE_X) = scale;
}

void bo4_hud_widescreen(void)
{
    struct { uint32_t part; float x, scale; } was[MAX_ANCHORS];
    uint32_t i, node;
    int n = 0;
    int on = widescreen();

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

/* ---- The menus and the pause screen ----
 *
 * EA's Apt, a player of Flash-like movies, draws them: a tree of items on a 640x480
 * stage. sub_0026F5C0(context, item, clip) draws one and what is in it. Going down the
 * tree, a bar or background that reaches a side of the picture stays as wide as it is,
 * and the first group inside that reaches none is narrowed as a whole. */
#define CTX_MATRIX   0x20u         /* a b c d x y */
#define ITEM_KIND    0x4u          /* in the top 7 bits */
#define ITEM_MATRIX  0xCu
#define ITEM_CHAR    0x48u
#define ITEM_NEXT    0x50u
#define ITEM_DEPTH   0x54u         /* the low 17 bits */
#define ITEM_FLAGS   0x58u
#define ITEM_VISIBLE 0x100000u
#define CHAR_CLIP    0x4u          /* a mask: covers the items up to this depth; or -1 */
#define CHAR_LIST    0x24u
#define KIND_CLIP    0x0Du
#define KIND_TEXT    0x0Fu
#define KIND_MOVIE   0x12u
#define KIND_EMPTY   0x13u
#define SCRIPTED     16384         /* depths of items the movie's script adds */
#define MAX_DEPTH    32
#define SLACK        40.0f         /* so far past a side is still at rest */

typedef struct { float x0, y0, x1, y1; } box_t;

enum { LOOK, LEAVE, IN_PLACE, SLIDE };    /* what to do with the items inside */

static uint32_t kind(uint32_t item) { return MEM32(item + ITEM_KIND) >> 25; }
static int holds(uint32_t item) { return kind(item) == KIND_CLIP || kind(item) == KIND_MOVIE; }
static int depth_of(uint32_t item) { return (int32_t)(MEM32(item + ITEM_DEPTH) << 15) >> 15; }
static int empty(const box_t *b) { return b->x1 < b->x0; }
static int near_to(float a, float b) { return a - b < 2.0f && b - a < 2.0f; }
static int at_side(const box_t *b) { return b->x0 <= 4.0f || b->x1 >= WIDTH - 4.0f; }

static uint32_t first_in(uint32_t item)
{
    return MEM32(MEM32(MEM32(MEM32(item + ITEM_CHAR) + CHAR_LIST)) + ITEM_NEXT);
}

/* The game's own measure of an item, on the stage by the context's matrix. */
static box_t box_of(uint32_t item)
{
    uint32_t a = g_eax, b = g_ebx, c = g_ecx, d = g_edx, si = g_esi, di = g_edi, bp = g_ebp, sp = g_esp;
    uint32_t out = sp - 32;
    box_t r;

    g_esp = sp - 48;
    g_ecx = item;
    PUSH32(g_esp, out);
    PUSH32(g_esp, 0);
    sub_002710C9();
    r.x0 = MEMF(out);
    r.y0 = MEMF(out + 4);
    r.x1 = MEMF(out + 8);
    r.y1 = MEMF(out + 12);
    g_eax = a; g_ebx = b; g_ecx = c; g_edx = d; g_esi = si; g_edi = di; g_ebp = bp; g_esp = sp;
    return r;
}

/* The context's matrix, set to measure what is in an item. */
static void enter(uint32_t ctx, uint32_t item, float was[6])
{
    float i[6];
    int k;

    for (k = 0; k < 6; k++) {
        was[k] = MEMF(ctx + CTX_MATRIX + 4 * k);
        i[k] = MEMF(item + ITEM_MATRIX + 4 * k);
    }
    for (k = 0; k < 6; k++)
        MEMF(ctx + CTX_MATRIX + 4 * k) = i[k & ~1] * was[k & 1] + i[k | 1] * was[2 + (k & 1)]
                                       + (k >= 4 ? was[k] : 0.0f);
}

static void leave(uint32_t ctx, const float was[6])
{
    int k;

    for (k = 0; k < 6; k++)
        MEMF(ctx + CTX_MATRIX + 4 * k) = was[k];
}

/* What shows of a group: nothing hidden or beside the picture, no more of a masked item
 * than its mask, and texts only when it has nothing else (their boxes are too wide). */
static box_t shown(uint32_t ctx, uint32_t item, int level)
{
    box_t all = { 1e9f, 1e9f, -1e9f, -1e9f }, texts = all, mask = all;
    int mask_to = -1;
    float was[6];
    uint32_t i;

    if (!holds(item) || level > 3)
        return box_of(item);
    enter(ctx, item, was);
    for (i = first_in(item); i; i = MEM32(i + ITEM_NEXT)) {
        int clip = (int32_t)MEM32(MEM32(i + ITEM_CHAR) + CHAR_CLIP);
        box_t b, *to = kind(i) == KIND_TEXT ? &texts : &all;

        if (kind(i) == KIND_EMPTY || !(MEM32(i + ITEM_FLAGS) & ITEM_VISIBLE))
            continue;
        b = shown(ctx, i, level + 1);
        if (clip >= 0) {
            mask = b;
            mask_to = clip;
            continue;
        }
        if (empty(&b) || b.x1 < 8.0f || b.x0 > WIDTH - 8.0f)
            continue;
        if (depth_of(i) <= mask_to) {
            if (b.x0 < mask.x0) b.x0 = mask.x0;
            if (b.x1 > mask.x1) b.x1 = mask.x1;
        }
        if (b.x0 < to->x0) to->x0 = b.x0;
        if (b.y0 < to->y0) to->y0 = b.y0;
        if (b.x1 > to->x1) to->x1 = b.x1;
        if (b.y1 > to->y1) to->y1 = b.y1;
    }
    leave(ctx, was);
    return empty(&all) ? texts : all;
}

/* A row of things to choose from that slides past the middle: three or more alike, side
 * by side, added by the script. */
static int is_row(uint32_t ctx, uint32_t item, int level)
{
    float was[6], middle = 0.0f, step = 0.0f, w0 = 0.0f;
    uint32_t i, only = 0;
    int n = 0, others = 0, alike = 1;

    if (!holds(item) || level > 3)
        return 0;
    enter(ctx, item, was);
    for (i = first_in(item); i; i = MEM32(i + ITEM_NEXT)) {
        box_t b;
        float m, w;

        if (kind(i) == KIND_EMPTY || !(MEM32(i + ITEM_FLAGS) & ITEM_VISIBLE))
            continue;
        only = i;
        others++;
        if (depth_of(i) < SCRIPTED || n > 3)
            continue;
        b = box_of(i);
        if (empty(&b))
            continue;
        m = (b.x0 + b.x1) / 2;
        w = b.x1 - b.x0;
        if (n == 0)
            w0 = w;
        else if (w > w0 * 1.5f || w0 > w * 1.5f || m - middle < 20.0f)
            alike = 0;
        else if (n == 1)
            step = m - middle;
        else if (m - middle > step * 1.35f || step > (m - middle) * 1.35f)
            alike = 0;
        middle = m;
        n++;
    }
    alike = alike && n >= 3;
    if (!alike && others == 1)
        alike = is_row(ctx, only, level + 1);
    leave(ctx, was);
    return alike;
}

/* One of a background's tiles: another right beside it, as high. */
static int is_tile(uint32_t item, const box_t *b, uint32_t list)
{
    uint32_t i;

    for (i = list; i; i = MEM32(i + ITEM_NEXT)) {
        box_t o;

        if (i == item || kind(i) == KIND_EMPTY)
            continue;
        o = box_of(i);
        if (near_to(o.y0, b->y0) && near_to(o.y1, b->y1) && (near_to(o.x1, b->x0) || near_to(o.x0, b->x1)))
            return 1;
    }
    return 0;
}

/* The place a group is narrowed about: the side it is nearer to, or the middle. */
static float side_of(const box_t *b)
{
    float left = b->x0, right = WIDTH - b->x1;

    if (b->x1 - b->x0 > 400.0f || (left - right < 80.0f && right - left < 80.0f))
        return WIDTH / 2;
    return left < right ? edge(0.0f) : edge(WIDTH);
}

static int is_picture(uint32_t ctx, uint32_t item)   /* the map: things lie on a place of it */
{
    float was[6];
    uint32_t i;
    box_t b;

    if (kind(item) != KIND_MOVIE || !(i = first_in(item)))
        return 0;
    enter(ctx, item, was);
    b = box_of(i);
    leave(ctx, was);
    return near_to(b.x0, 0.0f) && near_to(b.x1, WIDTH) && b.y1 - b.y0 > 200.0f && b.y1 - b.y0 < 400.0f;
}

/* A line of the options: its name at the left, then the value between two arrows. Where the
 * value starts, or past everything. */
static float value_from(uint32_t item)
{
    box_t b;

    if (!holds(item))
        return 1e9f;
    b = box_of(item);
    return b.y1 - b.y0 < 64.0f && b.x1 - b.x0 > 600.0f && b.x1 - b.x0 < 700.0f ? b.x0 + 270.0f : 1e9f;
}

/* One of the loading screen's photos, which slide by: left stretched. */
static int is_photo(const box_t *b)
{
    return near_to(b->y0, 0.0f) && b->y1 - b->y0 > 300.0f && b->x1 - b->x0 < 300.0f;
}

/* A panel waits just beside the 4:3 picture, and narrowed about the middle it would show.
 * How much further out it goes: nothing at rest, all it takes when it is out of the picture. */
static float further_out(const box_t *b)
{
    float w = b->x1 - b->x0, left = -b->x0, right = b->x1 - WIDTH, out = left > right ? left : right;
    float all = WIDTH / 2 * (1.0f - NARROW), part;

    if (w > WIDTH || out <= SLACK || (left > 0.0f && right > 0.0f))
        return 0.0f;
    part = out >= w ? 1.0f : (out - SLACK) / (w - SLACK);
    return left > right ? -all * part : all * part;
}

/* A panel, such as the results', on its way in or out. */
static int is_sliding(uint32_t item, const box_t *b)
{
    return holds(item) && b->x1 - b->x0 > 500.0f && b->x1 - b->x0 < 600.0f
        && (b->x0 < -4.0f || b->x1 > WIDTH + 4.0f);
}

/* In a group narrowed about the middle. */
static void draw_in_group(uint32_t ctx, uint32_t item, int clip, int *masks, int *inside)
{
    uint32_t x = ctx + CTX_MATRIX + 16;
    float was = MEMF(x);

    *inside = LEAVE;
    if (clip)
        *masks = clip > 0;
    else if (!*masks && holds(item)) {
        box_t b = box_of(item);

        b.x0 = WIDTH / 2 + (b.x0 - WIDTH / 2) / NARROW;
        b.x1 = WIDTH / 2 + (b.x1 - WIDTH / 2) / NARROW;
        if (b.x1 - b.x0 > WIDTH)
            *inside = SLIDE;
        MEMF(x) = was + further_out(&b);
    }
    sub_0026F5C0_gen();
    MEMF(x) = was;
}

void bo4_menu_widescreen(void)
{
    static int level, mode[MAX_DEPTH];
    static uint32_t list[MAX_DEPTH];
    static int masks[MAX_DEPTH];      /* in a narrowed group: between a mask and its end */
    static float masked[MAX_DEPTH];   /* what a mask above is narrowed about; or -1 */
    static float value[MAX_DEPTH];    /* in an options line: what is right of this goes together */
    uint32_t ctx = MEM32(g_esp + 4), item = MEM32(g_esp + 8), m = ctx + CTX_MATRIX;
    int clip = (int32_t)MEM32(g_esp + 12), inside = LOOK, here;
    float about = -1.0f, next_value = 1e9f, out = 0.0f, a, c, x;
    box_t b;

    if (!widescreen() || level >= MAX_DEPTH - 1 || (here = level ? mode[level] : LOOK) == LEAVE) {
        sub_0026F5C0_gen();
        return;
    }
    if (here == SLIDE) {
        level++;
        masks[level] = 0;
        draw_in_group(ctx, item, clip, &masks[level - 1], &mode[level]);
        level--;
        return;
    }
    if (level == 0) {
        masked[0] = -1.0f;
        value[0] = 1e9f;
    }
    if (clip < 0 && masked[level] >= 0.0f) {
        about = masked[level];
        masked[level] = -1.0f;
    } else if (clip == 0 && masked[level] >= 0.0f) {
        about = masked[level];
    } else {
        box_t whole = box_of(item);

        b = shown(ctx, item, 0);
        if (empty(&b) || is_photo(&b)) {
            inside = LEAVE;
        } else if (whole.x0 > value[level]) {
            about = edge(WIDTH);
        } else if (here == IN_PLACE) {
            inside = IN_PLACE;
            if (b.x1 - b.x0 < 200.0f)
                about = (b.x0 + b.x1) / 2;
            else if (!holds(item))
                inside = LEAVE;
        } else if (is_sliding(item, &whole)) {
            about = WIDTH / 2;
            out = further_out(&whole);
            inside = LEAVE;
        } else if (is_row(ctx, item, 0)) {
            about = WIDTH / 2;
            inside = LEAVE;
        } else if (is_picture(ctx, item)) {
            inside = IN_PLACE;
        } else if (!at_side(&b) || kind(item) == KIND_TEXT) {
            if (level && is_tile(item, &b, list[level]))
                inside = LEAVE;
            else
                about = side_of(&b);
        }
        if (clip > 0)
            masked[level] = about;
    }
    if (about < 0.0f && inside == LOOK)
        next_value = value_from(item);
    a = MEMF(m);
    c = MEMF(m + 8);
    x = MEMF(m + 16);
    if (about >= 0.0f) {
        inside = inside == LOOK && about == WIDTH / 2 && holds(item) ? SLIDE : LEAVE;
        MEMF(m) = a * NARROW;
        MEMF(m + 8) = c * NARROW;
        MEMF(m + 16) = about + (x - about) * NARROW + out;
    }
    level++;
    mode[level] = inside;
    masks[level] = 0;
    masked[level] = -1.0f;
    value[level] = next_value;
    list[level] = holds(item) ? first_in(item) : 0;
    sub_0026F5C0_gen();
    level--;
    MEMF(m) = a;
    MEMF(m + 8) = c;
    MEMF(m + 16) = x;
}

/* sub_000C6200 (ecx = a text) draws the menus' "FlyingTextEffect", such as the stars to
 * the next rank. Its letters go by its box's height alone, so its width is narrowed here. */
void bo4_flying_text_widescreen(void)
{
    uint32_t text = g_ecx;
    float x, w, middle;

    if (text < FLYING_TEXTS || text >= FLYING_TEXTS + 8 * FLYING_TEXT_SIZE || !widescreen()) {
        sub_000C6200_gen();
        return;
    }
    x = MEMF(text + 0x160);
    w = MEMF(text + 0x168);
    middle = MEMF(text + 0x8);
    MEMF(text + 0x160) = middle + (x - middle) * NARROW;
    MEMF(text + 0x168) = w * NARROW;
    sub_000C6200_gen();
    MEMF(text + 0x160) = x;
    MEMF(text + 0x168) = w;
}

/* The 3, 2, 1 of the start: its width is the picture's over 640. */
void bo4_countdown_widescreen(void)
{
    uint32_t w = MEM32(PICTURE_WIDTH);

    if (widescreen())
        MEM32(PICTURE_WIDTH) = (uint32_t)(w * NARROW);
    sub_0001C430_gen();
    MEM32(PICTURE_WIDTH) = w;
}
