#include "common.h"
#include "extern.h"
#include "lib/movie.h"
#include "lib/libmscd.h"
#include "lib/sa_task.h"
#include "lib/sasa.h"

void func_206DB30(void);

extern s8 D_0030D068;
extern s32 movie_ready;
extern s8 D_0030D086;
extern s32 D_0030D088;
extern s32 D_0030D090;
extern s32 D_0030D094;

extern char D_0056B1A8[]; // "movie_buff_org!=NULL"
extern char D_0056B1C0[]; // "moviefunc.ac"

extern void* movie_buff_org;
extern MovieCtx* D_0058F9D4;
extern s32 D_0058F9D8;
extern s32 D_0058F9DC;
extern s32 D_0058F9E8;
extern s32 D_0058F9EC;
extern /*?*/ u8 D_0058F9F0[0x2000];

const char* movie_ver_get(void) { return "Nov 28 2001  18:32:44"; }

void movie_err(const char* expr, const char* file, s32 line) {
    movie_ver_get();
    DebugLogFlush();
    dbgBreak();
}

s32 func_001577B0(void) { return func_002B3518(0x28F0); }

void func_001577D0(void) { func_002B3650(0x28F0); }

s8 func_001577D8(void) { return D_0030D086; }

void func_001577E8(void) { D_0030D086 = 1; }

void func_001577F8(s32 arg0) {
    TaskGroupInit();
    sceCdInitEeCB(30, D_0058F9F0, 0x2000);
    func_0015B810(func_0015B7E8);

    if (func_002D93E8() == 1) {
        if (arg0 == 0) {
            SaFileReadInit(0);
        } else {
            SaFileReadInit(1);
        }

        if (func_002D93F8() != 0) {
            func_001AD0E8();
        }
    } else {
        SaFileReadInit(1);
    }
}

void movie_init(void) {
    movie_ready = 0;
    D_0030D088 = 0;
    movie_buff_org = NULL;
    D_0058F9D4 = NULL;
    D_0058F9D8 = 0;
    D_0058F9DC = 0;
    D_0058F9E8 = 0;
    D_0058F9EC = 0;
    D_0030D090 = 0;
    D_0030D094 = 0;
    D_0030D068 = 0;

    if (func_002D93F8() != 0) { // devkit only?
        func_206DB30();         // above retail PS2's addressable range (32mb)
    }

    func_001608B0();
}

void func_00157918(void) {}

void func_00157920(void) {}

void func_00157928(s32 arg0) {
    if (arg0 != 0) {
        D_0030D094 = 3;
        return;
    } else {
        D_0030D094 = 0;
    }
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00157948);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00157BC8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_001581E0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_001583F0);

void func_001584E0(void) {}

void func_001584E8(s32 arg0) {
    if (movie_buff_org == NULL) {
        movie_err(D_0056B1A8, D_0056B1C0, 799);
    }
    D_0058F9D4->unk505C0 = D_0058F9D4->unk505C0 | arg0;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158548);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_001585B0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158640);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_001586D8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158738);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158748);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158848);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_001588D8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158928);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158938);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158988);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_001589C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_001589F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158A18);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158A48);

INCLUDE_RODATA("asm/jp_intl/nonmatchings/lib/moviefunc_ac", D_0056B1A8);

INCLUDE_RODATA("asm/jp_intl/nonmatchings/lib/moviefunc_ac", D_0056B1C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158A88);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158D40);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158E60);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158F28);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158F88);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00158FC8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159030);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159090);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159100);

INCLUDE_RODATA("asm/jp_intl/nonmatchings/lib/moviefunc_ac", D_0056B378);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159128);

INCLUDE_RODATA("asm/jp_intl/nonmatchings/lib/moviefunc_ac", D_0056B3B0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159348);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159620);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159630);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159668);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_001596A8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159A68);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159AD0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159AF8);

void func_00159B20(void) {}

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159B28);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159BA0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159C68);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159CB8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159CC8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159E60);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00159EA8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_0015A100);

void func_0015A238(void) {}

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_0015A240);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_0015A278);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_0015A340);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_0015A348);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_0015A468);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_0015A530);
