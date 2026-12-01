#include "common.h"
#include "common/2D9430.h"
#include "game/atel.h"
#include "game/battle.h"
#include "game/game.h"
#include "mem.h"

extern s32 D_003190F8[];                       // character number by party index? (MsGetChrID)
extern u8* D_006620E0;                         // item_get_mem buffer (MsBtlGetItemMem)
extern SaveWeapon D_0031D5EC[SAVE_WEAPON_NUM]; // Switch save_ram + 0x449C (save weapons)

void* MsGetExcelData(s32 index, BattleDataTable* table, u8** outText) {
    u8* base = (u8*)table;
    BattleDataEntry* entries = table->entries;
    BattleDataEntry* entry = entries;
    s32 i;

    for (i = 0; i < table->entryCount; i++, entry++) {
        s32 first = entry->first;
        if (index >= first && index <= entry->last) {
            if (outText) {
                *outText = base + entry->dataOffset + entry->extra;
            }
            return base + entry->dataOffset + (index - first) * entry->stride;
        }
    }

    if (outText) {
        *outText = base + entries->dataOffset + entries->extra;
    }

    return base + entries->dataOffset;
}

s32 MsGetExcelDataNum(BattleDataTable* table, s32 index) {
    BattleDataEntry* entries = table->entries;
    BattleDataEntry* entry = &entries[index];

    return (entry->last - entry->first) + 1;
}

void MsBtlInitItemMem(void) {
    D_006620E0 = NULL;
    btl_ply_win = NULL;
}

void MsBtlGetItemMem(void) {
    D_006620E0 = Mem_Alloc(0x21E8, 5, "item_get_mem", -1);
    if (D_006620E0 != NULL) {
        func_001CCA48(D_006620E0, 0x21E8);
    }

    btl_ply_win = Mem_Alloc(31 * sizeof(UnkPlyWin), 5, "ply_win_mem", -1);
    if (btl_ply_win != NULL) {
        func_001CCA78(btl_ply_win, 31 * sizeof(UnkPlyWin), 0xFF);
    }
}

void MsBtlFreeItemMem(void) {
    if (D_006620E0 != NULL) {
        Mem_Free(D_006620E0, 5);
        D_006620E0 = NULL;
    }

    if (btl_ply_win != NULL) {
        Mem_Free(btl_ply_win, 5);
        btl_ply_win = NULL;
    }
}

s32 MsGetChrID(BtlChr* mon) {
    s32 chrId = 0;
    s32 modelId = 0;
    s32 result = 0;
    s32 id = mon->unkE;
    s32 index = id & 0xFFF;
    s32 type = id >> 12;

    switch (type) {
    case 0:
        chrId = D_003190F8[index];
        if (index == 6 && func_0014AB90()) {
            modelId = 0x29;
            mon->unk1D = 0;
        } else {
            modelId = chrId;
        }
        result = index;
        break;
    case 1:
        chrId = index + 0x1000;
        result = index;
        modelId = chrId;
        break;
    }

    mon->unk4 = modelId;
    mon->unk8 = chrId;
    return result;
}

s32 MsCheckRange(s32 value, s32 min, s32 max) {
    if (value < min) {
        value = min;
    }
    if (value > max) {
        value = max;
    }

    return value;
}

void MsCheckStatus(void) {
    BtlChr* chr;
    s32 i;

    for (i = 0; i < 31; i++) {
        chr = MsGetChr(i);
        if (chr->unk10 != 0) {
            chr->params.hp = MsCheckRange(chr->params.hp, 0, chr->params.maxHp);
            chr->params.mp = MsCheckRange(chr->params.mp, 0, chr->params.maxMp);
        }
    }
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001B8C30);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001B9260);

s32 MsGetRamChrCommand(s32 chrIndex, s32 command) {
    BtlChr* chr = MsGetChr(chrIndex);
    s32 flags = 0;
    s32 bit;
    s32 i;

    command &= 0xFFF;
    bit = 1 << (command & 0xF);
    i = command / 16;

    if (chr->params.unk124[i] & bit) {
        flags = 1;
    }
    if (chr->params.unk150[i] & bit) {
        flags |= 2;
    }
    return flags;
}

