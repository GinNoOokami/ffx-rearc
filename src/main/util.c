#include <string.h>
#include <stdio.h>
#include <sdk/sifdev.h>

#include "common.h"
#include "mem.h"

extern s32 D_00307C20;

extern char D_00569978[]; // "host0:%s"
extern char D_005699C0[]; // "Sg_PcRead"
extern char D_005699D0[]; // "File Open Error"
extern char D_005699E8[]; // ""

extern s32 D_00580680; // size

void func_0011EE40(s32 arg0) { D_00307C20 = arg0; }

s32 func_0011EE50(void) { return D_00580680; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", Sg_PcReadL);

void func_00179058(s32, const char*, const char*, const char*);

void* Sg_PcRead(const char* path, s32 mode) {
    char filename[0x80];
    void* buffer;
    s32 fd;

    sprintf(filename, D_00569978, path);

    fd = sceOpen(filename, SCE_RDONLY);
    if (fd < 0) {
        if (D_00307C20 != 0) {
            D_00307C20 = 1;
            return NULL;
        }

        func_00179058(0, D_005699C0, D_005699D0, path);
    }

    D_00580680 = sceLseek(fd, 0, SCE_SEEK_END);
    sceLseek(fd, 0, SCE_SEEK_SET);

    buffer = NULL;
    switch (mode) {
    case 2:
        buffer = Mem_AllocFromEnd(D_00580680, 6, D_005699E8, 147);
        break;
    case 1:
        buffer = Mem_AllocDebug(D_00580680, 6, D_005699E8, 148);
        break;
    case 0:
        buffer = Mem_Alloc(D_00580680, 6, D_005699E8, 149);
        break;
    }

    sceRead(fd, buffer, D_00580680);
    sceClose(fd);

    D_00307C20 = 1;
    return buffer;
}

void* func_0011F0E8(const char* path) {
    void* ptr = Sg_PcRead(path, 0);

    Mem_SetBlockRA(ptr);
    return ptr;
}

void* func_0011F120(const char* path) {
    void* ptr = Sg_PcRead(path, 1);
    Mem_SetBlockRA(ptr);
    return ptr;
}

void* func_0011F158(const char* path) {
    void* ptr = Sg_PcRead(path, 2);
    Mem_SetBlockRA(ptr);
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
