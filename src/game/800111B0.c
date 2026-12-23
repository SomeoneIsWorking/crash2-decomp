#include "common.h"
#include "sdk.h"
#include "game.h"

s32 D_8005F17C = 0;
s32 g_Paused = 0;
s32 g_StackSize = 0x1000;
s32 g_RamSize = 0x200000;
s32 D_8005F18C = 0;
char D_8005F190[] = "dead\n";

#ifdef NON_MATCHING
extern s32 *g_HeapBreak;
extern s32 D_8005F2AC;
extern s32 *g_HeapEnd;

s32 func_800111B0(u32 n) {
    s32 lim;
    s32 hi;
    s32 lo;

    if (n != 0) {
        hi = n;
        lo = n;
        if ((u32)D_8005F2AC < n) {
            lo = D_8005F2AC;
        } else {
            hi = D_8005F2AC;
        }
        lim = ((((char *)g_HeapEnd - (char *)g_HeapBreak) >> 2) * 4) - 8;
        if (lim >= hi) {
            n = hi;
        } else if (lim >= lo) {
            n = lo;
        } else {
            return -1;
        }
    } else {
        n = 0;
        if ((u32)g_HeapBreak >= (u32)g_HeapEnd) {
            return -1;
        }
    }
    g_HeapBreak[(s32)n / 4] = -2;
    g_HeapBreak[-1] = n | 1;
    g_HeapBreak = &g_HeapBreak[((s32)n + 4) / 4];
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/800111B0", func_800111B0);
#endif

#ifdef NON_MATCHING
#define HEAP_END_MARK (-2)
#define HEAP_FREE_BIT 1
#define HEAP_SIZE_MASK (~3)
#define HEAP_FLAGS_MASK (~1)
#define HEAP_ALIGN_MASK 3
#define WORD_SIZE 4
#define WORD_SHIFT 2
#define HEAP_RESERVE_WORDS 4

s32 func_800112A4(s32 arg0, s32 arg1) {
    u32 size;
    u32 acc;
    u32 need;
    u32 gap;
    u32 hdr;
    u32 next;
    u32 *head;
    u32 *cur;
    u32 *blk;
    u32 *rest;

    need = (arg1 + HEAP_ALIGN_MASK) & HEAP_SIZE_MASK;
    head = (u32 *)(arg0 - WORD_SIZE);
    if (*head == (u32)HEAP_END_MARK) {
        return 0;
    }
    acc = *head & HEAP_FLAGS_MASK;
    if (acc < need) {
        cur = head;
        while (1) {
            blk = (u32 *)((u8 *)cur + (*cur & HEAP_SIZE_MASK));
            next = blk[1];
            cur = blk + 1;
            if (next == (u32)HEAP_END_MARK) {
                gap = need - acc;
                if ((u32)(((s32)((u8 *)g_HeapEnd - (u8 *)cur) >> WORD_SHIFT) - HEAP_RESERVE_WORDS) < gap) {
                    break;
                }
                blk[1] = gap | HEAP_FREE_BIT;
                g_HeapBreak = (s32 *)((u8 *)cur + (gap & HEAP_SIZE_MASK));
                *g_HeapBreak = HEAP_END_MARK;
                g_HeapBreak = (s32 *)((u8 *)g_HeapBreak + WORD_SIZE);
            } else if (!(next & HEAP_FREE_BIT)) {
                break;
            } else {
                /* free neighbour: merge below */
            }
            *head += *cur & HEAP_FLAGS_MASK;
            acc += *cur & HEAP_FLAGS_MASK;
            if (!(acc < need)) {
                break;
            }
        }
    }
    hdr = *head;
    size = hdr & HEAP_SIZE_MASK;
    if (need < size) {
        rest = (u32 *)((u8 *)head + need);
        rest[1] = (hdr & HEAP_FLAGS_MASK) - need - WORD_SIZE;
        rest[1] |= HEAP_FREE_BIT;
        *head = need | (*head & HEAP_FREE_BIT);
        return arg0;
    } else if ((hdr & HEAP_FLAGS_MASK) < need) {
        return 0;
    } else {
        return arg0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/800111B0", func_800112A4);
#endif

extern s32 *g_HeapBreak;
extern s32 D_8005F2AC;
extern s32 *g_HeapEnd;
extern s32 g_HeapStarted;

void Heap_Init(s32 *arg0, u32 arg1) {
    g_HeapBreak = arg0;
    do { *arg0 = 0; g_HeapEnd = &arg0[arg1 >> 2] + 1; } while (0);
    D_8005F2AC = arg1 - 4;
    g_HeapStarted = 0;
}

#ifdef NON_MATCHING
extern s32 *D_8006074C;
extern s32 *D_80062BAC;

#define HEAP_FREE_END (-2)
#define HEAP_USED_BIT 1
#define HEAP_HEADER_SIZE 4
#define HEAP_ALIGN_MASK (~3)
#define HEAP_PASSES 2

/* Heap block header at p: bit 0 set = free, upper bits = payload size in bytes; -2 ends a chunk. */
#define HEAP_AT(p, off) ((s32 *)((u8 *)(p) + (off)))

s32 Heap_Alloc(s32 arg0) {
    s32 passes;
    u32 size;
    u32 want;
    s32 hdr;
    u32 cur;
    s32 *next;
    s32 nextHdr;

    passes = HEAP_PASSES;
    size = (arg0 + 3) & HEAP_ALIGN_MASK;
    want = size | HEAP_USED_BIT;

    if (g_HeapStarted == 0) {
        if (!((u32) g_HeapBreak < (u32) g_HeapEnd)) {
            return 0;
        }
        *g_HeapBreak = HEAP_FREE_END;
        D_8006074C = g_HeapBreak;
        g_HeapBreak = HEAP_AT(g_HeapBreak, HEAP_HEADER_SIZE);
        if (func_800111B0(size) != 0) {
            return 0;
        }
        g_HeapStarted = 1;
        D_80062BAC = D_8006074C;
    }
    D_8006074C = D_80062BAC;

    for (;;) {
        hdr = *D_8006074C;
        if ((hdr & HEAP_USED_BIT) == 0) {
            if (hdr != HEAP_FREE_END) {
                D_8006074C = HEAP_AT(D_8006074C, ((u32) hdr >> 2 << 2) + HEAP_HEADER_SIZE);
            } else {
                passes--;
                if (passes > 0) {
                    D_8006074C = D_80062BAC;
                } else {
                    if (func_800111B0(size) != 0) {
                        return 0;
                    }
                }
            }
        } else if ((u32) hdr == want) {
            *D_8006074C = hdr & ~HEAP_USED_BIT;
            return (s32) HEAP_AT(D_8006074C, HEAP_HEADER_SIZE);
        } else {
            cur = *D_8006074C;
            if (want < cur) {
                *HEAP_AT(D_8006074C, size + HEAP_HEADER_SIZE) = cur - size - HEAP_HEADER_SIZE;
                *D_8006074C = size;
                return (s32) HEAP_AT(D_8006074C, HEAP_HEADER_SIZE);
            } else if (cur < size) {
                next = HEAP_AT(D_8006074C, (cur >> 2 << 2) + HEAP_HEADER_SIZE);
                nextHdr = *next;
                if (nextHdr == HEAP_FREE_END) {
                    *D_8006074C = nextHdr;
                    g_HeapBreak = HEAP_AT(D_8006074C, HEAP_HEADER_SIZE);
                } else if (nextHdr & HEAP_USED_BIT) {
                    *D_8006074C = cur + HEAP_HEADER_SIZE + (nextHdr & ~HEAP_USED_BIT);
                } else {
                    D_8006074C = next;
                }
            } else {
                /* cur == size: no merge or split possible; rescan from the same block. */
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/800111B0", Heap_Alloc);
#endif

void Heap_Free(s32 arg0) {
    ((s32 *)arg0)[-1] |= 1;
}

#ifdef NON_MATCHING
void bcopy(s32, s32, s32);

s32 Heap_Realloc(s32 arg0, s32 arg1) {
    s32 r;

    if (arg0 == 0) {
        r = Heap_Alloc(arg1);
    } else {
        if (arg1 == 0) {
            Heap_Free(arg0);
            CALLER_LEFT(Heap_Realloc);
            /* The block is freed: none to return */
            CALLER_LEFT_VALUE(r, 0);
        } else {
            r = func_800112A4(arg0, arg1);
            if (r == 0) {
                r = Heap_Alloc(arg1);
                if (r != 0) {
                    bcopy(arg0, r, arg1);
                    Heap_Free(arg0);
                }
            }
        }
    }
    return r;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/800111B0", Heap_Realloc);
#endif

#ifdef NON_MATCHING
/* count elements of size bytes from Heap_Alloc, zeroed; 0 when it returns none */
s32 *Heap_AllocZeroed(s32 count, s32 size) {
    s32 total;
    s32 *block;

    total = size * count;
    block = (s32 *)Heap_Alloc(total);
    if (block == 0) {
        return 0;
    }
    bzero((u8 *)block, total);
    return block;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/800111B0", Heap_AllocZeroed);
#endif

extern s32 g_UseCd;

/* GCC calls __main at the start of a function named main */
s32 main(void) {
    g_UseCd = 1;
    Sys_Init();
    Sys_MainLoop(0x3C);
    Sys_Shutdown();
    return 0;
}

#ifdef NON_MATCHING
/* CrashEdit's ControllerButtons: Start */
#define BUTTON_START 0x800
#define SCRATCH_ENTRY_BASE (SCRATCHPAD + 0x280)
#define SAVE_MAGIC 0x6396347F
#define SAVE_FLAGS_MASK 0x20000001
#define STATE_DEAD 0x3B
#define STATE_NONE -1
#define STATE_PENDING -2
#define STATE_PAUSE 2
#define LEVEL_A 0x200
#define LEVEL_B 0x300
#define LEVEL_C 0x400
#define FLAG_16 0x10
#define FLAG_400000 0x400000
#define PAUSE_BUF_ID 0xC00
#define CD14(off) (*(s32 *)(g_PlaybackState + (off)))

extern s32 g_TimerTicks;
extern s32 g_Paused;
extern s32 D_8005F18C;
extern char D_8005F190[];
extern s32 g_Quit;
extern s32 D_8005F1F4;
extern s32 D_8005F2C4;
extern s32 D_8005F2C8;
extern s32 g_DemoEid;
extern s32 g_Player;
extern s32 D_8005F390;
extern s32 g_EntityQueueCount;
extern s32 g_LevelRequest;
extern char g_ViewMatrix[];
extern NsfEntry *g_CurrentZone;
extern s32 D_80060944;
extern char D_80060958[];
extern s32 D_80060988;
extern char g_Scene[];
extern s32 D_80062A90;
extern s32 D_80062AA0;
extern s32 g_SceneFlags;
extern GfxFrame *g_DrawBuffer;
extern GfxFrame *g_BuildBuffer;
extern NsfLevel D_80067588;
extern NsdLevel *g_LevelHeader;
extern s32 D_80069944;
extern s32 g_FrameFlags;
extern s32 D_8006CB98;
extern s32 D_8006CBA0;
extern s32 D_8006CBB4;
extern s32 D_8006CCB8;
extern char g_PlaybackState[];
extern s32 g_SpawnIndex;

void SetRotMatrix(void *);
/* Gfx_DrawWorlds stays undeclared: 800158E0.c declares it void, but its v0 is stored below (implicit int). */
int printf(const char *, ...);

void Sys_MainLoop(s32 arg0) {
    s32 spC0;
    s32 state;
    s32 pending;
    s32 count;
    s32 *entry;
    s32 *out;
    s32 *list;

    Sys_InitGame();
    Nsf_OpenLevel(&D_80067588, arg0);
    Sys_InitLevel();
    do {
        if (!FRAME_BETWEEN) {
            if (((D_80069944 & BUTTON_START) || ((g_Paused == 1) && (D_8006CBA0 == 0))) && (CD14(0) == 0) &&
                (CD14(4) == 0) && (CD14(-0x7C) != 0)) {
                g_Paused = g_Paused == 0;
                if (g_Paused != 0) {
                    if (CD14(-0x174) == 0) {
                        CD14(-0x174) = Obj_Spawn(g_PlaybackState - 0x1C4, 4, 4, 0, 0, 0);
                        if (CD14(-0x174) >= -0xFE) {
                            g_Paused = 0;
                            CD14(-0x174) = 0;
                            D_8005F18C = 0;
                        } else {
                            D_8005F18C = 1;
                            D_8005F2C4 = g_TimerTicks;
                            /* Raw: through the member GCC 2.7.2 reads it before the store to D_8005F2C4 */
                            D_8005F2C8 = *(s32 *)((u8 *)g_DrawBuffer + GFX_FRAME_START_TICKS);
                        }
                    } else {
                        /* flag state kept; nothing to do */
                    }
                } else if (CD14(-0x174) != 0) {
                    spC0 = 0;
                    Gool_SendEvent(0, CD14(-0x174), PAUSE_BUF_ID, 1, &spC0);
                    g_Paused = 1;
                } else {
                    D_8005F18C = -1;
                    g_TimerTicks = D_8005F2C4;
                    g_DrawBuffer->start_ticks = D_8005F2C8;
                }
            } else {
                D_8005F18C = 0;
            }
            func_80011E80();
            if ((g_Player != 0) && (g_DemoEid != SAVE_MAGIC)) {
                Input_LoadDemo(&g_DemoEid);
            }
            if (g_LevelRequest == STATE_NONE) {
                if ((g_LevelHeader->level_id != 2) &&
                    ((D_8006CBB4 == LEVEL_A) || (D_8006CBB4 == LEVEL_B) || (D_8006CBB4 == LEVEL_C))) {
                    printf(D_8005F190);
                    g_LevelRequest = STATE_DEAD;
                    g_SpawnIndex = 0;
                } else {
                    /* no death transition */
                }
            } else {
                /* a state change is pending */
            }
            if (g_LevelRequest != STATE_NONE) {
                state = g_LevelRequest;
                Gool_BroadcastEvent(0, 0x2900, 0, 0, 0);
                pending = 0;
                if (g_LevelRequest == STATE_PENDING) {
                    state = D_80060988;
                    pending = 1;
                    D_8005F1F4 = 1;
                } else {
                    D_8005F1F4 = 0;
                }
                D_80067588.display_hold = 2;
                Nsf_CloseLevel(&D_80067588);
                g_Paused = 0;
                g_EntityQueueCount = 0;
                if ((state == 2) || ((u32)(state - STATE_DEAD) < 2U)) {
                    D_8006CB98 = D_8006CBB4;
                } else {
                    /* other states keep the saved level */
                }
                Nsf_OpenLevel(&D_80067588, state);
                Sys_InitLevel();
                if (pending != 0) {
                    g_LevelRequest = STATE_NONE;
                    Sys_LoadCheckpoint(D_80060958);
                } else {
                    /* nothing to clear */
                }
                D_8005F1F4 = 0;
            } else {
                /* no pending state */
            }
            Nsf_UpdatePaging(-1);
        } else {
            /* A frame of the picture alone: none of the game's logic */
        }
        if (g_Paused == 0 && !FRAME_BETWEEN) {
            Cam_Update();
        } else {
            /* paused */
        }
        Gfx_UpdateView();
        if ((g_FrameFlags & 1) && (*(s32 *)g_CurrentZone->items[0] != 0)) {
            SetRotMatrix(g_ViewMatrix);
            list = (s32 *)g_CurrentZone->items[0];
            count = *list;
            out = (s32 *)SCRATCH_ENTRY_BASE;
            if (count != 0) {
                entry = list + 0x2C / 4;
                do {
                    s32 *owner = (s32 *)entry[-6];
                    out[0] = ((entry[-8] & 0xFFFE) << 16) | *(u16 *)((char *)entry - 0x24);
                    out[1] = entry[-7];
                    out[2] = entry[-5] + owner[0x14 / 4] * 4;
                    out[3] = entry[-4];
                    out[4] = entry[-3] + owner[0x10 / 4] * 4;
                    out[5] = entry[-2];
                    out[6] = entry[-1];
                    out[7] = entry[0];
                    out += 8;
                    count -= 1;
                    entry += 12;
                } while (count != 0);
            } else {
                /* empty list */
            }
            func_8002FB84(0);
            D_8006CCB8 = Gfx_DrawWorlds(WORLD_SORT_LIST(D_8005F390), g_BuildBuffer, g_Scene, D_80060944);
        } else {
            Gfx_ResetOt((u8 *)g_BuildBuffer->ot, GFX_OT_LENGTH);
        }
        if (g_FrameFlags & SAVE_FLAGS_MASK) {
            if ((D_80062A90 != 0) && (g_SceneFlags & FLAG_16)) {
                Gfx_DrawStreaks(D_80062A90, g_BuildBuffer, g_Scene);
            } else {
                /* skipped */
            }
            if ((D_80062AA0 != 0) && (g_SceneFlags & FLAG_400000)) {
                func_80045218(D_80062AA0, g_BuildBuffer, g_Scene);
            } else {
                /* skipped */
            }
        } else {
            /* skipped */
        }
        Obj_UpdateAll((void *)(g_Paused == 0));
        Sys_BeforeDrawObjects();
        Gfx_DrawObjects(g_BuildBuffer->object_queue, g_BuildBuffer, g_Scene);
        Gfx_EndFrame();
        Sys_AfterFrame();
    } while (g_Quit == 0);
    g_FrameFlags = 0;
    Gfx_EndFrame();
    Gfx_EndFrame();
    Nsf_CloseLevel(&D_80067588);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/800111B0", Sys_MainLoop);
#endif
