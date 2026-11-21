#ifndef EXTERN_H
#define EXTERN_H

/* Declarations for code whose source file isn't split yet, grouped by area. Move each group to its
 * owner's header once that file exists. */

#include "common.h"
#include "lib/libmscd.h"
#include "lib/sasa.h"

/* main program */
/*?*/ void func_00103828();
void* func_001038F8();
void func_0010E338(void);
s32 func_00116068(void);
void func_00119028(s32);
void func_00119038(s32);
char* func_0011A330(s32);
char* func_0011A470(void);       // user name?
const char* func_0011A480(void); // returns "sugimoto"
void func_0011A538(s32* out);
void func_0011A5A0(s32, s32);

// 0x126108-0x157778: not split yet, before moviefunc.ac (event script VM and native functions)
s32 func_00138220(void); // Switch AtelGetAsia (same call in TkInitSaveWork)?
void func_0013ABB0(/*?*/ s32);
s32 func_0013AD80(s32, s32);
s32 func_0013CEB8(s32, s32); // pops an int argument from the argument stack (arg 2); arg 1 only goes to the error call
/*?*/ void func_00145888();  // Switch AtelRemoveTotal (same call in TkRemove)?
void func_00145930(void);    // Switch AtelInitTotal (same call in TkInit)?
void func_00145BF0(void);    // Switch AtelInitSaveWork (same call in TkInitSaveWork)?
void func_0014AC58(void);    // Switch TkRefreshSoundMode (same call in TkInitSaveWork)?
void func_0014D790(const char*);
/*?*/ void func_0014E618();
void func_0014E6D8(void);
/*?*/ void func_0014E6E0();
/*?*/ void func_0014E700(void);
/*?*/ void func_0014E7D8();
/*?*/ void func_0014E828(s32);
/*?*/ void func_0014EF00();

// 0x15A540-0x15B320: not split yet, before movie_cd.c after moviefunc.ac
/*?*/ void func_0015AEF0(void*, void*, MovieCtx*); /* extern */

// 0x160988-0x1625F8: not split yet, between movie_str.c and libmscd.c
void func_00160B88(void);

/* HDD install: hddcopy.c */
s32 func_00165EB8(void);
void func_00165ED8(void);
s32 func_00165F30(s32);
void func_00165F88(void);
s8 func_00166370(void);
s32 func_00166380(void);
void func_00166438(void);
void func_00166650(s32, void*, s32, s32);
void func_00166798(char*, void*, s32, s32);
void func_00166878(void);
/*?*/ void func_00167C58(/*?*/ s32);
s32 func_00167F58(ExFile*);

/* 0x170BA4-0x171628: hand-written, before sa_task.c */
/* Hand-written: moves are `addu rd,$0,rs` (compiled code here uses `daddu rd,rs,$0`), it calls
 * through $1 (gcc never allocates `at`), has no frame, and switches sp to a caller-supplied buffer.
 * Saves ra/sp/s0 at stack[0..2], runs fn(arg) with sp = stack + size - 0x10, then restores them;
 * v0 from fn passes through. */
void SPAD_CALL(void* stack, u32 size, void* fn, void* arg); // calls a function on the given stack
/* Hand-written (`addu rd,$0,rs` moves, $1 as scratch, no frame). Patches printf to jump to fn:
 * copies printf's first two instructions to func_001715A0, which then jumps to printf+8 (so it
 * acts as the original printf), and overwrites printf's first two with `j fn; nop`.
 * The caller must flush the caches afterwards. */
void sa_printf_set(void* fn); // redirects printf to fn
s32 func_001715A0(const char* fmt, ...);

/* other game code */
// Switch yiSetDrawMask?
void func_001736D0(s32 mask);
// Switch yiGetDrawMask?
s32 func_001736E8(void);
/*?*/ void func_00173A50(/*?*/ s32);
/*?*/ void func_00173A70(/*?*/ s32);
u32 func_00173A98();
void func_00179058(s32, const char*, const char*, ...);
/*?*/ void func_001A55F0();
/*?*/ void func_001A9F98(/*?*/ s32, /*?*/ s32, /*?*/ s32, /*?*/ s32, /*?*/ s32, /*?*/ s32);
/*?*/ s32 func_001ACEE8(char*); // getRegionCode?

/* battle code */
/*?*/ void func_001AD0E8();

