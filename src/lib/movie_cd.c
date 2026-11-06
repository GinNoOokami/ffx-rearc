#include <sdk/libcdvd.h>
#include <sdk/sifdev.h>

#include "common.h"
#include "extern.h"
#include "lib/movie.h"
#include "lib/libmscd.h"

extern sceCdRMode D_0030D960;

extern s8 D_00591A30;
extern s32 D_00591A40;
extern s32 D_00591A44;

s32 func_0015B490(u32 lsn, u32 sectors, void* buff, sceCdRMode* mode, MovieCtx* m);

sceCdRMode* func_0015B320(void) { return &D_0030D960; }

void func_0015B330(void) {
    D_00591A40 = 0;
    D_00591A44 = 0;
}

// If the CD lid was opened, stop the movie and wait (one task tick per pass) until the
// disc is ready and the lid is closed. Returns 1 if the lid wasn't opened, else 0.
s32 func_0015B348(MovieCtx* m) {
    if (m->unk5075D) {
        return 0;
    }

    if (sceCdStatus() != SCECdStatShellOpen) {
        return 1;
    }

    D_00591A30 = SCECdStatShellOpen;
    func_0015A6A8(m);

    do {
        if (sceCdDiskReady(DiskReadyNoWait) == SCECdComplete && sceCdStatus() != SCECdStatShellOpen) {
            break;
        }
        func_001631C0(1);
        func_0015C7E8();
        func_0015DD98();
    } while (1);

    return 0;
}

s32 func_0015B3F8(s32 arg0) {
    if (sceCdStatus() != SCECdStatShellOpen) {
        return 1;
    }

    do {
        if (sceCdDiskReady(DiskReadyNoWait) == SCECdComplete && sceCdStatus() != SCECdStatShellOpen) {
            break;
        }
        func_001631C0(1);
        if (arg0 == 0) {
            func_002D3C80(0);
        } else {
            func_0015C7E8();
        }
    } while (1);

    return 0;
}

extern u32 D_00591A20;
extern u32 D_00591A24;
extern u32 D_00591A28;
extern u32 D_00591A2C;
extern void* D_00591A34;
extern void* D_00591A38;
extern sceCdRMode* D_00591A3C;

// Closest goto-free version: 187 words vs 185, 95 differ. The target returns sceCdRead's v0
// without reloading 1, keeps the retry loop's test at the top, and spills m and mode to the stack.
#ifndef NON_MATCHING
INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B490);
#else
s32 func_0015B490(u32 lsn, u32 sectors, void* buff, sceCdRMode* mode, MovieCtx* m) {
    s32 retries;
    u32 prev_end;

    D_00591A34 = buff;
    D_00591A3C = mode;
    D_00591A20 = lsn;
    D_00591A28 = sectors;

    if (D_00591A30 == 0) {
        prev_end = D_00591A24 + D_00591A2C;
        if (lsn == prev_end - 1) {
            FlushCache(0);

            memcpy(buff, D_00591A38, 0x800);

            buff += 0x800;
            sectors--;
            lsn++;
        }
    }

    D_00591A2C = sectors;
    D_00591A30 = 1;
    D_00591A24 = lsn;

    if (m->unk5075D != 0) {
        D_00591A38 = buff + ((sectors - 1) * 2048);
        if (m->fd < 0) {
            dbgAssert("m->fd>=0", "movie_cd.c", 194);
        }

        return func_00166970(lsn, buff, sectors * 2048, m->unk50764, m->fd);
    }

    func_001631C0(0);

    while (1) {
        for (retries = 0; retries < 60; retries++) {
            if (sceCdDiskReady(DiskReadyNoWait) == SCECdComplete) {
                func_0015B330();
                D_00591A38 = buff + (sectors - 1) * 0x800;
                D_00591A40 = 0;
                if (D_00591A44 == 0) {
                    FlushCache(0);

                    if (sceCdRead(lsn, sectors, buff, mode) == 1) {
                        return 1;
                    }
                }
                func_001631C0(2);
            }

            func_0015B348(m);
            func_0015C7E8();
            func_0015DD98();
        }

        sceCdBreak();
        func_0015C7E8();
        func_0015DD98();
    }
}
#endif

