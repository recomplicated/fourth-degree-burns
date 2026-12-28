/*
 * No traffic checking outside Traffic Attack and Crash: a port of the idea
 * behind "Disable Traffic Check - Regular modes only" from Burnout
 * Re-Balanced (PS2, github.com/DeimanSt/Burnout-Re-Balance), found again in
 * the Xbox code. The mod no_traffic_check (config/mods.ini), off by default.
 *
 * The game checks a traffic car only above "Minimum closing speed to check
 * traffic (MPH)", a tuning value at 0x42A040 (75; vdb.bin sets it per
 * event). The check, sub_000F56C0, runs with it raised to 3500 and put back
 * after, so nothing is left behind when the event changes.
 *
 * The event type: the current mode object is at [[0x549178] + 4], one C++
 * class per mode; its virtual slot 76 returns 8 in Traffic Attack and 9 in
 * Crash (the game compares it the same way). Its functions are compared by
 * address instead of being called.
 */
#include <stdio.h>
#include <stdint.h>

#include "recomp_types.h"
#include "xr_mods.h"
#include "platform/host_log.h"

#define MIN_CHECK_SPEED 0x42A040u   /* float, MPH */
#define GAME_STATE      0x549178u   /* -> state; +4 -> mode object */
#define TYPE_SLOT       0x130u      /* vtable slot 76: returns the event type */
#define TYPE_FN_TA      0x0002EAD0u /* returns 8: Traffic Attack */
#define TYPE_FN_CRASH   0x00029C80u /* returns 9: Crash */

extern void sub_000F56C0_gen(void);

static int enabled(void)
{
    static int on = -1;
    if (on < 0)
        on = xr_mod_on("no_traffic_check");
    return on;
}

/* The event's slot-76 function, or 0 when there is no mode object. */
static uint32_t event_type_fn(void)
{
    uint32_t state = MEM32(GAME_STATE), mode, vtable;
    if (!state || !(mode = MEM32(state + 4)) || !(vtable = MEM32(mode)))
        return 0;
    return MEM32(vtable + TYPE_SLOT);
}

void bo4_traffic_check(void)
{
    static uint32_t logged = 0xFFFFFFFFu;
    uint32_t fn;
    int stock;
    float saved;

    if (!enabled()) {
        sub_000F56C0_gen();
        return;
    }
    fn = event_type_fn();
    stock = fn == TYPE_FN_TA || fn == TYPE_FN_CRASH;
    if (fn != logged) {             /* once per event type, not per check */
        logged = fn;
        xbox_HostLog("[TRAFFIC] event type fn 0x%08X (type %d): traffic "
                     "checking %s\n", fn,
                     fn ? (int)(MEM8(fn + 1)) : -1,  /* mov eax, imm32: its low byte */
                     stock ? "kept" : "off");
    }
    if (stock) {
        sub_000F56C0_gen();
        return;
    }
    saved = MEMF(MIN_CHECK_SPEED);
    MEMF(MIN_CHECK_SPEED) = 3500.0f;
    sub_000F56C0_gen();
    MEMF(MIN_CHECK_SPEED) = saved;
}
