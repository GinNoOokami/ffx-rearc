#ifndef COMMON_2D5820_H
#define COMMON_2D5820_H

#include "common.h"

/*?*/ void func_002D5978();
void func_002D5BE8(s32);
void func_002D5CC0(s32);              // SndSetMusicMute?
void func_002D6048(const char* path); // SsSetProjectBase?
void func_002D6068(s32 videoMode);    // SndSetCycleMode?
s32 func_002D6170(s32);
/*?*/ void func_002D62E0();
s32 func_002D6418(void);
s32 func_002D6478(void);
void func_002D73C8(void* data, s32 size); // SndStandbyShoutStream?
void func_002D7C98(u16* table);           // SndSortCommonWaveWithSet?
void func_002D7CF8(void);
void func_002D8238(s32); // SndDataSendSync?

#endif
