#include "common.h"
#include "common/2D93C0.h"
#include "devkit.h"
#include "game/battle.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10 - 0x00];
    /* 0x10 */ s8 unk10;
    /* 0x11 */ u8 pad11[0x12 - 0x11];
    /* 0x12 */ s8 unk12;
    /* 0x13 */ u8 pad13[0x25 - 0x13];
    /* 0x25 */ s8 unk25;
    /* 0x26 */ u8 pad26[0x27 - 0x26];
    /* 0x27 */ s8 unk27;
    /* 0x28 */ u8 pad28[0x4B - 0x28];
    /* 0x4B */ s8 unk4B;
    /* 0x4C */ u8 pad4C[0xEC - 0x4C];
    /* 0xEC */ s32 unkEC;
} Unk00316F70;

extern Unk00316F70 D_00316F70;
extern u8 D_00317074;
extern s8 D_0031906D;
extern s8 D_0031906E;

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ACEA8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ACEB8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ACEE8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AD020);

// func_001AD0E8.s also carries "btl_chr" (0x56DCA8), a string no code references: it has no label, so
// splat folded it into D_0056DC78. Once this function is C, the string must still be emitted right after
// D_0056DC78, or every later .rodata item in the file moves up 8 bytes.
INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AD0E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AD180);

void func_001AD880(void) { func_001CEC20(); }

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AD888);

s8 func_001AD8C0(void) { return D_0031906E; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AD8D0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AD9C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ADAB8);

void func_001ADB08(void) {}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ADB10);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ADB40);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ADCA0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ADD68);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ADDB0);

void func_001ADDF0(void) {
    if (FFXIsDebug()) {
        func_2038578();
    }
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ADE18);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ADE50);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE348);

s8 func_001AE3B0(void) { return D_00316F70.unk10; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE3C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE3D0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE478);

s8 func_001AE4E8(void) { return D_00316F70.unk4B; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE4F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE7A8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE858);

s8 func_001AE8E8(void) {
    s8 value = D_00316F70.unk12;

    if (D_00316F70.unk25 == 0) {
        D_00316F70.unk12 = 0;
    }

    return value;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE908);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE950);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE988);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AEA20);

s32 func_001AEA58(void) { return func_001B4058() != 0; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AEA78);

void func_001AEAD0(s32 arg0) { D_00316F70.unk27 = arg0 & 1; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AEAE0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AED38);

s32 func_001AF180(void) { return 1; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AF188);

s8 func_001AF1B0(void) { return D_0031906D; }

s32 func_001AF1C0(void) {
    if (D_00316F70.unk10) {
        return D_00316F70.unkEC;
    }
    return 0;
}

u8 func_001AF1E8(void) { return D_00317074; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AF1F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AF238);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AF310);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AF370);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AF4E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AF7E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AF830);
