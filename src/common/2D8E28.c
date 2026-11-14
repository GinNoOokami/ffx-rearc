#include <string.h>
#include <stdio.h>

#include "common.h"
#include "common/tklib.h"

extern s32 D_00565DE8; // loaded IOP modules: bit i = module table entry i (set by func_002D9028)
extern s32 D_00565DEC; // HDD enabled (JP region only)
extern s8 D_00565DF0;  // debug mode (USB mouse, dev kit module); only settable in a dev build

extern const s8 D_00576029; // dev build: load IOP modules from host0: instead of cdrom0:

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

s32 func_002D8F58(void) { return D_00565DEC; }

// Sets the HDD-enable flag: JP region only, unless D_00567AB3 is set
void func_002D8F68(void) {
    s32 enabled = 1;

    if (GetGameRegion() == GAME_REGION_JP) {
        if (func_002D9510()) {
            enabled = 0;
        }
    } else {
        enabled = 0;
    }

    printf("HDD Enable:%d\n", enabled);
    D_00565DEC = enabled;
}

// Copies a module argument string, turning each '\n' into '\0' (the NUL-separated list
// sceSifLoadModule takes). Returns the list's size including the final '\0', 0 for no arguments
s32 func_002D8FB8(char* dst, const char* src) {
    s32 len;
    u8 c;

    if (src == NULL) {
        *dst = '\0';
        return 0;
    }

    len = strlen(src) + 1;
    do {
        u8 out;

        c = *src++;
        out = (c != '\n') ? c : '\0';
        *dst++ = out;
    } while (c != '\0');

    return len;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8E28", func_002D9028);

s32 func_002D93C0(void) { return D_00576029 && D_00565DF0; }

s32 func_002D93E8(void) { return D_00576029; }

s32 func_002D93F8(void) { return D_00565DF0; }

// Sets debug mode (non-zero → 1). Only takes effect in a dev build
void func_002D9408(s32 enabled) {
    if (D_00576029) {
        if (enabled != 0) {
            enabled = 1;
        }
        D_00565DF0 = enabled;
    }
}
