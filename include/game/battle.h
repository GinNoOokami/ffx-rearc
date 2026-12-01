#ifndef GAME_BATTLE_H
#define GAME_BATTLE_H

#include <sdk/libvu0.h>

#include "common.h"

// Battle's inline copy of one quadword; Sony's sceVu0CopyVector does the same through $6
static inline void MsVu0CopyVector(sceVu0FVECTOR dst, sceVu0FVECTOR src) {
    __asm__ volatile("lq $8, 0x0(%1)\n"
                     "sq $8, 0x0(%0)\n"
                     :
                     : "r"(dst), "r"(src)
                     : "$8");
}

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
    /* 0x0 */ s16 id;
    /* 0x2 */ s16 encountDataOffset; // relative to listEncount
    /* 0x4 */ s16 unk4;              // number of the field's first battle file?
    /* 0x6 */ char unk6[8];          // field name?
} BtlListField;                      // size:0xE

typedef struct {
    /* 0x0 */ u8 id;     // low half of a battleId (the field id is the high half)
    /* 0x1 */ u8 weight; // high nibble = current weight, low nibble = base weight
} BtlListEntry;          // size:0x2

typedef struct {
    /* 0x00 */ u8 entryCount;
    /* 0x01 */ u8 unk1[2];
    /* 0x03 */ u8 rate; // 0 = no random battles, otherwise higher = rarer
    /* 0x04 */ u8 weightSum;
    /* 0x05 */ BtlListEntry entries[0];
} BtlListGroup;

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 groupCount;
    /* 0x02 */ BtlListGroup groups[0];
} BtlListEncountData;

// The loaded battle list file; the field table and encounter records follow at the header's offsets
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 fieldOffset;   // from the file start
    /* 0x08 */ s32 encountOffset; // from the file start
} BtlListData;

// One battle data table (command, item, ability... files): id ranges, each with its own records
typedef struct {
    /* 0x00 */ u16 first; // ids first..last
    /* 0x02 */ u16 last;
    /* 0x04 */ u16 stride; // record size
    /* 0x06 */ u16 extra;  // text area, relative to dataOffset
    /* 0x08 */ u32 dataOffset;
} BattleDataEntry; // size:0xC

typedef struct {
    /* 0x00 */ s16 entryCount;
    /* 0x02 */ u8 pad2[6];
    /* 0x08 */ BattleDataEntry entries[0];
} BattleDataTable;

// One battle equipment record (MsGetWeapon); the original calls all equipment "weapon": slot 0 = weapon, 1 = armor
typedef struct {
    /* 0x0 */ u8 unk0[0x50];
} BtlWeapon; // size:0x50

#define BTL_CHR_NAME_SIZE 0x28

#define BTL_CHR_MON_START 20
#define BTL_CHR_MON_NUM 8
#define BTL_CHR_MAGUS_START 15 // Magus Sisters?
#define BTL_CHR_MAGUS_NUM 3

#define BTL_DAMAGE_BUFFER_NUM 2

#define SAVE_WEAPON_NUM 200   // entries in the save weapon table (D_0031D5EC)
#define WEAPON_SLOT_NUM 2     // slot 0 = weapon, 1 = armor (all equipment is "weapon" in the original)
#define WEAPON_ID_BASE 0x5000 // save weapon index + this = id in the ply_win weapon lists

// BtlChr.damageBuffer entry (Switch MsClearDamageBuffer, MsCalcCommand)
typedef struct {
    /* 0x000 */ u8 pad0[2];
    /* 0x002 */ u8 unk2; // 0xFF = free
    /* 0x003 */ u8 pad3[0x2D8 - 0x3];
} BtlDamageBuffer; // size:0x2D8

// BtlChr.status and its auto-status copy
typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u8 unk2[13];
    /* 0x0F */ u8 padF;
    /* 0x10 */ u16 unk10;
} BtlChrStatus; // size:0x12

