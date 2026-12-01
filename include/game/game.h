#ifndef GAME_GAME_H
#define GAME_GAME_H

#include "common.h"

// Game code that isn't SDK, platform or shared-library code, and isn't owned by one system.

// game state: save data, events, key items (code inside the battle block, called game-wide)
s32 func_001BD1A0(void); // Switch MsGetCheckEnglish?
s32 func_001BD228(void); // Switch MsGetSaveConfigEnglish?
void func_001BD278(s32); // Switch MsSetSaveConfigEnglish (same call in TkInitSaveWork)?
s32 func_001BDC98(s32);  // Switch MsGetSavePlyJoin?
typedef struct {
    /* 0x000 */ u16 nowJumpId;
    /* 0x002 */ u16 lastJumpId;
    /* 0x004 */ u16 nowJumpMapNo;
    /* 0x006 */ u16 lastJumpMapNo;
    /* 0x008 */ u16 nowJumpMapIdNo;
    /* 0x00A */ u16 lastJumpMapIdNo;
    /* 0x00C */ u8 nowJumpIndex;
    /* 0x00D */ u8 lastJumpIndex;
    /* 0x00E */ s16 unkE;
    /* 0x010 */ u32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s8 unk20;
    /* 0x021 */ u8 unk21;
    /* 0x022 */ u8 unk22;
    /* 0x023 */ u8 unk23;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s8 unk28;
    /* 0x029 */ s8 unk29;
    /* 0x02A */ u8 saveStatus;
    /* 0x02B */ u8 newGame;
    /* 0x02C */ s32 unk2C[8];
    /* 0x04C */ s32 unk4C[20];
    /* 0x09C */ u8 unk9C[0x0AC - 0x09C];
    /* 0x0AC */ u8 unkAC[8];
    /* 0x0B4 */ s16 unkB4;
    /* 0x0B6 */ s16 unkB6;
    /* 0x0B8 */ u16 unkB8;
    /* 0x0BA */ u16 unkBA;
    /* 0x0BC */ u8 unkBC[0xC0 - 0xBC];
    /* 0x0C0 */ u16 unkC0;
    /* 0x0C2 */ u16 unkC2;
    /* 0x0C4 */ u16 unkC4;
    /* 0x0C6 */ u16 unkC6;
    /* 0x0C8 */ u16 unkC8;
    /* 0x0CA */ u16 unkCA;
    /* 0x0CC */ u16 unkCC;
    /* 0x0CE */ u16 unkCE;
    /* 0x0D0 */ s8 unkD0;
    /* 0x0D1 */ u8 unkD1[0x0D2 - 0x0D1];
    /* 0x0D2 */ s8 unkD2;
    /* 0x0D3 */ s8 unkD3;
    /* 0x0D4 */ s16 unkD4;
    /* 0x0D6 */ s8 unkD6;
    /* 0x0D7 */ s8 unkD7;
    /* 0x0D8 */ u8 unkD8[0x0E4 - 0x0D8];
    /* 0x0E4 */ s32 unkE4;
    /* 0x0E8 */ s16 unkE8;
    /* 0x0EA */ s16 unkEA;
    /* 0x0EC */ s8 unkEC;
    /* 0x0ED */ u8 unkED[0x10C - 0x0ED];
    /* 0x10C */ s32 unk10C[56];
} EventSave;
EventSave* func_001BE200(void); // returns &D_00319150
s32 func_001BE3B8(void);        // returns D_0031CE64

#define SAVE_PLAYER_COUNT 18
// Entries of D_0031E71C (SAVE_PLAYER_COUNT), returned by func_001BE710.
typedef struct {
    /* 0x00 */ u8 unk0[0x2D];
    /* 0x2D */ u8 unk2D; // weapon? equipped save weapon index, 0xFF = none (Switch MsGetSaveChrWeaponModel)
    /* 0x2E */ u8 unk2E; // armor? equipped save weapon index, 0xFF = none (Switch MsGetSaveChrArmorModel)
    /* 0x2F */ u8 pad2F[0x4C - 0x2F];
    /* 0x4C */ u16 unk4C; // bit 15: HP Stroll?
    /* 0x4E */ u16 unk4E; // bit 0: MP Stroll?
    /* 0x50 */ u8 pad50[0x94 - 0x50];
} SavePlayer;                   // size:0x94
SavePlayer* func_001BE710(s32); // Switch MsGetSavePlayerPtr?

// Flags word D_0031CE5C, read and written one bit at a time (bit 16 by func_001BD228).
typedef struct {
    u32 unk0_0 : 7;
    u32 unk0_7 : 1;
} Unk0031CE5C;
void func_001BF180(void);         // Switch MsSaveEncountCheck?
Unk0031CE5C* func_001BF2B8(void); // returns &D_0031CE5C
void func_001BF338(s32, s32);     // Switch MsSaveAddHP?
void func_001BF388(s32, s32);     // Switch MsSaveAddMP?
void func_001DD808(/*?*/ s32);
void func_001DD860(/*?*/ s32);

#endif