void MsSetRamChrCommand(s32 chrIndex, s32 command, s32 enable) {
    BtlChr* chr = MsGetChr(chrIndex);
    s32 bit;
    s32 i;

    command &= 0xFFF;
    bit = 1 << (command & 0xF);
    i = command / 16;

    if (enable) {
        chr->params.unk124[i] |= bit;
    } else {
        chr->params.unk124[i] &= ~bit;
    }
}

void MsSetRamChrCommandUse(s32 chrIndex, s32 command, s32 enable) {
    BtlChr* chr = MsGetChr(chrIndex);
    s32 bit;
    s32 i;

    command &= 0xFFF;
    bit = 1 << (command & 0xF);
    i = command / 16;

    if (enable) {
        chr->params.unk150[i] |= bit;
    } else {
        chr->params.unk150[i] &= ~bit;
    }
}

// MsGetChrCommandDisable?
s32 func_001B9440(s32 chrIndex) {
    s32 result = 0;
    BtlChr* chr = MsGetChr(chrIndex);

    if (chr->params.hp <= 0 || chr->unkA94 == 0 || chr->unkA8D != 0 || chr->params.unk198 != 0) {
        result = 1;
    }
    return result;
}

s32 MsGetCommandUse(s32 chrIndex, s32 command) {
    BtlChr* chr;
    s32 result = 0;
    s32 index;
    s32 type;
    s32 bit;
    s32 i;
    s32 j;

    type = command >> 0xC;
    index = command & 0xFFF;

    switch (type) {
    case 3:
        chr = MsGetChr(chrIndex);
        bit = 1 << (index & 0xF);
        i = index / 16;
        if (chr->params.unk150[i] & bit) {
            result = 1;
        }

        if (command == 0x30FF) {
            for (j = BTL_CHR_MAGUS_START; j < BTL_CHR_MAGUS_START + BTL_CHR_MAGUS_NUM; j++) {
                if (func_001B9440(j)) {
                    result = 1;
                    break;
                }
            }
        }
        break;

    case 0:
        result = func_001B9440(index) != 0;
        break;

    case 2:
        if (command == D_00316F70.unk2078) {
            result = func_001BFCF8(command) < 1;
        }
        break;
    }
    return result;
}

void MsSetCommandUse(s32 chrIndex, s32 command, s32 enable) {
    BtlChr* chr;
    s32 index;
    s32 type;
    s32 i;
    s32 bit;

    type = command >> 12;
    index = command & 0xFFF;

    switch (type) {
    case 0:
        chr = MsGetChr(index);
        chr->unkA94 = enable;
        break;

    case 3:
        chr = MsGetChr(chrIndex);
        bit = 1 << (command & 0xF);
        i = index / 16;
        if (enable) {
            chr->params.unk150[i] |= bit;
        } else {
            chr->params.unk150[i] &= ~bit;
        }
        break;
    }
}

s32 MsGetRamChrAbility(s16* abilityBits, s32 command) {
    s32 bit;
    s32 i;

    command &= 0xFFF;
    bit = 1 << (command & 0xF);
    i = command / 16;

    return (abilityBits[i] & bit) ? -1 : 0;
}

void MsClearStatus(s32 chrIndex, s32 flags) {
    BtlChr* chr;
    BtlChrParams* params;
    s32 i;

    chr = MsGetChr(chrIndex);
    params = &chr->params;
    params->status.flags = 0;

    for (i = 0; i < 13; i++) {
        params->status.unk2[i] = 0;
    }
    params->status.unk10 = 0;

    for (i = 0; i < 6; i++) {
        params->unk11E[i] = 0;
    }

    func_001C7400(chrIndex, chr, 0);

    // Bit 0 of status.flags ends up as flags & 1 rather than cleared
    chr->params.status.flags = (chr->params.status.flags & ~1) | (flags & 1);
}

void MsClearDamageBuffer(BtlChr* chr) {
    s32 i;

    for (i = 0; i < BTL_DAMAGE_BUFFER_NUM; i++) {
        chr->damageBuffer[i].unk2 = 0xFF;
    }
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001B97A8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001B9F18);

static inline s16* GetWeaponList(UnkPlyWin* win, s32 chrIndex, s32 slot) {
    return slot == 0 ? win[chrIndex].unk158 : win[chrIndex].unk2E8;
}

