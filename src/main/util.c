#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <sdk/sifdev.h>
#include <sdk/libgraph.h>

#include "common.h"
#include "extern.h"
#include "mem.h"

typedef struct {
    /* 0x0 */ s8 unk0; // month?
    /* 0x1 */ s8 unk1; // day?
    /* 0x2 */ s8 unk2; // hour?
    /* 0x3 */ s8 unk3; // min?
    /* 0x4 */ s8 unk4; // sec?
} Unk00580690;

extern s32 D_00307C20;
extern s8 D_00307C5E;
extern s8 D_00307C5F;
extern s32 D_00307C60;  // Captures remaining / capture enabled?
extern s32 D_00307C64;  // Startup delay before finite captures?
extern s32 D_00307C68;  // Capture ID used in the filename?
extern s32 D_00307C6C;  // Continuous capture flag?
extern s32 D_00307C70;  // Capture index within the sequence?
extern s32 D_00307C74;  // Capture directory setup pending?
extern u8 D_00307C79[]; // Character classification flags?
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

extern s8 D_00565DF0;

extern s32 D_00580680; // size
extern s8 D_00580684;
extern u8 D_00580685;
extern s32 D_00580688;
extern Unk00580690 D_00580690;
extern s32 D_00580698;
extern s32 D_0058069C;
extern s32 D_005806A0;
extern s8 D_005806A4;

void func_0011EDA0(void) {}

void func_0011EDA8(s32 arg0, s32 arg1) {
    if (arg1 > 0) {
        while (arg1 != 0) {
            arg1--;
        }
    }
}

void func_0011EDD8(s32 arg0, s32 arg1) {
    if (arg1 > 0) {
        while (arg1 != 0) {
            arg1--;
        }
    }
}

void func_0011EE08(s32 arg0, s32 arg1) { func_0011EDD8(arg0, arg1); }

void func_0011EE10(s32 arg0, s32 arg1) {
    if (arg1 > 0) {
        while (arg1 != 0) {
            arg1--;
        }
    }
}

void func_0011EE40(s32 arg0) { D_00307C20 = arg0; }

s32 func_0011EE50(void) { return D_00580680; }

void* Sg_PcReadL(const char* path, void* buffer, s32 offset, s32 size) {
    char filename[0x80];
    s32 fd = 0;
    s32 error = D_00565DF0 == 0;

    if (!error) {
        sprintf(filename, D_00569978, path);
        fd = sceOpen(filename, SCE_RDONLY);
        error = fd < 0;
    }

    if (error) {
        if (D_00307C20 != 0) {
            D_00307C20 = 1;
            return NULL;
        }
        func_00179058(0, D_00569988, D_00569998, path, offset, size);
    }

    sceLseek(fd, offset, 0);
    sceRead(fd, buffer, size);
    sceClose(fd);

    D_00307C20 = 1;
    return buffer;
}

void* Sg_PcRead(const char* path, s32 mode) {
    char filename[0x80];
    void* buffer;
    s32 fd;

    sprintf(filename, D_00569978, path);

    fd = sceOpen(filename, SCE_RDONLY);
    if (fd < 0) {
        if (D_00307C20 != 0) {
            D_00307C20 = 1;
            return NULL;
        }

        func_00179058(0, D_005699C0, D_005699D0, path);
    }

    D_00580680 = sceLseek(fd, 0, SCE_SEEK_END);
    sceLseek(fd, 0, SCE_SEEK_SET);

    buffer = NULL;
    switch (mode) {
    case 2:
        buffer = Mem_AllocFromEnd(D_00580680, 6, D_005699E8, 147);
        break;
    case 1:
        buffer = Mem_AllocDebug(D_00580680, 6, D_005699E8, 148);
        break;
    case 0:
        buffer = Mem_Alloc(D_00580680, 6, D_005699E8, 149);
        break;
    }

    sceRead(fd, buffer, D_00580680);
    sceClose(fd);

    D_00307C20 = 1;
    return buffer;
}

void* func_0011F0E8(const char* path) {
    void* ptr = Sg_PcRead(path, 0);

    Mem_SetBlockRA(ptr);
    return ptr;
}

void* func_0011F120(const char* path) {
    void* ptr = Sg_PcRead(path, 1);
    Mem_SetBlockRA(ptr);
    return ptr;
}

void* func_0011F158(const char* path) {
    void* ptr = Sg_PcRead(path, 2);
    Mem_SetBlockRA(ptr);
    return ptr;
}

