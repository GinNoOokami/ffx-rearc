#ifndef COMMON_2D2258_H
#define COMMON_2D2258_H

#include "common.h"

s32 TkGetControlerBindAnalogIndex(s32 port, s32 slot, s32 code);
s32 TkGetControlerBind(s32 port, s32 slot, u16 bindMask);
s32 TkGetControlerActuatorNumber(s32 port, s32 slot);
void TkSetControlerActuatorLow(s32 port, s32 slot, u8 level);
void TkSetControlerActuatorHigh(s32 port, s32 slot, u8 level);
u16 TkGetControlerHist(s32 port, s32 slot, s32 n);
u16 TkGetControlerReptHist(s32 port, s32 slot, s32 n);
u16 TkGetControlerRept2Hist(s32 port, s32 slot, s32 n);
u16 TkGetControlerTrigHist(s32 port, s32 slot, s32 n);
u16 TkGetControlerTrigRHist(s32 port, s32 slot, s32 n);
u8 TkGetControlerAnalogHist(s32 port, s32 slot, s32 index, s32 n);
u8 TkGetControlerAnalog(s32 port, s32 slot, s32 index);
void TkInitControlerWork(void);
void TkResetControlerWork(void);
void TkOpenControler(s32 port, s32 slot);
void TkCloseControler(s32 port, s32 slot);
/*?*/ void func_002D34F8();

#endif