// chr battle parameters: MsSetRamChr clears it as one block
typedef struct {
    /* 0x000 */ u8 name[BTL_CHR_NAME_SIZE];
    /* 0x028 */ u8 nameConverted[BTL_CHR_NAME_SIZE];
    /* 0x050 */ u8 typeFlags;
    /* 0x051 */ u8 pad051[0x054 - 0x051];
    /* 0x054 */ s32 maxHp;
    /* 0x058 */ s32 maxMp;
    /* 0x05C */ u8 pad05C[0x068 - 0x05C];
    /* 0x068 */ u8 strength;
    /* 0x069 */ u8 pad069[0x06A - 0x069];
    /* 0x06A */ u8 magic;
    /* 0x06B */ u8 pad06B[0x078 - 0x06B];
    /* 0x078 */ u16 flags;
    /* 0x07A */ u8 pad07A[0x082 - 0x07A];
    /* 0x082 */ u8 iconType;
    /* 0x083 */ u8 iconNumber;
    /* 0x084 */ u8 pad084[0x086 - 0x084];
    /* 0x086 */ u8 threatSource; // chr id that threatened this one? 0xFF on the threatener
    /* 0x087 */ u8 pad087[0x090 - 0x087];
    /* 0x090 */ s32 hp;
    /* 0x094 */ s32 mp;
    /* 0x098 */ u8 pad098[0x0C6 - 0x098];
    /* 0x0C6 */ BtlChrStatus status;
    /* 0x0D8 */ BtlChrStatus autoStatus; // copied into status by MsResetAutoStatus
    /* 0x0EA */ u16 unkEA;
    /* 0x0EC */ u16 unkEC;
    /* 0x0EE */ u16 unkEE;
    /* 0x0F0 */ u8 pad0F0[0x11D - 0x0F0];
    /* 0x11D */ u8 ctbBasic; // base turn delay, calculated as: ctb_base[agility] * 3
    /* 0x11E */ u8 unk11E[6];
    /* 0x124 */ u16 unk124[22]; // commands the chr has learned?
    /* 0x150 */ u16 unk150[22]; // commands disabled this battle?
    /* 0x17C */ u8 pad17C[0x198 - 0x17C];
    /* 0x198 */ u8 unk198; // relife time?
    /* 0x199 */ u8 pad199[0x1EC - 0x199];
} BtlChrParams; // size:0x1EC

// one battle chr record (MsGetChr; MsGetMon returns monster entries at D_00662074)
typedef struct {
    /* 0x000 */ void* model;
    /* 0x004 */ s32 unk4; // character number shown? (MsGetChrID: 0x29 for Al Bhed Rikku)
    /* 0x008 */ s32 unk8; // character number? (MsGetChrID)
    /* 0x00C */ u8 padC[0xE - 0xC];
    /* 0x00E */ u16 unkE; // type << 12 | index
    /* 0x010 */ s8 unk10;
    /* 0x011 */ s8 unk11;
    /* 0x012 */ s8 unk12;
    /* 0x013 */ u8 pad13[0x01D - 0x013];
    /* 0x01D */ u8 unk1D;
    /* 0x01E */ u8 pad1E[0x020 - 0x01E];
    /* 0x020 */ s8 unk20;
    /* 0x021 */ s8 unk21;
    /* 0x022 */ s8 unk22;
    /* 0x023 */ u8 pad23[0x038 - 0x023];
    /* 0x038 */ s8 unk38;
    /* 0x039 */ u8 pad39[0x03A - 0x039];
    /* 0x03A */ s8 unk3A; // packet purged? (func_001B4218 sets it after func_00100420)
    /* 0x03B */ u8 pad3B[0x03E - 0x03B];
    /* 0x03E */ u8 unk3E;
    /* 0x03F */ u8 pad3F[0x048 - 0x03F];
    /* 0x048 */ void* unk48;
    /* 0x04C */ u8 pad4C[0x200 - 0x04C];
    /* 0x200 */ BtlChrParams params;
    /* 0x3EC */ u8 pad3EC[0x434 - 0x3EC];
    /* 0x434 */ BtlDamageBuffer damageBuffer[BTL_DAMAGE_BUFFER_NUM];
    /* 0x9E4 */ u8 pad9E4[0xA8D - 0x9E4];
    /* 0xA8D */ s8 unkA8D; // escaped?
    /* 0xA8E */ u8 padA8E[0xA94 - 0xA8E];
    /* 0xA94 */ s8 unkA94; // switch-in command enabled?
    /* 0xA95 */ s8 unkA95; // name in English charset?
    /* 0xA96 */ u8 padA96[0xC50 - 0xA96];
} BtlChr; // size:0xC50

// BtlChr.typeFlags bits
typedef enum {
    BTL_CHR_TYPE_MAN = 0x1,
    BTL_CHR_TYPE_FEMALE = 0x2,
    BTL_CHR_TYPE_SUMMON = 0x4,
    BTL_CHR_TYPE_MEGAS = 0x8,
} BtlChrType;

