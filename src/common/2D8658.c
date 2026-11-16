#include <string.h>
#include <stdio.h>
#include <sdk/libmc.h>

#include "common.h"
#include "common/tklib.h"

// Names of the sceMcFuncNo* command codes, by code (no code reference in this build)
char* D_00565C60[] = {
    "None",
    "sceMcFuncNoCardInfo",
    "sceMcFuncNoOpen",
    "sceMcFuncNoClose",
    "sceMcFuncNoSeek",
    "sceMcFuncNoRead",
    "sceMcFuncNoWrite",
    "undefined(7)",
    "undefined(8)",
    "undefined(9)",
    "sceMcFuncNoFlush",
    "sceMcFuncNoMkdir",
    "sceMcFuncNoChDir",
    "sceMcFuncNoGetDir",
    "sceMcFuncNoFileInfo",
    "sceMcFuncNoDelete",
    "sceMcFuncNoFormat",
    "sceMcFuncNoUnformat",
    "sceMcFuncNoEntSpace",
    "sceMcFuncNoRename",
};

// Unused here; it only leaves its two strings in .rodata. Body and name are guesses: the bytes show
// an unused inline using "unknown" then "no reg" right after the table's strings.
static inline char* McFuncName(s32 no) {
    if (no >= (s32)(sizeof(D_00565C60) / sizeof(D_00565C60[0]))) {
        return "unknown";
    }
    if (no < 0) {
        return "no reg";
    }
    return D_00565C60[no];
}

extern s32 D_0078B700;         // card type output of func_002D8D50, which also passes it as the port
extern s32 D_0078B704;         // gTkMcExecPort
extern s32 D_0078B708;         // port of the last issued command, no Switch name
extern s32 D_0078B70C;         // gTkMcDebugLock
extern /*?*/ s32 D_0078B710[]; // gTkMcLoadFilePos, indexed by port

void TkMcSetDebugLock(s32 lock) { D_0078B70C = lock; }

s32 TkMcGetDebugLock(void) { return D_0078B70C; }

void TkMcSetLoadFilePos(s32 port, s32 pos) { D_0078B710[port] = pos; }

s32 TkMcGetLoadFilePos(s32 port) { return D_0078B710[port]; }

static s32 TkMcSyncOnce(s32 mode, s32* outCmd, s32* outResult) {
    s32 cmd;
    s32 result;
    s32 ret;
    s32 cmdCopy;

    if (TkGetTGS()) {
        return 1;
    }

    ret = sceMcSync(mode, &cmd, &result);
    if (ret == sceMcExecFinish && cmd == sceMcFuncNoCardInfo && result < 0 && TkMcGetLoadFilePos(D_0078B708) >= 0) {
        TkMcSetLoadFilePos(D_0078B708, -1);
    }

    cmdCopy = cmd; // Fake match, or artifact of macro/inline/stripped code?
    if (outCmd != NULL) {
        *outCmd = cmdCopy;
    }

    if (outResult != NULL) {
        *outResult = result;
    }
    return ret;
}

s32 TkMcSync(s32 mode, s32* outCmd, s32* outResult) {
    if (mode == 0) {
        s32 ret;
        do {
            ret = TkMcSyncOnce(1, outCmd, outResult);
            TkBusyWait(1000000);
        } while (ret == sceMcExecRun);
        return ret;
    }
    return TkMcSyncOnce(mode, outCmd, outResult);
}

s32 TkMcSetFileInfo(const char* name, const char* info, u32 valid) {
    D_0078B708 = D_0078B704;
    if (TkGetTGS()) {
        return 0;
    }

    return sceMcSetFileInfo(D_0078B704, 0, name, info, valid);
}

s32 TkMcSeek(s32 fd, s32 offset, s32 mode) {
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcSeek(fd, offset, mode);
}

s32 TkMcRename(const char* oldName, const char* newName) {
    D_0078B708 = D_0078B704;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcRename(D_0078B704, 0, oldName, newName);
}

s32 TkMcWrite(s32 fd, void* buff, s32 size) {
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcWrite(fd, buff, size);
}

s32 TkMcRead(s32 fd, void* buff, s32 size) {
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcRead(fd, buff, size);
}

s32 TkMcOpen(const char* name, s32 mode) {
    D_0078B708 = D_0078B704;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcOpen(D_0078B704, 0, name, mode);
}

s32 TkMcMkdir(const char* name) {
    D_0078B708 = D_0078B704;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcMkdir(D_0078B704, 0, name);
}

s32 TkMcGetEntSpace(const char* path) {
    D_0078B708 = D_0078B704;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcGetEntSpace(D_0078B704, 0, path);
}

s32 TkMcGetDir(const char* name, u32 mode, s32 maxent, sceMcTblGetDir* table) {
    D_0078B708 = D_0078B704;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcGetDir(D_0078B704, 0, name, mode, maxent, table);
}

s32 TkMcFormat(void) {
    D_0078B708 = D_0078B704;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcFormat(D_0078B704, 0);
}

s32 TkMcFlush(s32 fd) {
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcFlush(fd);
}

s32 TkMcDelete(const char* name) {
    D_0078B708 = D_0078B704;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcDelete(D_0078B704, 0, name);
}

s32 TkMcClose(s32 fd) {
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcClose(fd);
}

s32 TkMcChdir(const char* path) {
    D_0078B708 = D_0078B704;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcChdir(D_0078B704, 0, path, NULL);
}

void TkMcSetExecPort(s32 port) { D_0078B704 = port; }

s32 TkMcGetExecPort(void) { return D_0078B704; }

s32 TkMcGetInfo(s32 port, s32* type, s32* free, s32* format) {
    D_0078B708 = port;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcGetInfo(port, 0, type, free, format);
}

// Not matching yet: with NON_MATCHING the C below is 19 words off. cse reuses the first load's
// address register for &D_0078B700 and keeps it in s1 across the TkGetTGS call; the target
// rebuilds the address with lui/addiu after the call. Passing a different symbol at the same
// address as the second argument matches, so the original names this variable twice somehow.
#ifndef NON_MATCHING
INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8658", func_002D8D50);
#else
void func_002D8D50(void) {
    D_0078B708 = D_0078B700;
    if (TkGetTGS()) {
        return;
    }
    TkMcGetInfo(D_0078B700, &D_0078B700, NULL, NULL);
}
#endif

static void TkMcResetState(void) {
    TkMcSetExecPort(0);
    D_0078B700 = 0;
    TkMcSetDebugLock(0);
}

void TkInitMc(void) {
    if (TkGetTGS()) {
        return;
    }
    sceMcInit();
    TkMcResetState();
    printf("TkInitMc Done.\n");
}

void TkRemoveMc(void) {}

void TkMcDebugWrite(const char* name, const char* text, u32 len) {}

void func_002D8E28(char* path, const char* format, s32 slot) {
    char buffer[0x400];

    sprintf(buffer, format, slot);

    strcpy(path, "/");
    strcat(path, buffer);
    strcat(path, "/");
    strcat(path, buffer);
}

void func_002D8E98(char* path, const char* format) {
    char buffer[0x400];
    s32 len;

    sprintf(buffer, format, 0);
    strcpy(path, "/");
    strcat(path, buffer);
    len = strlen(path);
    path[len - 1] = '?'; // sceMcGetDir wildcards over the slot digits
    path[len - 2] = '?';
}

// Parses the two-digit number at the end of a save name ("...FF090617" -> 17)
s32 func_002D8F00(const char* path) {
    const char* digits = path + strlen(path) - 2;
    s32 tens = digits[0] - '0';
    s32 ones = digits[1] - '0';

    return ones + tens * 10;
}
