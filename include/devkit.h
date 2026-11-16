#ifndef DEVKIT_H
#define DEVKIT_H

#include "common.h"
#include "sdk/deci2.h"

// 0x02xxxxxx: outside the ELF image (past the 32 MB of retail RAM) - a devkit only module

// Switch TkCreateDECI2Header?
void func_2064180(sceDeci2Hdr* header, u16 len, u16 proto, u8 src, u8 dest);
// Switch TkRegistSendDeci2 (same call in TkSendClip, the twin of func_002D8570)?
s32 func_2064408(void* packet, s32 size);
// Switch TkIsDeci2Send (same calls in TkSendClip)?
s32 func_20644B8(void);

#endif