// BtlChr.flags bits
typedef enum {
    BTL_CHR_FLAG_DISABLE_ZAN = 0x200,
} BtlChrFlag;

// func_001B4218 flags: which parts of a chr/weapon record to free (names from Switch's callees there)
typedef enum {
    BTL_CHR_FREE_MODEL = 0x1,  // Ch_Dispose the model
    BTL_CHR_FREE_DATA = 0x2,   // ChN_DataDispose unk4
    BTL_CHR_FREE_MGRP = 0x4,   // ChN_DisposeSystemMGRP unk8
    BTL_CHR_FREE_PACKET = 0x8, // purge the model's packet
} BtlChrFree;

#define BTL_CTB_LIST_NUM 32

// one turn-order slot (Switch MsGetCTBlist)
typedef struct {
    /* 0x0 */ u8 chrId;
    /* 0x1 */ u8 pad1;
    /* 0x2 */ u16 ctb; // the chr's CTB counter when listed
} BtlCtbEntry;         // size:0x4

// battle state block, read across battle
typedef struct {
    /* 0x0000 */ f32 unk0[4]; // map center?
    /* 0x0010 */ s8 unk10;    // battle status (0 = no battle)?
    /* 0x0011 */ u8 pad11[0x12 - 0x11];
    /* 0x0012 */ s8 unk12; // encounter started?
    /* 0x0013 */ u8 pad13[0x25 - 0x13];
    /* 0x0025 */ s8 unk25;
    /* 0x0026 */ s8 unk26; // file mode? 1 = CD, 2 = local
    /* 0x0027 */ s8 unk27;
    /* 0x0028 */ u8 pad28[0x4B - 0x28];
    /* 0x004B */ s8 unk4B; // map circle on?
    /* 0x004C */ u8 pad4C[0x005C - 0x004C];
    /* 0x005C */ void* commandData;
    /* 0x0060 */ void* monMagic1Data;
    /* 0x0064 */ void* monMagic2Data;
    /* 0x0068 */ void* plyRomData; // player fixed data?
    /* 0x006C */ void* unk6C;
    /* 0x0070 */ void* itemData;
    /* 0x0074 */ void* aAbilityData;    // auto-abilities?
    /* 0x0078 */ void* summonStatsData; // "sum_ass": aeon minimum stats, 10 aeons x 20 tiers of 30 battles
    /* 0x007C */ void* ctbBaseData;     // "ctb_base"
    /* 0x0080 */ void* magicListData;   // effect number -> effect module map
    /* 0x0084 */ void* unk84;
    /* 0x0088 */ void* stNumberData;
    /* 0x008C */ u8 pad8C[0x0090 - 0x008C];
    /* 0x0090 */ void* summonGrowData; // "sum_grow"
    /* 0x0094 */ void* kaizouData;     // "kaizou" (改造, modification): Customize recipes, ability + item cost
    /* 0x0098 */ u16 commandSize;
    /* 0x009A */ u16 plyRomSize;
    /* 0x009C */ u8 pad9C[0x009E - 0x009C];
    /* 0x009E */ u16 itemSize;
    /* 0x00A0 */ u16 aAbilitySize;
    /* 0x00A2 */ u8 padA2[0x00B4 - 0x00A2];
    /* 0x00B4 */ UnkStub2 unkB4[2];
    /* 0x00F4 */ BtlListData* listData;
    /* 0x00F8 */ BtlListField* listField;
    /* 0x00FC */ u8* listEncount;
    /* 0x0100 */ s16 listFieldCount;
    /* 0x0102 */ u8 pad102[0x0104 - 0x0102];
    /* 0x0104 */ s8 encountType;
    /* 0x0105 */ s8 unk105; // encounter effect type?
    /* 0x0106 */ s8 encountRate;
    /* 0x0107 */ u8 encountEnabled;    // random encounters on?
    /* 0x0108 */ f32 encountRollDist;  // distance not yet used up, 10 units per roll
    /* 0x010C */ f32 encountDist;      // distance since the last battle
    /* 0x0110 */ f32 unk110;           // product of (256 - chance) per roll; / unk114 = odds of no battle so far?
    /* 0x0114 */ f32 unk114;           // 256^rolls?
    /* 0x0118 */ f32 walkDist;         // walked since the last HP/MP Stroll tick?
    /* 0x011C */ f32 walkStep;         // distance per tick?
    /* 0x0120 */ BtlListField* unk120; // current field entry?
    /* 0x0124 */ u8 pad124[0x012C - 0x0124];
    /* 0x012C */ u8* unk12C; // encounter number?
    /* 0x0130 */ BtlCtbEntry ctbList[BTL_CTB_LIST_NUM];
    /* 0x01B0 */ u8 pad1B0[0x15C8 - 0x01B0];
    /* 0x15C8 */ void* unk15C8; // buffer a battle script command allocates?
    /* 0x15CC */ u8 pad15CC[0x1752 - 0x15CC];
    /* 0x1752 */ s8 unk1752;
    /* 0x1753 */ u8 pad1753[0x1986 - 0x1753];
    /* 0x1986 */ s16 fieldIndex; // the battle to run (set by event requests and the encounter roll)
    /* 0x1988 */ s8 groupIndex;
    /* 0x1989 */ s8 entryIndex;
    /* 0x198A */ u8 pad198A[0x1C56 - 0x198A];
    /* 0x1C56 */ s16 unk1C56[SAVE_WEAPON_NUM]; // save weapon ids (MsGetSaveWeaponList)
    /* 0x1DE6 */ u8 pad1DE6[0x2078 - 0x1DE6];
    /* 0x2078 */ u16 unk2078;
    /* 0x207A */ u8 pad207A[0x20FC - 0x207A];
    /* 0x20FC */ s8 draw;       // battle scene ready: effect type 0 encounter transitions wait for it
    /* 0x20FD */ s8 cursorType; // target cursor: 0 = Up/Down moves, Left/Right changes side; 2 = swapped; 1/3 reversed?
    /* 0x20FE */ s8 unk20FE;
    /* 0x20FF */ u8 pad20FF[0x212D - 0x20FF];
    /* 0x212D */ s8 unk212D; // map center set?
    /* 0x212E */ u8 pad212E[0x2148 - 0x212E];
} Unk00316F70; // size:0x2148