void MsSetRamChrWeaponList(s32 chrIndex) {
    UnkPlyWin* win = btl_ply_win; // quirk: unusual local copy, unexplained but needed for match
    s32 slot;
    s32 index;

    for (slot = 0; slot < WEAPON_SLOT_NUM; slot++) {
        s16* list = GetWeaponList(win, chrIndex, slot);

        for (index = 0; index < SAVE_WEAPON_NUM; index++) {
            SaveWeapon* weapon = &D_0031D5EC[index];
            if (weapon->unk2 && weapon->unk5 == slot && weapon->unk4 == chrIndex && !((weapon->unk3 >> 1) & 1)) {
                *list++ = index + WEAPON_ID_BASE;
            }
        }
    }
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001BA698);

// MsSetCTBlist? (inlined in Switch MsGetCTBlist)
void func_001BAC70(s32 slot, s32 chrId, s32* ctbByChr) {
    D_00316F70.ctbList[slot].chrId = chrId;
    D_00316F70.ctbList[slot].ctb = ctbByChr[chrId];
}

// MsAddNextCTB? (inlined twice in Switch MsGetCTBlist)
void func_001BACA0(s32 index, s32 cost, s32* ctbByChr, u8* hasteTurns, u8* slowTurns) {
    ctbByChr[index] += func_001C0908(MsGetChr(index), cost, hasteTurns[index], slowTurns[index]);

    if (hasteTurns[index] != 0 && hasteTurns[index] < 0xFE) {
        hasteTurns[index]--;
    }
    if (slowTurns[index] != 0 && slowTurns[index] < 0xFE) {
        slowTurns[index]--;
    }
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001BAD50);

// MsCheckRamChrNameConvert?
s32 func_001BB008(BtlChr* chr) {
    if (FFXGetLang() == GAME_REGION_JP && !func_001BD228() && chr->unkA95) {
        return -1;
    }
    return 0;
}

u8* MsGetRamChrName(s32 index) {
    BtlChr* chr = MsGetChr(index);

    if (func_001BB008(chr)) {
        func_0014D6F8(chr->params.name, chr->params.nameConverted);
        return chr->params.nameConverted;
    }

    return chr->params.name;
}

s32 MsGetRamChrNameSize(void) { return BTL_CHR_NAME_SIZE; }

s32 MsGetRamChrHP(s32 index) {
    BtlChr* chr = MsGetChr(index);
    return chr->params.hp;
}

s32 MsGetRamChrMP(s32 index) {
    BtlChr* chr = MsGetChr(index);
    return chr->params.mp;
}

u8 MsGetRamChrStr(s32 index) {
    BtlChr* chr = MsGetChr(index);
    return chr->params.strength;
}

u8 MsGetRamChrMag(s32 index) {
    BtlChr* chr = MsGetChr(index);
    return chr->params.magic;
}

s32 MsGetRamChrHPmax(s32 index) {
    BtlChr* chr = MsGetChr(index);
    return chr->params.maxHp;
}

s32 MsGetRamChrMPmax(s32 index) {
    BtlChr* chr = MsGetChr(index);
    return chr->params.maxMp;
}

u8 MsGetRamChrCTBbasic(s32 index) {
    BtlChr* chr = MsGetChr(index);
    return chr->params.ctbBasic;
}

s32 MsGetRamChrMan(s32 index) {
    BtlChr* chr = MsGetChr(index);
    return (chr->params.typeFlags & BTL_CHR_TYPE_MAN) != 0;
}

s32 MsGetRamChrFemale(s32 index) {
    BtlChr* chr = MsGetChr(index);
    return (chr->params.typeFlags & BTL_CHR_TYPE_FEMALE) != 0;
}

s32 MsGetRamChrSummon(s32 index) {
    BtlChr* chr = MsGetChr(index);
    return (chr->params.typeFlags & BTL_CHR_TYPE_SUMMON) != 0;
}

s32 MsGetRamChrMegas(s32 index) {
    BtlChr* chr = MsGetChr(index);
    return (chr->params.typeFlags & BTL_CHR_TYPE_MEGAS) != 0;
}

