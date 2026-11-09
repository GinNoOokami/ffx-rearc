#include "common.h"

extern s32 D_00307C20;

extern s32 D_00580680;

void func_0011EE40(s32 arg0) { D_00307C20 = arg0; }

s32 func_0011EE50(void) { return D_00580680; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", Sg_PcReadL);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", Sg_PcRead);

void* Sg_PcRead(/*?*/ s32, s32); /* extern */
/*?*/ void func_0011BD08(void*); /* extern */

void* func_0011F0E8(s32 arg0) {
    void* ptr = Sg_PcRead(arg0, 0);

    func_0011BD08(ptr);
    return ptr;
}

void* func_0011F120(s32 arg0) {
    void* ptr = Sg_PcRead(arg0, 1);
    func_0011BD08(ptr);
    return ptr;
}

void* func_0011F158(s32 arg0) {
    void* ptr = Sg_PcRead(arg0, 2);
    func_0011BD08(ptr);
    return ptr;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011F190);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011F248);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011F258);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011F268);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011F278);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011F288);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011F298);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011F2A8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011F2B8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011F658);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011F8D0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011F8F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011F990);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011FA30);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011FAA8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011FAB8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011FC58);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011FCE8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011FD00);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011FD18);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011FD38);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011FD70);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011FE00);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011FEC8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011FED0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_00120080);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_00120108);

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_00120150);
