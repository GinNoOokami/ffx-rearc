#include "common.h"
#include "game/battle.h"
#include "game/chr.h"
#include "mem.h"

extern UnkMon* D_00662070; // chr_mem?
extern UnkMon* D_00662074;
extern UnkStub* D_00662078; // wep_mem?

void MsBtlChrInit(void);
s32 func_001B4218(s32 index, void* chr, s32 flags);

void MsBtlChrInitMem(void) {
    D_00662070 = NULL;
    D_00662074 = NULL;
    D_00662078 = NULL;
}

void MsBtlChrGetMem(void) {
    D_00662070 = Mem_Alloc(0x1F * sizeof(UnkMon), 5, "chr_mem", -1);
    D_00662074 = D_00662070 + 20; // mon array starts at index 20

    D_00662078 = Mem_Alloc(0x3E * sizeof(UnkStub), 5, "wep_mem", -1);
    MsBtlChrInit();
}

// start of the chr_mem records; callers only test it for NULL (records exist = in battle)
UnkMon* MsGetChrTop(void) { return D_00662070; }

void MsBtlChrFreeMem(void) {
    if (D_00662070 != NULL) {
        Mem_Free(D_00662070, 5);
    }
    if (D_00662078 != NULL) {
        Mem_Free(D_00662078, 5);
    }
    MsBtlChrInitMem();
}

void MsBtlChrInit(void) {
    s32 i;

    for (i = 0; i < 0x1F; i++) {
        func_001CCA48(&D_00662070[i], sizeof(UnkMon));
    }

    func_001CCA48(&D_00661420, sizeof(UnkMon));

    for (i = 0; i < 0x3E; i++) {
        func_001CCA48(&D_00662078[i], sizeof(UnkStub));
    }
}

s32 MsBtlChrNumCheck(u32 index) {
    index &= 0xFF;
    return index < 0x1F;
}

void* MsGetChr(s32 index) {
    index &= 0xFF;
    if (index < 0x1F) {
        return &D_00662070[index];
    }

    if (index < 0x5D) {
        return &D_00662078[index - 0x1F];
    }

    return &D_00661420;
}

UnkMon* MsGetMon(s32 index) {
    index &= 0xFF;
    return &D_00662074[index];
}

UnkStub* MsGetWeapon(s32 index, s32 slot) {
    index &= 0xFF;
    if (index < 0x1F) {
        if (slot == 0) {
            return &D_00662078[index];
        }
        return &D_00662078[index + 31];
    }
    return NULL;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4218);

void MsBtlChrFreeAll(void) {
    s32 flags;
    UnkMon* chr;
    s32 i;

    for (i = 0; i < 0x5D; i++) {
        chr = MsGetChr(i);
        if (chr->model && !chr->unk12) {
            func_00103208(chr->model);
        }
    }

    for (i = 0; i < 0x5D; i++) {
        chr = MsGetChr(i);
        chr->unk3E = 0;
        flags = 0;
        if (chr->unk22) {
            flags |= 2;
        }
        if (chr->unk21) {
            flags |= 4;
        }
        func_001B4218(i, chr, flags);
    }
}

s32 MsChrCreatePacket(UnkMon* chr) {
    void* model = chr->model;
    s32 created = 0;

    if (chr->unk3A != 0 && model != NULL) {
        created = 1;
        func_00100530(model);
    }
    chr->unk3A = 0;
    return created;
}

void MsBtlChrFree(s32 index, s32 flags) {
    UnkMon* chr = MsGetChr(index);
    s32 slot;

    func_001B56B8(index, 0);
    func_001CE338(index);
    func_001CF2B8(index);
    func_001B3080(2, 0, index + 5);
    func_001B4218(index, chr, flags);

    for (slot = 0; slot < 2; slot++) {
        func_001E07B8(index, slot, flags, MsGetWeapon(index, slot));
    }

    func_001B4510(chr);
}
