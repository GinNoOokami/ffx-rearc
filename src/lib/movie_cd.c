#include "common.h"
#include "lib/movie.h"

extern sceCdRMode D_0030D960;

extern s32 D_00591A40;
extern s32 D_00591A44;

sceCdRMode* func_0015B320(void) { return &D_0030D960; }

void func_0015B330(void) {
    D_00591A40 = 0;
    D_00591A44 = 0;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B348);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B3F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B490);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B778);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B7E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B810);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B830);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B860);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B8F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015B9C8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_cd", func_0015BB88);
