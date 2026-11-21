#include <sdk/sifdev.h>
#include <sdk/eeregs.h>

#include "common.h"
#include "lib/movie.h"
#include "devkit.h"
#include "extern.h"
#include "lib/sasa.h"
#include "common/2D9430.h"

/*?*/ void func_0015CAE0(); /* static */
void func_0015F7E0(MovieCtx* m, s32 width, s32 height, s32 arg3);

extern MovieCtx* D_0030DA70;
extern s32 D_0030DA74;

void func_0015C588(s32 arg0) { D_0030DA74 = arg0; }

s32 func_0015C598(s8* datName, s8* fileName, MovieCtx* m, s32 mode) {
    s32 i;

    if (mode == 0) {
        func_0015F7E0(m, 512, 416, mode);
    } else {
        func_0015F7E0(m, 640, 448, mode);
    }

    func_0015A630(m);

    D_0030DA70->unk5075C = 0;

    for (i = 0;; i++) {
        D_0030DA70->unk505C4[i] = datName[i];

        if (datName[i] == 0) {
            break;
        }
    }

    for (i = 0;; i++) {
        D_0030DA70->unk50644[i] = fileName[i];

        if (fileName[i] == 0) {
            break;
        }
    }

    D_0030DA70->unk506E4 = 0;
    D_0030DA70->unk506E8 = 0;
    D_0030DA70->unk506EC = 0;
    D_0030DA70->unk506F0 = 0;
    D_0030DA70->unk503C0 = 0;
    D_0030DA70->unk503C4 = 0;
    D_0030DA70->unk503C8 = 0;
    D_0030DA70->unk503CC = 0;
    D_0030DA70->unk503D0 = 0;

    return 0;
}

s32 func_0015C6F8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, MovieCtx* m, s32 mode) {
    if (mode == 0) {
        func_0015F7E0(m, 512, 416, mode);
    } else {
        func_0015F7E0(m, 640, 448, mode);
    }

    func_0015A630(m);

    D_0030DA70->unk5075C = 1;
    D_0030DA70->unk505C4[0] = 0;
    D_0030DA70->unk50644[0] = 0;
    D_0030DA70->unk506E4 = arg0;
    D_0030DA70->unk506E8 = arg1;
    D_0030DA70->unk506EC = arg2;
    D_0030DA70->unk506F0 = arg3;
    D_0030DA70->unk503C0 = 0;
    D_0030DA70->unk503C4 = 0;
    D_0030DA70->unk503C8 = 0;
    D_0030DA70->unk503CC = 0;
    D_0030DA70->unk503D0 = 0;

    return 0;
}

void func_0015C7E8(void) { task_wait(1); }

void func_0015C7F0(void) {
    u8* cursor = D_0030DA70->unk5059C;
    u8* payload = cursor + 0x10;
    s32 recordSize = *(s32*)cursor + 0x10; // probably a header struct with first field representing size

    D_0030DA70->unk5059C = cursor + recordSize;

    if (recordSize != 0x10) {
        func_00254650(payload, D_0030DA70->unk5051C, 0x1C0, D_0030DA70);
        D_0030DA70->unk5076D = 1;
    }
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015C868);

s32 func_0015C908(s32 arg0, s32 arg1, MovieCtx* m) {
    if (m->unk5075C) {
        return func_0015B9C8(arg1, m);
    } else {
        return func_206C558(arg1, m);
    }
}

s32 func_0015C948(MovieCtx* m) {
    s32 status = -1;

    if (m->fd < 0) {
        return 0;
    }

    sceIoctl(m->fd, SCE_FS_EXECUTING, &status);
    return status != 0;
}

s32 func_0015C990(MovieCtx* m) {
    if (m->unk5075C) {
        return func_0015BB88(m);
    }
    return func_0015C948(m);
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015C9D0);

void func_0015CAC0(void) {
    // Unclear why this offsets 0x80 bytes into MovieCtx*
    SPAD_CALL((u8*)D_0030DA70 + 0x80, 0x10000, func_0015CAE0, NULL);
}

INCLUDE_RODATA("asm/jp_intl/nonmatchings/lib/movie_str", D_0056B448);

INCLUDE_RODATA("asm/jp_intl/nonmatchings/lib/movie_str", D_0056B458);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015CAE0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015D538);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015D570);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015D710);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015D920);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015DC58);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015DD20);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015DD98);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015DE70);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015E1B0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015E838);

void func_0015E8A0(void) {
    switch (D_0030DA70->unk506C8) {
    case 0:
        func_0015AEF0(D_0030DA70->unk5059C + 0x10, NULL, D_0030DA70);
        break;
    case 1:
        func_0015AEF0(D_0030DA70->unk5059C + 0x10, D_0030DA70->unk5059C + (D_0030DA70->unk50758 + 0x10), D_0030DA70);
        break;
    }
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015E8F0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015ED38);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015F008);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015F120);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015F178);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015F1D8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015F238);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015F2A8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015F318);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015F398);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015F4E8);

