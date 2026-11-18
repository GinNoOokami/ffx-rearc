#include <string.h>
#include <stdio.h>
#include <sdk/libmc.h>

#include "common.h"
#include "common/tklib.h"
#include "common/2D19F8.h"
#include "common/2D8658.h"

// Indexed by sceMcFuncNo* command code; no code reference in this build
char* gMcFuncNames[] = {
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
    if (no >= (s32)(sizeof(gMcFuncNames) / sizeof(gMcFuncNames[0]))) {
        return "unknown";
    }
    if (no < 0) {
        return "no reg";
    }
    return gMcFuncNames[no];
}

// Zero-length, so it shares its address with gMcCheckPort: TkCheckMc's card type output overwrites
// the port it reads. Probably meant to hold one entry per port (a count of 0 in the source).
// The assembler warns ".space repeat count is zero, ignored" for it; expected.
static s32 gMcCardTypes[0];
static s32 gMcCheckPort;
static s32 gMcExecPort;
static s32 gMcPendingPort; // port of the last issued command, read by TkMcSyncOnce; no Switch name
static s32 gMcDebugLock;
static s32 gMcLoadFilePos[12]; // indexed by port; size unknown, fills the .bss to 0x78B740

void TkMcSetDebugLock(s32 lock) { gMcDebugLock = lock; }

s32 TkMcGetDebugLock(void) { return gMcDebugLock; }

void TkMcSetLoadFilePos(s32 port, s32 pos) { gMcLoadFilePos[port] = pos; }

s32 TkMcGetLoadFilePos(s32 port) { return gMcLoadFilePos[port]; }

static s32 TkMcSyncOnce(s32 mode, s32* outCmd, s32* outResult) {
    s32 cmd;
    s32 result;
    s32 ret;
    s32 cmdCopy;

    if (TkGetTGS()) {
        return 1;
    }

    ret = sceMcSync(mode, &cmd, &result);
    if (ret == sceMcExecFinish && cmd == sceMcFuncNoCardInfo && result < 0 && TkMcGetLoadFilePos(gMcPendingPort) >= 0) {
        TkMcSetLoadFilePos(gMcPendingPort, -1);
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
            TkWaitFunc(1000000);
        } while (ret == sceMcExecRun);
        return ret;
    }
    return TkMcSyncOnce(mode, outCmd, outResult);
}

s32 TkMcSetFileInfo(const char* name, const char* info, u32 valid) {
    gMcPendingPort = gMcExecPort;
    if (TkGetTGS()) {
        return 0;
    }

    return sceMcSetFileInfo(gMcExecPort, 0, name, info, valid);
}

s32 TkMcSeek(s32 fd, s32 offset, s32 mode) {
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcSeek(fd, offset, mode);
}

s32 TkMcRename(const char* oldName, const char* newName) {
    gMcPendingPort = gMcExecPort;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcRename(gMcExecPort, 0, oldName, newName);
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
    gMcPendingPort = gMcExecPort;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcOpen(gMcExecPort, 0, name, mode);
}

s32 TkMcMkdir(const char* name) {
    gMcPendingPort = gMcExecPort;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcMkdir(gMcExecPort, 0, name);
}

s32 TkMcGetEntSpace(const char* path) {
    gMcPendingPort = gMcExecPort;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcGetEntSpace(gMcExecPort, 0, path);
}

s32 TkMcGetDir(const char* name, u32 mode, s32 maxent, sceMcTblGetDir* table) {
    gMcPendingPort = gMcExecPort;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcGetDir(gMcExecPort, 0, name, mode, maxent, table);
}

s32 TkMcFormat(void) {
    gMcPendingPort = gMcExecPort;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcFormat(gMcExecPort, 0);
}

s32 TkMcFlush(s32 fd) {
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcFlush(fd);
}

s32 TkMcDelete(const char* name) {
    gMcPendingPort = gMcExecPort;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcDelete(gMcExecPort, 0, name);
}

s32 TkMcClose(s32 fd) {
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcClose(fd);
}

s32 TkMcChdir(const char* path) {
    gMcPendingPort = gMcExecPort;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcChdir(gMcExecPort, 0, path, NULL);
}

void TkMcSetExecPort(s32 port) { gMcExecPort = port; }

s32 TkMcGetExecPort(void) { return gMcExecPort; }

s32 TkMcGetInfo(s32 port, s32* type, s32* free, s32* format) {
    gMcPendingPort = port;
    if (TkGetTGS()) {
        return 0;
    }
    return sceMcGetInfo(port, 0, type, free, format);
}

void TkCheckMc(void) {
    gMcPendingPort = gMcCheckPort;
    if (TkGetTGS()) {
        return;
    }
    TkMcGetInfo(gMcCheckPort, gMcCardTypes, NULL, NULL);
}

static void TkMcResetState(void) {
    TkMcSetExecPort(0);
    gMcCheckPort = 0;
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

void TkMcCreateFilename(char* path, const char* format, s32 slot) {
    char buffer[0x400];

    sprintf(buffer, format, slot);

    strcpy(path, "/");
    strcat(path, buffer);
    strcat(path, "/");
    strcat(path, buffer);
}

void TkMcCreateDirnameMask(char* path, const char* format) {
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
s32 TkMcGetFileNameIndex(const char* path) {
    const char* digits = path + strlen(path) - 2;
    s32 tens = digits[0] - '0';
    s32 ones = digits[1] - '0';

    return ones + tens * 10;
}
