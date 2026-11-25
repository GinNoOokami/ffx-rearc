#include <sdk/eekernel.h>
#include <sdk/sifdev.h>
#include <stdio.h>
#include <string.h>

#include "common.h"
#include "extern.h"
#include "lib/libmscd.h"
#include "mem.h"
#include "lib/read_debug.h"
#include "common/tklib.h"
#include "common/2D8E28.h"
#include "common/2D93C0.h"
#include "lib/sasa.h"
#include "game/battle.h"

#define FILE_NAME_CHG_TBL_CNT 16

extern char cddata_mdg_path[];       // host:/ffx/proj/battle/jp/cddata/cdrom.mdg
extern char cddata_fid_path[];       // host:/ffx/proj/battle/jp/cddata/cdrom.fid
extern char cddata_fnd_path[];       // host:/ffx/proj/battle/jp/cddata/cdrom.fnd
extern char cdidx_mdg_path[];        // host:/ffx/proj/prog/cdidx/jp/cdrom.mdg
extern char cdidx_fid_path[];        // host:/ffx/proj/prog/cdidx/jp/cdrom.fid
extern char cdidx_sizetbl_path[];    // host:/ffx/proj/prog/cdidx/jp/sizetbl.bin
extern char cdidx_modulesize_path[]; // host:/ffx/proj/prog/cdidx/jp/modulesize.bin
extern s8 file_name_chg_init;
// Debug-mode flag: the allocator init (0x11BE48) sets up the second (debug) heap only when it is set
extern const char* file_name_chg_from[FILE_NAME_CHG_TBL_CNT];
extern const char* file_name_chg_to[FILE_NAME_CHG_TBL_CNT];
extern char file_name_buff[0x200]; // name buffer, size inferred
extern char D_006A2F10[];

// Clears the file-name change table, the first time only (file_name_chg_init).
void FileNameChgInit(void) {
    s32 i;

    if (file_name_chg_init == 0) {
        file_name_chg_init = 1;
        for (i = 0; i < FILE_NAME_CHG_TBL_CNT; i++) {
            file_name_chg_from[i] = NULL;
            file_name_chg_to[i] = NULL;
        }
    }
}

// Adds a name change: text matching arg0 in a name from TblNameGet is replaced by arg1.
// Returns its slot.
s32 FileNameChgAdd(const char* arg0, const char* arg1) {
    s32 i = 0;

    if (file_name_chg_from[0] != NULL) {
        for (i = 0; i < FILE_NAME_CHG_TBL_CNT; i++) {
            if (file_name_chg_from[i] == NULL) {
                break;
            }
        }
    }

    if (i == FILE_NAME_CHG_TBL_CNT) {
        movie_err("i!=FILE_NAME_CHG_TBL_CNT", "read_debug.c", 0x50);
    }

    file_name_chg_from[i] = arg0;
    file_name_chg_to[i] = arg1;
    return i;
}

// Removes name change arg0.
void FileNameChgDel(s32 arg0) {
    file_name_chg_from[arg0] = NULL;
    file_name_chg_to[arg0] = NULL;
}

// Returns the cdrom.fnd name table (cd_read.name_tbl), NULL if none is loaded.
void* NameTblGet(void) { return GetCD()->name_tbl; }

