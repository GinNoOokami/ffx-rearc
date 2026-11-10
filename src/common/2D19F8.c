#include <sdk/eekernel.h>
#include <sdk/eeregs.h>
#include <sdk/sifdev.h>
#include <sdk/libcdvd.h>

#include "common.h"
#include "common/tklib.h"
#include "extern.h"

extern char D_00575B88[]; // "pfs:"
extern char D_00575B90[]; // "hdd:"

extern TkCallback D_0078A760; // array of callbacks?
extern s32 D_0078A780;
extern s32 D_0078A7BC;

void func_002D19F8(s32 arg0) {
    s32 i;

    for (i = 0; i < arg0; i++) {
        D_0078A7BC++;
    }
}

s32 func_002D1A30(void) { return D_0078A7BC; }

void func_002D1A40(s32 semaId) {
    s32 status;
    while (1) {
        WaitSema(semaId);
        if (func_002D8F48() & 0x800) {
            sceDevctl(D_00575B88, PDIOC_CLOSEALL, NULL, 0, NULL, 0);
        }

        while (sceDevctl(D_00575B90, HDIOC_DEV9OFF, NULL, 0, NULL, 0) < 0) {
            func_002D19F8(100000);
        }

        while (sceCdPowerOff(&status) == 0) {
            func_002D19F8(100000);
        }
    }
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1AF8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1B00);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1BA8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1BD8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1C18);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1C48);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1C60);

TkCallback func_002D1C70(TkCallback callback) {
    TkCallback prev = D_0078A760;
    D_0078A760 = callback;
    return prev;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1C80);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1C90);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1CA0);

s32 func_002D1CE0(void) { return D_0078A780; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1CF0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1D60);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1DF8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1E08);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1E10);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1E38);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1EA0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D1FC0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D2000);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D19F8", func_002D2188);
