#ifndef GAME_ATEL_H
#define GAME_ATEL_H

#include "common.h"

typedef struct {
    /* 0x000 */ u8 unk0[0x33 - 0x00];
    /* 0x033 */ u8 unk33; // linkWork?
    /* 0x034 */ u8 unk34[0x09C - 0x034];
    /* 0x09C */ void* unk9C; // charHandle?
    /* 0x0A0 */ u8 unkA0[0x0A8 - 0x0A0];
    /* 0x0A8 */ u16 unkA8; // charId?
    /* 0x0AA */ u8 unkAA;  // bindId?
    /* 0x0AB */ u8 unkAB[0xAF4 - 0xAB];
    /* 0xAF4 */ void* unkAF4[2]; // elemHandles?
    /* 0xAFC */ s32 unkAFC[2];   // elemPos?
    /* 0xB04 */ u16 unkB04[2];   // elemCharIds?
    /* 0xB08 */ u8 unkB08[0xB14 - 0xB08];
    /* 0xB14 */ u16 unkB14; // elemStatus?
} AtelBasicWork;

// Event script VM (Switch Atel* names) and its native functions; not split yet.
s32 func_00138220(void);                                 // Switch AtelGetAsia (same call in TkInitSaveWork)?
void* func_0013A580(void* ctrl);                         // Switch AtelSetCurrentCtrl?
void* func_0013A590(s32 index);                          // Switch AtelChangeCurrentCtrl?
void func_0013ABB0(/*?*/ s32);                           // Switch AtelCheckMemory (same call in TkCtrl, empty on both)?
u16 func_0013ABB8(void);                                 // Switch AtelGetCurrentActorTotal?
AtelBasicWork* func_0013ABF0(s32 actorId);               // Switch AtelGetBasicWork?
void* func_0013B2F0(AtelBasicWork* work);                // Switch AtelGetCharHandle?
void* func_0013B2F8(AtelBasicWork* work, s32 elemIndex); // Switch AtelGetElemHandle?
void func_0013B308(AtelBasicWork* work, s32 elemIndex, void* handle); // Switch AtelSetElemHandle?
s32 func_0013AD80(s32, s32);
s32 func_0013CEB8(s32, s32); // pops an int argument from the argument stack (arg 2); arg 1 only goes to the error call
u8 func_00142AD8(s32 actorId); // Switch AtelGetActorType? (7 when actorId is out of range)
/*?*/ void func_00145888();    // Switch AtelRemoveTotal (same call in TkRemove)?
void func_00145930(void);      // Switch AtelInitTotal (same call in TkInit)?
void func_00145BF0(void);      // Switch AtelInitSaveWork (same call in TkInitSaveWork)?
u8 func_0014AB90(void);        // Switch AtelGetAlbhedRikku (same EventSave byte 0xD1)?
void func_0014AC58(void);      // Switch TkRefreshSoundMode (same call in TkInitSaveWork)?
s32 func_0014AD68(void);       // Switch AtelGetWaterBattleEffect (same EventSave byte 0xD7)?
void func_0014D6F8(u8*, u8*);  // (src, dst): on JP converts English-charset text to Japanese codes, else strcpy
void func_0014D790(
    const char*);           // Switch AtelPs2DebugString (same calls in TkCdReadWithMallocWithMessage, empty on both)?
/*?*/ void func_0014E618(); // Switch AtelCtrl (same call in TkCtrl)?
void func_0014E6D8(void);   // Switch AtelMove (same call in TkMove)?
/*?*/ void func_0014E6E0(); // Switch AtelDrawNoTrans (same call in TkDrawNoTrans)?
/*?*/ void func_0014E700(void); // Switch AtelDrawSemiTrans (Switch order and size)?
/*?*/ void func_0014E7D8();     // Switch AtelDrawDebug (Switch order, empty on both)?
/*?*/ void func_0014E828(s32);  // Switch AtelEventSetUp (same call in TkInitScene)?
/*?*/ void func_0014EF00();     // Switch AtelEventRemove (same call in TkRemoveScene)?

#endif
