#include <sdk/libcdvd.h>

#include "common.h"
#include "extern.h"
#include "lib/movie.h"
#include "lib/libmscd.h"

extern sceCdRMode D_0030D960;

extern s8 D_00591A30;
extern s32 D_00591A40;
extern s32 D_00591A44;

sceCdRMode* func_0015B320(void) { return &D_0030D960; }

void func_0015B330(void) {
    D_00591A40 = 0;
    D_00591A44 = 0;
}

// If the CD lid was opened, stop the movie and wait (one task tick per pass) until the
// disc is ready and the lid is closed. Returns 1 if the lid wasn't opened, else 0.
s32 func_0015B348(MovieCtx* ctx) {
    if (ctx->unk5075D) {
        return 0;
    }

    if (sceCdStatus() != SCECdStatShellOpen) {
        return 1;
    }

    D_00591A30 = SCECdStatShellOpen;
    func_0015A6A8(ctx);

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

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B490);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B778);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B7E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B810);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B830);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B860);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B8F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B9C8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015BB88);