s32 func_001BD228(void);
void func_001BD278(s32); // Switch MsSetSaveConfigEnglish (same call in TkInitSaveWork)?
typedef struct {
    /* 0x000 */ u16 nowJumpId;
    /* 0x002 */ u16 lastJumpId;
    /* 0x004 */ u16 nowJumpMapNo;
    /* 0x006 */ u16 lastJumpMapNo;
    /* 0x008 */ u16 nowJumpMapIdNo;
    /* 0x00A */ u16 lastJumpMapIdNo;
    /* 0x00C */ u8 nowJumpIndex;
    /* 0x00D */ u8 lastJumpIndex;
    /* 0x00E */ s16 unkE;
    /* 0x010 */ u32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s8 unk20;
    /* 0x021 */ u8 unk21;
    /* 0x022 */ u8 unk22;
    /* 0x023 */ u8 unk23;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s8 unk28;
    /* 0x029 */ s8 unk29;
    /* 0x02A */ u8 saveStatus;
    /* 0x02B */ u8 newGame;
    /* 0x02C */ s32 unk2C[8];
    /* 0x04C */ s32 unk4C[20];
    /* 0x09C */ u8 unk9C[0x0AC - 0x09C];
    /* 0x0AC */ u8 unkAC[8];
    /* 0x0B4 */ s16 unkB4;
    /* 0x0B6 */ s16 unkB6;
    /* 0x0B8 */ u16 unkB8;
    /* 0x0BA */ u16 unkBA;
    /* 0x0BC */ u8 unkBC[0xC0 - 0xBC];
    /* 0x0C0 */ u16 unkC0;
    /* 0x0C2 */ u16 unkC2;
    /* 0x0C4 */ u16 unkC4;
    /* 0x0C6 */ u16 unkC6;
    /* 0x0C8 */ u16 unkC8;
    /* 0x0CA */ u16 unkCA;
    /* 0x0CC */ u16 unkCC;
    /* 0x0CE */ u16 unkCE;
    /* 0x0D0 */ s8 unkD0;
    /* 0x0D1 */ u8 unkD1[0x0D2 - 0x0D1];
    /* 0x0D2 */ s8 unkD2;
    /* 0x0D3 */ s8 unkD3;
    /* 0x0D4 */ s16 unkD4;
    /* 0x0D6 */ s8 unkD6;
    /* 0x0D7 */ s8 unkD7;
    /* 0x0D8 */ u8 unkD8[0x0E4 - 0x0D8];
    /* 0x0E4 */ s32 unkE4;
    /* 0x0E8 */ s16 unkE8;
    /* 0x0EA */ s16 unkEA;
    /* 0x0EC */ s8 unkEC;
    /* 0x0ED */ u8 unkED[0x10C - 0x0ED];
    /* 0x10C */ s32 unk10C[56];
} EventSave;
EventSave* func_001BE200(void); // returns &D_00319150
s32 func_001BE3B8(void);        // returns D_0031CE64

// Flags word D_0031CE5C, read and written one bit at a time (bit 16 by func_001BD228).
typedef struct {
    u32 unk0_0 : 7;
    u32 unk0_7 : 1;
} Unk0031CE5C;
Unk0031CE5C* func_001BF2B8(void); // returns &D_0031CE5C
void func_001DD808(/*?*/ s32);
void func_001DD860(/*?*/ s32);

// 0x1EF7D8- UI layer
/*?*/ void func_00202228(/*?*/ u32);
void func_00209738(void); // Switch TOInit (same call in TkInit)?
/*?*/ void func_0020A738();
// Switch TORemove (same call in TkRemove; empty here)?
void func_0020A798(void);
/*?*/ void func_0020AD98();
/*?*/ void func_0020D2A0();
s32 func_0020D378(void);
void func_00241F70(void); // Switch TkMenuLoadIcon (same call in TkInit)?

// 0x251098-0x253F44: sound library (EE side, IOP RPC)
s32 func_002517E8(s32);                            // SqsReportStandbyStatus?
void func_00251E08(void* data, s32 size, s32 lsn); // SqsInitWaveInfo?
void func_00251E80(void* data, s32 size, s32 lsn); // SqsInitMusicInfo?
void func_00251EF8(char* path);                    // SqsInitWaveInfoHdd?
void func_00251F28(char* path);                    // SqsInitMusicInfoHdd?
void func_002524B8(void* data);                    // SqsSeBlockDataSend?
void func_00252688(s32, s32);                      // SqsSeBlockWaveStandby?

void func_00254500(MovieCtx*);
/*?*/ void func_00254650(void*, s32, /*?*/ s32, MovieCtx*);
void func_00265A90(void); // Switch eiAbmLoad (same call in TkInit)?

// 0x292DD8-0x2D19F8: (op) effect operations and op_md model drawing
/*?*/ void func_002B2DF8(s32);
/*?*/ s32 func_002B3518(/*?*/ s32);
void func_002B3650(s32);

// 0x2D2258-
/*?*/ void func_002D34F8();

/* 0x2D5BE8- */
/*?*/ void func_002D5978();
void func_002D5BE8(s32);
s32 func_002D6170(s32);
s32 func_002D6418(void);
s32 func_002D6478(void);

#endif
