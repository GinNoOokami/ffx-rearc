#ifndef LIBMSCD_H
#define LIBMSCD_H

#include <sdk/libcdvd.h>

#include "common.h"

#define READ_Q_CNT 64
#define READ_Q_PATH_SIZE 128

/* Request type of a read queue entry: read data, or only seek to its LSN. */
typedef enum { READ_Q_TYPE_READ, READ_Q_TYPE_SEEK } ReadQType;

/* Read queue entry: 64 entries at read_q (= archive state +0x98), stride 0x38. */
typedef struct {
    /* 0x00 */ u32 size;     // read size (sceRead); compared unsigned with disc_size
    /* 0x04 */ void* buffer; // destination buffer (sceRead, memcpy)
    /* 0x08 */ s32 no;       // check_ex_file's second argument
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 lsn;        // sector: lsn << 11 is the seek offset
    /* 0x20 */ void* callback; // nonzero: sa_read_callback(entry) is called
    /* 0x24 */ s32 req_no;
    /* 0x28 */ s32 group;     // check_ex_file's first argument; Sa_CdRead_task's fifth
    /* 0x2C */ u32 disc_size; // size: rounded to and masked by 0x800
    /* 0x30 */ s8 type;       // ReadQType
    /* 0x31 */ s8 active;     // 0: entry skipped; cleared at the end
    /* 0x32 */ s8 cancel;     // nonzero: cd_read_q_clear(index) instead
    /* 0x33 */ s8 compressed; // selects the copy path
    /* 0x34 */ s8 unk34;
    /* 0x35 */ u8 pad35[0x38 - 0x35];
} ReadQEntry; // size: 0x38

/* Archive state (cd_read). Function slots are filled by SaFileModeSet; the
   comments give the release function, and the host one from read_debug.c where
   HostModeSet overrides the slot. */
typedef struct {
    /* 0x00 */ s32 (*read_q_file_add)(s32, void*, void*, ReadQEntry*); // ReadQFileAdd
    /* 0x04 */ s32 (*file_lsn_get)(s32);                               // FileLsnGet / HostFileLsnGet
    /* 0x08 */ s32 (*read_q_sync)(s32);                                // ReadQSync
    /* 0x0C */ void (*mode_set)(s32);                                  // SaFileModeSet (this table's own init)
    /* 0x10 */ s16 (*group_set)(s32);                                  // GroupSet
    /* 0x14 */ s32 (*file_size_get)(s32);                              // CDfileSize_CD / HostFileSizeGet
    /* 0x18 */ s32 mode;                                               // SaFileModeSet's argument; 0 = host mode
    /* 0x1C */ void (*read_q_cancel)(s32);                             // ReadQCancel
    /* 0x20 */ s32 id_base;
    /* 0x24 */ s32 group;
    /* 0x28 */ u32* file_tbl;          // cdrom.mdg
    /* 0x2C */ s16* group_tbl;         // cdrom.fid
    /* 0x30 */ void* name_tbl;         // cdrom.fnd (host mode)
    /* 0x34 */ s32 id_lsn;             // dvd_cd_id_sector (279)
    /* 0x38 */ s32 file_tbl_lsn;       // dvd_cd_fat_sector (280); never read
    /* 0x3C */ s32 group_tbl_lsn;      // dvd_cd_fid_sector (344); never read
    /* 0x40 */ s32 id_size;            // dvd_cd_id_size (48)
    /* 0x44 */ s32 file_tbl_size;      // dvd_cd_fat_size (0x20000); never read
    /* 0x48 */ s32 group_tbl_size;     // dvd_cd_fid_size (130); never read
    /* 0x4C */ s32 file_tbl_data_size; // dvd_cd_fat_data_size (2)
    /* 0x50 */ s32 unk50;
    /* 0x54 */ void* (*pc_load)(const char*, s32*); // PCload / HostPcLoad
    /* 0x58 */ const char* (*file_name_get)(s32);   // FileNameGet / HostFileNameGet
    /* 0x5C */ s32 host_fd;                         // file descriptor during a host read (HostReadQServe); -1 when idle
    /* 0x60 */ void (*pc_file_tbl_set)(const char*, s32); // PcFileTblSet / HostPcFileTblSet
    /* 0x64 */ void (*read_q_init)(void);                 // ReadQInit
    /* 0x68 */ void (*read_q_serve)(void);                // ReadQServe / HostReadQServe
    /* 0x6C */ u32 (*group_file_lsn_get)(s32, s32);       // CDfileSector2
    /* 0x70 */ s32 busy;                                  // 1 while an entry is being processed, 0 after
    /* 0x74 */ s32 busy_index;                            // index of that entry in read_q, -1 after
    /* 0x78 */ s32 (*read_q_lsn_add)(s32, void*, u32, void*, ReadQEntry*); // CDfileReadSector_CD / HostReadQLsnAdd
    /* 0x7C */ void (*read_spin_set)(s32);                                 // ReadSpinSet
    /* 0x80 */ s32 (*read_q_file_stat_get)(s32, s32);                      // ReadQFileStatGet
    /* 0x84 */ void (*movie_spin_set)(s32);                                // MovieSpinSet
    /* 0x88 */ s32 (*read_q_file_seek_add)(s32, s32);                      // ReadQFileSeekAdd / HostReadQFileSeekAdd
    /* 0x8C */ s32 (*read_q_lsn_seek_add)(s32);                            // ReadQLsnSeekAdd / HostReadQLsnSeekAdd
    /* 0x90 */ s32 (*read_q_file_part_add)(s32, void*, s32, u32, void*, ReadQEntry*); // ReadQFilePartAdd
    /* 0x94 */ s32 unk94;
} CdRead; // size: 0x98

