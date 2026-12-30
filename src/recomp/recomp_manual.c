/**
 * Manual function overrides and ICALL diagnostics
 *
 * This file provides:
 *   - recomp_lookup_manual()  : intercept specific Xbox VAs with hand-written code
 *   - recomp_icall_fail_log() : log when an indirect call target can't be resolved
 *   - ICALL trace ring buffer  : globals used by the RECOMP_ICALL macro
 *
 * The recomp pipeline generates an auto-dispatch table (recomp_lookup) that
 * resolves most function addresses. recomp_lookup_manual() is called FIRST,
 * giving you a chance to override any function with a custom implementation.
 *
 * Common reasons to add manual overrides:
 *   - Trace a function to understand call flow (wrap the generated version)
 *   - Fix a function the lifter translated incorrectly
 *   - Stub out a function that crashes (return early, set eax to a safe value)
 *   - Redirect a function to a native implementation (e.g., skip CRT init)
 *   - Intercept D3D/audio calls for custom rendering or sound
 */

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>   /* ptrdiff_t */

/* ── ICALL trace ring buffer ───────────────────────────────── */

/*
 * These globals are written by the RECOMP_ICALL macro (defined in
 * recomp_types.h) every time an indirect call is dispatched. When a
 * crash occurs, the VEH handler or recomp_icall_fail_log() can dump
 * the last 16 call targets to help you trace what happened.
 *
 * The runtime owns them: xbox_kernel defines all three in
 * src/kernel/xbox_memory_layout.c, and recomp_types.h declares them extern.
 * Declare, do not define -- a definition here as well is a duplicate symbol,
 * and a project copied from this template failed to link on all three:
 *
 *   xbox_memory_layout.obj : error LNK2005: g_icall_count already defined
 *                            in recomp_manual.obj
 */
extern volatile uint32_t g_icall_trace[16];
extern volatile uint32_t g_icall_trace_idx;
extern volatile uint64_t g_icall_count;

typedef void (*recomp_func_t)(void);

/* ── Register state (defined in xbox_memory_layout.c) ──────── */

#include "xbox_memory_layout.h"   /* RECOMP_TLS */

/* Thread-local, like every guest register: a plain extern here would read
 * and write the wrong copy. */
#ifndef RECOMP_REGS_IN_ONE
extern RECOMP_TLS uint32_t g_eax;
#endif
extern ptrdiff_t g_xbox_mem_offset;

/* ── Wrapped functions ─────────────────────────────────────── */

/* regen.sh reads this file for the functions written by hand: these call
 * their generated body as sub_X_gen. */
extern void sub_000F56C0_gen(void);
void bo4_traffic_check(void);                      /* traffic_check.c */

void sub_000F56C0(void) { bo4_traffic_check(); }   /* checking a traffic car */

extern void sub_00100990_gen(void);
void bo4_aftertouch_steer(void);                   /* aftertouch.c */

void sub_00100990(void) { bo4_aftertouch_steer(); } /* steering a wreck */

extern void sub_0003BB10_gen(void);
void bo4_unlock_vehicles(void);                    /* vehicle_unlock.c */

void sub_0003BB10(void) { bo4_unlock_vehicles(); } /* what a profile has unlocked */

extern void sub_00015980_gen(void);
void bo4_car_detail(void);                         /* car_detail.c */

void sub_00015980(void) { bo4_car_detail(); }      /* setting up a race's drawing */

extern void sub_00155340_gen(void);
void bo4_speed_shake(void);                        /* speed_shake.c */

void sub_00155340(void) { bo4_speed_shake(); }     /* camera shake at high speed */

extern void sub_000201A0_gen(void);
void bo4_frame_rate(void);                         /* frame_rate.c */

void sub_000201A0(void) { bo4_frame_rate(); }      /* full or half frame rate */

extern void sub_00015100_gen(void);
void bo4_frame_present(void);                      /* frame_rate.c */

void sub_00015100(void) { bo4_frame_present(); }   /* each frame's present interval */

extern void sub_001527B0_gen(void);
void bo4_camera_start(void);                       /* chase_camera.c */

void sub_001527B0(void) { bo4_camera_start(); }    /* the chase camera's first frame */

