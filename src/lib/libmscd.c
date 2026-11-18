#include <sdk/eekernel.h>
#include <stdio.h>
#include <string.h>
#include <sdk/sifdev.h>
#include <sdk/libcdvd.h>
#include <stdarg.h>

#include "common.h"
#include "lib/decode.h"
#include "extern.h"
#include "lib/libmscd.h"
#include "mem.h"
#include "lib/read_debug.h"
#include "lib/sa_task.h"
#include "common/tklib.h"
#include "common/2D19F8.h"
#include "common/2D3A08.h"
#include "common/2D8658.h"
#include "common/2D8E28.h"
#include "common/2D93C0.h"
#include "common/2D9430.h"
#include "lib/movie.h"
#include "lib/sasa.h"

#define DBG_LINE_SIZE 40
#define DBG_LINE_COUNT 128

#define SCRATCH_BUFF_SIZE 0x1800

#define TBL_ENTRY_SIZE_MASK 0x3FFFFF
#define TBL_ENTRY_COMPRESSED_FLAG 0x400000
#define TBL_ENTRY_EMPTY_FLAG 0x800000

typedef enum {
    DBG_OUT_NONE,
    DBG_OUT_LOG_FILE,
    DBG_OUT_LOG_MEMORY,
    DBG_OUT_STREAM_FFXDEBUG,
    DBG_OUT_STREAM_FILE
} DebugOutLogMode;

typedef struct {
    /* 0x0 */ u32 file_tbl_lsn;   // CDROM.MDG LSN
    /* 0x4 */ u32 file_tbl_size;  // CDROM.MDG size
    /* 0x8 */ u32 group_tbl_lsn;  // CDROM.FID LSN
    /* 0xC */ u32 group_tbl_size; // CDROM.FID size
} Unk0030DA88;

extern SaTask* read_task_buff;

s32 CdReadPoll(void);
void ReadQEntryRead(SaFile*, ReadQEntry*, s32);
void ReadQEntrySeek(SaFile*, ReadQEntry*, s32);
s32 ReadQFilePartAdd(s32 id, void* buffer, s32 arg2, u32 size, void* callback, ReadQEntry* arg5);
void ReadSpinSet(s32);
s32 ReadQSeekAdd(s32 lsn, s32 group, s32 no);
void SaFileModeSet(s32 mode);

extern s32 read_q_req_no; // Always wraps around to 1, not 0 for some reason
extern s8 D_0030DA7C;
extern s8 D_0030DA7E;
extern s8 sa_file_read_init;
extern s32 last_read_ticks;
extern s32 last_read_size;
extern Unk0030DA88 demo_desc;
extern sceCdRMode read_mode;
extern sceCdRMode retry_mode;

extern s8 D_0030DAA4;
extern s8 disc_check;
extern s32 cd_retry_cnt;
extern s32 lsn_base;
extern s32 ex_file_cnt;
extern char D_0030DAB8[];
extern s8 D_0030DAC1;
extern s32 D_0030DAC4;
extern s32 dbg_line_index; // ring buffer index
extern s8 dbg_pending;     // dirty flag
extern s8 dbg_out_mode;
extern s8 dbg_filter_mode; // 1: print only lines starting with dbg_filter; 0: only lines that don't
extern s8 dbg_printf_hooked;
extern char* disc_id;

// rodata string literals
extern char D_0056B720[]; // "libmscd.c"
extern char D_0056B730[]; // "PcFileTblSet  DVD MODE ONLY"
extern char D_0056B750[]; // "PCload  DVD MODE ONLY"
extern char D_0056B768[]; // "pfs0:/ex/%s"
extern char D_0056B778[]; // "sa_file_read_init!=0"
extern char D_0056B790[]; // "q_cnt != READ_Q_CNT"
extern char D_0056B7A8[]; // "HDD FILE"
extern char D_0056B7B8[]; // "DVD FILE"
extern char D_0056B7C8[]; // "movie running"
extern char D_0056B7E0[]; // "name=%s.module=%d.num=%d"
extern char D_0056B800[]; // "read_task_buff != NULL"
extern char D_0056B818[]; // "0"
extern char D_0056B820[]; // "sa_file_read_init==0"
extern char D_0056B838[]; // "pfs0:cdrom.mdg"
extern char D_0056B848[]; // "hdd err"
extern char D_0056B850[]; // "hdd file open err pfs0:cdrom.mdg\n"
extern char D_0056B878[]; // "pfs0:cdrom.fid"
extern char D_0056B888[]; // "hdd file open err pfs0:cdrom.fid\n"
extern char D_0056B8B0[]; // "pfs0:sizetbl.bin"
extern char D_0056B8C8[]; // "hdd file open err pfs0:sizetbl.bin\n"
extern char D_0056B8F0[]; // "pfs0:modulesize.bin"
extern char D_0056B908[]; // "hdd file open err pfs0:modulesize.bin\n"
extern char D_0056B930[]; // "hdd mount err\n"
extern char D_0056B940[]; // "host:printf.log"
extern char D_0056B950[]; // "FFXDEBUG"

extern void* module_size_tbl;
extern u8 D_00591AD0[0x4000];
extern char* scratch_buff;
extern s32 cd_read_lsn;
extern s32 cd_read_size;
extern void* cd_read_buff;
extern sceCdRMode cd_read_mode;
extern u8* size_tbl;
extern ExFile* ex_file_tbl; // 512 allocated
extern char D_00595AF0[];
extern char dbg_line_buff[DBG_LINE_COUNT][DBG_LINE_SIZE]; // ring buffer
extern char dbg_filter[];

s32 ModuleSizeTblNoGet(void) {
    if (func_001BD228() == 0) {
        switch (FFXGetLang()) {
        case GAME_REGION_DE:
            return ModuleSizeTblNoGetDe();
        case GAME_REGION_FR:
            return ModuleSizeTblNoGetFr();
        case GAME_REGION_IT:
            return ModuleSizeTblNoGetIt();
        case GAME_REGION_ES:
            return ModuleSizeTblNoGetEs();
        case GAME_REGION_UK:
            return ModuleSizeTblNoGetUk();
        default:
        case GAME_REGION_JP:
            return ModuleSizeTblNoGetJp();
        case GAME_REGION_US:
            return ModuleSizeTblNoGetUs();
        }
    }
    return ModuleSizeTblNoGetUs();
}

s32 SizeTblNoGet(void) {
    if (func_001BD228() == 0) {
        switch (FFXGetLang()) {
        case GAME_REGION_DE:
            return SizeTblNoGetDe();
        case GAME_REGION_FR:
            return SizeTblNoGetFr();
        case GAME_REGION_IT:
            return SizeTblNoGetIt();
        case GAME_REGION_ES:
            return SizeTblNoGetEs();
        case GAME_REGION_UK:
            return SizeTblNoGetUk();
        default:
        case GAME_REGION_JP:
            return SizeTblNoGetJp();
        case GAME_REGION_US:
            return SizeTblNoGetUs();
        }
    }
    return SizeTblNoGetUs();
}

s32 func_00162778(void) {
    if (func_001BD228() == 0) {
        switch (FFXGetLang()) {
        case GAME_REGION_DE:
            return func_00171E38();
        case GAME_REGION_FR:
            return func_00171CD0();
        case GAME_REGION_IT:
            return func_00171D18();
        case GAME_REGION_ES:
            return func_00171E80();
        case GAME_REGION_UK:
            return func_00171DA8();
        default:
        case GAME_REGION_JP:
            return func_00171D60();
        case GAME_REGION_US:
            return func_00171DF0();
        }
    }
    return func_00171DF0();
}

