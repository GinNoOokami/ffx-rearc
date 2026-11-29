#include "common.h"
#include "game/battle.h"
#include "game/chr.h"
#include "mem.h"

extern UnkMon* D_00662070; // chr_mem?
extern UnkMon* D_00662074;
extern UnkStub* D_00662078; // wep_mem?

void MsBtlChrInit(void);
s32 func_001B4218(s32 index, UnkMon* chr, s32 flags);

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

// MsChrDispose?
s32 func_001B4218(s32 index, UnkMon* chr, s32 flags) {
    s32 data;
    s32 mgrp;
    s8 mgrpArg;
    s32 result = 0;
    void* model = chr->model;

    if (model != NULL) {
        if (flags & BTL_CHR_FREE_PACKET) {
            func_00100420(model, 1);
            chr->unk3A = 1;
        }
        if (flags & BTL_CHR_FREE_MODEL) {
            func_00103208(model);
            chr->model = NULL;
        }
    }

    if (chr->unk11 != 0) {
        if (chr->unk12 == 0) {
            func_001CCB88(index);
            result = 1;

            mgrp = chr->unk8;
            data = chr->unk4;
            mgrpArg = chr->unk20;

            if (mgrp != 0 && (flags & BTL_CHR_FREE_MGRP) && chr->unk3E == 0) {
                func_00104EF0(mgrp, mgrpArg);
                chr->unk38 = 0;
            }

            if (data != 0 && (flags & BTL_CHR_FREE_DATA) && chr->unk3E == 0) {
                func_00101D08(data, 0);
            }

            if (chr->unk48 != NULL) {
                Mem_Free(chr->unk48, 5);
                chr->unk48 = NULL;
            }

            if (index < 0x1F) {
                func_001DF688(chr, 0);
            }
        }
    }
    return result;
}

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
            flags |= BTL_CHR_FREE_DATA;
        }
        if (chr->unk21) {
            flags |= BTL_CHR_FREE_MGRP;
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

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4510);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4530);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B47C8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4808);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4868);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B48E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4C10);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4CE0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4D20);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4D70);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4E28);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4F50);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5068);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B50D0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5120);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5160);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B51B8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5208);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5248);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5288);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B52C8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5320);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5398);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B53D8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5428);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5468);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B54A8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B54E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5528);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5568);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B55A8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B55F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5648);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5698);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B56B8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B56D8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B56F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5728);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B59F0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5B38);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5BD8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5C00);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5D08);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5E70);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5F70);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B5FC0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6028);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6060);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B60D8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B60F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B61D8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6280);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B62D8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6320);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6378);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B63D0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6418);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6460);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B64A0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B64E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6528);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B65A8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6658);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B66B0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6760);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6800);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6898);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6998);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6A08);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6A78);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6AF8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6B58);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6BE8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6CA8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6D10);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6D70);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6DC0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6E20);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6E80);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6EA0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B6EF0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B7040);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B7168);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B71B8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B7290);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B7310);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B7360);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B73E0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B7400);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B7468);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B74D8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B7548);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B75F0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B7650);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B7778);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B7968);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B7A68);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B8060);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B80B0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B8128);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B82B0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B8320);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B8380);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B83C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B8410);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B8478);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B84B8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B84F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B8538);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B85A0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B85E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B85F0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B8628);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B8770);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B87A8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B88A0);
