#ifndef COMMON_2D8658_H
#define COMMON_2D8658_H

#include <sdk/libmc.h>

#include "common.h"

void TkMcSetDebugLock(s32 lock);
void TkMcSetLoadFilePos(s32 port, s32 pos);
s32 TkMcGetLoadFilePos(s32 port);
s32 TkMcSync(s32 mode, s32* outCmd, s32* outResult);
s32 TkMcSeek(s32 fd, s32 offset, s32 mode);
s32 TkMcWrite(s32 fd, void* buff, s32 size);
s32 TkMcRead(s32 fd, void* buff, s32 size);
s32 TkMcOpen(const char* name, s32 mode);
s32 TkMcMkdir(const char* name);
s32 TkMcGetDir(const char* name, u32 mode, s32 maxent, sceMcTblGetDir* table);
s32 TkMcFormat(void);
s32 TkMcClose(s32 fd);
void TkMcSetExecPort(s32 port);
s32 TkMcGetExecPort(void);
s32 TkMcGetInfo(s32 port, s32* type, s32* free, s32* format);
void TkInitMc(void);
void TkRemoveMc(void);
void TkMcDebugWrite(const char* name, const char* text, u32 len);
void TkMcCreateFilename(char* path, const char* format, s32 slot);
void TkMcCreateDirnameMask(char* path, const char* format);

#endif
