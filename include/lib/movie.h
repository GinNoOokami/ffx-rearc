#ifndef MOVIE_H
#define MOVIE_H

#include <sdk/libcdvd.h>

#include "common.h"
#include "lib/sasa.h"

struct MovieCtx {
    /* 0x00000 */ u8 pad0[0x10100 - 0x0];
    /* 0x10100 */ s32 unk10100;
    /* 0x10104 */ u8 pad10104[0x460E8 - 0x10104];
    /* 0x460E8 */ s32 unk460E8;
    /* 0x460EC */ s32 unk460EC;
    /* 0x460F0 */ s32 unk460F0;
    /* 0x460F4 */ s32 unk460F4;
    /* 0x460F8 */ s32 unk460F8;
    /* 0x460FC */ s8 unk460FC;
    /* 0x460FD */ u8 pad460FD[0x503C0 - 0x460FD];
    /* 0x503C0 */ s32 unk503C0;
    /* 0x503C4 */ s32 unk503C4;
    /* 0x503C8 */ s32 unk503C8;
    /* 0x503CC */ s32 unk503CC;
    /* 0x503D0 */ s32 unk503D0;
    /* 0x503D4 */ s32 unk503D4;
    /* 0x503D8 */ u8 pad503D8[0x50514 - 0x503D8];
    /* 0x50514 */ s32 unk50514; // w mpeg macroblock
    /* 0x50518 */ s32 unk50518; // h mpeg macroblock
    /* 0x5051C */ s32 unk5051C; // w pixels
    /* 0x50520 */ s32 unk50520; // h pixels
    /* 0x50524 */ s32 unk50524;
    /* 0x50528 */ s32 unk50528;
    /* 0x5052C */ s32 unk5052C;
    /* 0x50530 */ s32 unk50530;
    /* 0x50534 */ s32 unk50534;
    /* 0x50538 */ s32 unk50538;
    /* 0x5053C */ s32 unk5053C; // current slot
    /* 0x50540 */ s32 unk50540;
    /* 0x50544 */ s32 fd;
    /* 0x50548 */ s32 unk50548;
    /* 0x5054C */ s32 unk5054C[5];
    /* 0x50560 */ u8* unk50560[5]; // slot buffers
    /* 0x50574 */ s32 unk50574[5];
    /* 0x50588 */ s32 unk50588[5];
    /* 0x5059C */ void* unk5059C; // cursor to buffer frame?
    /* 0x505A0 */ s32 unk505A0;
    /* 0x505A4 */ s8 unk505A4;
    /* 0x505A5 */ u8 pad505A5[0x505A8 - 0x505A5];
    /* 0x505A8 */ s32 unk505A8;
    /* 0x505AC */ s8 unk505AC;
    /* 0x505AD */ u8 pad505AD[0x505B0 - 0x505AD];
    /* 0x505B0 */ s32 unk505B0;
    /* 0x505B4 */ s32 unk505B4;
    /* 0x505B8 */ s32 unk505B8;
    /* 0x505BC */ s32 unk505BC;
    /* 0x505C0 */ u32 unk505C0; // flags
    /* 0x505C4 */ char unk505C4[0x80];
    /* 0x50644 */ char unk50644[0x80];
    /* 0x506C4 */ s32 unk506C4;
    /* 0x506C8 */ s32 unk506C8;
    /* 0x506CC */ s32 unk506CC;
    /* 0x506D0 */ s32 unk506D0;
    /* 0x506D4 */ s32 unk506D4;
    /* 0x506D8 */ s32 unk506D8;
    /* 0x506DC */ s32 unk506DC;
    /* 0x506E0 */ s32 unk506E0;
    /* 0x506E4 */ s32 unk506E4;   // lsn
    /* 0x506E8 */ s32 unk506E8;   // size
    /* 0x506EC */ s32 unk506EC;   // lsn
    /* 0x506F0 */ s32 unk506F0;   // size
    /* 0x506F4 */ void* unk506F4; // buffer end
    /* 0x506F8 */ s32 unk506F8;   // read size (size − 0x1000)
    /* 0x506FC */ s32 unk506FC;   // slot size
    /* 0x50700 */ u8 pad50700[0x50708 - 0x50700];
    /* 0x50708 */ s32 unk50708;
    /* 0x5070C */ s32 unk5070C;
    /* 0x50710 */ s32 unk50710;
    /* 0x50714 */ s32 unk50714;
    /* 0x50718 */ u8 pad50718[0x5071C - 0x50718];
    /* 0x5071C */ s32 unk5071C;
    /* 0x50720 */ s32 unk50720;
    /* 0x50724 */ s32 unk50724;
    /* 0x50728 */ s32 unk50728;
    /* 0x5072C */ s32 unk5072C;
    /* 0x50730 */ s32 unk50730[7];
    /* 0x5074C */ u8 pad5074C[0x50750 - 0x5074C];
    /* 0x50750 */ s32 unk50750;
    /* 0x50754 */ s32 unk50754; // slot count
    /* 0x50758 */ s32 unk50758;
    /* 0x5075C */ s8 unk5075C;
    /* 0x5075D */ s8 unk5075D;
    /* 0x5075E */ u8 pad5075E[0x5075F - 0x5075E];
    /* 0x5075F */ s8 unk5075F;
    /* 0x50760 */ s8 unk50760;
    /* 0x50761 */ s8 unk50761;
    /* 0x50762 */ s8 unk50762;
    /* 0x50763 */ s8 unk50763;
    /* 0x50764 */ s8 unk50764; // group?
    /* 0x50765 */ s8 unk50765;
    /* 0x50766 */ s8 unk50766;
    /* 0x50767 */ s8 unk50767;
    /* 0x50768 */ s8 unk50768;
    /* 0x50769 */ s8 unk50769;
    /* 0x5076A */ s8 unk5076A;
    /* 0x5076B */ s8 unk5076B;
    /* 0x5076C */ s8 unk5076C;
    /* 0x5076D */ s8 unk5076D;
    /* 0x5076E */ s8 unk5076E;
    /* 0x5076F */ u8 unk5076F;
    /* 0x50770 */ u8 unk50770;
    /* 0x50771 */ u8 unk50771;
    /* 0x50772 */ s8 unk50772;
    /* 0x50773 */ s8 unk50773;
    /* 0x50774 */ u8 pad50774[0x50780 - 0x50774];
}; // size: 0x50780

// moviefunc.ac
s32 func_0015A530(void);
s32 func_0015A6A8(); // callers pass 1 or 2 args (moviefunc.ac adds 0); body reads only a0

// movie_cd.c
sceCdRMode* func_0015B320(void);
void func_0015B330(void);
s32 func_0015B3F8(s32 arg0);
s32 func_0015B778(u32 lsn, s32 size, void* buff, MovieCtx* m);
void func_0015B7E8(s32 arg0);
s32* func_0015B810(void (*callback)(s32));
s32 func_0015B830(void);
s32 func_0015B9C8(s32 arg0, MovieCtx* m);

// movie_str.c
void func_0015C7E8(void);
void func_0015DD98(void);

// devkit
/*?*/ s32 func_206C558(s32, MovieCtx*); /* extern */

#endif
