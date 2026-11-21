#include <sdk/eekernel.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <sdk/sifdev.h>
#include <sdk/libgraph.h>

#include "common.h"
#include "extern.h"
#include "devkit.h"
#include "game/chr.h"
#include "mem.h"
#include "common/2D8E28.h"

typedef enum { PC_READ_ALLOC_DEFAULT, PC_READ_ALLOC_DEBUG, PC_READ_ALLOC_FROM_END } PcReadAllocMode;

// Field order inferred from the PC build.
typedef struct {
    /* 0x0 */ s8 month;
    /* 0x1 */ s8 day;
    /* 0x2 */ s8 hour;
    /* 0x3 */ s8 minute;
    /* 0x4 */ s8 second;
} DateTime; // size:0x5

extern s32 D_00307BAC;
extern s32 g_PcReadAllowFailure;
extern char g_ScreenshotBmpHeader[54];   // "BM6"
extern s8 g_ScreenshotAllRows;           // Sample every capture row; otherwise duplicate every other row
extern s8 g_ScreenshotRowAverage;        // Average adjacent capture rows when g_ScreenshotAllRows is set
extern s32 g_ScreenshotCount;            // Captures remaining / capture enabled?
extern s32 g_ScreenshotDelay;            // Startup delay before finite captures?
extern s32 g_ScreenshotId;               // Capture ID used in the filename?
extern s32 g_ScreenshotContinuous;       // Continuous capture flag?
extern s32 g_ScreenshotIndex;            // Capture index within the sequence?
extern s32 g_ScreenshotDirectoryPending; // Capture directory setup pending?
extern u8 g_CharClassFlags[];            // Character classification flags?
extern s32 D_00307D7C;

extern char D_00569978[]; // "host0:%s"
extern char D_00569988[]; // "Sg_PcReadL"
extern char D_00569998[]; // "File Open Error\n%s\nseek=%xh\nsize=%xh\n"
extern char D_005699C0[]; // "Sg_PcRead"
extern char D_005699D0[]; // "File Open Error\n%s\n"
extern char D_005699E8[]; // ""
extern char D_005699F0[]; // "%s%s"
extern char D_005699F8[]; // "host0:"
extern char D_00569A00[]; // "Sg_PcWrite"
extern char D_00569A10[]; // "SG write file open error '%s'"
extern char D_00569A30[]; // "/bin/chmod 777 %s"
extern char D_00569A48[]; // "/bin/mkdir /ffx/proj/proj/capture/%s"
extern char D_00569A70[]; // "/bin/chmod 777 /ffx/proj/proj/capture/%s"
extern char D_00569AA0[]; // "/ffx/proj/proj/capture/%s/%d_%02d%02d%02d%02d%02d_%d.bmp"
extern char D_00569AE0[]; // "/ffx/proj/proj/capture/%d_%02d%02d%02d%02d%02d_%d.bmp"
extern char
    D_00569B18[]; // "\033[31mSG:[%s]ASSERT(%s)\nSG:file=%s:%d\nSG:caller=%s(%x)\nSG:caller2=%s(%x)\nSG:%s\n\033[m\n"
extern char D_00569B70[]; // "file=%s:%d\ncaller=%s(%x)\ncaller2=%s(%x)\n%s\n"
extern char D_00569BA0[]; // "SG:[ %s ]ASSERT(%s)"

extern sceGsStoreImage g_ScreenshotStoreImages[2];
extern sceGsStoreImage g_DepthStoreImage;
extern s32 g_PcReadSize;
extern s8 D_00580684;
extern u8 D_00580685;
extern s32 D_00580688;
extern DateTime g_ScreenshotTimestamp;
extern s32 g_DisplayBlendOffsetX; // Horizontal offset subtracted from display circuit 1's position
extern s32 g_DisplayBlendOffsetY; // Vertical offset subtracted from display circuit 1's position
extern s32 g_DisplayBlendAlpha;   // Blend alpha placed in the GS PMODE ALP field
extern s8 g_DisplayBlendEnabled;

void func_0011EDA0(void) {}

void func_0011EDA8(s32 unused, s32 count) {
    if (count > 0) {
        while (count != 0) {
            count--;
        }
    }
}

