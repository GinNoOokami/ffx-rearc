#ifndef DEVKIT_H
#define DEVKIT_H

#include "common.h"

// 0x02xxxxxx: outside the ELF image (past the 32 MB of retail RAM) - a devkit only module

// Switch TkRegistSendDeci2 (same call in TkSendClip, the twin of func_002D8570)?
s32 func_2064408(void* packet, s32 size);
// Switch TkIsDeci2Send (same calls in TkSendClip)?
s32 func_20644B8(void);

#endif