// Returns file `index`'s name from the cdrom.fnd table, expanded into a static buffer:
// "$USER$" becomes func_0011A480()'s string, and a prefix found in the name-change table
// (FileNameChgAdd) becomes its replacement. NULL if there is no table or no such name.
const char* TblNameGet(s32 index) {
    const char* name = NULL;
    const char* user;
    const char* str;
    s32* fileTbl;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 n;

    // fileTbl[0] = entry count, fileTbl[1 + n] = offset of name n from the table start; a name
    // runs to the next offset, and an entry with no length has no name.
    fileTbl = NameTblGet();
    if (fileTbl != NULL && index < fileTbl[0]) {
        s32 offset = fileTbl[index + 1];

        if (fileTbl[index + 2] - offset > 0) {
            name = (char*)fileTbl + offset;
        }
    }

    if (name != NULL) {
        user = func_0011A480();
        for (j = 0, i = 0; file_name_buff[j] = name[i], name[i] != '\0'; i++, j++) {
            const char* p = &name[i];

            if (p[0] == '$' && p[1] == 'U' && p[2] == 'S' && p[3] == 'E' && p[4] == 'R' && p[5] == '$') {
                if (user != NULL) {
                    for (k = 0; file_name_buff[j++] = user[k], user[k] != '\0'; k++) {
                    }
                    // The copy leaves j past the '\0'; back up so the loop's j++ lands on it.
                    j -= 2;
                    i += 5;
                }
            } else {
                // A match doesn't end the search: later entries are tried at the new position,
                // and a second match overwrites the last character of the first replacement.
                for (n = 0; n < FILE_NAME_CHG_TBL_CNT; n++) {
                    if (file_name_chg_from[n] == NULL) {
                        continue;
                    }

                    str = file_name_chg_from[n];
                    for (k = 0; name[i + k] != '\0' && str[k] != '\0' && name[i + k] == str[k]; k++) {
                    }

                    if (str[k] == '\0') {
                        str = file_name_chg_to[n];
                        for (m = 0; file_name_buff[j++] = str[m], str[m] != '\0'; m++) {
                        }
                        j -= 2;
                        i += k - 1;
                    }
                }
            }
        }

        name = file_name_buff;
    }

    return name;
}

// Name of file id in the current group (TblNameGet).
const char* HostFileNameGet(s32 arg0) { return TblNameGet(GetCD()->id_base + arg0); }

// Name of file arg1 in group arg0 (TblNameGet).
const char* GroupFileNameGet(s32 arg0, s32 arg1) { return TblNameGet(cd_read.group_tbl[arg0] + arg1); }

// Host slot +0x14: the ex-file size if there is one; else CDfileSize_CD when ffx_hddmode is set,
// else the host file's size rounded up to 16 bytes.
s32 HostFileSizeGet(s32 id) {
    CdRead* state = GetCD();
    s32 size = check_ex_file_size(cd_read.group, id);
    s32 index;
    s32 fd;

    if (size != 0) {
        return size;
    }
    if (ffx_hddmode != 0) {
        size = CDfileSize_CD(id);
    } else {
        index = state->id_base + id;
        if (NameTblGet() != NULL) {
            const char* name = TblNameGet(index);
            if (name != NULL) {
                fd = sceOpen(name, SCE_RDONLY);
                if (fd < 0) {
                    return 0;
                }
                size = sceLseek(fd, 0, SCE_SEEK_END);
                size = (size + 15) / 16 * 16;
                sceClose(fd);
            }
        }
    }
    return size;
}

// Host slot +0x04: the same lookup as FileLsnGet.
s32 HostFileLsnGet(s32 arg0) { return cd_file_sector(cd_read.id_base + arg0); }

// Assert an invalid fd
void FdCheck(s32 fd, const char* path) {
    if (fd < 0) {
        movie_err("fd >= 0", "read_debug.c", 0x14D);
    }
}

// Debug PCload
void* HostPcLoad(const char* path, s32* arg1) {
    void* block;
    s32 size;
    s32 fd;

    fd = sceOpen(path, SCE_RDONLY);
    FdCheck(fd, path);

    size = sceLseek(fd, 0, SCE_SEEK_END);
    sceLseek(fd, 0, SCE_SEEK_SET);

    block = Mem_Alloc((size + 3) / 4 * 4, 10, "read_debug.c", 0x165);

    FlushCache(0);

    sceRead(fd, block, size);
    sceClose(fd);
    FlushCache(0);

    if (arg1 != NULL) {
        *arg1 = size;
    }

    return block;
}

