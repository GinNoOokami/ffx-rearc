#ifndef TKLIB_H
#define TKLIB_H

#include "common.h"
#include "game/game.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x0A - 0x00];
    /* 0x0A */ s8 cdRead;
    /* 0x0B */ s8 dvdPrintfCut;
    /* 0x0C */ s8 yiAssertEnabled;
    /* 0x0D */ s8 musicMute;
    /* 0x0E */ u8 bootType;
    /* 0x0F */ s8 movieRead;
    /* 0x10 */ s8 threadMode;
    /* 0x11 */ u8 unk11[8];
    /* 0x19 */ u8 pad19[0x40 - 0x19];
} FFXConfig; // size:0x40

s32 TkGetTGS(void); // non-zero only in the demo build: memory card and HDD calls are skipped
FFXConfig* TkGetFFXCofingAdrs(void);
void TkPushEvStatus(EventSave* eventSave);
void TkSetEvSaveStatus(EventSave* eventSave);
EventSave* func_00124828(void);
void TkInitScene(s32);
void TkVU1SyncPath(void);
void TkDrawNoTrans(void);
void TkDrawDebug(void);
void TkDrawSemiTrans(void);
void TkRefreshHDDMode(void);

#endif