extern void sub_00152CC0_gen(void);
void bo4_camera_follow(void);                      /* chase_camera.c */

void sub_00152CC0(void) { bo4_camera_follow(); }   /* the chase camera, each frame */

extern void sub_00156790_gen(void);
void bo4_retry_path(void);                         /* crash_retry_camera.c */

void sub_00156790(void) { bo4_retry_path(); }      /* the camera's path back to a Crash start */

extern void sub_00155F30_gen(void);
void bo4_retry_move(void);                         /* crash_retry_camera.c */

void sub_00155F30(void) { bo4_retry_move(); }      /* the same from close by, in one move */

/* The functions that pick MPH or KPH, miles or km, by the game's language. */
void bo4_metric_units(void (*game)(void));         /* metric_units.c */

extern void sub_00068F10_gen(void);
extern void sub_00069360_gen(void);
extern void sub_0006D720_gen(void);
extern void sub_0006EE70_gen(void);
extern void sub_0006F1D0_gen(void);
extern void sub_00077230_gen(void);
extern void sub_000775A0_gen(void);
extern void sub_000853B0_gen(void);
extern void sub_00085450_gen(void);
extern void sub_0008F560_gen(void);
extern void sub_0009C340_gen(void);
extern void sub_0009EDD0_gen(void);
extern void sub_00177A10_gen(void);

void sub_00068F10(void) { bo4_metric_units(sub_00068F10_gen); }   /* a speed's label */
void sub_00069360(void) { bo4_metric_units(sub_00069360_gen); }   /* that speed */
void sub_0006D720(void) { bo4_metric_units(sub_0006D720_gen); }   /* a distance counter's start */
void sub_0006EE70(void) { bo4_metric_units(sub_0006EE70_gen); }   /* its update */
void sub_0006F1D0(void) { bo4_metric_units(sub_0006F1D0_gen); }   /* its reading */
void sub_00077230(void) { bo4_metric_units(sub_00077230_gen); }   /* the speedometer's label */
void sub_000775A0(void) { bo4_metric_units(sub_000775A0_gen); }   /* the speedometer's number */
void sub_000853B0(void) { bo4_metric_units(sub_000853B0_gen); }   /* a distance in feet or metres */
void sub_00085450(void) { bo4_metric_units(sub_00085450_gen); }   /* the same, miles or km when long */
void sub_0008F560(void) { bo4_metric_units(sub_0008F560_gen); }   /* a speed kept for display */
void sub_0009C340(void) { bo4_metric_units(sub_0009C340_gen); }   /* a speed with its label */
void sub_0009EDD0(void) { bo4_metric_units(sub_0009EDD0_gen); }   /* a speed with its label */
void sub_00177A10(void) { bo4_metric_units(sub_00177A10_gen); }   /* a speed kept for display */

/* ── Manual function overrides ─────────────────────────────── */

/*
 * Return a function pointer to override the given Xbox VA, or NULL
 * to fall through to the auto-generated dispatch table.
 *
 * This is called on every indirect call (RECOMP_ICALL) and every
 * direct call through the dispatch table, so keep it fast. A chain
 * of if-statements on uint32_t compiles to a simple comparison
 * sequence; for large override tables, consider a sorted array
 * with binary search.
 *
 * Examples of common override patterns:
 *
 *   // Trace wrapper: log entry/exit around the generated function
 *   extern void sub_00012345(void);
 *   static void traced_sub_00012345(void) {
 *       fprintf(stderr, "[TRACE] sub_00012345 entered, eax=0x%08X\n", g_eax);
 *       sub_00012345();
 *       fprintf(stderr, "[TRACE] sub_00012345 returned, eax=0x%08X\n", g_eax);
 *   }
 *
 *   // Stub: skip a function entirely (return 0 in eax)
 *   static void stub_00067890(void) {
 *       g_eax = 0;
 *   }
 *
 *   // Fix: replace a broken lifted function with correct C
 *   static void fixed_sub_000ABCDE(void) {
 *       // Read arguments from stack/registers per calling convention
 *       uint32_t arg1 = g_ecx;
 *       uint32_t arg2 = MEM32(g_esp + 4);
 *       // ... correct implementation ...
 *       g_eax = result;
 *   }
 */
