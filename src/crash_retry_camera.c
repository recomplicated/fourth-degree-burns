/*
 * Faster camera after a Crash retry: the mod crash_retry_camera (config/mods.ini),
 * off by default; its value "speed" (the Mods tab) divides the flight's time.
 *
 * After a retry the camera flies back to the start, and the event starts again
 * once it is there. sub_001563D0 begins the flight in one of two ways:
 *
 * - sub_00156790 (the camera behaviour on the stack) makes a path of the
 *   event's intro path, reversed. Each key holds the time the camera is there,
 *   0.025 s for each metre; the last comes a second after the one before.
 * - sub_00155F30 (eax = the behaviour), when the camera is close already, makes
 *   one move, as long as its distance times 0.025 s.
 *
 * Both are left to do their work and the times are divided afterwards: the
 * 0.025 is a constant much other code reads. The intro uses them too, for its
 * own way to the start; the message that began the behaviour tells them apart.
 * How it was found: docs/mods.md.
 */
#include <stdio.h>
#include <stdint.h>

#include "recomp_types.h"
#include "xr_mods.h"

#define MESSAGE 0x18u           /* camera behaviour + these */
#define DIRECTOR 0x54u
#define KEY_COUNT 0x68u
#define KEYS 0x74u
#define KEY_SIZE 0x20u          /* time first */
#define MAX_KEYS 16u            /* the room the behaviour has for them */
#define MESSAGE_RETRY 0x2Cu     /* the intro's is 0x2A */
#define MOVE_TIME (0x1C40u + 0x1ACu)   /* float, camera director + this */

extern void sub_00156790_gen(void);
extern void sub_00155F30_gen(void);

/* What to divide the flight's time by: 1 when it is not to change. */
static float speed(uint32_t behaviour)
{
    static int on = -1;
    float value;

    if (on < 0)
        on = xr_mod_on("crash_retry_camera");
    if (!on || MEM32(behaviour + MESSAGE) != MESSAGE_RETRY)
        return 1.0f;
    value = (float)xr_mod_value("crash_retry_camera", "speed");
    return value > 1.0f ? value : 1.0f;
}

static void log_flight(const char *how, float before, float after)
{
    fprintf(stderr, "[CRASH RETRY CAMERA] %s, %.2f s -> %.2f s\n", how, before, after);
    fflush(stderr);
}

void bo4_retry_path(void)
{
    uint32_t behaviour = MEM32(g_esp + 4);   /* past the return address */
    float by = speed(behaviour);
    uint32_t count, i, key;
    float last = 0.0f;

    sub_00156790_gen();
    if (by == 1.0f)
        return;
    count = MEM32(behaviour + KEY_COUNT);
    if (count < 2 || count > MAX_KEYS) {
        fprintf(stderr, "[CRASH RETRY CAMERA] %u keys, left alone\n", count);
        fflush(stderr);
        return;
    }
    for (i = 0; i < count; i++) {
        key = behaviour + KEYS + i * KEY_SIZE;
        last = MEMF(key);
        MEMF(key) = last / by;
    }
    log_flight("path", last, last / by);
}

void bo4_retry_move(void)
{
    uint32_t behaviour = g_eax;
    float by = speed(behaviour);
    uint32_t time;
    float before, set;

    if (by == 1.0f) {
        sub_00155F30_gen();
        return;
    }
    /* Already at the start, it makes no move and sets no time. */
    time = MEM32(behaviour + DIRECTOR) + MOVE_TIME;
    before = MEMF(time);
    MEMF(time) = -1.0f;
    sub_00155F30_gen();
    set = MEMF(time);
    if (set < 0.0f) {
        MEMF(time) = before;
        return;
    }
    MEMF(time) = set / by;
    log_flight("one move", set, set / by);
}
