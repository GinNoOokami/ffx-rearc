#include <stdio.h>

#include "common.h"
#include "common/2D93C0.h"
#include "common/2D9430.h"
#include "devkit.h"
#include "game/atel.h"
#include "game/battle.h"
#include "game/game.h"
#include "lib/libmscd.h"
#include "lib/read_debug.h"
#include "mem.h"
#include "extern.h"

extern char D_00316F50[]; // "btlenv.txt"
extern s8 D_00316F60[];   // menu text IDs the battle loader reads, -1 ends?
extern char btl_file_name_country[];
extern char btl_config_file[];
extern s32 btl_screen_set;
extern s32 D_0065FA40;
extern s32 D_00319150[]; // Switch save_ram? (+0x3D14 = battle count, MsGetSaveBattleCount)
extern s32 D_0065FA44;   // isEnglishConfig the battle data was last read for
extern u32 D_0065FA68;   // MsBattleReadDataNB state
extern s32 D_0065FA6C;   // MsBattleReadDataNB index within the current state

#define ENCOUNT_ROLL_DIST 10.0   // distance walked per encounter roll
#define ENCOUNT_CHANCE_SCALE 256 // roll chances are out of 256

s8 MsBattleGetStatus(void);
void func_001ADE50(s32, s32, s32, s32); // Switch MsBattleExe?
s32 func_001AE348(s32 arg0, s32 fid);
void MsBattleFree(void);
void func_001ADD68(s32 slot);
void func_001ADDB0(void);
void func_001AED38(void); // Switch MsBtlBridgeBtl2Event?
s32 MsBattleReadDataNB(s32);
s32 func_001AF4E8(s32);
void MsBtlSystemDataSet(void);
s32 func_00117E28(s32); // Switch Sg_FadeInW?

const char* MsGetBattleVersion(void) { return "Dec  5 2001  22:40:52"; }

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

void MsDebugInfoRead(void) {
    s32 err;

    btl_screen_set = FFXGetVideoMode();
    if (FFXIsDebug()) {
        sprintf(btl_config_file, "host0:%s", D_00316F50);
        D_0065FA40 = func_204CB90(btl_config_file, &err);
        if (err != 0) {
            sprintf(btl_config_file, "host0:/home/%s/%s", func_0011A470(), D_00316F50);
            D_0065FA40 = func_204CB90(btl_config_file, &err);
        }
        MsSetCountryName(btl_file_name_country);
    }
}

void MsEnvInit(void) {
    char buf[128];

    if (FFXIsDebug()) {
        MsSetCountryName(btl_file_name_country);
        if (D_00316F70.unk26 == 1) {
            sprintf(buf, "host0:/ffx/proj/battle/%s/cddata/cdrom_cd.fnd", btl_file_name_country);
            HostPcFileTblSet(buf, 13);
        } else if (D_00316F70.unk26 == 2) {
            sprintf(buf, "host0:/ffx/proj/battle/%s/cddata/cdrom_lc.fnd", btl_file_name_country);
            HostPcFileTblSet(buf, 13);
        }
    }
}