s32 FileTblLsnGet(void) {
    if (func_001BD228() == 0) {
        switch (FFXGetLang()) {
        case GAME_REGION_DE:
            return FileTblLsnGetDe();
        case GAME_REGION_FR:
            return FileTblLsnGetFr();
        case GAME_REGION_IT:
            return FileTblLsnGetIt();
        case GAME_REGION_ES:
            return FileTblLsnGetEs();
        case GAME_REGION_UK:
            return FileTblLsnGetUk();
        default:
        case GAME_REGION_JP:
            return FileTblLsnGetJp();
        case GAME_REGION_US:
            return FileTblLsnGetUs();
        }
    }
    return FileTblLsnGetUs();
}

s32 GroupTblLsnGet(void) {
    if (func_001BD228() == 0) {
        switch (FFXGetLang()) {
        case GAME_REGION_DE:
            return GroupTblLsnGetDe();
        case GAME_REGION_FR:
            return GroupTblLsnGetFr();
        case GAME_REGION_IT:
            return GroupTblLsnGetIt();
        case GAME_REGION_ES:
            return GroupTblLsnGetEs();
        case GAME_REGION_UK:
            return GroupTblLsnGetUk();
        default:
        case GAME_REGION_JP:
            return GroupTblLsnGetJp();
        case GAME_REGION_US:
            return GroupTblLsnGetUs();
        }
    }
    return GroupTblLsnGetUs();
}

s32 FileTblSizeGet(void) {
    if (func_001BD228() == 0) {
        switch (FFXGetLang()) {
        case GAME_REGION_DE:
            return FileTblSizeGetDe();
        case GAME_REGION_FR:
            return FileTblSizeGetFr();
        case GAME_REGION_IT:
            return FileTblSizeGetIt();
        case GAME_REGION_ES:
            return FileTblSizeGetEs();
        case GAME_REGION_UK:
            return FileTblSizeGetUk();
        default:
        case GAME_REGION_JP:
            return FileTblSizeGetJp();
        case GAME_REGION_US:
            return FileTblSizeGetUs();
        }
    }
    return FileTblSizeGetUs();
}

s32 func_00162A78(void) {
    if (func_001BD228() == 0) {
        switch (FFXGetLang()) {
        case GAME_REGION_DE:
            return func_00171E58();
        case GAME_REGION_FR:
            return func_00171CF0();
        case GAME_REGION_IT:
            return func_00171D38();
        case GAME_REGION_ES:
            return func_00171EA0();
        case GAME_REGION_UK:
            return func_00171DC8();
        default:
        case GAME_REGION_JP:
            return func_00171D80();
        case GAME_REGION_US:
            return func_00171E10();
        }
    }
    return func_00171E10();
}

s32 GroupTblSizeGet(void) {
    if (func_001BD228() == 0) {
        switch (FFXGetLang()) {
        case GAME_REGION_DE:
            return GroupTblSizeGetDe();
        case GAME_REGION_FR:
            return GroupTblSizeGetFr();
        case GAME_REGION_IT:
            return GroupTblSizeGetIt();
        case GAME_REGION_ES:
            return GroupTblSizeGetEs();
        case GAME_REGION_UK:
            return GroupTblSizeGetUk();
        default:
        case GAME_REGION_JP:
            return GroupTblSizeGetJp();
        case GAME_REGION_US:
            return GroupTblSizeGetUs();
        }
    }
    return GroupTblSizeGetUs();
}

s32 func_00162BF8(void) {
    if (func_001BD228() == 0) {
        switch (FFXGetLang()) {
        case GAME_REGION_DE:
            return func_00171E68();
        case GAME_REGION_FR:
            return func_00171D00();
        case GAME_REGION_IT:
            return func_00171D48();
        case GAME_REGION_ES:
            return func_00171EB0();
        case GAME_REGION_UK:
            return func_00171DD8();
        default:
        case GAME_REGION_JP:
            return func_00171D90();
        case GAME_REGION_US:
            return func_00171E20();
        }
    }
    return func_00171E20();
}

void DiscCheckSet(s8 arg0) { disc_check = arg0; }

// Allocates the ex-file table (512 entries), zeroes it and resets ex_file_cnt.
void ExFileTblInit(void) {
    ex_file_cnt = 0;
    ex_file_tbl = (ExFile*)Mem_Alloc(512 * sizeof(ExFile), 10, D_0056B720, 515);
    memset(ex_file_tbl, 0, 512 * sizeof(ExFile));
}

void PcFileTblSet(const char* path) { movie_err(D_0056B730, D_0056B720, 524); }

void* PCload(const char* path, s32* unused) { movie_err(D_0056B750, D_0056B720, 529); }

// Returns scratch_buff, the 0x1800-byte buffer used for partial sectors and for unpacking.
char* ScratchBuffGet(void) { return scratch_buff; }

void func_00162D58(void) {
    switch ((s8)D_0030DAB4) {
    case 1:
        ReadQEntryUnpack(D_0057C700);
        D_0030DAB4 = 0;
        break;
    case 3:
        func_00166878();
        D_0030DAB4 = 0;
        break;
    }
}

void func_00162DC0(void) { TkRegistBGThreadFunc(func_00162D58); }

SaFile* SaFileGet(void) { return &sa_file; }

// Resets read queue slot index to an empty read request (and its path, in host mode).
void ReadQEntryClear(s32 arg0) {
    if (sa_file.mode == 0) {
        *read_q_path[arg0] = 0;
    }

    read_q[arg0].no = 0;
    read_q[arg0].buffer = NULL;
    read_q[arg0].size = 0;
    read_q[arg0].type = READ_Q_TYPE_READ;
    read_q[arg0].active = 0;
    read_q[arg0].req_no = 0;
    read_q[arg0].cancel = 0;
    read_q[arg0].compressed = 0;
}

// Clears every read queue slot and the state of the read in progress (sa_file slot unk64).
void ReadQInit(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        ReadQEntryClear(i);
    }

    D_0030DA7C = 0;
    cd_read_lsn = 0;
    cd_read_size = 0;
    last_read_ticks = 0;
    last_read_size = 0;
    cd_read_buff = NULL;
    read_q_req_no = 0;

    func_0015B330();
}

s32 FileSizeGet(s32 id) {
    s32 index = sa_file.id_base + id;
    s32 offset = index * 3;
    s32 size;
    u8* data;

    size = ExFileSizeGet(sa_file.group, id);
    if (size == 0) {
        u32 entry = sa_file.file_tbl[index];
        if (!(entry & TBL_ENTRY_EMPTY_FLAG)) {
            if (entry & TBL_ENTRY_COMPRESSED_FLAG) {
                data = size_tbl + offset;
                size = data[0];
                size += data[1] << 8;
                size += data[2] << 16;
                size *= 8;
            } else {
                u32 curr = entry & TBL_ENTRY_SIZE_MASK;
                u32 next = sa_file.file_tbl[index + 1] & TBL_ENTRY_SIZE_MASK;
                size = ((next - curr) * 2048) - ((entry >> 24) * 8);
            }
        }
        return size;
    }
    // No return when the override hook returns nonzero: its result is still in v0
}

s32 GroupFileSizeGet(s32 arg0, s32 id) {
    s32 index = sa_file.group_tbl[arg0] + id;
    s32 offset = index * 3;
    s32 size;
    u8* data;

    size = ExFileSizeGet(arg0, id);
    if (size == 0) {
        u32 entry = sa_file.file_tbl[index];
        if (!(entry & TBL_ENTRY_EMPTY_FLAG)) {
            if (entry & TBL_ENTRY_COMPRESSED_FLAG) {
                data = size_tbl + offset;
                size = data[0];
                size += data[1] << 8;
                size += data[2] << 16;
                size *= 8;
            } else {
                u32 curr = entry & TBL_ENTRY_SIZE_MASK;
                u32 next = sa_file.file_tbl[index + 1] & TBL_ENTRY_SIZE_MASK;
                size = ((next - curr) * 2048) - ((entry >> 24) * 8);
            }
        }
        return size;
    }
    // No return when the override hook returns nonzero: its result is still in v0
}

