#ifndef DEVKIT_H
#define DEVKIT_H

#include "common.h"
#include "sdk/deci2.h"

struct MovieCtx;

// 0x02xxxxxx: outside the ELF image (past the 32 MB of retail RAM) - a devkit only module

// data
extern s32 D_02004A1C;
extern s32 D_02004A20;
extern s32 D_02004A24;
extern s32 D_02004A28;
extern s32 D_02004A2C;

/*?*/ void func_202CEF8(const char*, const char*);
s32 func_204CB90(const char* path, s32* err); // Switch MsDebugEnvLoad?
void func_2031978(void);
void func_2038578(void);
s32 func_2058368(const char* path);
/*?*/ void func_20584C0(s32 fd, void* buf, s32 size);
s32 func_2058538(s32 fd);
/*?*/ void func_20585A0(s32 fd);
// Switch TkCreateDECI2Header?
void func_2064180(sceDeci2Hdr* header, u16 len, u16 proto, u8 src, u8 dest);
// Switch TkRegistSendDeci2 (same call in TkSendClip, the twin of func_002D8570)?
s32 func_2064408(void* packet, s32 size);
// Switch TkIsDeci2Send (same calls in TkSendClip)?
s32 func_20644B8(void);
// Switch TkInitDeci2 (same call in TkInit)?
void func_20644E8(void);
// Switch TkRemoveDeci2 (same call in TkRemove)?
void func_2064548(void);
void* func_2065AB0(/*?*/ s32, /*?*/ s32, /*?*/ s32);
s32 func_206C538(s32);
/*?*/ s32 func_206C558(s32, struct MovieCtx*);
void func_206DB30(void);
void func_2070000(s32);
void func_20727C8(void);

#endif