// orphaned string literal belonging to func_001AD180: "btl_chr"
// Could have been something like: int on = 0; if (on) Mem_Alloc(1, 2, "btl_chr");
INCLUDE_RODATA("asm/jp_intl/nonmatchings/game/battle/1ACEA8", D_0056DCA8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACEA8", func_001AD180);

void func_001AD880(void) { func_001CEC20(); }

void func_001AD888(s32 arg0) {
    if (arg0) {
        D_00316F70.encountType = 0;
        D_00316F70.unk105 = 0;
    }

    D_00316F70.encountRollDist = 0.0F;
    D_00316F70.encountDist = 0.0F;
    D_00316F70.unk110 = 1.0F;
    D_00316F70.unk114 = 1.0F;
}

s8 func_001AD8C0(void) { return D_00316F70.unk20FE; }

// MsInitEncountWeights?
void func_001AD8D0(s32 fieldId, s32 keepWeights) {
    BtlListEncountData* encounter;
    BtlListGroup* group;
    BtlListEntry* entry;
    s32 fieldIndex;
    s32 groupIndex;
    s32 sum;
    s32 i;

    fieldIndex = MsBtlListFieldNum(fieldId);
    if (fieldIndex >= 0) {
        encounter = MsBtlListEncount(fieldIndex);
        for (groupIndex = 0; groupIndex < encounter->groupCount; groupIndex++) {
            group = MsBtlListGroup(fieldIndex, groupIndex);
            entry = group->entries;

            for (i = 0, sum = 0; i < group->entryCount; i++) {
                if (!keepWeights) {
                    u8 baseWeight = entry->weight & 0xF;
                    entry->weight = baseWeight | (baseWeight << 4);
                }

                sum += entry->weight >> 4;
                entry++;
            }
            group->weightSum = sum;
        }
    }
}

// MsFindBattleEncount?
BtlListEntry* func_001AD9C0(s32 battleId, s32* outFieldIndex, s32* outGroupIndex, s32* outEntryIndex) {
    BtlListEncountData* encounter;
    BtlListGroup* group;
    BtlListEntry* entry;
    s32 fieldIndex;
    s32 groupIndex;
    u16 entryId = battleId;
    u16 fieldId = battleId >> 16;
    s32 i;

    fieldIndex = MsBtlListFieldNum(fieldId);
    if (fieldIndex >= 0) {
        encounter = MsBtlListEncount(fieldIndex);
        for (groupIndex = 0; groupIndex < encounter->groupCount; groupIndex++) {
            group = MsBtlListGroup(fieldIndex, groupIndex);
            entry = group->entries;

            for (i = 0; i < group->entryCount; i++) {
                if (entryId == entry->id) {
                    if (outFieldIndex != NULL) {
                        *outFieldIndex = fieldIndex;
                    }
                    if (outGroupIndex != NULL) {
                        *outGroupIndex = groupIndex;
                    }
                    if (outEntryIndex != NULL) {
                        *outEntryIndex = i;
                    }
                    return entry;
                }
                entry++;
            }
        }
    }
    return NULL;
}

void MsBattleInitAtEvent(s32 fieldId) {
    D_00316F70.walkStep = 3.0F;
    D_00316F70.walkDist = 0.0F;

    func_001CE498();
    func_001AD888(1);
    func_001AD8D0(fieldId, 0);
}

void MsBattleDisposeAtEvent(void) {}

void MsBattleChangeField(s32 fieldId) {
    func_001AD888(0);
    func_001AD8D0(fieldId, 0);
}

void MsBattleAllFree(void) {
    MsBattleFree();
    func_001ADD68(0);
    func_001DBB80(0);
    func_001DBB80(1);
    func_001DBB80(3);
    func_001DBB80(4);
    func_001DBB80(5);
    func_001DBB80(6);
    func_001DBB80(8);
    func_001DBB80(0xA);
    func_001DBB80(0xB);
    func_001DBB80(0xC);
    func_001DBB80(7);
    func_001DBB80(0xE);
    func_001DBB80(9);
    func_001DBB80(0xF);
    func_001DBB80(0x10);
    func_001DD3E8();
    func_001DD9A8();
    MsMemCheckFree();

    Mem_Free(D_00316F70.listData, 5);
    Mem_Free(D_00316F70.commandData, 5);
    Mem_Free(D_00316F70.monMagic1Data, 5);
    Mem_Free(D_00316F70.monMagic2Data, 5);
    Mem_Free(D_00316F70.aAbilityData, 5);
    Mem_Free(D_00316F70.summonStatsData, 5);
    Mem_Free(D_00316F70.plyRomData, 5);
    Mem_Free(D_00316F70.unk6C, 5);
    Mem_Free(D_00316F70.itemData, 5);
    Mem_Free(D_00316F70.magicListData, 5);
    Mem_Free(D_00316F70.stNumberData, 5);
    Mem_Free(D_00316F70.unk84, 5);
    Mem_Free(D_00316F70.kaizouData, 5);
    Mem_Free(D_00316F70.summonGrowData, 5);
}

void MsBattleFree(void) {
    if (D_00316F70.unk10) {
        func_001BF180();
        func_00121C18(0);
        func_001ADDB0();
        func_001D7FB8();
        MsBtlFreeItemMem();
        func_001D9F90();
        func_001DF620();
        func_001B0A68();
        func_001CED10();
        func_001CB760();
        func_00214AC8();
        func_001AED38();
        func_001ADD68(1);
        MsBtlChrFreeAll();
        func_001B14F8();
        func_001CCB08();
        MsBtlChrFreeMem();

        D_00316F70.unk1752 = 0;
        D_00316F70.unk10 = 0;
        D_00316F70.unk2078 = 0;
    }
}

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

s8 MsBattleGetDraw(void) { return D_00316F70.draw; }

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
        if (D_00316F70.draw) {
            return 1;
        }
    }

    return 0;
}

