#include <string.h>
#include <stdio.h>
#include <sdk/libcdvd.h>
#include <sdk/sifdev.h>
#include <sdk/sifrpc.h>

#include "common.h"
#include "common/tklib.h"

typedef struct {
    /* 0x00 */ s8 debugOnly;    // load only in debug mode (ffx_debugmode)
    /* 0x01 */ s8 unk1;         // set for dev9/atad/hdd/pfs; not read by TkSg_IOPInit
    /* 0x02 */ s8 hostRoot;     // with ffx_loadlocalsoundirx: "host0:%s.irx" instead of the project irx dir
    /* 0x03 */ s8 hostOverride; // with ffx_loadirxfrompc: load from host0: even in a disc build
    /* 0x04 */ s8 hddLevel;     // > 0: skipped when HDD is off; on failure 1 turns HDD off
    /* 0x05 */ s8 retries;      // load attempts; < 0 = retry forever with a busy-wait
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ const char* name; // "usbd", "hdd", ...
    /* 0x0C */ const char* args; // '\n'-separated, or NULL (see func_002D8FB8)
} ModuleTableEntry;

extern s32 siffilemask;
extern s32 hddenableflag;

extern const s8 ffx_pcmode; // dev build: load IOP modules from host0: instead of cdrom0:

// 0x02031978: dev kit RAM (past the 32 MB of retail RAM)
void func_2031978(void);

s32 TkGetSifStatus(void) { return siffilemask; }

s32 FFXGetHddEnable(void) { return hddenableflag; }

// Sets the HDD-enable flag: JP region only, and not in Asia mode
static void func_002D8F68(void) {
    s32 enabled = 1;

    if (FFXGetLang() == GAME_REGION_JP) {
        if (FFXGetAsiaMode()) {
            enabled = 0;
        }
    } else {
        enabled = 0;
    }

    printf("HDD Enable:%d\n", enabled);
    hddenableflag = enabled;
}

// Copies a module argument string, turning each '\n' into '\0' (the NUL-separated list
// sceSifLoadModule takes). Returns the list's size including the final '\0', 0 for no arguments
static s32 func_002D8FB8(char* dst, const char* src) {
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

char D_00565CB0[] = "-o\n1";
char D_00565CB8[] = "-m\n1\n-o\n1\n-n\n8";

ModuleTableEntry D_00565CC8[12] = {
    // module table (normal boot)
    {1, 0, 0, 0, 0, -1, {}, "usbd", NULL},      {1, 0, 0, 0, 0, -1, {}, "sg_mouse", NULL},
    {0, 0, 0, 0, 0, -1, {}, "sio2man", NULL},   {0, 0, 0, 0, 0, -1, {}, "padman", NULL},
    {0, 0, 0, 0, 0, -1, {}, "mcman", NULL},     {0, 0, 0, 0, 0, -1, {}, "mcserv", NULL},
    {0, 1, 1, 0, 1, 3, {}, "dev9", NULL},       {0, 1, 1, 0, 1, 3, {}, "atad", NULL},
    {0, 1, 1, 0, 2, -1, {}, "hdd", D_00565CB0}, {0, 1, 1, 0, 2, -1, {}, "pfs", D_00565CB8},
    {0, 0, 0, 0, 0, -1, {}, "libsd", NULL},     {0, 0, 1, 1, 0, -1, {}, "iopsound", NULL},
};

ModuleTableEntry D_00565D88[6] = {
    // module table (demo boot)
    {1, 0, 0, 0, 0, -1, {}, "usbd", NULL},    {1, 0, 0, 0, 0, -1, {}, "sg_mouse", NULL},
    {0, 0, 0, 0, 0, -1, {}, "sio2man", NULL}, {0, 0, 0, 0, 0, -1, {}, "padman", NULL},
    {0, 0, 0, 0, 0, -1, {}, "libsd", NULL},   {0, 0, 1, 1, 0, -1, {}, "iopsound", NULL},
};

s32 siffilemask = 0;      // loaded IOP modules: bit i = module table entry i (set by TkSg_IOPInit)
s32 hddenableflag = 0;    // HDD enabled (JP region only)
s8 ffx_debugmode = 0;     // debug mode (USB mouse, dev kit module); only settable in a dev build
s8 ffx_replaceiopimg = 1; // reboot the IOP with IOPRP234.IMG
s8 ffx_loadlocalsoundirx = 0;
s8 ffx_loadirxfrompc = 0;
s8 ffx_hddmode = 0;
s8 ffx_cdmode = 0; // sceCdMmode media: 0 = DVD (2), else CD (1)

// Boots the IOP side: optionally reboots it with the disc's IOPRP image, then loads the IOP modules
// from the module table (disc, or host0: in a dev build) and records which ones loaded.
void TkSg_IOPInit(void) {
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
    if (TkGetTGS()) {
        dir = "cdrom0:\\FFXDEMO\\";
    } else {
        dir = "cdrom0:\\";
    }

    if (FFXGetHddEnable()) {
        hddUsable = 1;
        hddEnabled = 1;
    } else {
        hddEnabled = 0;
        hddUsable = 0;
    }

    sceSifInitRpc(0);
    sceCdInit(SCECdINIT);
    sprintf(file, "%s%s", dir, "IOPRP234.IMG;1");

    if (ffx_pcmode == 0) {
        if (ffx_replaceiopimg != 0) {
            while (sceSifRebootIop(file) == 0) {
            }
            while (sceSifSyncIop() == 0) {
            }

            sceSifInitRpc(0);
            sceCdInit(SCECdINIT);
        }

        if (ffx_cdmode == 0) {
            sceCdMmode(SCECdDVD);
        } else {
            sceCdMmode(SCECdCD);
        }

        sceFsReset();
    }

    siffilemask = 0;
    if (TkGetTGS() != 0) {
        count = 6;
        table = D_00565D88;
    } else {
        count = 12;
        table = D_00565CC8;
    }

    for (i = 0; i < count; i++) {
        entry = &table[i];
        retries = entry->retries;
        if ((ffx_debugmode != 0 || entry->debugOnly == 0) && (entry->hddLevel <= 0 || hddEnabled != 0)) {
            if ((entry->hostOverride != 0 && ffx_loadirxfrompc != 0) || ffx_pcmode != 0) {
                if (entry->hostRoot != 0 && ffx_loadlocalsoundirx != 0) {
                    sprintf(file, "host0:%s.irx", entry->name);
                } else {
                    sprintf(file, "host0:/ffx/proj/prog/irx/%s.irx", entry->name);
                }
            } else {
                char* p;

                // Disc file names are upper case (ISO 9660); the table's are lower case.
                sprintf(file, "%s%s.irx;1", dir, entry->name);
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
                siffilemask |= 1 << i;
            }
        }
    }

    func_00166098();
    func_00164A50(hddUsable); // no prototype: a void one changes this function's codegen

    if (ffx_debugmode != 0) {
        func_2031978();
    }
}