// One save weapon (Switch MsGetSaveWeapon etc.): weapons and armor alike, unk5 = slot
typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8 unk2; // in use? (tested for nonzero; MsAddSaveWeapon sets 1)
    /* 0x03 */ u8 unk3; // flags? bit 1 set = left out of the battle lists
    /* 0x04 */ u8 unk4; // owner? (compared with a chr index)
    /* 0x05 */ u8 unk5; // slot? (WEAPON_SLOT_NUM)
    /* 0x06 */ u8 unk6; // equipped by? chr index, 0xFF = none (set on add; MsInitSaveWeaponEquipFlag rebuilds it)
    /* 0x07 */ u8 pad7[0x14 - 0x07];
    /* 0x14 */ s16 unk14;
} SaveWeapon; // size:0x16

typedef struct {
    /* 0x000 */ u8 pad0[0x158];
    /* 0x158 */ s16 unk158[SAVE_WEAPON_NUM]; // slot0List? ids of the chr's slot 0 weapons (MsSetRamChrWeaponList)
    /* 0x2E8 */ s16 unk2E8[SAVE_WEAPON_NUM]; // slot1List? ids of the chr's slot 1 weapons
} UnkPlyWin;                                 // size:0x478

extern Unk00316F70 D_00316F70; // Switch btl?
extern UnkPlyWin* btl_ply_win;
extern BtlChr D_00661420;                      // MsGetChr's record for ids 0x5D and up
extern SaveWeapon D_0031D5EC[SAVE_WEAPON_NUM]; // Switch save_ram + 0x449C (save weapons)

// battle camera (Switch Ms* names), not split yet
/*?*/ void func_001A55F0(); // Switch MsCameraInit (same call in TkInitScene)?
/*?*/ void func_001A9F98(/*?*/ s32, /*?*/ s32, /*?*/ s32, /*?*/ s32, /*?*/ s32, /*?*/ s32);

// 1ACC98.c
void MsRandMize(s32 arg0);
s32 rnd(void);
s32 brnd(s32 stream);

// 1ACEA8.c
s32 MsSetCountryName(char* name);
void MsEnvInit(void);