s8 MsBattleGetMapCircleOn(void) { return D_00316F70.unk4B; }

s32 MsBattleEncountExe(f32 dist, s32 fieldId, s32 groupIndex) {
    BtlListEncountData* encounter;
    BtlListGroup* group;
    s32 fieldIndex;
    s32 count;
    s32 i;

    fieldIndex = MsBtlListFieldNum(fieldId);
    if (D_00316F70.unk12 == 2) {
        return 0;
    }

    if (fieldIndex < 0) {
        return 0;
    }

    if (dist == 0.0) {
        return 0;
    }

    if (!D_00316F70.encountEnabled) {
        return 0;
    }

    encounter = MsBtlListEncount(fieldIndex);
    if (groupIndex < 0 || groupIndex >= encounter->groupCount) {
        return 0;
    }

    group = MsBtlListGroup(fieldIndex, groupIndex);
    if (!group->rate) {
        return 0;
    }

    if (!group->weightSum) {
        return 0;
    }

    D_00316F70.encountRollDist += dist;
    D_00316F70.encountDist += dist;
    D_00316F70.encountRate = group->rate;

    count = D_00316F70.encountDist / ENCOUNT_ROLL_DIST;
    while (D_00316F70.encountRollDist > ENCOUNT_ROLL_DIST) {
        u8 rate = group->rate;
        if ((rate >> 1) < count) {
            count -= rate >> 1;
            count = count * ENCOUNT_CHANCE_SCALE / (rate << 2); // now the chance out of 256
            D_00316F70.unk110 *= (f32)(ENCOUNT_CHANCE_SCALE - count);
            D_00316F70.unk114 *= ENCOUNT_CHANCE_SCALE;

            if ((brnd(0) & (ENCOUNT_CHANCE_SCALE - 1)) < count) {
                s32 roll = brnd(1) % group->weightSum;
                s32 sum = 0;
                BtlListEntry* entry = group->entries;

                for (i = 0; i < group->entryCount; i++) {
                    sum += entry->weight >> 4;
                    if (roll < sum) {
                        if (D_00316F70.unk27) {
                            func_00117E28(3);
                            D_00319150[0x3D14 / 4]++;
                        } else {
                            D_00316F70.unk12 = 1;
                        }

                        D_00316F70.fieldIndex = fieldIndex;
                        D_00316F70.groupIndex = groupIndex;
                        D_00316F70.entryIndex = i;
                        func_001AD888(1);
                        return -1;
                    }

                    entry++;
                }
            }
        }

        D_00316F70.encountRollDist -= ENCOUNT_ROLL_DIST;
    }

    return 0;
}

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