void* func_00255020(const char* path, s32* arg1) {
    s32 size;
    s32 fd;
    void* block;

    fd = sceOpen(path, SCE_RDONLY);
    FdCheck(fd, path);

    size = sceLseek(fd, 0, SCE_SEEK_END);
    sceLseek(fd, 0, SCE_SEEK_SET);

    if ((FFXIsPC() == 1) && ffx_debugmode == 0) {
        block = Mem_Alloc((size + 3) / 4 * 4, 10, "read_debug.c", 0x188);
    } else {
        block = Mem_AllocDebug((size + 3) / 4 * 4, 10, "read_debug.c", 0x18A);
    }
    FlushCache(0);

    sceRead(fd, block, size);
    sceClose(fd);
    FlushCache(0);

    if (arg1 != NULL) {
        *arg1 = size;
    }

    return block;
}

// Matches, but not in its original shape: three changes below steer the compiler and are
// unlikely to be in the original source. Each stands in for something not yet identified.
// - `goto copy`: the target shares one FlushCache/memcpy tail between the two reads of the
//   disc_size block. Written as plain if/else the tails stay separate: the one-sector copy
//   falls into the join, so flow puts a (use (const_int 0)) after its memcpy call, and
//   cross-jumping stops at that insn. The original likely has duplicated code of some other
//   shape that still merges.
// - `size = entry->disc_size;` after the unpack block: a dead store. Any dead assignment to a
//   used local works, but only at the end of this path; it keeps a block there until gcse,
//   so gcse's split edge for `i + 1` doesn't add a jump at the end of the host-read branch.
// - `one`: the ex-file waits pass a local set to 1. Any local set to 1 inside the loop and
//   read somewhere works: it adds a third constant 1 next to the ones for `archive->busy = 1`
//   and `D_0030DAB4 = 1`, so the loop pass hoists them (a0 for busy, the target's store order
//   around TkSignalSemaBGThread).
// Not a stand-in: TkSignalSemaBGThread has no prototype in this file (its 2D19F8.h isn't
// included); a void prototype puts the D_0030DAB4 re-test in v0 instead of v1.
// The release counterpart ReadQEntryRead has the same read logic.
void HostReadQServe(void) {
    sceCdRMode mode;
    s32 stat;
    CdRead* archive = GetCD();
    char* buf = get_read_buffer();
    ReadQEntry* entry;
    ExFile* exFile;
    s32 fd;
    s32 size;
    s32 secs;
    s32 rest;
    s32 i;
    s32 one;

    for (i = 0; i < 64; i++) {
        entry = &read_q[i];
        if (entry->active == 0) {
            continue;
        }

        if (entry->cancel != 0) {
            cd_read_q_clear(i);
            continue;
        }

        archive->busy_index = i;
        archive->busy = 1;
        exFile = check_ex_file(entry->group, entry->no);
        if (exFile != NULL) {
            sprintf(D_006A2F10, "pfs0:/ex/%s", exFile->name);
            one = 1;
            fd = sceOpen(D_006A2F10, SCE_RDONLY | SCE_NOWAIT);
            if (fd < 0) {
                dbgBreak();
            }

            while (sceIoctl(fd, SCE_FS_EXECUTING, &stat), stat != 0) {
                task_wait(one);
            }

            sceLseek(fd, exFile->offset, SCE_SEEK_SET);
            while (sceIoctl(fd, SCE_FS_EXECUTING, &stat), stat != 0) {
                task_wait(one);
            }
            FlushCache(0);

            sceRead(fd, entry->buffer, exFile->size);
            while (sceIoctl(fd, SCE_FS_EXECUTING, &stat), stat != 0) {
                task_wait(one);
            }

            sceClose(fd);
            FlushCache(0);
        } else if (ffx_hddmode != 0) {
            size = entry->disc_size;
            if (entry->compressed != 0 && entry->size < size) {
                size = entry->size + 5;
                secs = size / 2048;

                if (secs != 0 && size > 0) {
                    rest = secs * 2048;
                    Sa_CdRead_task(entry->lsn, size, entry->buffer, &mode, entry->group);
                    FlushCache(0);

                    memcpy(entry->buffer, (char*)entry->buffer + 5, rest);
                    Sa_CdRead_task(entry->lsn + secs, 0x800, buf, &mode, entry->group);
                    FlushCache(0);

                    size -= rest;
                    memcpy((char*)entry->buffer + rest, buf, size - 5);
                } else {
                    Sa_CdRead_task(entry->lsn, 0x800, buf, &mode, entry->group);
                    FlushCache(0);
                    memcpy(entry->buffer, buf + 5, size - 5);
                }
            } else {
                secs = size / 2048;
                if (secs != 0) {
                    Sa_CdRead_task(entry->lsn, entry->disc_size, entry->buffer, &mode, entry->group);
                    if ((size & 0x7FF) != 0) {
                        Sa_CdRead_task(entry->lsn + secs, 0x800, buf, &mode, entry->group);
                        goto copy;
                    }
                    FlushCache(0);
                } else {
                    Sa_CdRead_task(entry->lsn, 0x800, buf, &mode, entry->group);
                copy:
                    rest = size & 0x7FF;
                    FlushCache(0);
                    memcpy((char*)entry->buffer + size - rest, buf, rest);
                }
                if (entry->compressed != 0) {
                    if (TkGetFFXCofingAdrs()->threadMode != 0) {
                        while (D_0030DAB4 != 0) {
                            task_wait(1);
                        }

                        D_0030DAB4 = 1;
                        D_0057C700 = entry;
                        TkSignalSemaBGThread(); // no prototype: a void one changes this function's codegen

                        while (D_0030DAB4 != 0) {
                            task_wait(1);
                        }
                    } else {
                        cd_decode_data(entry);
                    }
                }
            }

            size = entry->disc_size;
        } else {
            if (entry->lsn != 0) {
                archive->host_fd = sceOpen(read_q_path[i], SCE_RDONLY);
                FdCheck(archive->host_fd, read_q_path[i]);
                sceLseek(archive->host_fd, entry->lsn << 11, SCE_SEEK_SET);
                FlushCache(0);

                sceRead(archive->host_fd, entry->buffer, entry->size);
                sceClose(archive->host_fd);
                FlushCache(0);
            } else {
                archive->host_fd = sceOpen(read_q_path[i], SCE_RDONLY | SCE_NOWAIT);
                FdCheck(archive->host_fd, read_q_path[i]);
                FlushCache(0);

                sceRead(archive->host_fd, entry->buffer, entry->size);
                while (sceIoctl(archive->host_fd, SCE_FS_EXECUTING, &stat), stat != 0) {
                    task_wait(1);
                }
                sceClose(archive->host_fd);
                FlushCache(0);
            }
        }

        if (entry->callback != NULL) {
            sa_read_callback(entry);
        }

        archive->busy = 0;
        archive->busy_index = -1;
        archive->host_fd = -1;
        entry->active = 0;
    }
}

