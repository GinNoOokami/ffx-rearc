#include <stdio.h>

#include "common.h"
#include "common/2D93C0.h"
#include "common/2D9430.h"
#include "devkit.h"
#include "game/atel.h"
#include "game/battle.h"
#include "game/game.h"
#include "lib/libmscd.h"
#include "mem.h"
#include "extern.h"

typedef struct {
    /* 0x0 */ s16 unk0; // field number?
    /* 0x2 */ u8 pad2[0x6 - 0x2];
    /* 0x6 */ char unk6[8]; // field name?
} UnkEntry1;                // size:0xE

typedef struct {
    /* 0x00 */ void* unk0;
    /* 0x04 */ void* unk4; // loaded battle data file ("btlbin")?
    /* 0x08 */ void* unk8;
    /* 0x0C */ void* unkC;
    /* 0x10 */ void* unk10;
    /* 0x14 */ void* unk14;
    /* 0x18 */ void* unk18;
    /* 0x1C */ void* unk1C;
} UnkStub2; // size:0x20

typedef struct {
    /* 0x0000 */ f32 unk0[4]; // map center?
    /* 0x0010 */ s8 unk10;    // battle status (0 = no battle)?
    /* 0x0011 */ u8 pad11[0x12 - 0x11];
    /* 0x0012 */ s8 unk12; // encounter started?
    /* 0x0013 */ u8 pad13[0x25 - 0x13];
    /* 0x0025 */ s8 unk25;
    /* 0x0026 */ u8 pad26[0x27 - 0x26];
    /* 0x0027 */ s8 unk27;
    /* 0x0028 */ u8 pad28[0x4B - 0x28];
    /* 0x004B */ s8 unk4B; // map circle on?
    /* 0x004C */ u8 pad4C[0x00B4 - 0x004C];
    /* 0x00B4 */ UnkStub2 unkB4[2];
    /* 0x00F4 */ u8 padF4[0x00F8 - 0x00F4];
    /* 0x00F8 */ UnkEntry1* unkF8; // field table?
    /* 0x00FC */ u8 padFC[0x0104 - 0x00FC];
    /* 0x0104 */ s8 unk104; // encounter type?
    /* 0x0105 */ s8 unk105; // encounter effect type?
    /* 0x0106 */ u8 pad106[0x108 - 0x106];
    /* 0x0108 */ f32 unk108;
    /* 0x010C */ f32 unk10C;
    /* 0x0110 */ f32 unk110;
    /* 0x0114 */ f32 unk114;
    /* 0x0118 */ f32 walkDist;      // walked since the last HP/MP Stroll tick?
    /* 0x011C */ f32 walkStep;      // distance per tick?
    /* 0x0120 */ UnkEntry1* unk120; // current field entry?
    /* 0x0124 */ u8 pad124[0x012C - 0x0124];
    /* 0x012C */ u8* unk12C; // encounter number?
    /* 0x0130 */ u8 pad130[0x15C8 - 0x0130];
    /* 0x15C8 */ void* unk15C8; // buffer a battle script command allocates?
    /* 0x15CC */ u8 pad15CC[0x1986 - 0x15CC];
    /* 0x1986 */ s16 unk1986; // current field index?
    /* 0x1988 */ u8 pad1988[0x20FC - 0x1988];
    /* 0x20FC */ s8 unk20FC; // battle draw flag?
    /* 0x20FD */ s8 unk20FD; // cursor type?
    /* 0x20FE */ s8 unk20FE;
    /* 0x20FF */ u8 pad20FF[0x212D - 0x20FF];
    /* 0x212D */ s8 unk212D; // map center set?
    /* 0x212E */ u8 pad212E[0x2148 - 0x212E];
} Unk00316F70; // size:0x2148

extern s8 D_00316F60[];        // menu text IDs the battle loader reads, -1 ends?
extern Unk00316F70 D_00316F70; // Switch btl?
extern s32 D_0065FA40;

s8 MsBattleGetStatus(void);
s32 func_001AE348(s32 arg0, s32 fid);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ACEA8);