s32 FileDiscSizeGet(s32 id) {
    s32 index = sa_file.id_base + id;
    u32 entry = sa_file.file_tbl[index];
    s32 size = 0;

    if (!(entry & TBL_ENTRY_EMPTY_FLAG)) {
        u32 curr = entry & TBL_ENTRY_SIZE_MASK;
        u32 next = sa_file.file_tbl[index + 1] & TBL_ENTRY_SIZE_MASK;
        size = ((next - curr) * 2048) - ((entry >> 24) * 8);
    }
    return size;
}

s32 FileCompressedGet(s32 id) {
    u32 entry = sa_file.file_tbl[sa_file.id_base + id];
    if (!(entry & TBL_ENTRY_EMPTY_FLAG)) {
        if (entry & TBL_ENTRY_COMPRESSED_FLAG) {
            return 1;
        }
    }
    return 0;
}

s32 TblLsnGet(s32 arg0) { return (sa_file.file_tbl[arg0] & TBL_ENTRY_SIZE_MASK) + lsn_base; }

u32 GroupFileLsnGet(s32 arg0, s32 arg1) { return TblLsnGet(sa_file.group_tbl[arg0] + arg1); }

s32 FileLsnGet(s32 id) { return TblLsnGet(sa_file.id_base + id); }

void func_001631C0(s8 arg0) { D_0030DAA4 = arg0; }

// Records the read in cd_read_* and starts sceCdRead of size bytes at lsn (no wait).
// Returns sceCdRead's result.
s32 CdReadStart(s32 lsn, s32 size, void* buffer, sceCdRMode* mode) {
    s32 sectors;
    D_0030DAA4 = 0;
    cd_retry_cnt = 0;

    cd_read_lsn = lsn;
    cd_read_size = size;
    cd_read_buff = buffer;
    cd_read_mode = *mode;

    func_0015B330();

    sectors = size / 2048;
    FlushCache(0);
    return sceCdRead(lsn, sectors, buffer, mode);
}

s32 func_00163290(void) {
    if (D_0030DAA4 != 0) {
        return func_0020D378();
    }
    // no return on this path: a void function or a return value here compiles to a tail jump
}

// After the disc lid was opened: waits for the drive, then re-reads a sector until its first 32 bytes
// match disc_id (same disc). Returns 1 if the lid wasn't opened or there is no ID, else 0.
// gotos: gcc 2.95 moves a loop's test to the bottom if a break/condition exits it near the top, but the
// inner wait loop keeps its test at the top; no break/continue shape found matches, these gotos do.
s32 DiscCheck(void) {
    u32 lsn;
    s32 result;

    if (sceCdStatus() == SCECdStatShellOpen) {
    restart:
        while (1) {
            if (sceCdDiskReady(DiskReadyNoWait) == SCECdComplete && sceCdStatus() != SCECdStatShellOpen) {
            read:
                if (disc_check == 0) {
                    return 0;
                }
                if (disc_id == NULL) {
                    return 1;
                }

                task_wait(1);
                func_0015B330();

                lsn = GroupFileLsnGet(1, 1);
                FlushCache(0);
                if (sceCdRead(lsn, 1, scratch_buff, &read_mode) == 0) {
                    goto restart;
                }

                while ((result = func_0015B830()) != 0) {
                    if (result != -1) {
                        goto restart;
                    }
                    task_wait(1);
                }

                FlushCache(0);
                scratch_buff[32] = '\0';
                if (memcmp(scratch_buff, disc_id, 32) == 0) {
                    return 0;
                }

                while (1) {
                    if (sceCdDiskReady(DiskReadyNoWait) == SCECdComplete) {
                        if (sceCdStatus() == SCECdStatShellOpen) {
                            goto restart;
                        }
                        goto read;
                    }
                    task_wait(1);
                }
            }

            D_0030DAA4 = 1;
            task_wait(1);
        }
    }
    return 1;
}

// Blocking read: uses the HDD copy if there is one, else reads the disc with retries, switching to
// retry_mode after repeated failures. Returns 1.
s32 CdReadRetry(s32 lsn, s32 size, void* buffer, sceCdRMode* mode, s32 group) {
    s32 sectors;
    s32 found;
    s32 retry;
    s32 tries;
    s32 wait;
    s32 i;

    while (func_002D6418() != 0) {
        task_wait(1);
    }

    cd_read_lsn = lsn;
    cd_read_size = size;
    cd_read_buff = buffer;
    cd_read_mode = *mode;
    sectors = size / 2048;
    found = func_00165F30(group);

    if (ffx_hddmode != 0 && found != 0) {
        func_0015B330();
        func_00166650(lsn, buffer, sectors * 2048, group);
        if (func_00165EB8() == 0) {
            return 1;
        }

        ffx_hddmode = 0;
        func_00125B40();
    }

    cd_retry_cnt = 0;
    D_0030DAA4 = 0;
    retry = 0;
    tries = 60;
    wait = 450;

    while (1) {
        for (i = 0; i < tries; i++) {
            if (sceCdDiskReady(DiskReadyNoWait) == SCECdComplete) {
                func_0015B330();
                FlushCache(0);

                if (sceCdRead(lsn, sectors, buffer, mode) == 1) {
                    for (i = 0; i < wait; i++) {
                        if (CdReadPoll() == 0) {
                            return 1;
                        }
                        task_wait(1);
                    }
                    break;
                }
            }
            DiscCheck();
            cd_retry_cnt++;
            D_0030DAA4 = 2;
            task_wait(1);
        }

        sceCdBreak();
        D_0030DAA4 = 2;
        task_wait(1);

        if (retry > 2) {
            wait = 600;
            tries = 120;

            for (i = 0; i < 60; i++) {
                if (sceCdStandby() != 0) {
                    break;
                }
                task_wait(1);
            }

            for (i = 0; i < 120; i++) {
                if (sceCdSync(1) == 0) {
                    break;
                }
                task_wait(1);
            }

            mode = &retry_mode;
            continue;
        }
        retry++;
    }
}

// Polls the read in progress: 0 = done, 1 = busy (or restarted with retry_mode after an error),
// -1 = error with the drive not ready.
s32 CdReadPoll(void) {
    s32 status = func_0015B830();

    if (status == 0) {
        return 0;
    }

    if (status == -1) {
        return 1;
    }

    if (sceCdDiskReady(DiskReadyNoWait) != SCECdComplete) {
        return -1;
    }

    sceCdBreak();
    CdReadStart(cd_read_lsn, cd_read_size, cd_read_buff, &retry_mode);
    return 1;
}

// Unpacks a compressed entry in place: byte 0 = method (1/2), bytes 1-4 = unpacked size (LE).
// Input over 0x1800 bytes keeps its tail in scratch_buff and moves the rest to the end of the output.
void ReadQEntryUnpack(ReadQEntry* entry) {
    u8* buff = entry->buffer;
    u32 packedSize = entry->disc_size;
    s32 unpackedSize = DECODE_SIZE(buff);
    s32 headSize;
    u8* dst;
    s32 i;

    if (packedSize <= SCRATCH_BUFF_SIZE) {
        memcpy(scratch_buff, buff, packedSize);
        func_002548A0(buff, scratch_buff);
        return;
    }

    headSize = packedSize - SCRATCH_BUFF_SIZE;
    memcpy(scratch_buff, buff + headSize, SCRATCH_BUFF_SIZE);
    dst = buff + unpackedSize - 1;
    for (i = 0; i < headSize; i++) {
        *dst-- = buff[headSize - 1 - i];
    }

    dst++;
    switch (*dst) {
    case 1: // lz decoder, 2kb window
        func_00255C18(dst, buff, headSize, scratch_buff);
        return;
    case 2: // lz decoder, 4kb window
        func_00255DE8(dst, buff, headSize, scratch_buff);
        return;
    default:
        return;
    }
}

