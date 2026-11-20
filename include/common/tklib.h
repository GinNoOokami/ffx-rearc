#ifndef TKLIB_H
#define TKLIB_H

#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xB];
    /* 0x0B */ s8 unkB;
    /* 0x0C */ s8 unkC; // TkyiAssert output on/off, set by TkSetyiAssert?
    /* 0x0D */ u8 padD[0x10 - 0xD];
    /* 0x10 */ s8 unk10;
} FFXConfig;

s32 TkGetTGS(void); // non-zero only in the demo build: memory card and HDD calls are skipped
FFXConfig* TkGetFFXCofingAdrs(void);
void TkInitScene(s32);
void TkVU1SyncPath(void);
void TkDrawNoTrans(void);
void TkDrawDebug(void);
void TkDrawSemiTrans(void);
void TkRefreshHDDMode(void);

#endif