void MsBattleMemInit(void) {
    D_0065FA40 = 0;
    func_001CCA48(&D_00316F70, sizeof(D_00316F70));
    func_001CEB60();
}

s32 MsSetCountryName(char* name) {
    s32 result = 0;

    switch (FFXGetLang()) {
    case GAME_REGION_JP:
        result = 0;
        if (name != NULL) {
            sprintf(name, "jp");
        }
        break;
    case GAME_REGION_US:
        result = 0;
        if (name != NULL) {
            sprintf(name, "us");
        }
        break;
    case GAME_REGION_DE:
        result = 1;
        if (name != NULL) {
            sprintf(name, "de");
        }
        break;
    case GAME_REGION_FR:
        result = 1;
        if (name != NULL) {
            sprintf(name, "fr");
        }
        break;
    case GAME_REGION_IT:
        result = 1;
        if (name != NULL) {
            sprintf(name, "it");
        }
        break;
    case GAME_REGION_ES:
        result = 1;
        if (name != NULL) {
            sprintf(name, "es");
        }
        break;
    case GAME_REGION_UK:
        result = 1;
        if (name != NULL) {
            sprintf(name, "uk");
        }
        break;
    }
    return result;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AD020);

// func_001AD0E8.s also carries "btl_chr" (0x56DCA8), a string no code references: it has no label, so
// splat folded it into D_0056DC78. Once this function is C, the string must still be emitted right after
// D_0056DC78, or every later .rodata item in the file moves up 8 bytes.
INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AD0E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AD180);

void func_001AD880(void) { func_001CEC20(); }

void func_001AD888(s32 arg0) {
    if (arg0) {
        D_00316F70.unk104 = 0;
        D_00316F70.unk105 = 0;
    }

    D_00316F70.unk108 = 0.0F;
    D_00316F70.unk10C = 0.0F;
    D_00316F70.unk110 = 1.0F;
    D_00316F70.unk114 = 1.0F;
}

s8 func_001AD8C0(void) { return D_00316F70.unk20FE; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AD8D0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AD9C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ADAB8);

void func_001ADB08(void) {}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ADB10);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ADB40);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ADCA0);

// MsBattleFreeData?
void func_001ADD68(s32 slot) {
    void* buf = D_00316F70.unkB4[slot].unk4;

    if (buf != NULL) {
        Mem_Free(buf, 5);
        D_00316F70.unkB4[slot].unk4 = NULL;
    }
}

// MsBtlFreeScriptMem?
void func_001ADDB0(void) {
    if (D_00316F70.unk15C8 != NULL) {
        Mem_Free(D_00316F70.unk15C8, 5);
        D_00316F70.unk15C8 = NULL;
    }
}

void MsBattleDraw(void) {
    if (FFXIsDebug()) {
        func_2038578();
    }
}

void MsBattleCursorCalc(void) {
    if (MsBattleGetStatus()) {
        func_001D8038();
        func_001D83D0();
    }
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001ADE50);

// MsGetBtlFileSize?
s32 func_001AE348(s32 arg0, s32 fid) {
    if (arg0) {
        return MsGetFileSize(14, 11, fid);
    }

    GetCD()->group_set(14);
    return GetCD()->file_size_get(fid);
}

s8 MsBattleGetStatus(void) { return D_00316F70.unk10; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE3C0);

// MsGetEncountEffect?
s32 func_001AE3D0(s32 type, s32* outId) {
    s32 effect = -1;
    s32 id = 0;
    s32 water = func_0014AD68();

    switch (type) {
    case -1:
        break;
    case 1:
    case 2:
    case 3:
        if (!water) {
            effect = 1;
            id = 0x65;
        } else {
            effect = 3;
            id = 0x3F;
        }
        break;
    case 0:
    default:
        if (!water) {
            effect = 0;
            id = 0x31;
        } else {
            effect = 2;
            id = 0x31;
        }
        break;
    }

    if (outId != NULL) {
        *outId = id;
    }
    return effect;
}

