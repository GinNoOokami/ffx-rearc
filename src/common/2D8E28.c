#include <string.h>
#include <stdio.h>

#include "common.h"
#include "common/tklib.h"

extern s32 D_00565DE8;

void func_002D8E28(char* path, const char* format, s32 slot) {
    char buffer[0x400];

    sprintf(buffer, format, slot);

    strcpy(path, "/");
    strcat(path, buffer);
    strcat(path, "/");
    strcat(path, buffer);
}

void func_002D8E98(char* path, const char* format) {
    char buffer[0x400];
    s32 len;

    sprintf(buffer, format, 0);
    strcpy(path, "/");
    strcat(path, buffer);
    len = strlen(path);
    path[len - 1] = '?'; // sceMcGetDir wildcards over the slot digits
    path[len - 2] = '?';
}

// Parses the two-digit number at the end of a save name ("...FF090617" -> 17)
s32 func_002D8F00(const char* path) {
    const char* digits = path + strlen(path) - 2;
    s32 tens = digits[0] - '0';
    s32 ones = digits[1] - '0';

    return ones + tens * 10;
}

s32 func_002D8F48(void) { return D_00565DE8; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D8F58);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D8F68);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D8FB8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D9028);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D93C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D93E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D93F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D9408);