void ReadQCallbackCall(ReadQEntry* arg0) { SPAD_CALL(D_00591AD0, 0x4000, arg0->callback, arg0); }

// Not matching yet. The C below has the target's behaviour without gotos; it compiles to 257 words
// (target 244).
// For compressed entries (entry->compressed, entry->size < size) the target reads the first
// sectors, tests the first data byte and, if it is nonzero, carries on in the generic read code:
// the long read joins at the `rest` test (0x163B68), the one-sector read at the FlushCache/memcpy
// tail (0x163BE4), so that path runs FlushCache twice (0x163AFC, 0x163BE8). The PC port's version
// (0x76E1C0) has the same flow.
// Here those continuations are written out a second time, the stored (first byte 0) paths set
// `stored` to skip the unpack, and a failed HDD read clears exFile to fall back to the disc. gcc
// keeps all of that: cross-jumping only merges identical code after register allocation, and the
// `stored`/exFile re-tests are not folded away. That is the 13 extra words.
// Gotos at the two joins plus one for the HDD exit give 245 words, but still differ: the target
// recomputes size / 2048 at the partial read (0x163B70), copies rest at the tail (0x163BEC) and
// keeps %hi(cur_task) in s8 for the whole function.
// Helpers are ruled out: this compiler won't inline a static inline function that ends in a call
// (memcpy), so they'd show up as calls. Compiler options are not the cause: the rest of
// read_debug.c (same library) matches with -O2 -G0, and -fno-cse-follow-jumps, the only option
// found that makes the division recompute, breaks two of those matches.
#ifndef NON_MATCHING
INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/libmscd", ReadQEntryRead);
#else
void ReadQEntryRead(SaFile* archive, ReadQEntry* entry, s32 index) {
    ExFile* exFile;
    s32 start;
    s32 size;
    s32 secs;
    s32 rest;
    s32 stored;

    if (archive->busy != 0) {
        return;
    }
    archive->busy_index = index;
    archive->busy = 1;
    archive->host_fd = 0;

    start = cur_task->ticks;
    size = entry->disc_size;

    exFile = ExFileFind(entry->group, entry->no);
    if (exFile != NULL) {
        sprintf(D_00595AF0, D_0056B768, exFile->name);
        func_00166798(D_00595AF0, entry->buffer, exFile->size, exFile->offset);
        if (func_00165EB8() != 0) {
            ffx_hddmode = 0;
            func_00125B40();
            exFile = NULL;
        }
    }

    if (exFile == NULL) {
        stored = 0;
        if (entry->compressed != 0 && entry->size < size) {
            size = entry->size + 5;
            secs = size / 2048;
            if (secs != 0 && size > 0) {
                CdReadRetry(entry->lsn, size, entry->buffer, &read_mode, entry->group);
                FlushCache(0);
                if (*(char*)entry->buffer == 0) {
                    memcpy(entry->buffer, (char*)entry->buffer + 5, secs * 2048);
                    size -= secs * 2048;
                    CdReadRetry(entry->lsn + secs, 0x800, scratch_buff, &read_mode, entry->group);
                    FlushCache(0);
                    memcpy((char*)entry->buffer + secs * 2048, scratch_buff, size - 5);
                    stored = 1;
                } else {
                    rest = size & 0x7FF;
                    if (rest != 0) {
                        CdReadRetry(entry->lsn + size / 2048, 0x800, scratch_buff, &read_mode, entry->group);
                        FlushCache(0);
                        memcpy((char*)entry->buffer + size - rest, scratch_buff, rest);
                    } else {
                        FlushCache(0);
                    }
                }
            } else {
                CdReadRetry(entry->lsn, 0x800, scratch_buff, &read_mode, entry->group);
                FlushCache(0);
                if (*scratch_buff == 0) {
                    memcpy(entry->buffer, scratch_buff + 5, size - 5);
                    stored = 1;
                } else {
                    rest = size & 0x7FF;
                    FlushCache(0);
                    memcpy((char*)entry->buffer + size - rest, scratch_buff, rest);
                }
            }
        } else if (size / 2048 != 0) {
            CdReadRetry(entry->lsn, entry->disc_size, entry->buffer, &read_mode, entry->group);
            rest = size & 0x7FF;
            if (rest != 0) {
                CdReadRetry(entry->lsn + size / 2048, 0x800, scratch_buff, &read_mode, entry->group);
                FlushCache(0);
                memcpy((char*)entry->buffer + size - rest, scratch_buff, rest);
            } else {
                FlushCache(0);
            }
        } else {
            CdReadRetry(entry->lsn, 0x800, scratch_buff, &read_mode, entry->group);
            rest = size & 0x7FF;
            FlushCache(0);
            memcpy((char*)entry->buffer + size - rest, scratch_buff, rest);
        }

        if (stored == 0 && entry->compressed != 0) {
            if (func_001244D0()->unk10 != 0) {
                while (D_0030DAB4 != 0) {
                    task_wait(1);
                }
                D_0057C700 = entry;
                D_0030DAB4 = 1;
                TkSignalSemaBGThread();
                while (D_0030DAB4 != 0) {
                    task_wait(1);
                }
            } else {
                ReadQEntryUnpack(entry);
            }
        }
    }

    last_read_size = cd_read_size;
    last_read_ticks = cur_task->ticks - start;
    if (entry->callback != NULL) {
        ReadQCallbackCall(entry);
    }
    archive->busy = 0;
    archive->host_fd = -1;
    archive->busy_index = -1;
    entry->active = 0;
    entry->req_no = 0;
}
#endif

// Seek request: if it is the only active entry, seeks to its LSN (up to 16 tries) and waits,
// breaking off when another request arrives. Then frees the entry.
void ReadQEntrySeek(SaFile* archive, ReadQEntry* entry, s32 index) {
    s32 count;
    s32 retry;
    s32 i;

    if (ffx_hddmode == 0) {
        archive->busy_index = index;

        count = 0;
        for (i = 0; i < READ_Q_CNT; i++) {
            if (read_q[i].active != 0) {
                count++;
            }
        }

        if (count == 1) {
            for (retry = 0; retry < 16; retry++) {
                if (sceCdSeek(entry->lsn) == 1) {
                    break;
                }
                task_wait(1);
            }

            if (retry != 16) {
                do {
                    count = 0;
                    for (i = 0; i < READ_Q_CNT; i++) {
                        if (read_q[i].active != 0) {
                            count++;
                        }
                    }

                    if (count != 1) {
                        while (sceCdBreak() == 0) {
                            task_wait(1);
                        }
                        break;
                    }

                    if (CdReadPoll() == 0) {
                        break;
                    }
                    task_wait(1);
                } while (1);
            }
        }
    }

    archive->busy_index = -1;
    archive->host_fd = -1;
    archive->busy = 0;
    entry->active = 0;
    entry->req_no = 0;
}

