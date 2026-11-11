#include <stdio.h>

#include "common.h"
#include "common/tklib.h"

extern volatile u8 D_00567AB0;
extern volatile s8 D_00567AB1;

extern char D_00576018[]; // "TK:VideoMode:%d"

void func_002D9430(GameRegion region) { D_00567AB0 = region; }

s8 func_002D9440(void) { return D_00567AB0; }

void func_002D9458(GameRegion region) { func_002D9430(region); }

GameRegion GetGameRegion(void) { return func_002D9440(); }

void func_002D9480(u32 mode) {
    s32 isValid = mode < 2;
    mode = isValid ? mode : 0;

    D_00567AB1 = mode;
    switch (mode) {
    case 0:
        func_002D6068(0);
        break;
    case 1:
        func_002D6068(1);
        break;
    }
    printf(D_00576018, D_00567AB1);
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D9430", func_002D94F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D9430", func_002D9510);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D9430", func_002D9520);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D9430", func_002D9530);