void Sg_PcWrite(void* buffer, s32 size, const char* path) {
    char filename[0x100];
    s32 fd;

    if (D_00565DF0 == 0) {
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

void func_0011F248(s8 arg0) { D_00307C5E = arg0; }

void func_0011F258(s8 arg0) { D_00580684 = arg0; }

s8 func_0011F268(void) { return D_00580684; }

void func_0011F278(s8 arg0) { D_00580685 = arg0; }

s8 func_0011F288(void) { return D_00580685; }

void func_0011F298(s8 arg0) { D_00307C5F = arg0; }

s8 func_0011F2A8(void) { return D_00307C5F; }

extern s32 D_00307BAC;
extern char D_00307C28[54]; // "BM6"
extern sceGsStoreImage D_00580530[2];
extern sceGsStoreImage D_00580610;

void func_0011F2B8(const char* path);

// Not matching yet: with NON_MATCHING the C below is 10 words off, all in the row loops' headers.
// gcse PRE moves each latch's row-- into the header as t0 = row - 1, after the last use of row,
// so row dies there; sched1 then ranks it ahead of written += 0x600 (lower register weight).
// The target has written += first (and src in a0 in the last two loops).
#ifndef NON_MATCHING
INCLUDE_ASM("asm/jp_intl/nonmatchings/main/util", func_0011F2B8);
#else
void func_0011F2B8(const char* path) {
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

    sceGsSetDefStoreImage(&D_00580530[0], bufferPage1, 8, 0, 0, 0, 0x200, 0x1A0);
    sceGsSetDefStoreImage(&D_00580530[1], bufferPage2, 8, 0, 0, 0, 0x200, 0x1A0);

    FlushCache(0);
    sceGsExecStoreImage(&D_00580530[0], (u_long128*)block1);
    sceGsExecStoreImage(&D_00580530[1], (u_long128*)block2);
    sceGsSyncPath(0, 0);

    D_00307C28[0x16] = -0x60;
    D_00307C28[0x17] = 1;

    sceWrite(fd, D_00307C28, 0x36);

    written = 0;
    dst = block3;
    if (D_00307C5E) {
        if (D_00307C5F) {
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
void func_0011F658(const char* path) {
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

    sceGsSetDefStoreImage(&D_00580610, depthBufferBase, width / 64, SCE_GS_PSMZ32, 0, 0, width, height);
    FlushCache(0);
    sceGsExecStoreImage(&D_00580610, image1);
    sceGsSyncPath(0, 0);
    sceGsSetDefStoreImage(&D_00580610, depthBufferBase, width / 64, SCE_GS_PSMZ32, 0, 0, width, height);
    FlushCache(0);
    sceGsExecStoreImage(&D_00580610, image2);

    sceGsSyncPath(0, 0);
    sceWrite(fd, D_00307C28, sizeof(D_00307C28));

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

s32 func_0011F8D0(void) { return D_00307C60 != 0 && D_00580688 != 0; }

void func_0011F8F8(void) {
    D_00307C60 = 1;
    D_00580688 = 1 - (D_00580685 & 1);
    D_00307C64 = 3;
    D_00307C68 = 0;
    D_00307C6C = 0;
    D_00580690.unk0 = D_02004A28;
    D_00580690.unk1 = D_02004A2C;
    D_00580690.unk2 = D_02004A1C;
    D_00580690.unk3 = D_02004A20;
    D_00580690.unk4 = D_02004A24;
}

void func_0011F990(s32 arg0, s32 arg1) {
    if (!arg1) {
        return;
    }
    D_00307C68 = arg0;
    D_00307C60 = arg1;
    D_00580688 = 1;
    D_00307C64 = 3;
    D_00307C6C = 0;
    D_00307C70 = 0;
    D_00580690.unk0 = D_02004A28;
    D_00580690.unk1 = D_02004A2C;
    D_00580690.unk2 = D_02004A1C;
    D_00580690.unk3 = D_02004A20;
    D_00580690.unk4 = D_02004A24;
}

void func_0011FA30(s32 arg0) {
    D_00307C68 = arg0;
    D_00307C60 = 1;
    D_00580688 = 1;
    D_00307C6C = 1;
    D_00307C70 = 0;
    D_00580690.unk0 = D_02004A28;
    D_00580690.unk1 = D_02004A2C;
    D_00580690.unk2 = D_02004A1C;
    D_00580690.unk3 = D_02004A20;
    D_00580690.unk4 = D_02004A24;
}

void func_0011FAA8(void) { D_00307C60 = 0; }

// Process pending screen captures, building timestamped BMP filenames on the host.
// Supports delayed finite captures and continuous capture; returns 1 while active.
s32 func_0011FAB8(void) {
    char filename[0x200];

    if (D_00307C60 == 0) {
        return 0;
    }

    if (func_0011A470()) {
        if (D_00307C74) {
            sprintf(filename, D_00569A48, func_0011A470());
            func_202CEF8(filename, filename);
            sprintf(filename, D_00569A70, func_0011A470());
            func_202CEF8(filename, filename);
            D_00307C74 = 0;
        }
        sprintf(filename, D_00569AA0, func_0011A470(), D_00307C68, D_00580690.unk0, D_00580690.unk1, D_00580690.unk2,
                D_00580690.unk3, D_00580690.unk4, D_00307C70);
    } else {
        sprintf(filename, D_00569AE0, D_00307C68, D_00580690.unk0, D_00580690.unk1, D_00580690.unk2, D_00580690.unk3,
                D_00580690.unk4, D_00307C70);
    }

    if (D_00307C6C) {
        func_0011F2B8(filename);
        D_00307C70 += 1;
    } else if (!D_00307C64) {
        func_0011F2B8(filename);
        D_00307C70 += 1;
        D_00307C60 -= 1;
    } else {
        D_00307C64 -= 1;
    }

    return 1;
}

void func_0011FC58(sceGsDispEnv* disp) {
    u_long display = *(u_long*)&disp->display;
    u_long pmode = *(u_long*)&disp->pmode;

    if (D_005806A4) {
        pmode |= (D_005806A0 << GS_PMODE_ALP_O) | GS_PMODE_EN1_M | GS_PMODE_MMOD_M;
        DPUT_GS_PMODE(pmode);
        DPUT_GS_DISPFB1(*(u_long*)&disp->dispfb);
        DPUT_GS_DISPFB2(*(u_long*)&disp->dispfb);
        DPUT_GS_DISPLAY2(display);

        // Offset display circuit 1 relative to circuit 2
        display -= (D_0058069C << GS_DISPLAY1_DY_O) | (D_00580698 << GS_DISPLAY1_DX_O);
        DPUT_GS_DISPLAY1(display);
    }
}

void func_0011FCE8(void) {
    D_005806A4++;
    D_005806A4 &= 1;
}

s8 func_0011FD00(s32 val) {
    s8 oldVal = D_005806A4;
    D_005806A4 = val & 1;
    return oldVal;
}

void func_0011FD18(s32 arg0, s32 arg1, s32 arg2) {
    D_00580698 = arg0;
    D_0058069C = arg1;
    D_005806A0 = arg2;
}

void func_0011FD38(s32* arg0, s32* arg1, s32* arg2) {
    if (arg0 != NULL) {
        *arg0 = D_00580698;
    }
    if (arg1 != NULL) {
        *arg1 = D_0058069C;
    }
    if (arg2 != NULL) {
        *arg2 = D_005806A0;
    }
}

// Convert one packed Shift-JIS character to JIS row/column bytes; return 0 for invalid input
u16 func_0011FD70(u16 code) {
    s32 lead = code >> 8;
    s32 trail = code & 0xFF;

    if (lead < 0xF0 && (D_00307C79[lead] & 4) && (D_00307C79[trail] & 8)) {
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
void func_0011FE00(const char* input, char* dst) {
    const u8* src = (const u8*)input;
    u8 c;
    u16 code;

    while (*src) {
        c = *src;
        if (!(D_00307C79[c] & 3)) {
            if (!(D_00307C79[c] & 4) || !(D_00307C79[src[1]] & 8)) {
                *dst = c;
                src++;
            } else {
                // Set the high bit of each converted character byte
                code = func_0011FD70((c << 8) | src[1]) + 0x8080;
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

void func_0011FEC8(char* message, char* buffer) { func_0011FE00(message, buffer); }

void func_0011FED0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, char* arg4, s32 arg5) {
    char message[0x400];
    char buffer[0x400];
    s32 caller;
    char* sourceName;
    char* callerName;
    char* gcallerName;

    GetReturnAddress(&caller);
    callerName = func_0011A330(arg5);
    if (D_00307D7C != 0) {
        gcallerName = func_0011A330(D_00307D7C);
    } else {
        gcallerName = D_005699E8;
    }

    sourceName = func_0011A330(caller);
    sprintf(message, D_00569B18, sourceName, arg1, arg2, arg3, callerName, arg5, gcallerName, D_00307D7C,
            arg4 ? arg4 : D_005699E8);
    func_0011FEC8(message, buffer);

    if (arg0) {
        func_00103828();
        Mem_Dump(0);

        sprintf(message, D_00569B70, arg2, arg3, callerName, arg5, gcallerName, D_00307D7C, arg4 ? arg4 : D_005699E8);
        func_0011FEC8(message, buffer);

        sprintf(message, D_00569BA0, sourceName, arg1);
        func_00179058(arg0 == 2, message, buffer);
    }
}

void func_00120080(s32 arg0, s32 arg1, s32 arg2, s32 arg3, const char* format, s32 arg5, ...) {
    char message[0x400];
    va_list args;

    va_start(args, arg5);
    vsprintf(message, format, args);
    va_end(args);
    func_0011FED0(arg0, arg1, arg2, arg3, message, arg5);
}

void func_00120108(s8* format, ...) {
    char message[0x400];
    va_list args;

    va_start(args, format);
    vsprintf(message, format, args);
    va_end(args);

    printf(message);
}

void func_00120150(s8* format, ...) {
    char raw[0x400];
    char message[0x400];
    va_list args;

    va_start(args, format);
    vsprintf(raw, format, args);
    va_end(args);

    func_0011FE00(raw, message);
    printf(message);
}