// Release read loop (sa_file.read_q_serve): serves the read queue forever, passing each active entry to ReadQEntryRead
// (READ_Q_TYPE_READ: read, or cancel if flagged) or ReadQEntrySeek (READ_Q_TYPE_SEEK), then waiting a frame.
void ReadQServe(void) {
    SaFile* archive = SaFileGet();
    ReadQEntry* entry;
    s32 i;
    s32 j;

    while (1) {
        for (i = 0; i < READ_Q_CNT; i++) {
            entry = &read_q[i];

            if (entry->active == 0) {
                continue;
            }

            switch (entry->type) {
            case READ_Q_TYPE_READ:
                if (entry->cancel != 0) {
                    while (sceCdBreak() == 0) {
                        task_wait(1);
                    }

                    entry->cancel = 0;
                    ReadQEntryClear(archive->busy_index);

                    for (j = 0; j < READ_Q_CNT; j++) {
                        if (read_q[j].active != 0) {
                            break;
                        }
                    }

                    if (j == READ_Q_CNT) {
                        archive->busy = 0;
                        archive->host_fd = -1;
                        func_0015B330();
                    }
                    archive->busy_index = -1;
                } else {
                    ReadQEntryRead(archive, entry, i);
                }
                break;

            case READ_Q_TYPE_SEEK:
                ReadQEntrySeek(archive, entry, i);
                break;
            }
        }

        task_wait(1);
    }
}

// Selects the archive group: file ids are then counted from its start in group_tbl.
// Returns the group's first id, or -1 if the group has no entry.
s16 GroupSet(s32 arg0) {
    s16 fid;

    if (sa_file_read_init == 0) {
        movie_err(D_0056B778, D_0056B720, 1332);
    }

    fid = sa_file.group_tbl[arg0];
    sa_file.group = arg0;
    sa_file.id_base = fid;
    if (fid < 0) {
        sa_file.id_base = 0;
        fid = -1;
    }
    return fid;
}

// Queues a read of file id (current group) into buffer; callback (if set) runs when it completes.
// Returns the request number.
// arg3 isn't a ReadQEntry: callers pass a small struct (often a local) whose +0xC..+0x18 are four
// words for the callback, e.g. func_001B06C8 -> callback func_001B0670 reads entry->unkC/unk10.
s32 ReadQFileAdd(s32 id, void* buffer, void* callback, ReadQEntry* arg3) {
    const char* str = NULL;
    ReadQEntry* entry;
    s32 q_cnt;
    s32 i;

    for (q_cnt = 0; q_cnt < READ_Q_CNT; q_cnt++) {
        if (read_q[q_cnt].active == 0) {
            break;
        }
    }

    if (q_cnt == READ_Q_CNT) {
        movie_err(D_0056B790, D_0056B720, 1360);
    }

    entry = &read_q[q_cnt];
    entry->active = 1;
    entry->buffer = buffer;
    entry->no = id;
    entry->group = sa_file.group;

    if (arg3 == NULL) {
        entry->unkC = 0;
        entry->unk10 = 0;
        entry->unk14 = 0;
        entry->unk18 = 0;
    } else {
        entry->unkC = arg3->unkC;
        entry->unk10 = arg3->unk10;
        entry->unk14 = arg3->unk14;
        entry->unk18 = arg3->unk18;
    }

    entry->type = READ_Q_TYPE_READ;
    entry->callback = callback;

    if (++read_q_req_no > 0xFFFF) {
        read_q_req_no = 1;
    }

    entry->req_no = read_q_req_no;

    switch (sa_file.mode) {
    case 0:
        if (ffx_hddmode == 0) {
            entry->disc_size = entry->size = HostFileSizeGet(id);
        } else {
            entry->size = FileSizeGet(id);
        }

        entry->lsn = 0;

        if (ffx_hddmode == 0) {
            str = HostFileNameGet(id);
            TkSyncV(2);
        } else {
            entry->lsn = FileLsnGet(id);
            entry->disc_size = FileDiscSizeGet(id);
            str = D_0056B7A8;
        }

        for (i = 0; i < READ_Q_PATH_SIZE; i++) {
            read_q_path[q_cnt][i] = str[i];
            if (str[i] == '\0') {
                break;
            }
        }
        break;
    case 1:
        entry->size = FileSizeGet(id);
        entry->lsn = FileLsnGet(id);
        entry->disc_size = FileDiscSizeGet(id);
        str = D_0056B7B8;
        break;
    }

    if (func_0015A530() != 0) {
        func_00179058(1, D_0056B7C8, D_0056B7E0, str, sa_file.group, id);
    }

    entry->compressed = FileCompressedGet(id);
    entry->unk34 = 0;

    return read_q_req_no;
}

// Like ReadQFileAdd, but reads size bytes from byte offset arg2 of the file (rounded down to its
// sector). Returns the request number.
// arg5 isn't a ReadQEntry (see ReadQFileAdd).
s32 ReadQFilePartAdd(s32 id, void* buffer, s32 arg2, u32 size, void* callback, ReadQEntry* arg5) {
    const char* str = NULL;
    ReadQEntry* entry;
    s32 q_cnt;
    s32 i;

    for (q_cnt = 0; q_cnt < READ_Q_CNT; q_cnt++) {
        if (read_q[q_cnt].active == 0) {
            break;
        }
    }

    if (q_cnt == READ_Q_CNT) {
        movie_err(D_0056B790, D_0056B720, 1450);
    }

    entry = &read_q[q_cnt];
    entry->active = 1;
    entry->buffer = buffer;
    entry->group = sa_file.group;
    entry->no = id;

    if (arg5 == NULL) {
        entry->unkC = 0;
        entry->unk10 = 0;
        entry->unk14 = 0;
        entry->unk18 = 0;
    } else {
        entry->unkC = arg5->unkC;
        entry->unk10 = arg5->unk10;
        entry->unk14 = arg5->unk14;
        entry->unk18 = arg5->unk18;
    }

    entry->type = READ_Q_TYPE_READ;
    entry->callback = callback;

    if (++read_q_req_no > 0xFFFF) {
        read_q_req_no = 1;
    }

    entry->req_no = read_q_req_no;

    switch (sa_file.mode) {
    case 0:
        if (ffx_hddmode == 0) {
            entry->size = size;
            entry->disc_size = size;
        } else {
            entry->size = size;
        }

        if (ffx_hddmode == 0) {
            entry->lsn = arg2 / 2048;
            str = HostFileNameGet(id);
            TkSyncV(2);
        } else {
            entry->lsn = FileLsnGet(id) + arg2 / 2048;
            entry->disc_size = size;
            str = D_0056B7A8;
        }

        for (i = 0; i < READ_Q_PATH_SIZE; i++) {
            read_q_path[q_cnt][i] = str[i];
            if (str[i] == '\0') {
                break;
            }
        }
        break;
    case 1:
        entry->size = size;
        entry->lsn = FileLsnGet(id) + arg2 / 2048;
        entry->disc_size = size;
        str = D_0056B7B8;
        break;
    }

    if (func_0015A530() != 0) {
        func_00179058(1, D_0056B7C8, D_0056B7E0, str, sa_file.group, id);
    }

    entry->compressed = FileCompressedGet(id);
    entry->unk34 = 0;

    return read_q_req_no;
}

// Queues a read of size bytes at lsn into buffer; callback (if set) runs when it completes.
// The entry's unkC..unk18 are copied from arg4, or zeroed if NULL. In mode 0 its path reads
// "DVD FILE", as it has no file name. Returns the request number.
// arg4 isn't a ReadQEntry (see ReadQFileAdd).
s32 ReadQLsnAdd(s32 lsn, void* buffer, u32 size, void* callback, ReadQEntry* arg4) {
    ReadQEntry* entry;
    char* src;
    s32 q_cnt;
    s32 i;

    for (q_cnt = 0; q_cnt < READ_Q_CNT; q_cnt++) {
        if (read_q[q_cnt].active == 0) {
            break;
        }
    }

    if (q_cnt == READ_Q_CNT) {
        movie_err(D_0056B790, D_0056B720, 1540);
    }

    entry = &read_q[q_cnt];
    entry->active = 1;
    entry->buffer = buffer;
    entry->no = -1;
    entry->group = -1;

    if (arg4 == NULL) {
        entry->unkC = 0;
        entry->unk10 = 0;
        entry->unk14 = 0;
        entry->unk18 = 0;
    } else {
        entry->unkC = arg4->unkC;
        entry->unk10 = arg4->unk10;
        entry->unk14 = arg4->unk14;
        entry->unk18 = arg4->unk18;
    }

    entry->callback = callback;

    if (++read_q_req_no > 0xFFFF) {
        read_q_req_no = 1;
    }

    entry->req_no = read_q_req_no;
    entry->size = size;
    entry->disc_size = size;
    entry->lsn = lsn;

    src = D_0056B7B8;

    if (sa_file.mode == 0) { // developer mode only
        for (i = 0; i < READ_Q_PATH_SIZE; i++) {
            if ((read_q_path[q_cnt][i] = src[i]) == '\0') {
                break;
            }
        }
    }

    entry->compressed = 0;
    entry->unk34 = 0;

    return read_q_req_no;
}