// Debug PcFileTblSet
void HostPcFileTblSet(const char* path, s32 arg1) {
    if (cd_read.name_tbl != NULL) {
        Mem_Free(cd_read.name_tbl, 10);
    }
    cd_read.name_tbl = func_00255020(path, NULL);
}

// Loads the index tables from host paths with the region code patched in: cdrom.mdg/.fid/.fnd from
// cddata, or with ffx_hddmode set cdrom.mdg/.fid from cdidx and no name table.
void HostIndexLoad(void) {
    char region[3];

    MsSetCountryName(region);

    if (ffx_hddmode == 0) {
        cddata_mdg_path[0x16] = region[0];
        cddata_mdg_path[0x17] = region[1];
        cddata_fid_path[0x16] = region[0];
        cddata_fid_path[0x17] = region[1];
        cddata_fnd_path[0x16] = region[0];
        cddata_fnd_path[0x17] = region[1];

        cd_read.file_tbl = HostPcLoad(cddata_mdg_path, NULL);
        cd_read.group_tbl = HostPcLoad(cddata_fid_path, NULL);
        cd_read.name_tbl = func_00255020(cddata_fnd_path, NULL);
    } else {
        cdidx_mdg_path[0x1A] = region[0];
        cdidx_mdg_path[0x1B] = region[1];
        cdidx_fid_path[0x1A] = region[0];
        cdidx_fid_path[0x1B] = region[1];

        cd_read.file_tbl = HostPcLoad(cdidx_mdg_path, NULL);
        cd_read.group_tbl = HostPcLoad(cdidx_fid_path, NULL);
        cd_read.name_tbl = NULL;
    }
}

