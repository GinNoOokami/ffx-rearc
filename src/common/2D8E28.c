#include <string.h>
#include <stdio.h>
#include <sdk/libcdvd.h>
#include <sdk/sifdev.h>
#include <sdk/sifrpc.h>

#include "common.h"
#include "common/tklib.h"
#include "lib/sasa.h"

typedef struct {
    /* 0x00 */ s8 debugOnly;    // load only in debug mode (D_00565DF0)
    /* 0x01 */ s8 unk1;         // set for dev9/atad/hdd/pfs; not read by func_002D9028
    /* 0x02 */ s8 hostRoot;     // with D_00565DF2: "host0:%s.irx" instead of the project irx dir
    /* 0x03 */ s8 hostOverride; // with D_00565DF3: load from host0: even in a disc build
    /* 0x04 */ s8 hddLevel;     // > 0: skipped when HDD is off; on failure 1 turns HDD off
    /* 0x05 */ s8 retries;      // load attempts; < 0 = retry forever with a busy-wait
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ const char* name; // "usbd", "hdd", ...
    /* 0x0C */ const char* args; // '\n'-separated, or NULL (see func_002D8FB8)
} ModuleTableEntry;

extern ModuleTableEntry D_00565CC8[12]; // module table (normal boot)
extern ModuleTableEntry D_00565D88[6];  // module table (demo boot)
extern s32 D_00565DE8;                  // loaded IOP modules: bit i = module table entry i (set by func_002D9028)
extern s32 D_00565DEC;                  // HDD enabled (JP region only)
extern s8 D_00565DF0;                   // debug mode (USB mouse, dev kit module); only settable in a dev build
extern s8 D_00565DF1;                   // reboot the IOP with IOPRP234.IMG
extern s8 D_00565DF2;
extern s8 D_00565DF3;
extern s8 D_00565DF5; // sceCdMmode media: 0 = DVD (2), else CD (1)

extern char D_00575F98[];   // "cdrom0:\\FFXDEMO\\"
extern char D_00575FB0[];   // "cdrom0:\\"
extern char D_00575FC0[];   // "%s%s"
extern char D_00575FC8[];   // "IOPRP234.IMG;1"
extern char D_00575FD8[];   // "host0:%s.irx"
extern char D_00575FE8[];   // "host0:/ffx/proj/prog/irx/%s.irx"
extern char D_00576008[];   // "%s%s.irx;1"
extern const s8 D_00576029; // dev build: load IOP modules from host0: instead of cdrom0:

// 0x02031978: dev kit RAM (past the 32 MB of retail RAM)
void func_2031978(void);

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

// Returns loaded IOP modules
s32 func_002D8F48(void) { return D_00565DE8; }

// Returns whether HDD is enabled
s32 func_002D8F58(void) { return D_00565DEC; }

// Sets the HDD-enable flag: JP region only, unless D_00567AB3 is set
void func_002D8F68(void) {
    s32 enabled = 1;

    if (GetGameRegion() == GAME_REGION_JP) {
        if (func_002D9510()) {
            enabled = 0;
        }
    } else {
        enabled = 0;
    }

    printf("HDD Enable:%d\n", enabled);
    D_00565DEC = enabled;
}

// Copies a module argument string, turning each '\n' into '\0' (the NUL-separated list
// sceSifLoadModule takes). Returns the list's size including the final '\0', 0 for no arguments
s32 func_002D8FB8(char* dst, const char* src) {
    s32 len;
    u8 c;

    if (src == NULL) {
        *dst = '\0';
        return 0;
    }

    len = strlen(src) + 1;
    do {
        u8 out;

        c = *src++;
        out = (c != '\n') ? c : '\0';
        *dst++ = out;
    } while (c != '\0');

    return len;
}