void func_0011EDD8(s32 unused, s32 count) {
    if (count > 0) {
        while (count != 0) {
            count--;
        }
    }
}

void func_0011EE08(s32 unused, s32 count) { func_0011EDD8(unused, count); }

void func_0011EE10(s32 unused, s32 count) {
    if (count > 0) {
        while (count != 0) {
            count--;
        }
    }
}

void Sg_PcReadAllowFailure(s32 allowFailure) { g_PcReadAllowFailure = allowFailure; }

s32 Sg_PcReadSizeGet(void) { return g_PcReadSize; }

void* Sg_PcReadL(const char* path, void* buffer, s32 offset, s32 size) {
    char filename[0x80];
    s32 fd = 0;
    s32 error = ffx_debugmode == 0;

    if (!error) {
        sprintf(filename, D_00569978, path);
        fd = sceOpen(filename, SCE_RDONLY);
        error = fd < 0;
    }

    if (error) {
        if (g_PcReadAllowFailure != 0) {
            g_PcReadAllowFailure = 1;
            return NULL;
        }
        func_00179058(0, D_00569988, D_00569998, path, offset, size);
    }

    sceLseek(fd, offset, 0);
    sceRead(fd, buffer, size);
    sceClose(fd);

    g_PcReadAllowFailure = 1;
    return buffer;
}

void* Sg_PcRead(const char* path, s32 mode) {
    char filename[0x80];
    void* buffer;
    s32 fd;

    sprintf(filename, D_00569978, path);

    fd = sceOpen(filename, SCE_RDONLY);
    if (fd < 0) {
        if (g_PcReadAllowFailure != 0) {
            g_PcReadAllowFailure = 1;
            return NULL;
        }

        func_00179058(0, D_005699C0, D_005699D0, path);
    }

    g_PcReadSize = sceLseek(fd, 0, SCE_SEEK_END);
    sceLseek(fd, 0, SCE_SEEK_SET);

    buffer = NULL;
    switch (mode) {
    case PC_READ_ALLOC_FROM_END:
        buffer = Mem_AllocFromEnd(g_PcReadSize, 6, D_005699E8, 147);
        break;
    case PC_READ_ALLOC_DEBUG:
        buffer = Mem_AllocDebug(g_PcReadSize, 6, D_005699E8, 148);
        break;
    case PC_READ_ALLOC_DEFAULT:
        buffer = Mem_Alloc(g_PcReadSize, 6, D_005699E8, 149);
        break;
    }

    sceRead(fd, buffer, g_PcReadSize);
    sceClose(fd);

    g_PcReadAllowFailure = 1;
    return buffer;
}

void* Sg_PcFileRead(const char* path) {
    void* buffer = Sg_PcRead(path, PC_READ_ALLOC_DEFAULT);

    Mem_SetBlockRA(buffer);
    return buffer;
}

void* Sg_PcFileDebugRead(const char* path) {
    void* buffer = Sg_PcRead(path, PC_READ_ALLOC_DEBUG);
    Mem_SetBlockRA(buffer);
    return buffer;
}

void* Sg_PcFileEndRead(const char* path) {
    void* buffer = Sg_PcRead(path, PC_READ_ALLOC_FROM_END);
    Mem_SetBlockRA(buffer);
    return buffer;
}