/* Files installed on the HDD that stand in for archive entries, keyed by (group, no). Named after
 * their directory, "pfs0:/ex/%s" (what "ex" stands for is unknown). Entries of ex_file_tbl
 * (ex_file_cnt in use, 512 allocated), found by check_ex_file. */
typedef struct {
    /* 0x00 */ u8 group; // matched against check_ex_file's first argument
    /* 0x01 */ u8 pad1[0x8 - 0x1];
    /* 0x08 */ s32 no;     // matched against its second argument
    /* 0x0C */ s32 offset; // seek offset in the loose file
    /* 0x10 */ s32 size;   // read size
    /* 0x14 */ u8 pad14[0x24 - 0x14];
    /* 0x24 */ char name[0x10]; // file name under pfs0:/ex/
} ExFile;                       // size: 0x34

CdRead* GetCD(void);
char* get_read_buffer(void);
void cd_read_q_clear(s32);
s32 CDfileSize_CD(s32);
s32 cd_file_sector(s32);
s32 Sa_CdRead_task(s32 lsn, s32 size, void* buffer, sceCdRMode* mode, s32 group);
void cd_decode_data(ReadQEntry*);
void sa_read_callback(ReadQEntry*);
s32 CDfileReadSector_CD(s32 lsn, void* buffer, u32 size, void* callback, ReadQEntry* arg4);
void CdEnvInit(s32 mode);
ExFile* check_ex_file(s32, s32);
s32 check_ex_file_size(s32, s32);
void read_err_disp_set(s8 arg0);
void printf_write(void);

// Variant getters, defined in 171CC8.c (`jr ra; li v0, N`): nine values, seven variants each.
// Each selector at the top of libmscd.c returns its getter for FFXGetLang()'s region
s32 fr_system_file_sizetbl(void);
s32 fr_cd_id_sector(void);
s32 fr_cd_fat_sector(void);
s32 fr_cd_fid_sector(void);
s32 fr_cd_fat_size(void);
s32 fr_cd_id_size(void);
s32 fr_cd_fid_size(void);
s32 fr_cd_fat_data_size(void);
s32 fr_system_module_sizetbl(void);
s32 it_system_file_sizetbl(void);
s32 it_cd_id_sector(void);
s32 it_cd_fat_sector(void);
s32 it_cd_fid_sector(void);
s32 it_cd_fat_size(void);
s32 it_cd_id_size(void);
s32 it_cd_fid_size(void);
s32 it_cd_fat_data_size(void);
s32 it_system_module_sizetbl(void);
s32 jp_system_file_sizetbl(void);
s32 jp_cd_id_sector(void);
s32 jp_cd_fat_sector(void);
s32 jp_cd_fid_sector(void);
s32 jp_cd_fat_size(void);
s32 jp_cd_id_size(void);
s32 jp_cd_fid_size(void);
s32 jp_cd_fat_data_size(void);
s32 jp_system_module_sizetbl(void);
s32 uk_system_file_sizetbl(void);
s32 uk_cd_id_sector(void);
s32 uk_cd_fat_sector(void);
s32 uk_cd_fid_sector(void);
s32 uk_cd_fat_size(void);
s32 uk_cd_id_size(void);
s32 uk_cd_fid_size(void);
s32 uk_cd_fat_data_size(void);
s32 uk_system_module_sizetbl(void);
s32 us_system_file_sizetbl(void);
s32 us_cd_id_sector(void);
s32 us_cd_fat_sector(void);
s32 us_cd_fid_sector(void);
s32 us_cd_fat_size(void);
s32 us_cd_id_size(void);
s32 us_cd_fid_size(void);
s32 us_cd_fat_data_size(void);
s32 us_system_module_sizetbl(void);
s32 de_system_file_sizetbl(void);
s32 de_cd_id_sector(void);
s32 de_cd_fat_sector(void);
s32 de_cd_fid_sector(void);
s32 de_cd_fat_size(void);
s32 de_cd_id_size(void);
s32 de_cd_fid_size(void);
s32 de_cd_fat_data_size(void);
s32 de_system_module_sizetbl(void);
s32 es_system_file_sizetbl(void);
s32 es_cd_id_sector(void);
s32 es_cd_fat_sector(void);
s32 es_cd_fid_sector(void);
s32 es_cd_fat_size(void);
s32 es_cd_id_size(void);
s32 es_cd_fid_size(void);
s32 es_cd_fat_data_size(void);
s32 es_system_module_sizetbl(void);

extern volatile u8 D_0030DAB4;
extern ReadQEntry* D_0057C700;
extern CdRead cd_read;
extern ReadQEntry read_q[READ_Q_CNT];
extern char read_q_path[READ_Q_CNT][READ_Q_PATH_SIZE];

#endif
