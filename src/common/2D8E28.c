#include <string.h>
#include <stdio.h>

#include "common.h"

void func_002D8E28(s8* path, s8* name) {
    char buffer[0x400];

    sprintf(buffer, name);

    strcpy(path, "/");
    strcat(path, buffer);
    strcat(path, "/");
    strcat(path, buffer);
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D8E98);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D8F00);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D8F48);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D8F58);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D8F68);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D8FB8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D9028);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D93C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D93E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D93F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D9408);