void Sg_PcWrite(void* buffer, s32 size, const char* path) {
    char filename[0x100];
    s32 fd;

    if (ffx_debugmode == 0) {
        return;
    }

    sprintf(filename, D_005699F0, D_005699F8, path);
    fd = sceOpen(filename, SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
    if (fd < 0) {
        func_00179058(0, D_00569A00, D_00569A10, path);
        return;
    }

    sceWrite(fd, buffer, size);
    sceClose(fd);
}

void Sg_ScreenshotAllRowsSet(s8 sampleAllRows) { g_ScreenshotAllRows = sampleAllRows; }

void func_0011F258(s8 value) { D_00580684 = value; }

s8 func_0011F268(void) { return D_00580684; }

void func_0011F278(s8 value) { D_00580685 = value; }

s8 func_0011F288(void) { return D_00580685; }

void Sg_ScreenshotRowAverageSet(s8 averageRows) { g_ScreenshotRowAverage = averageRows; }

s8 Sg_ScreenshotRowAverageGet(void) { return g_ScreenshotRowAverage; }

void Sg_ScreenshotWrite(const char* path);

// Not matching yet: with NON_MATCHING the C below is 10 words off, all in the row loops' headers.
// gcse PRE moves each latch's row-- into the header as t0 = row - 1, after the last use of row,
// so row dies there; sched1 then ranks it ahead of written += 0x600 (lower register weight).
// The target has written += first (and src in a0 in the last two loops).
#ifndef NON_MATCHING
INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", Sg_ScreenshotWrite);
#else
void Sg_ScreenshotWrite(const char* path) {
    char filename[0x100];
    s16 bufferPage1;
    s16 bufferPage2;
    s32 fd;
    s32 row;
    s32 col;
    s32 written;
    u8* block1;
    u8* block2;
    u8* block3;
    u8* dst;

    if (D_00307BAC & 1) {
        bufferPage1 = 0;
        bufferPage2 = 0xD00;
    } else {
        bufferPage2 = 0;
        bufferPage1 = 0xD00;
    }

    sprintf(filename, D_005699F0, D_005699F8, path);
    fd = sceOpen(filename, 0x602);

    block1 = Mem_AllocDebug(0xD0000, 6, D_005699E8, 259);
    block2 = Mem_AllocDebug(0xD0000, 6, D_005699E8, 260);
    block3 = Mem_AllocDebug(0x138000, 6, D_005699E8, 261);

    sceGsSetDefStoreImage(&g_ScreenshotStoreImages[0], bufferPage1, 8, 0, 0, 0, 0x200, 0x1A0);
    sceGsSetDefStoreImage(&g_ScreenshotStoreImages[1], bufferPage2, 8, 0, 0, 0, 0x200, 0x1A0);

    FlushCache(0);
    sceGsExecStoreImage(&g_ScreenshotStoreImages[0], (u_long128*)block1);
    sceGsExecStoreImage(&g_ScreenshotStoreImages[1], (u_long128*)block2);
    sceGsSyncPath(0, 0);

    g_ScreenshotBmpHeader[0x16] = -0x60;
    g_ScreenshotBmpHeader[0x17] = 1;

    sceWrite(fd, g_ScreenshotBmpHeader, 0x36);

    written = 0;
    dst = block3;
    if (g_ScreenshotAllRows) {
        if (g_ScreenshotRowAverage) {
            for (row = 0x19F; row >= 0; row--) {
                u8* src;

                src = block1 + (row << 11);
                if (row) {
                    written += 0x600;
                    for (col = 0; col < 0x200; col++) {
                        dst[2] = (src[0] + src[0x800]) >> 1;
                        dst[1] = (src[1] + src[0x801]) >> 1;
                        dst[0] = (src[2] + src[0x802]) >> 1;
                        src += 4;
                        dst += 3;
                    }
                } else {
                    written += 0x600;
                    for (col = 0; col < 0x200; col++) {
                        dst[2] = src[0];
                        dst[1] = src[1];
                        dst[0] = src[2];
                        src += 4;
                        dst += 3;
                    }
                }
            }
        } else {
            for (row = 0x19F; row >= 0; row--) {
                u8* src;

                written += 0x600;
                src = block1 + (row << 11);
                for (col = 0; col < 0x200; col++) {
                    dst[2] = *src++;
                    dst[1] = *src++;
                    dst[0] = *src++;
                    src++;
                    dst += 3;
                }
            }
        }
    } else {
        for (row = 0x19E; row >= 0; row -= 2) {
            u8* src;

            written += 0xC00;
            src = block1 + (row << 11);
            for (col = 0; col < 0x200; col++) {
                dst[0x602] = dst[2] = *src++;
                dst[0x601] = dst[1] = *src++;
                dst[0x600] = dst[0] = *src++;
                src++;
                dst += 3;
            }
            dst += 0x600;
        }
    }
    sceWrite(fd, block3, written);
    sceClose(fd);

    sprintf(filename, D_00569A30, path);
    func_202CEF8(filename, (char*)block3);

    Mem_Free(block2, 6);
    Mem_Free(block1, 6);
    Mem_Free(block3, 6);
}
#endif

// Capture the GS depth buffer as grayscale BMP output on the host.
void Sg_DepthImageWrite(const char* path) {
    const s32 width = 512;
    const s32 height = 416;
    const s32 captureSize = width * height * 4;
    const s32 lineSize = width * 3 * 2;
    const s32 depthBufferBase = 0x1A00;
    char filename[0x100];
    s32 fd;
    s32 row;
    s32 col;
    s32 depth;
    void* image1;
    void* image2;
    u8* line;
    u8* dst;

    sprintf(filename, D_005699F0, D_005699F8, path);
    fd = sceOpen(filename, SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
    image1 = Mem_Alloc(captureSize, 6, D_005699E8, 413);
    image2 = Mem_Alloc(captureSize, 6, D_005699E8, 414);
    line = Mem_Alloc(lineSize, 6, D_005699E8, 415);

    sceGsSetDefStoreImage(&g_DepthStoreImage, depthBufferBase, width / 64, SCE_GS_PSMZ32, 0, 0, width, height);
    FlushCache(0);
    sceGsExecStoreImage(&g_DepthStoreImage, image1);
    sceGsSyncPath(0, 0);
    sceGsSetDefStoreImage(&g_DepthStoreImage, depthBufferBase, width / 64, SCE_GS_PSMZ32, 0, 0, width, height);
    FlushCache(0);
    sceGsExecStoreImage(&g_DepthStoreImage, image2);

    sceGsSyncPath(0, 0);
    sceWrite(fd, g_ScreenshotBmpHeader, sizeof(g_ScreenshotBmpHeader));

    for (row = height; row >= 0; row--) {
        u8* src;

        dst = line;
        src = image1 + row * width * 4;
        for (col = 0; col < width; col++) {
            depth = *src++;
            depth |= *src++ << 8;
            depth |= *src++ << 16;
            src++;
            // Use depth bits 10-17 as the grayscale byte
            depth >>= 10;
            dst[2] = dst[1] = dst[0] = depth;
            dst += 3;
        }
        src = image2 + row * width * 4;
        for (col = 0; col < width; col++) {
            depth = *src++;
            depth |= *src++ << 8;
            depth |= *src++ << 16;
            src++;
            // Use depth bits 10-17 as the grayscale byte
            depth >>= 10;
            dst[2] = dst[1] = dst[0] = depth;
            dst += 3;
        }
        sceWrite(fd, line, lineSize);
    }

    sceClose(fd);
    sprintf(filename, D_00569A30, path);

    func_202CEF8(filename, (char*)line);

    Mem_Free(line, 6);
    Mem_Free(image2, 6);
    Mem_Free(image1, 6);
}

s32 Sg_ScreenshotActiveGet(void) { return g_ScreenshotCount != 0 && D_00580688 != 0; }

void Sg_ScreenshotRequest(void) {
    g_ScreenshotCount = 1;
    D_00580688 = 1 - (D_00580685 & 1);
    g_ScreenshotDelay = 3;
    g_ScreenshotId = 0;
    g_ScreenshotContinuous = 0;
    g_ScreenshotTimestamp.month = D_02004A28;
    g_ScreenshotTimestamp.day = D_02004A2C;
    g_ScreenshotTimestamp.hour = D_02004A1C;
    g_ScreenshotTimestamp.minute = D_02004A20;
    g_ScreenshotTimestamp.second = D_02004A24;
}

void Sg_ScreenshotSequenceStart(s32 captureId, s32 count) {
    if (!count) {
        return;
    }
    g_ScreenshotId = captureId;
    g_ScreenshotCount = count;
    D_00580688 = 1;
    g_ScreenshotDelay = 3;
    g_ScreenshotContinuous = 0;
    g_ScreenshotIndex = 0;
    g_ScreenshotTimestamp.month = D_02004A28;
    g_ScreenshotTimestamp.day = D_02004A2C;
    g_ScreenshotTimestamp.hour = D_02004A1C;
    g_ScreenshotTimestamp.minute = D_02004A20;
    g_ScreenshotTimestamp.second = D_02004A24;
}

void Sg_ScreenshotContinuousStart(s32 captureId) {
    g_ScreenshotId = captureId;
    g_ScreenshotCount = 1;
    D_00580688 = 1;
    g_ScreenshotContinuous = 1;
    g_ScreenshotIndex = 0;
    g_ScreenshotTimestamp.month = D_02004A28;
    g_ScreenshotTimestamp.day = D_02004A2C;
    g_ScreenshotTimestamp.hour = D_02004A1C;
    g_ScreenshotTimestamp.minute = D_02004A20;
    g_ScreenshotTimestamp.second = D_02004A24;
}

void Sg_ScreenshotStop(void) { g_ScreenshotCount = 0; }

// Process pending screen captures, building timestamped BMP filenames on the host.
// Supports delayed finite captures and continuous capture; returns 1 while active.
s32 Sg_ScreenshotUpdate(void) {
    char filename[0x200];

    if (g_ScreenshotCount == 0) {
        return 0;
    }

    if (func_0011A470()) {
        if (g_ScreenshotDirectoryPending) {
            sprintf(filename, D_00569A48, func_0011A470());
            func_202CEF8(filename, filename);
            sprintf(filename, D_00569A70, func_0011A470());
            func_202CEF8(filename, filename);
            g_ScreenshotDirectoryPending = 0;
        }
        sprintf(filename, D_00569AA0, func_0011A470(), g_ScreenshotId, g_ScreenshotTimestamp.month,
                g_ScreenshotTimestamp.day, g_ScreenshotTimestamp.hour, g_ScreenshotTimestamp.minute,
                g_ScreenshotTimestamp.second, g_ScreenshotIndex);
    } else {
        sprintf(filename, D_00569AE0, g_ScreenshotId, g_ScreenshotTimestamp.month, g_ScreenshotTimestamp.day,
                g_ScreenshotTimestamp.hour, g_ScreenshotTimestamp.minute, g_ScreenshotTimestamp.second,
                g_ScreenshotIndex);
    }

    if (g_ScreenshotContinuous) {
        Sg_ScreenshotWrite(filename);
        g_ScreenshotIndex++;
    } else if (!g_ScreenshotDelay) {
        Sg_ScreenshotWrite(filename);
        g_ScreenshotIndex++;
        g_ScreenshotCount--;
    } else {
        g_ScreenshotDelay--;
    }

    return 1;
}

void Sg_DisplayBlendApply(sceGsDispEnv* disp) {
    u_long display = *(u_long*)&disp->display;
    u_long pmode = *(u_long*)&disp->pmode;

    if (g_DisplayBlendEnabled) {
        pmode |= (g_DisplayBlendAlpha << GS_PMODE_ALP_O) | GS_PMODE_EN1_M | GS_PMODE_MMOD_M;
        DPUT_GS_PMODE(pmode);
        DPUT_GS_DISPFB1(*(u_long*)&disp->dispfb);
        DPUT_GS_DISPFB2(*(u_long*)&disp->dispfb);
        DPUT_GS_DISPLAY2(display);

        // Offset display circuit 1 relative to circuit 2
        display -= (g_DisplayBlendOffsetY << GS_DISPLAY1_DY_O) | (g_DisplayBlendOffsetX << GS_DISPLAY1_DX_O);
        DPUT_GS_DISPLAY1(display);
    }
}

void Sg_DisplayBlendToggle(void) {
    g_DisplayBlendEnabled++;
    g_DisplayBlendEnabled &= 1;
}

s8 Sg_DisplayBlendEnableSet(s32 enabled) {
    s8 wasEnabled = g_DisplayBlendEnabled;
    g_DisplayBlendEnabled = enabled & 1;
    return wasEnabled;
}

void Sg_DisplayBlendParamsSet(s32 offsetX, s32 offsetY, s32 alpha) {
    g_DisplayBlendOffsetX = offsetX;
    g_DisplayBlendOffsetY = offsetY;
    g_DisplayBlendAlpha = alpha;
}

void Sg_DisplayBlendParamsGet(s32* offsetX, s32* offsetY, s32* alpha) {
    if (offsetX != NULL) {
        *offsetX = g_DisplayBlendOffsetX;
    }
    if (offsetY != NULL) {
        *offsetY = g_DisplayBlendOffsetY;
    }
    if (alpha != NULL) {
        *alpha = g_DisplayBlendAlpha;
    }
}

// Convert one packed Shift-JIS character to JIS row/column bytes; return 0 for invalid input
u16 Sg_ShiftJisToJis(u16 code) {
    s32 lead = code >> 8;
    s32 trail = code & 0xFF;

    if (lead < 0xF0 && (g_CharClassFlags[lead] & 4) && (g_CharClassFlags[trail] & 8)) {
        // Normalize the lead-byte ranges, then select the JIS row.
        lead = lead >= 0xE0 ? lead - 0x40 : lead;
        lead -= 0x70;
        lead *= 2;
        if (trail < 0x9F) {
            trail -= 0x1F;
            lead--;
            if (trail >= 0x61) {
                trail--;
            }
        } else {
            trail -= 0x7E;
        }
        return (lead << 8) | trail;
    }
    return 0;
}

// Convert a Shift-JIS string to EUC-JP for debug output
void Sg_ShiftJisToEuc(const char* input, char* dst) {
    const u8* src = (const u8*)input;
    u8 c;
    u16 code;

    while (*src) {
        c = *src;
        if (!(g_CharClassFlags[c] & 3)) {
            if (!(g_CharClassFlags[c] & 4) || !(g_CharClassFlags[src[1]] & 8)) {
                *dst = c;
                src++;
            } else {
                // Set the high bit of each converted character byte
                code = Sg_ShiftJisToJis((c << 8) | src[1]) + 0x8080;
                src += 2;
                *dst++ = code >> 8;
                *dst = code;
            }
        } else {
            *dst = ' ';
        }
        dst++;
    }
    *dst = '\0';
}

void Sg_DebugMessageConvert(char* message, char* buffer) { Sg_ShiftJisToEuc(message, buffer); }

void Sg_AssertReport(s32 mode, const char* expression, const char* file, s32 line, char* detail, s32 callerAddress) {
    char message[0x400];
    char buffer[0x400];
    s32 returnAddress;
    char* functionName;
    char* callerName;
    char* gcallerName;

    GetReturnAddress(&returnAddress);
    callerName = func_0011A330(callerAddress);
    if (D_00307D7C != 0) {
        gcallerName = func_0011A330(D_00307D7C);
    } else {
        gcallerName = D_005699E8;
    }

    functionName = func_0011A330(returnAddress);
    sprintf(message, D_00569B18, functionName, expression, file, line, callerName, callerAddress, gcallerName,
            D_00307D7C, detail ? detail : D_005699E8);
    Sg_DebugMessageConvert(message, buffer);

    if (mode) {
        func_00103828();
        Mem_Dump(0);

        sprintf(message, D_00569B70, file, line, callerName, callerAddress, gcallerName, D_00307D7C,
                detail ? detail : D_005699E8);
        Sg_DebugMessageConvert(message, buffer);

        sprintf(message, D_00569BA0, functionName, expression);
        func_00179058(mode == 2, message, buffer);
    }
}

void Sg_AssertFormat(
    s32 mode, const char* expression, const char* file, s32 line, const char* format, s32 callerAddress, ...) {
    char message[0x400];
    va_list args;

    va_start(args, callerAddress);
    vsprintf(message, format, args);
    va_end(args);
    Sg_AssertReport(mode, expression, file, line, message, callerAddress);
}

void Sg_DebugPrint(s8* format, ...) {
    char message[0x400];
    va_list args;

    va_start(args, format);
    vsprintf(message, format, args);
    va_end(args);

    printf(message);
}

void Sg_DebugTextPrint(s8* format, ...) {
    char raw[0x400];
    char message[0x400];
    va_list args;

    va_start(args, format);
    vsprintf(raw, format, args);
    va_end(args);

    Sg_ShiftJisToEuc(raw, message);
    printf(message);
}
