#include "common.h"

extern u8 D_00561B10[16];

extern u8 D_0078ABC0[2][1][16];

void TkSetControlerBindList(s32 port, s32 slot, s32 index, u8 button) { D_0078ABC0[port][slot][index] = button; }

s32 func_002D2280(s32 port, s32 slot, s32 index) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_0078ABC0[port][slot][i] == D_00561B10[index]) {
            return i;
        }
    }
    return -1;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D22D0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2358);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D23C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D23F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2420);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2448);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2498);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D24C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D24E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2510);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2538);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2558);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2578);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2598);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D25C8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D25E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2608);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2628);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2648);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2678);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D26A0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2730);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D27C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D27E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D27F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2848);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2890);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2928);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2BB0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2D70);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2E10);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2F48);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2F80);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2FC0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2FD8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D30F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D3178);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D34F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D35B0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D3668);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D3738);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D3818);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D3850);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D38C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D3990);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D39F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D3A00);