// 1B3250.c
void MsBtlListInit(void);
BtlListField* MsBtlListField(s32 fieldIndex);
BtlListEncountData* MsBtlListEncount(s32 fieldIndex);
BtlListGroup* MsBtlListGroup(s32 fieldIndex, s32 groupIndex);
s32 MsBtlListCDpos(s32 fieldIndex, s32* groupIndex, s32* entryIndex);
s32 MsBtlListFieldNum(s32 id);

// 1B3FC8.c
void MsBtlChrGetMem(void);
BtlChr* MsGetChrTop(void);
void MsBtlChrFreeMem(void);
s32 MsBtlChrNumCheck(u32 index);
void* MsGetChr(s32 index);
BtlChr* MsGetMon(s32 index);
BtlWeapon* MsGetWeapon(s32 index, s32 slot);
void MsBtlChrFreeAll(void);
s32 MsChrCreatePacket(BtlChr* chr);
void MsBtlChrFree(s32 index, s32 flags);

// 1B8920.c
void* MsGetExcelData(s32 index, BattleDataTable* table, u8** outText);
s32 MsGetExcelDataNum(BattleDataTable* table, s32 index);
void MsBtlInitItemMem(void);
void MsBtlFreeItemMem(void);
s32 MsGetChrID(BtlChr* mon);
s32 MsCheckRange(s32 value, s32 min, s32 max);
void MsCheckStatus(void);
void MsResetAutoStatus(BtlChr* chr);

// 1BC308.c
s32 func_001BFCF8(s32 id); // Switch MsGetSaveItemNum?

// battle core, not split yet
void func_001AFFD8(void);                // Switch MsBtlReadSetScene?
void func_001B0A68(void);                // Switch MsBtlReadSceneFree?
void func_001B14F8(void);                // Switch MsAtelRegistFree?
/*?*/ void func_001B3080(s32, s32, s32); // Switch MsAtelRequestCancel? (MsBtlChrFree call order)
void func_001B4510(void* chr);           // clears chr fields; Switch inlines it into MsBtlChrFree
/*?*/ void func_001B56B8(s32 index, s32);
s32 func_001C0908(BtlChr*, s32, u8, u8);           // Switch MsGetNextCTB?
s32 func_001C7400(s32 chrIndex, BtlChr* chr, s32); // Switch MsLimitStatusProcess?
void func_001CB760(void);                          // Switch MsDebugCameraSleepInit?
void func_001CCA48(void*, s32);                    // Switch MsStructClear?
void func_001CCA78(void*, s32 size, u16 value);    // Switch MsStructFill? (fills halfwords)
void func_001CCAB8(const char* message);           // Switch MsBattleError?
void func_001CCB08(void);                          // Switch MsEffectEnvFree?
void func_001CCB88(s32 index);                     // Switch MsEffectWeaponFree? (call order in func_001B4218)
/*?*/ void func_001CE338(s32 index);               // Switch MsResetBindEffect? (MsBtlChrFree call order)
/*?*/ void func_001CE498(void);                    // Switch MsEventEffectInit?
/*?*/ void func_001CEB60();                        // Switch MsEtEffectReadInit?
void func_001CEC20(void);
void func_001CED10(void);                // Switch MsEtEffectStop?
/*?*/ void func_001CF2B8(s32 index);     // Switch MsStatusEffectClear? (MsBtlChrFree call order)
void func_001D7FB8(void);                // Switch MsNumberFreeMem?
void func_001D8038(void);                // Switch MsCalcCursorPos?
void func_001D83D0(void);                // Switch MsNumberDrawProcess?
void func_001D9F90(void);                // Switch MsBattleSpecialFree?
/*?*/ void func_001DBAA8(s8, /*?*/ s32); // Switch MsMenuReadText?
void func_001DBB80(s32);                 // Switch MsMenuFreeText?
s32 func_001DD698(void);                 // Switch MsImportantRead?
void func_001DD3E8(void);                // Switch MsFieldItemFree?
void func_001DD910(void);                // Switch MsWeaponNameRead?
void func_001DD9A8(void);                // Switch MsWeaponNameFree?
void func_001DF620(void);                // Switch MsSEPbattleClear?
void func_001DF688(void* chr, s32);      // Switch MsSEPchrClear? (call order in func_001B4218)
/*?*/ void func_001E07B8(s32 index, s32 slot, s32 flags, BtlWeapon* weapon); // Switch MsWeaponDispose?
void MsMemCheckInit(void);
void MsMemCheckRegist(void* buffer, s32 size);
void MsMemCheckSum(s32 max);
void MsMemCheckFree(void);

#endif