void ReadQWait(void) {
    char* msg;
    s32 i;

    if (read_task_buff == NULL) {
        movie_err(D_0056B800, D_0056B720, 1595);
    }

    // Waits until no queue entry is active: the task step and frame wait sit in the for's
    // increment, so they run only between searches (the target jumps straight to the first search)
    for (;; read_task_buff->run(), TkSyncV(0)) {
        for (i = 0; i < READ_Q_CNT; i++) {
            if (read_q[i].active != 0) {
                if (func_002D6478() != 0) {
                    movie_err(D_0056B818, D_0056B720, 1602);
                }
                break;
            }
        }

        if (i == READ_Q_CNT) {
            break;
        }
    }
}

s32 ReadQFileStatGet(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < READ_Q_CNT; i++) {
        if (read_q[i].active != 0 && read_q[i].group == arg0 && read_q[i].no == arg1) {
            if (sa_file.busy != 0 && sa_file.busy_index == i) {
                return 2;
            }
            return 1;
        }
    }

    return 0;
}

s32 ReadQSync(s32 arg0) {
    s32 i;

    switch (arg0) {
    default:
    case 0:
        ReadQWait();
        break;

    case 1:
        for (i = 0; i < READ_Q_CNT; i++) {
            if (read_q[i].active != 0) {
                if (func_002D6478() != 0) {
                    movie_err(D_0056B818, D_0056B720, 1662);
                }
                return 1;
            }
        }
        break;
    }

    return 0;
}

const char* FileNameGet(s32 unused) { return D_0030DAB8; }

void ReadTask(void) {
    while (1) {
        sa_file.read_q_serve();
        task_wait(1);
    }
}

void func_00164A50(s8 arg0) { D_0030DAC1 = arg0; }

void func_00164A60(s32 arg0) { D_0030DAC4 = arg0; }

// Archive init: fills sa_file, then loads the index tables (cdrom.mdg, cdrom.fid, sizetbl.bin,
// modulesize.bin) from the host (mode 0), the HDD (PS2 CD disk types) or the disc, and starts ReadTask.
void SaFileReadInit(s32 mode) {
    s32 fd;
    s32 lastLsnBase;
    s32 offset;
    u32 size;
    s32 lsn;

    D_0030DAB4 = 0;
    if (sa_file_read_init != 0) {
        movie_err(D_0056B820, D_0056B720, 1717);
    }

    sa_file_read_init = 1;
    read_task_buff = TaskBuffAlloc(1);
    SaFileModeSet(mode);

    sa_file.unk50 = 0;
    sa_file.unk34 = func_00162778();
    sa_file.file_tbl_lsn = FileTblLsnGet();
    sa_file.group_tbl_lsn = GroupTblLsnGet();
    sa_file.unk40 = func_00162A78();
    sa_file.file_tbl_size = FileTblSizeGet();
    sa_file.group_tbl_size = GroupTblSizeGet();
    sa_file.unk4C = func_00162BF8();

    ReadSpinSet(0);
    Mem_SetAlignment(0x40);

    scratch_buff = Mem_Alloc(SCRATCH_BUFF_SIZE, 10, D_0056B720, 1737);
    func_00165ED8();

    D_0030DA7E = 0;
    disc_check = 0;

    if (mode == 0) {
        FileNameChgInit();
        HostIndexLoad();
        size_tbl = HostSizeTblLoad();
        module_size_tbl = HostModuleSizeTblLoad();
        func_00165F88();
    } else {
        if (D_0030DAC4 != 0) {
            while (sceCdSync(1) != 0) {
                TkSyncV(0);
            }

            while (sceCdStandby() == 0) {
                TkSyncV(0);
            }
        }

        while (sceCdSync(1) != 0) {
            TkSyncV(0);
        }

        switch (sceCdGetDiskType()) {
        case SCECdPS2CD:
        case SCECdPS2CDDA:
            if (func_00166380() == 0) {
                D_0030DA7E = 1; // only set here: tables came from the HDD?

                fd = sceOpen(D_0056B838, SCE_RDONLY);
                if (fd < 0) {
                    func_00179058(1, D_0056B848, D_0056B850);
                    dbgBreak();
                }
                size = sceLseek(fd, 0, SCE_SEEK_END);
                Mem_SetAlignment(0x40);
                sa_file.file_tbl = Mem_Alloc(size, 10, D_0056B720, 1794);
                sceLseek(fd, 0, SCE_SEEK_SET);
                if (sceRead(fd, sa_file.file_tbl, size) != size) {
                    dbgBreak();
                }
                sceClose(fd);

                fd = sceOpen(D_0056B878, SCE_RDONLY);
                if (fd < 0) {
                    func_00179058(1, D_0056B848, D_0056B888);
                    dbgBreak();
                }
                size = sceLseek(fd, 0, SCE_SEEK_END);
                Mem_SetAlignment(0x40);
                sa_file.group_tbl = Mem_Alloc(size, 10, D_0056B720, 1810);
                sceLseek(fd, 0, SCE_SEEK_SET);
                if (sceRead(fd, sa_file.group_tbl, size) != size) {
                    dbgBreak();
                }
                sceClose(fd);

                fd = sceOpen(D_0056B8B0, SCE_RDONLY);
                if (fd < 0) {
                    func_00179058(1, D_0056B848, D_0056B8C8);
                    dbgBreak();
                }
                size = sceLseek(fd, 0, SCE_SEEK_END);
                Mem_SetAlignment(0x40);
                size_tbl = Mem_Alloc(size, 10, D_0056B720, 1826);
                sceLseek(fd, 0, SCE_SEEK_SET);
                if (sceRead(fd, size_tbl, size) != size) {
                    dbgBreak();
                }
                sceClose(fd);

                fd = sceOpen(D_0056B8F0, SCE_RDONLY);
                if (fd < 0) {
                    func_00179058(1, D_0056B848, D_0056B908);
                    dbgBreak();
                }
                size = sceLseek(fd, 0, SCE_SEEK_END);
                Mem_SetAlignment(0x40);
                module_size_tbl = Mem_Alloc(size, 10, D_0056B720, 1842);
                sceLseek(fd, 0, SCE_SEEK_SET);
                if (sceRead(fd, module_size_tbl, size) != size) {
                    dbgBreak();
                }
                sceClose(fd);

                FlushCache(0);
                func_00166438();
            } else {
                func_00179058(1, D_0056B848, D_0056B930);
                dbgBreak();
            }
            break;

        default:
            // The two index tables load from fixed LSNs, so lsn_base is cleared until they are in.
            lastLsnBase = lsn_base;
            lsn_base = 0;
            if (demo_desc.file_tbl_lsn == 0) {
                size = FileTblSizeGet();
                lsn = FileTblLsnGet();
            } else {
                size = demo_desc.file_tbl_size;
                lsn = demo_desc.file_tbl_lsn;
            }

            // sceCdRead transfers whole sectors: the buffer is rounded up to them, and the unmasked
            // size makes CdReadStart's size / 2048 round up too.
            size += 0x7FF;
            Mem_SetAlignment(0x40);
            sa_file.file_tbl = Mem_Alloc(size & ~0x7FF, 10, D_0056B720, 1883);

            while (CdReadStart(lsn, size, sa_file.file_tbl, &read_mode) == 0) {
                do {
                    TkSyncV(0);
                } while (sceCdDiskReady(DiskReadyNoWait) != SCECdComplete);
            }

            while (CdReadPoll() != 0) {
                TkSyncV(0);
            }

            if (demo_desc.group_tbl_lsn == 0) {
                size = GroupTblSizeGet();
                lsn = GroupTblLsnGet();
            } else {
                size = demo_desc.group_tbl_size;
                lsn = demo_desc.group_tbl_lsn;
            }

            size += 0x7FF;
            Mem_SetAlignment(0x40);
            sa_file.group_tbl = Mem_Alloc(size & ~0x7FF, 10, D_0056B720, 1906);

            while (CdReadStart(lsn, size, sa_file.group_tbl, &read_mode) == 0) {
                do {
                    TkSyncV(0);
                } while (sceCdDiskReady(DiskReadyNoWait) != SCECdComplete);
            }

            while (CdReadPoll() != 0) {
                TkSyncV(0);
            }

            // Rebase so that group 1, file 0 lands on the LSN DemoDescSet found (if any).
            offset = GroupFileLsnGet(1, 0);
            lsn_base = lastLsnBase;
            if (lastLsnBase != 0) {
                lsn_base = lastLsnBase - offset;
            }
            GroupSet(1);

            size = FileSizeGet(SizeTblNoGet());
            Mem_SetAlignment(0x40);
            size += 0x7FF;
            size_tbl = Mem_Alloc(size & ~0x7FF, 10, D_0056B720, 1933);

            while (CdReadStart(TblLsnGet(SizeTblNoGet()), size, size_tbl, &read_mode) == 0) {
                do {
                    TkSyncV(0);
                } while (sceCdDiskReady(DiskReadyNoWait) != SCECdComplete);
            }

            while (CdReadPoll() != 0) {
                TkSyncV(0);
            }

            size = FileSizeGet(ModuleSizeTblNoGet());
            Mem_SetAlignment(0x40);
            size += 0x7FF;
            module_size_tbl = Mem_Alloc(size & ~0x7FF, 10, D_0056B720, 1948);

            while (CdReadStart(TblLsnGet(ModuleSizeTblNoGet()), size, module_size_tbl, &read_mode) == 0) {
                do {
                    TkSyncV(0);
                } while (sceCdDiskReady(DiskReadyNoWait) != SCECdComplete);
            }

            while (CdReadPoll() != 0) {
                TkSyncV(0);
            }
            FlushCache(0);
            break;
        }

        func_00165F88();
    }

    ExFileTblInit();
    ex_file_cnt = func_00167F58(ex_file_tbl);
    func_00167C58(0);

    sa_file.host_fd = -1;
    sa_file.busy_index = -1;
    sa_file.busy = 0;
    sa_file.read_q_init();

    read_task_buff->create(ReadTask, 1, 0);
    func_00166370();
}