// Boots the IOP side: optionally reboots it with the disc's IOPRP image, then loads the IOP modules
// from the module table (disc, or host0: in a dev build) and records which ones loaded.
void func_002D9028(void) {
    char file[0x40];
    char argBuf[0x100];
    s32 argLen;
    s8* args;
    ModuleTableEntry* table;
    ModuleTableEntry* entry;
    s32 hddEnabled;
    const char* dir;
    s32 retries;
    s8 hddUsable;
    s32 count;
    s32 result;
    s32 i;

    func_002D8F68();
    if (func_001244C0()) {
        dir = D_00575F98;
    } else {
        dir = D_00575FB0;
    }

    if (func_002D8F58()) {
        hddUsable = 1;
        hddEnabled = 1;
    } else {
        hddEnabled = 0;
        hddUsable = 0;
    }

    sceSifInitRpc(0);
    sceCdInit(SCECdINIT);
    sprintf(file, D_00575FC0, dir, D_00575FC8);

    if (D_00576029 == 0) {
        if (D_00565DF1 != 0) {
            while (sceSifRebootIop(file) == 0) {
            }
            while (sceSifSyncIop() == 0) {
            }

            sceSifInitRpc(0);
            sceCdInit(SCECdINIT);
        }

        if (D_00565DF5 == 0) {
            sceCdMmode(SCECdDVD);
        } else {
            sceCdMmode(SCECdCD);
        }

        sceFsReset();
    }

    D_00565DE8 = 0;
    if (func_001244C0() != 0) {
        count = 6;
        table = D_00565D88;
    } else {
        count = 12;
        table = D_00565CC8;
    }

    for (i = 0; i < count; i++) {
        entry = &table[i];
        retries = entry->retries;
        if ((D_00565DF0 != 0 || entry->debugOnly == 0) && (entry->hddLevel <= 0 || hddEnabled != 0)) {
            if ((entry->hostOverride != 0 && D_00565DF3 != 0) || D_00576029 != 0) {
                if (entry->hostRoot != 0 && D_00565DF2 != 0) {
                    sprintf(file, D_00575FD8, entry->name);
                } else {
                    sprintf(file, D_00575FE8, entry->name);
                }
            } else {
                char* p;

                // Disc file names are upper case (ISO 9660); the table's are lower case.
                sprintf(file, D_00576008, dir, entry->name);
                for (p = file + strlen(dir); *p != '\0'; p++) {
                    if ('a' <= *p && *p <= 'z') {
                        *p -= 'a' - 'A';
                    }
                }
            }

            argLen = func_002D8FB8(argBuf, entry->args);
            args = (argLen == 0) ? NULL : argBuf;

            while (1) {
                result = sceSifLoadModule(file, argLen, args);
                if (result >= 0) {
                    break;
                }

                if (retries < 0) {
                    // Reuses the table index: after this pause a successful load sets bit
                    // 100000 & 31 = 0 and the table walk ends.
                    for (i = 0; i < 100000; i++) {
                    }
                    continue;
                }

                if (retries > 0) {
                    retries--;
                }
                if (retries != 0) {
                    continue;
                }

                // Out of attempts: a failed dev9/atad stops the rest of the HDD chain.
                if (entry->hddLevel == 1) {
                    hddEnabled = 0;
                    hddUsable = 0;
                }
                if (entry->hddLevel != 0) {
                    hddUsable = 0;
                }
                break;
            }

            if (result >= 0) {
                D_00565DE8 |= 1 << i;
            }
        }
    }

    func_00166098();
    func_00164A50(hddUsable); // no prototype: a void one changes this function's codegen

    if (D_00565DF0 != 0) {
        func_2031978();
    }
}

s32 func_002D93C0(void) { return D_00576029 && D_00565DF0; }

s32 func_002D93E8(void) { return D_00576029; }

s32 func_002D93F8(void) { return D_00565DF0; }

// Sets debug mode (non-zero → 1). Only takes effect in a dev build
void func_002D9408(s32 enabled) {
    if (D_00576029) {
        if (enabled != 0) {
            enabled = 1;
        }
        D_00565DF0 = enabled;
    }
}