// MsSetEventBattle?
s32 func_001AE858(s32 battleId, s32 encountType, s32 effectType) {
    s32 fieldIndex;
    s32 groupIndex;
    s32 entryIndex;

    if (!MsBattleGetStatus() && func_001AD9C0(battleId, &fieldIndex, &groupIndex, &entryIndex) != NULL) {
        D_00316F70.unk12 = 2;
        D_00316F70.fieldIndex = fieldIndex;
        D_00316F70.groupIndex = groupIndex;
        D_00316F70.entryIndex = entryIndex;
        D_00316F70.encountType = encountType;
        D_00316F70.unk105 = effectType;
    }
    return -1;
}

s8 MsBattleExeClear(void) {
    s8 value = D_00316F70.unk12;

    if (D_00316F70.unk25 == 0) {
        D_00316F70.unk12 = 0;
    }

    return value;
}

void MsInitBattleEncount(s32 battleId) {
    if (func_001AD9C0(battleId, NULL, NULL, NULL) != NULL) {
        func_001AD8D0(battleId >> 16, 0);
    }
}

u8 MsGetBattleEncount(s32 battleId) {
    BtlListEntry* entry = func_001AD9C0(battleId, NULL, NULL, NULL);
    if (entry != NULL) {
        return entry->weight >> 4;
    }
    return 0;
}

u8 MsSetBattleEncount(s32 battleId, s32 newWeight) {
    BtlListEntry* entry = func_001AD9C0(battleId, NULL, NULL, NULL);
    u8 oldWeight = 0;

    if (entry != NULL) {
        oldWeight = entry->weight >> 4;

        if (newWeight < 0) {
            newWeight = 0;
        } else if (newWeight >= 16) {
            newWeight = 0xF;
        }

        entry->weight = (entry->weight & 0xF) + (newWeight << 4);
        func_001AD8D0(battleId >> 16, 1);
    }
    return oldWeight;
}

s32 MsBattleCheck(void) {
    if (MsBattleGetStatus() || D_00316F70.unk12) {
        return 1;
    }
    return 0;
}

s32 MsBattleChrStart(void) { return MsGetChrTop() != NULL; }