void func_0015F7E0(MovieCtx* m, s32 width, s32 height, s32 arg3) {
    s32 size;
    s32 i;

    D_0030DA70 = m;
    if (width != 0 || height != 0) {
        m->unk50514 = width / 16;
        m->unk50518 = height / 16;
        m->unk5051C = width;
        m->unk50520 = height;
    }

    D_0030DA70->unk50708 = 0xFFFF;
    D_0030DA70->unk506D8 = 0x7F;
    D_0030DA70->unk50524 = 0;
    D_0030DA70->unk50534 = 0;
    D_0030DA70->unk50528 = 0;
    D_0030DA70->unk5052C = 0;
    D_0030DA70->unk50530 = 0;
    D_0030DA70->unk50538 = 0;
    D_0030DA70->unk5053C = 0;
    D_0030DA70->unk50540 = 0;
    D_0030DA70->unk506CC = 0;
    D_0030DA70->unk506D0 = 0;
    D_0030DA70->unk506D4 = -1;
    D_0030DA70->unk505A0 = 0;
    D_0030DA70->unk505A4 = 0;
    D_0030DA70->unk505A8 = 0;
    D_0030DA70->unk505AC = 0;
    D_0030DA70->unk505C0 = 2;
    D_0030DA70->unk506C4 = 0;
    D_0030DA70->unk506C8 = 0;
    D_0030DA70->unk506DC = 0;
    D_0030DA70->fd = -1;
    D_0030DA70->unk5075F = 0;
    D_0030DA70->unk50760 = -1;
    D_0030DA70->unk50761 = 0;
    D_0030DA70->unk506E0 = 0;
    D_0030DA70->unk50762 = 0;
    D_0030DA70->unk50763 = 0;
    D_0030DA70->unk50765 = 0;
    D_0030DA70->unk50714 = 0;
    D_0030DA70->unk50767 = 0;
    D_0030DA70->unk5071C = 0;
    D_0030DA70->unk5070C = 0;
    D_0030DA70->unk50710 = 0;
    D_0030DA70->unk5076A = 0;
    D_0030DA70->unk5076B = 0;
    D_0030DA70->unk50768 = 0;
    D_0030DA70->unk50769 = 0;
    D_0030DA70->unk50766 = 0;
    D_0030DA70->unk50720 = 0;
    D_0030DA70->unk50724 = -1;
    D_0030DA70->unk50728 = -1;
    D_0030DA70->unk5076F = 0;
    D_0030DA70->unk50750 = 1;
    D_0030DA70->unk50770 = 0;
    D_0030DA70->unk50771 = 0;
    D_0030DA70->unk50772 = 0;
    D_0030DA70->unk50773 = 0;
    D_0030DA70->unk50548 = 0;
    D_0030DA70->unk5076D = 0;
    D_0030DA70->unk5076E = 0;
    D_0030DA70->unk50754 = 3;

    for (i = 0; i < 5; i++) {
        D_0030DA70->unk50588[i] = 0;
        D_0030DA70->unk50574[i] = 0;
        D_0030DA70->unk5054C[i] = 0;
    }

    if (arg3 == 0) {
        D_0030DA70->unk506F8 = 0xE3000;
        D_0030DA70->unk506FC = 0xE4000;
    } else {
        D_0030DA70->unk506F8 = 0xFF000;
        D_0030DA70->unk506FC = 0x100000;
    }

    // Stream read slots: 0-2 are three unk506FC-byte buffers right after the context, 3-4 sit at
    // 0x800000; unk506F4 marks the end of the in-RAM buffers
    size = D_0030DA70->unk506FC;
    D_0030DA70->unk50560[0] = (u8*)D_0030DA70 + sizeof(MovieCtx);
    D_0030DA70->unk50560[1] = D_0030DA70->unk50560[0] + size;
    D_0030DA70->unk50560[2] = D_0030DA70->unk50560[1] + size;
    D_0030DA70->unk50560[3] = (u8*)0x800000;
    D_0030DA70->unk50560[4] = D_0030DA70->unk50560[3] + size;
    D_0030DA70->unk506F4 = D_0030DA70->unk50560[2] + size;

    for (i = 0; i < 8; i++) {
        D_0030DA70->unk50730[i] = 0;
    }

    if (FFXGetVideoMode() == 0) {
        D_0030DA70->unk50758 = 0x6400;
    } else {
        D_0030DA70->unk50758 = 0x7800;
    }
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015FB10);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015FB88);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015FC00);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015FC88);

// SDK volatile writes reproduce the target with dtls13010's assembler; 991111-01 leaves the return slot empty.
// Two IPU DMA siblings show the same difference; movie-library assembler choice remains unresolved.
// Siblings: func_0015F178, func_0015F1D8
#ifndef NON_MATCHING
INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015FC98);
#else
void func_0015FC98(u32* tag) {
    DPUT_D4_TADR(tag);
    DPUT_D4_QWC(0);
    DPUT_D4_CHCR(0x105);
}
#endif

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_0015FCC8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_00160098);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_001600C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_00160378);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_00160398);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_001603C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_00160400);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_00160500);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_00160548);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_00160678);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_00160760);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_001607A0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_001607E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_00160808);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_00160848);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_001608B0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/movie_str", func_00160958);