void ReadQCancel(s32 arg0) {
    s32 i;

    if (arg0 <= 0) {
        for (i = 0; i < READ_Q_CNT; i++) {
            if (read_q[i].active != 0) {
                read_q[i].cancel = 1;
            }
        }
    } else {
        for (i = 0; i < READ_Q_CNT; i++) {
            if (read_q[i].active != 0 && read_q[i].req_no == arg0) {
                read_q[i].cancel = 1;
            }
        }
    }
}

void ReadSpinSet(s32 arg0) {
    switch (arg0) {
    default:
    case 0:
        read_mode.spindlctrl = SCECdSpinNom;
        break;
    case 1:
        read_mode.spindlctrl = SCECdSpinMax;
        break;
    }
}

void MovieSpinSet(s32 arg0) {
    switch (arg0) {
    default:
    case 0:
        func_0015B320()->spindlctrl = SCECdSpinNom;
        break;
    case 1:
        func_0015B320()->spindlctrl = SCECdSpinMax;
        break;
    }
}

// Takes a free read-queue slot and resets it for a read of lsn (group/no for the ExFile lookup).
// Returns the request's number: counts 1..0xFFFF and wraps back to 1, so 0 is never issued
s32 ReadQSeekAdd(s32 lsn, s32 group, s32 no) {
    ReadQEntry* entry;
    s32 q_cnt;

    for (q_cnt = 0; q_cnt < READ_Q_CNT; q_cnt++) {
        if (read_q[q_cnt].active == 0) {
            break;
        }
    }

    if (q_cnt == READ_Q_CNT) {
        movie_err(D_0056B790, D_0056B720, 2070);
    }

    entry = &read_q[q_cnt];
    entry->active = 1;
    entry->no = no;
    entry->group = group;
    entry->buffer = NULL;
    entry->unkC = 0;
    entry->unk10 = 0;
    entry->unk14 = 0;
    entry->unk18 = 0;
    entry->size = 0;
    entry->callback = NULL;

    if (++read_q_req_no > 0xFFFF) {
        read_q_req_no = 1;
    }

    entry->lsn = lsn;
    entry->req_no = read_q_req_no;
    entry->compressed = 0;
    entry->unk34 = 0;
    entry->disc_size = 0;
    entry->type = READ_Q_TYPE_SEEK;

    return read_q_req_no;
}

// Queues a seek to lsn. Returns the request number.
s32 ReadQLsnSeekAdd(s32 arg0) { return ReadQSeekAdd(arg0, 0, 0); }

// Queues a seek to file no of group. Returns the request number.
s32 ReadQFileSeekAdd(s32 arg0, s32 arg1) { return ReadQSeekAdd(GroupFileLsnGet(arg0, arg1), arg0, arg1); }

// Stores the archive mode and fills sa_file's function slots: mode 0 (host) takes most of them
// from read_debug.c, any other mode the release versions here.
void SaFileModeSet(s32 mode) {
    sa_file.mode = mode;

    if (mode == 0) {
        HostModeSet();
    } else {
        sa_file.file_size_get = FileSizeGet;
        sa_file.file_name_get = FileNameGet;
        sa_file.read_q_serve = ReadQServe;
        sa_file.pc_load = PCload;
        sa_file.pc_file_tbl_set = PcFileTblSet;
        sa_file.file_lsn_get = FileLsnGet;
        sa_file.read_q_lsn_add = ReadQLsnAdd;
        sa_file.read_q_file_seek_add = ReadQFileSeekAdd;
        sa_file.read_q_lsn_seek_add = ReadQLsnSeekAdd;
    }

    sa_file.read_q_sync = ReadQSync;
    sa_file.read_q_cancel = ReadQCancel;
    sa_file.read_q_file_add = ReadQFileAdd;
    sa_file.read_q_file_part_add = ReadQFilePartAdd;
    sa_file.read_q_init = ReadQInit;
    sa_file.mode_set = SaFileModeSet;
    sa_file.group_set = GroupSet;
    sa_file.read_spin_set = ReadSpinSet;
    sa_file.movie_spin_set = MovieSpinSet;
    sa_file.read_q_file_stat_get = ReadQFileStatGet;
    sa_file.group_file_lsn_get = GroupFileLsnGet;
}

void ReadTaskRun(void) { read_task_buff->run(); }