s32 MsBattleGetNum(void) {
    if (MsBattleGetStatus()) {
        return D_00316F70.listField[D_00316F70.fieldIndex].id << 16 | D_00316F70.unk12C[0];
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

s8 MsBattleCursorType(void) { return D_00316F70.cursorType; }

void* MsBattleGetFontAddress(void) {
    if (D_00316F70.unk10) {
        return D_00316F70.unkB4[1].unk18;
    }
    return 0;
}

u8 MsGetEncountType(void) { return D_00316F70.encountType; }

s32 MsGetBattleScene(void) {
    s32 result = 0;

    if (D_00316F70.unk10 && D_00316F70.unk120 != NULL) {
        result = (D_00316F70.unk120->id << 0x10) + D_00316F70.unk12C[0];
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

s32 MsBattleReadData(void) {
    s32 counter = 0;
    s32 result = 0;

    while (MsBattleReadDataNB(counter) != 0) {
        result = -1;
        GetCD()->read_q_sync(0);
        counter++;
    }

    return result;
}

s32 MsBattleReadDataNB(s32 counter) {
    s32 isEnglishConfig;
    s32 result = 0;

    if (func_001BD1A0()) {
        isEnglishConfig = func_001BD228();
        if (isEnglishConfig != D_0065FA44) {
            result = -1;
            if (counter == 0) {
                D_0065FA68 = 0;
                D_0065FA6C = 0;
            }

            switch (D_0065FA68) {
            case 0:
                func_001ADE50(-1, 0, 0, 1);
                D_0065FA68 = 1;
                break;
            case 1:
                func_001AFFD8();
                MsBtlSystemDataSet();
                D_0065FA68 = 2;
                break;
            case 2:
                if (func_001AF4E8(D_0065FA6C)) {
                    D_0065FA6C++;
                } else {
                    D_0065FA6C = 0;
                    D_0065FA68 = 3;
                }
                break;
            case 3:
                if (func_001AF7E8(D_0065FA6C)) {
                    D_0065FA6C++;
                } else {
                    D_0065FA6C = 0;
                    D_0065FA68 = 4;
                }
                break;
            case 4:
                func_001DD698();
                D_0065FA68 = 5;
                break;
            case 5:
                func_001DD910();
                D_0065FA68 = 6;
                break;
            case 6:
                func_002659E8();
                D_0065FA68 = 7;
                break;
            default:
                D_0065FA44 = isEnglishConfig;
                result = 0;
                break;
            }
        }
    }
    return result;
}

// MsBtlReadTable?
s32 func_001AF4E8(s32 tableIndex) {
    s32 size;
    void* buf;
    s32 result = -1;

    switch (tableIndex) {
    case 0:
        D_00316F70.commandSize = MsGetFileSize(13, 7, 2);
        if (D_00316F70.commandData == NULL) {
            Mem_SetAlignment(0x40);
            buf = Mem_Alloc(D_00316F70.commandSize, 5, "command", -1);
            D_00316F70.commandData = buf;
            MsMemCheckRegist(buf, D_00316F70.commandSize);
        }
        GetCD()->read_q_file_add(2, D_00316F70.commandData, NULL, NULL);
        break;
    case 1:
        D_00316F70.plyRomSize = MsGetFileSize(13, 7, 8);
        if (D_00316F70.plyRomData == NULL) {
            Mem_SetAlignment(0x40);
            buf = Mem_Alloc(D_00316F70.plyRomSize, 5, "ply_rom", -1);
            D_00316F70.plyRomData = buf;
            MsMemCheckRegist(buf, D_00316F70.plyRomSize);
        }
        GetCD()->read_q_file_add(8, D_00316F70.plyRomData, NULL, NULL);
        break;
    case 2:
        D_00316F70.aAbilitySize = MsGetFileSize(13, 7, 9);
        if (D_00316F70.aAbilityData == NULL) {
            Mem_SetAlignment(0x40);
            buf = Mem_Alloc(D_00316F70.aAbilitySize, 5, "a_ability", -1);
            D_00316F70.aAbilityData = buf;
            MsMemCheckRegist(buf, D_00316F70.aAbilitySize);
        }
        GetCD()->read_q_file_add(9, D_00316F70.aAbilityData, NULL, NULL);
        break;
    case 3:
        D_00316F70.itemSize = MsGetFileSize(13, 7, 13);
        if (D_00316F70.itemData == NULL) {
            Mem_SetAlignment(0x40);
            buf = Mem_Alloc(D_00316F70.itemSize, 5, "item", -1);
            D_00316F70.itemData = buf;
            MsMemCheckRegist(buf, D_00316F70.itemSize);
        }
        GetCD()->read_q_file_add(13, D_00316F70.itemData, NULL, NULL);
        break;
    case 4:
        size = MsGetFileSize(13, 7, 19);
        if (D_00316F70.monMagic1Data == NULL) {
            Mem_SetAlignment(0x40);
            buf = Mem_Alloc(size, 5, "monmagic1", -1);
            D_00316F70.monMagic1Data = buf;
            MsMemCheckRegist(buf, size);
        }
        GetCD()->read_q_file_add(19, D_00316F70.monMagic1Data, NULL, NULL);
        break;
    case 5:
        size = MsGetFileSize(13, 7, 20);
        if (D_00316F70.monMagic2Data == NULL) {
            Mem_SetAlignment(0x40);
            buf = Mem_Alloc(size, 5, "monmagic2", -1);
            D_00316F70.monMagic2Data = buf;
            MsMemCheckRegist(buf, size);
        }
        GetCD()->read_q_file_add(20, D_00316F70.monMagic2Data, NULL, NULL);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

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