s32 MsGetRamChrMonster(s32 index) {
    index &= 0xFF;
    return index >= BTL_CHR_MON_START && index < BTL_CHR_MON_START + BTL_CHR_MON_NUM;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001BB248);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001BB2B8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001BB430);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001BB6C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001BB7F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001BBAA0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001BBBC0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001BBC88);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001BBCC0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B8920", func_001BBDD0);

void MsResetAutoStatus(BtlChr* chr) {
    s32 i;
    u16 mask;
    u16 value;
    u16 source;
    u16 copyMask = chr->params.unkEC;

    mask = chr->params.unkEA;
    value = chr->params.status.flags;
    source = chr->params.autoStatus.flags;
    for (i = 0; i < 12; i++) {
        if ((mask >> i) & 1) {
            value = (value & ~(1 << i)) | (source & (1 << i));
        }
    }
    chr->params.status.flags = value;

    for (i = 0; i < 13; i++) {
        if ((copyMask >> i) & 1) {
            chr->params.status.unk2[i] = chr->params.autoStatus.unk2[i];
        }
    }

    mask = chr->params.unkEE;
    value = chr->params.status.unk10;
    source = chr->params.autoStatus.unk10;
    for (i = 0; i < 16; i++) {
        if ((mask >> i) & 1) {
            value = (value & ~(1 << i)) | (source & (1 << i));
        }
    }
    chr->params.status.unk10 = value;
}

void MsClearAutoStatus(BtlChr* chr) {
    s32 i;

    chr->params.autoStatus.flags = 0;

    for (i = 0; i < 13; i++) {
        chr->params.autoStatus.unk2[i] = 0;
    }

    chr->params.autoStatus.unk10 = 0;
}

u8 MsGetRamChrIconType(s32 index) {
    BtlChr* chr = MsGetChr(index);
    return chr->params.iconType;
}

u8 MsGetRamChrIconNumber(s32 index) {
    BtlChr* chr = MsGetChr(index);
    return chr->params.iconNumber;
}

s32 MsGetRamChrDisableZan(u8 index) {
    BtlChr* chr = MsGetChr(index);
    return (chr->params.flags & BTL_CHR_FLAG_DISABLE_ZAN) != 0;
}

s32 MsGetStatusThreat(s32 index) {
    s32 result = 0;
    BtlChr* chr = MsGetChr(index);

    if ((chr->params.status.flags >> 0xB) & 1) {
        result = chr->params.threatSource == 0xFF;
    }
    return result;
}

void* MsGetRomPlyCommand(s32 index, u8** outText) {
    return MsGetExcelData(index & 0xFFF, D_00316F70.commandData, outText);
}

void* MsGetRomMonCommand1(s32 index, u8** outText) {
    return MsGetExcelData(index & 0xFFF, D_00316F70.monMagic1Data, outText);
}

void* MsGetRomMonCommand2(s32 index, u8** outText) {
    return MsGetExcelData(index & 0xFFF, D_00316F70.monMagic2Data, outText);
}

void* MsGetRomItem(s32 index, u8** outText) { return MsGetExcelData(index & 0xFFF, D_00316F70.itemData, outText); }

void* MsGetRomAbility(s32 index, u8** outText) {
    return MsGetExcelData(index & 0xFFF, D_00316F70.aAbilityData, outText);
}

u8 MsGetRomCTBcount(s32 agility) {
    u8* data = MsGetExcelData(MsCheckRange(agility, 1, 255) - 1, D_00316F70.ctbBaseData, NULL);
    return *data;
}

void* MsGetRomCTBbase(s32 agility) {
    return MsGetExcelData(MsCheckRange(agility, 1, 255) - 1, D_00316F70.ctbBaseData, NULL);
}

void MsGetRomSummonGrow(s32* outCount) {
    s32 count = MsGetExcelDataNum(D_00316F70.summonGrowData, 0);

    MsGetExcelData(0, D_00316F70.summonGrowData, NULL);
    if (outCount != NULL) {
        *outCount = count;
    }
}

void MsGetRomKaizou(s32* outCount) {
    s32 count = MsGetExcelDataNum(D_00316F70.kaizouData, 0);

    MsGetExcelData(0, D_00316F70.kaizouData, NULL);
    if (outCount != NULL) {
        *outCount = count;
    }
}