s32 MsBattleGetEncountEffectStatus(void) {
    switch (D_00316F70.unk105) {
    case 1:
    case 2:
    case 3:
        if (D_00316F70.unk10 == 0x15 || D_00316F70.unk10 == 0x16 || D_00316F70.unk10 == 1) {
            return 1;
        }
        break;
    case 0:
    default:
        if (D_00316F70.unk20FC) {
            return 1;
        }
    }

    return 0;
}

s8 MsBattleGetMapCircleOn(void) { return D_00316F70.unk4B; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE4F8);

void MsWalkAbilityProcess(f32 dist) {
    s32 i;

    D_00316F70.walkDist += dist;
    if (D_00316F70.walkStep < D_00316F70.walkDist) {
        D_00316F70.walkDist = 0.0F;

        for (i = 0; i < SAVE_PLAYER_COUNT; i++) {
            if (func_001BDC98(i)) {
                SavePlayer* player = func_001BE710(i);

                if (player->unk4C >> 15) {
                    func_001BF338(i, 1);
                }

                if (player->unk4E & 1) {
                    func_001BF388(i, 1);
                }
            }
        }
    }
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE858);

s8 func_001AE8E8(void) {
    s8 value = D_00316F70.unk12;

    if (D_00316F70.unk25 == 0) {
        D_00316F70.unk12 = 0;
    }

    return value;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE908);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE950);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AE988);

s32 MsBattleCheck(void) {
    if (MsBattleGetStatus() || D_00316F70.unk12) {
        return 1;
    }
    return 0;
}

s32 MsBattleChrStart(void) { return func_001B4058() != 0; }

s32 MsBattleGetNum(void) {
    if (MsBattleGetStatus()) {
        return D_00316F70.unkF8[D_00316F70.unk1986].unk0 << 16 | D_00316F70.unk12C[0];
    }
    return 0;
}

void func_001AEAD0(s32 arg0) { D_00316F70.unk27 = arg0 & 1; }

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AEAE0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AED38);

s32 MsBattleGetChrDisposeFlag(void) { return 1; }

void MsGetMapCenter(sceVu0FVECTOR arg0) {
    if (D_00316F70.unk212D == 0) {
        func_00174560(arg0);
    } else {
        MsVu0CopyVector(arg0, D_00316F70.unk0);
    }
}

s8 MsBattleCursorType(void) { return D_00316F70.unk20FD; }

void* MsBattleGetFontAddress(void) {
    if (D_00316F70.unk10) {
        return D_00316F70.unkB4[1].unk18;
    }
    return 0;
}

u8 MsGetEncountType(void) { return D_00316F70.unk104; }

s32 MsGetBattleScene(void) {
    s32 result = 0;

    if (D_00316F70.unk10 && D_00316F70.unk120 != NULL) {
        result = (D_00316F70.unk120->unk0 << 0x10) + D_00316F70.unk12C[0];
    }
    return result;
}

// Larger of the file sizes in both groups, so one buffer fits either; altGroup stays selected while en-voice flag set?
s32 MsGetFileSize(s32 group, s32 altGroup, s32 fid) {
    s32 size;
    s32 altSize = 0;

    GetCD()->group_set(group);
    size = GetCD()->file_size_get(fid);

    if (func_001BD1A0()) {
        GetCD()->group_set(altGroup);
        altSize = GetCD()->file_size_get(fid);

        if (func_001BD228() == 0) {
            GetCD()->group_set(group);
        }
    }
    return altSize < size ? size : altSize;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AF310);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AF370);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AF4E8);

// MsBtlReadMenuText?
s32 func_001AF7E8(s32 arg0) {
    s32 result = 0;
    s8 value = D_00316F60[arg0];

    if (value >= 0) {
        result = -1;
        func_001DBAA8(value, 1);
    }
    return result;
}

void MsBtlSystemDataSet(void) {
    D_00316F70.unkB4[0] = D_00316F70.unkB4[1];

    D_00316F70.unk10 = 0;
    D_00316F70.unkB4[1].unk4 = NULL;
}