// Loads sizetbl.bin from the host (cdidx path, region code patched in).
u8* HostSizeTblLoad(void) {
    char region[3];

    MsSetCountryName(region);

    cdidx_sizetbl_path[0x1A] = region[0];
    cdidx_sizetbl_path[0x1B] = region[1];

    return HostPcLoad(cdidx_sizetbl_path, NULL);
}

// Loads modulesize.bin from the host (cdidx path, region code patched in).
void* HostModuleSizeTblLoad(void) {
    char region[3];

    MsSetCountryName(region);

    cdidx_modulesize_path[0x1A] = region[0];
    cdidx_modulesize_path[0x1B] = region[1];

    return HostPcLoad(cdidx_modulesize_path, NULL);
}

// Host slot +0x78: passes straight to CDfileReadSector_CD.
// arg4 isn't a ReadQEntry (see ReadQFileAdd in libmscd.c).
s32 HostReadQLsnAdd(s32 lsn, void* buffer, u32 size, void* callback, ReadQEntry* arg4) {
    return CDfileReadSector_CD(lsn, buffer, size, callback, arg4);
}

// Host slot +0x88: a stub that returns -1.
s32 HostReadQFileSeekAdd(s32 unused0, s32 unused1) { return -1; }

// Host slot +0x8C: a stub that returns -1.
s32 HostReadQLsnSeekAdd(s32 unused) { return -1; }

// Installs this file's loader functions into the archive state (cd_read).
// SaFileModeSet(arg) stores arg at +0x18; with arg == 0 it calls this function,
// otherwise it stores the release versions into the same nine slots:
//
//   slot   host (here)            release               type
//   +0x04  HostFileLsnGet         FileLsnGet            s32 (*)(s32)
//   +0x14  HostFileSizeGet        CDfileSize_CD         s32 (*)(s32)
//   +0x54  HostPcLoad             PCload                void* (*)(const char*, s32*)
//   +0x58  HostFileNameGet        FileNameGet           const char* (*)(s32)
//   +0x60  HostPcFileTblSet       PcFileTblSet          void (*)(const char*, s32)
//   +0x68  HostReadQServe         ReadQServe            void (*)(void)
//   +0x78  HostReadQLsnAdd        CDfileReadSector_CD   s32 (*)(s32, void*, u32, void*, ReadQEntry*)
//   +0x88  HostReadQFileSeekAdd   ReadQFileSeekAdd      s32 (*)(s32, s32)
//   +0x8C  HostReadQLsnSeekAdd    ReadQLsnSeekAdd       s32 (*)(s32)
//
// HostReadQLsnAdd just calls the release +0x78, and HostFileSizeGet calls the
// release +0x14 when ffx_hddmode != 0. The +0x88/+0x8C stubs only return -1,
// so their parameters, if any, are not visible here.

void HostModeSet(void) {
    cd_read.file_size_get = HostFileSizeGet;
    cd_read.file_name_get = HostFileNameGet;
    cd_read.pc_load = HostPcLoad;
    cd_read.read_q_serve = HostReadQServe;
    cd_read.pc_file_tbl_set = HostPcFileTblSet;
    cd_read.read_q_lsn_add = HostReadQLsnAdd;
    cd_read.read_q_file_seek_add = HostReadQFileSeekAdd;
    cd_read.read_q_lsn_seek_add = HostReadQLsnSeekAdd;
    cd_read.file_lsn_get = HostFileLsnGet;
}