// Used by DebugVprintf, creates a new file the first call and appends thereafter
void DebugLogAppend(const char* str, u32 len) {
    s32 fd;

    if (dbg_pending == 0) {
        fd = sceOpen(D_0056B940, SCE_TRUNC | SCE_WRONLY | SCE_CREAT);
        if (fd < 0) {
            return;
        }
        sceLseek(fd, 0, SCE_SEEK_SET);
    } else {
        fd = sceOpen(D_0056B940, SCE_TRUNC | SCE_WRONLY);
        if (fd < 0) {
            return;
        }
        sceLseek(fd, 0, SCE_SEEK_END);
    }

    sceWrite(fd, str, len);
    sceClose(fd);
}

// Sets the prefix filter for captured printf lines (NULL clears it) and whether matching lines are
// the ones echoed (filter_mode 1) or the ones dropped (0).
void DebugFilterSet(const char* str, s8 filter_mode) {
    s32 i;

    dbg_filter_mode = filter_mode;
    if (str == NULL) {
        dbg_filter[0] = '\0';
        return;
    }

    for (i = 0;; i++) {
        dbg_filter[i] = str[i];
        if (str[i] == '\0') {
            break;
        }
    }
}

// printf replacement: stores the line in the ring buffer, echoes it through the real printf
// (subject to the filter) and streams it as dbg_out_mode says.
void DebugVprintf(const char* fmt, va_list ap) {
    char text[0x200];
    char* line;
    u32 len;
    s32 match;
    s32 i;

    vsprintf(text, fmt, ap);
    line = dbg_line_buff[dbg_line_index];
    strncpy(line, text, sizeof(dbg_line_buff[0]) - 1);
    line[sizeof(dbg_line_buff[0]) - 1] = '\0';
    dbg_line_index = (dbg_line_index + 1) & (DBG_LINE_COUNT - 1);

    if (FFXIsPC() == 1) {
        if (dbg_filter[0] == '\0') {
            func_001715A0(text);
        } else {
            match = 0;
            for (i = 0; line[i] != 0; i++) {
                if (dbg_filter[i] == '\0') {
                    match = 1;
                    break;
                }
                if (line[i] != dbg_filter[i]) {
                    break;
                }
            }
            if (dbg_filter_mode == match) {
                func_001715A0(text);
            }
        }
    } else if (func_001244D0()->unkB != 0) {
        if (dbg_filter[0] == '\0') {
            func_001715A0(text);
        } else {
            match = 0;
            for (i = 0; line[i] != 0; i++) {
                if (dbg_filter[i] == '\0') {
                    match = 1;
                    break;
                }
                if (line[i] != dbg_filter[i]) {
                    break;
                }
            }
            if (dbg_filter_mode == match) {
                func_001715A0(text);
            }
        }
    }

    switch (dbg_out_mode) {
    case DBG_OUT_STREAM_FFXDEBUG:
        len = strlen(line);
        if (len != 0) {
            TkMcDebugWrite(D_0056B950, line, len);
        }
        break;
    case DBG_OUT_STREAM_FILE:
        if (FFXIsPC() == 1) {
            len = strlen(line);
            if (len != 0) {
                DebugLogAppend(line, len);
            }
        }
        break;
    }
    dbg_pending = 1;
}

// Varargs entry that DebugOutModeSet installs over printf.
void DebugPrintf(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    DebugVprintf(fmt, ap);
}

// Sets dbg_out_mode; the first mode other than DBG_OUT_NONE clears the ring buffer and redirects
// printf to DebugPrintf.
void DebugOutModeSet(s32 mode) {
    if (mode != DBG_OUT_NONE) {
        if (dbg_printf_hooked == 0) {
            memset(dbg_line_buff, 0, DBG_LINE_SIZE * DBG_LINE_COUNT);

            dbg_filter[0] = '\0';
            dbg_filter_mode = 0;
            dbg_printf_hooked = 1;

            sa_printf_set(DebugPrintf);
            FlushCache(0);
            FlushCache(2);
        }
    }
    dbg_out_mode = mode;
}

// Empty printf replacement used by PrintfMute.
void DebugPrintNull(void) {}

// Silences printf: redirects it to the empty DebugPrintNull, then writes back the data cache (0)
// and invalidates the instruction cache (2) so the patched code is fetched.
void PrintfMute(void) {
    sa_printf_set(DebugPrintNull);
    FlushCache(0);
    FlushCache(2);
}

// Writes the ring buffer out (DBG_OUT_LOG_FILE: to host:printf.log; DBG_OUT_LOG_MEMORY: to a heap
// block that is freed straight away), then resets it. The assert handler calls it before breaking.
void DebugLogFlush(void) {
    char* buffer;
    char* cursor;
    char* line;
    s32 fd;
    s32 index;
    s32 len;
    s32 i;

    if (FFXIsPC() != 1 || dbg_pending == 0) {
        return;
    }

    switch (dbg_out_mode) {
    case DBG_OUT_NONE:
        break;

    case DBG_OUT_LOG_FILE:
        index = dbg_line_index;
        fd = sceOpen(D_0056B940, SCE_TRUNC | SCE_WRONLY | SCE_CREAT);
        if (fd < 0) {
            return;
        }

        for (i = 0; i < DBG_LINE_COUNT; i++) {
            line = dbg_line_buff[index];
            len = strlen(line);
            if (len != 0) {
                sceWrite(fd, line, len);
            }
            index++;
            index &= DBG_LINE_COUNT - 1;
        }

        sceClose(fd);
        break;

    case DBG_OUT_LOG_MEMORY:
        index = dbg_line_index;
        len = 0;
        for (i = 0; i < DBG_LINE_COUNT; i++) {
            len += strlen(dbg_line_buff[index]);
            index++;
            index &= DBG_LINE_COUNT - 1;
        }

        if (len != 0) {
            buffer = Mem_Alloc(len, 10, D_0056B720, 2344);

            index = dbg_line_index;
            cursor = buffer;
            for (i = 0; i < DBG_LINE_COUNT; i++) {
                line = dbg_line_buff[index];
                len = strlen(line);
                if (len != 0) {
                    strncpy(cursor, line, len);
                    cursor += len;
                }
                index++;
                index &= DBG_LINE_COUNT - 1;
            }

            Mem_Free(buffer, 10);
        }
        break;
    }
    dbg_line_index = 0;
}

ExFile* ExFileFind(s32 arg0, s32 arg1) {
    ExFile* entry;
    s32 i;

    if (ex_file_cnt == 0 || arg0 == -1 || arg1 == -1) {
        return NULL;
    }

    entry = ex_file_tbl;
    for (i = 0; i < ex_file_cnt; i++) {
        if (entry->group == arg0 && entry->no == arg1) {
            return entry;
        }
        entry++;
    }
    return NULL;
}

s32 ExFileSizeGet(s32 arg0, s32 arg1) {
    ExFile* entry;
    s32 i;

    if (ex_file_cnt == 0) {
        return 0;
    }

    entry = ex_file_tbl;
    for (i = 0; i < ex_file_cnt; i++) {
        if (entry->group == arg0 && entry->no == arg1) {
            return entry->size;
        }
        entry++;
    }
    return 0;
}

void DemoDescSet(const char** arg0) {
    sceCdlFILE fp;
    if (arg0 != NULL) {
        while (sceCdSearchFile(&fp, arg0[0]) == 0) {
            TkSyncV(1);
        }
        lsn_base = fp.lsn;

        while (sceCdSearchFile(&fp, arg0[1]) == 0) {
            TkSyncV(1);
        }
        demo_desc.file_tbl_lsn = fp.lsn;
        demo_desc.file_tbl_size = fp.size;

        while (sceCdSearchFile(&fp, arg0[2]) == 0) {
            TkSyncV(1);
        }
        demo_desc.group_tbl_lsn = fp.lsn;
        demo_desc.group_tbl_size = fp.size;
    }
}
