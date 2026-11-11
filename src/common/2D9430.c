#include "common.h"
#include "common/tklib.h"

extern volatile u8 D_00567AB0;

void func_002D9430(GameRegion region) { D_00567AB0 = region; }

s8 func_002D9440(void) { return D_00567AB0; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D9430", func_002D9458);

GameRegion GetGameRegion(void) { return func_002D9440(); }

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D9430", func_002D9480);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D9430", func_002D94F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D9430", func_002D9510);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D9430", func_002D9520);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D9430", func_002D9530);
