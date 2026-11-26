#ifndef COMMON_2D8F48_H
#define COMMON_2D8F48_H

#include "common.h"

extern s8 ffx_debugmode; // debug mode (USB mouse, dev kit module); only settable in a dev build
extern s8 ffx_hddmode;

s32 TkGetSifStatus(void);
s32 FFXGetHddEnable(void);
void TkSg_IOPInit(void);

#endif