s32 func_0015B778(u32 lsn, s32 size, void* buff, MovieCtx* m) {
    s32 sectors;

    sectors = size / 2048;
    if (size & 0x7FF) {
        sectors++;
    }

    D_00591A30 = 1;
    func_0015B490(lsn, sectors, buff, &D_0030D960, m);
    func_0015B9C8(0, m);
    return 1;
}

void func_0015B7E8(s32 arg0) {
    D_00591A40 = arg0;
    D_00591A44 = sceCdGetError();
}

s32* func_0015B810(void (*callback)(s32)) { return sceCdCallback(callback); }

s32 func_0015B830(void) {
    if (D_00591A44 == 0) {
        return (D_00591A40 == 1) ? 0 : -1;
    }
    return D_00591A44;
}

extern /*?*/ sceCdlFILE D_005919F8;
extern s32 D_00591A1C;

s32 func_0015B860(MovieCtx* m) {
    D_00591A1C = 0;
    D_00591A20 = 0;
    D_00591A24 = 0;
    D_00591A28 = 0;
    D_00591A2C = 0;
    D_00591A30 = 1;

    func_0015B330();

    D_005919F8.lsn = m->unk506E4;
    D_005919F8.size = m->unk506E8;

    if (m->unk5075D != 0) {
        return func_001669B0(m->unk50764, m->unk506E4);
    }
    return 1;
}

s32 func_0015B8F8(s32 size, void* buff, s32* arg2, MovieCtx* m) {
    s32 sectors;

    if (D_00591A1C != 0) {
        *arg2 = 0x800 - D_00591A1C;
        size += 0x800 - D_00591A1C;
        D_005919F8.lsn -= 1;
    } else {
        *arg2 = 0;
    }

    sectors = size / 2048;
    if (size & 0x7FF) {
        D_00591A1C = 0x800 - (size % 0x800);
        sectors++;
    } else {
        D_00591A1C = 0;
    }

    func_0015B490(D_005919F8.lsn, sectors, buff, &D_0030D960, m);
    D_005919F8.lsn += sectors;

    return 1;
}

extern sceCdRMode D_0030D968;

s32 func_0015B9C8(s32 arg0, MovieCtx* m) {
    s32 stat;
    s32 paused;
    s32 count;
    s32 result;

    if (m->unk5075D) {
        paused = 0;
        for (;;) {
            sceIoctl(m->fd, SCE_FS_EXECUTING, &stat);
            if (stat == 0) {
                D_00591A30 = 0;
                return 1;
            }
            func_0015C7E8();
            if (arg0) {
                if (!paused) {
                    paused = 1;
                    func_0015A6A8(m);
                }
                func_0015DD98();
            }
        }
    }
    paused = 0;
    for (;;) {
        count = 0;
        do {
            result = func_0015B830();
            if (result == 0) {
                D_00591A30 = 0;
                return 1;
            }
            if (result != -1) {
                func_0015B330();
                count = 0;
                D_00591A30 = 1;
                func_0015B348(m);
                func_0015B490(D_00591A20, D_00591A28, D_00591A34, &D_0030D968, m);
            }
            func_0015C7E8();
            if (arg0) {
                if (!paused) {
                    paused = 1;
                    func_0015A6A8(m);
                }
                func_0015DD98();
                func_00160B88();
            }
            count++;
        } while (count < 150);
        func_0015B490(D_00591A20, D_00591A28, D_00591A34, &D_0030D968, m);
    }
}

s8 func_0015BB88(MovieCtx* m) {
    if (m->unk5075D != 0) {
        return D_00591A30;
    }

    if (func_0015B830() == 0) {
        D_00591A30 = 0;
        return 0;
    }
    
    return 1;
}