recomp_func_t recomp_lookup_manual(uint32_t xbox_va)
{
    /*
     * TODO: Add your overrides here. Examples:
     *
     * if (xbox_va == 0x00012345) return traced_sub_00012345;
     * if (xbox_va == 0x00067890) return stub_00067890;
     * if (xbox_va == 0x000ABCDE) return fixed_sub_000ABCDE;
     */

    (void)xbox_va;
    return (recomp_func_t)0;
}

/* ── ICALL failure logging ─────────────────────────────────── */

/*
 * Called when RECOMP_ICALL cannot resolve a target address.
 * This usually means one of:
 *   - A vtable dispatch to an address not in the dispatch table
 *   - A function pointer loaded from uninitialized or corrupt memory
 *   - A kernel thunk address that the bridge doesn't handle
 *
 * During early bring-up you will see many of these. Most are harmless
 * (the ICALL macro pops the dummy return address and continues).
 * Focus on the ones that cause crashes or incorrect behavior.
 */
void recomp_icall_fail_log(uint32_t va)
{
    fprintf(stderr, "[ICALL] Failed to resolve VA 0x%08X (total calls: %llu)\n",
            va, (unsigned long long)g_icall_count);

    /* Dump last 16 call targets from the ring buffer */
    fprintf(stderr, "  Recent ICALL targets:\n");
    for (int i = 0; i < 16; i++) {
        int idx = (g_icall_trace_idx - 16 + i) & 15;
        if (g_icall_trace[idx])
            fprintf(stderr, "    [%2d] 0x%08X\n", i, g_icall_trace[idx]);
    }
    fflush(stderr);
}

/* An indirect call whose target is not code: a null or wild function pointer.
 *
 * Skipping these is right -- calling a data address is worse -- but skipping
 * them *silently* is not. They almost always arrive inside a loop, so the
 * symptom is a hang with no output rather than a diagnosable null vtable call.
 *
 * Rate-limited per address: a spin can produce millions of these, and the
 * useful information is which addresses occur, not how often.
 */
void recomp_icall_not_code_log(uint32_t va)
{
    enum { SLOTS = 16 };
    static uint32_t seen[SLOTS];
    static uint64_t hits[SLOTS];
    static int count;
    int i;

    for (i = 0; i < count; i++)
        if (seen[i] == va)
            break;
    if (i == count) {
        if (count == SLOTS)
            return;
        seen[count] = va;
        hits[count] = 0;
        count++;
    }
    hits[i]++;
    /* Report at 1, 10, 100, 1000 ... rather than once. A single line says a
     * wild pointer was skipped; the progression says it is being skipped in a
     * loop, which is the difference between a curiosity and the reason the
     * title is hung. */
    {
        uint64_t n = hits[i];
        while (n >= 10 && n % 10 == 0)
            n /= 10;
        if (n != 1)
            return;
    }
    fprintf(stderr, "[ICALL] target 0x%08X is not code -- skipped %llu time(s) "
                    "(null or wild function pointer, at call #%llu)\n",
            va, (unsigned long long)hits[i],
            (unsigned long long)g_icall_count);
    fflush(stderr);
}

/* ── Untranslated instructions ───────────────────────────────────────────
 *
 * The lifter emits RECOMP_UNIMPL(text, va) at every instruction it has no
 * translation for, in place of the bare comment it used to leave. The
 * instruction is still a no-op; this only stops the omission being silent.
 * RECOMP_UNIMPL_TRAP=1 aborts at the first hit, at the guest address of the
 * cause rather than wherever the damage surfaces. */
#include <stdlib.h>

void recomp_unimpl(const char *text, uint32_t va)
{
    static int printed;
    const char *trap = getenv("RECOMP_UNIMPL_TRAP");
    int stop = trap && *trap && *trap != '0';

    if (printed < 50 || stop) {
        printed++;
        fprintf(stderr,
                "[UNIMPL] untranslated instruction REACHED: `%s` at 0x%08X"
                " (a no-op; set RECOMP_UNIMPL_TRAP=1 to stop here)\n",
                text, va);
        fflush(stderr);
    }
    if (stop) abort();
}
