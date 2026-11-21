#include <sdk/eekernel.h>
#include <string.h>
#include <sdk/libgraph.h>
#include <sdk/libvu0.h>
#include <sdk/libdma.h>

#include "common.h"
#include "extern.h"
#include "lib/movie.h"
#include "devkit.h"
#include "lib/libmscd.h"
#include "lib/sa_task.h"
#include "lib/sasa.h"
#include "mem.h"
#include "game/battle.h"
#include "game/chr.h"
#include "game/atel.h"
#include "game/game.h"
#include "common/2D5820.h"
#include "common/2D8E28.h"
#include "common/2D93C0.h"
#include "common/2D9430.h"

#define FPS_NTSC 30
#define FPS_PAL 25

// What D_0030D090 is playing
typedef enum {
    MOVIE_STATE_NONE,
    MOVIE_STATE_MOVIE,    // func_00159128: movie_buff_org / D_0058F9D4
    MOVIE_STATE_IPICTURE, // func_00159CC8, func_00159EA8: D_0058F9E0
} MovieState;

typedef struct {
    /* 0x00000 */ u8 unk0[0xF7120];
    /* 0xF7120 */ s32 unkF7120; // fid
    /* 0xF7124 */ s32 unkF7124; // size
    /* 0xF7128 */ s32 unkF7128;
    /* 0xF712C */ s32 unkF712C;
    /* 0xF7130 */ s32 unkF7130; // use 16 bit pixel storage mode
    /* 0xF7134 */ s32 unkF7134;
    /* 0xF7138 */ s32 unkF7138; // group
    /* 0xF713C */ s32 unkF713C;
    /* 0xF7140 */ u32 unkF7140; // flags
    /* 0xF7144 */ s32 unkF7144;
    /* 0xF7148 */ s32 unkF7148;
    /* 0xF714C */ s32 unkF714C; // x
    /* 0xF7150 */ s32 unkF7150; // y
    /* 0xF7154 */ s32 unkF7154; // w
    /* 0xF7158 */ s32 unkF7158; // h
    /* 0xF715C */ s8 unkF715C;
    /* 0xF715D */ s8 unkF715D;
    /* 0xF715E */ u8 unkF715E[0xF7160 - 0xF715E];
    /* 0xF7160 */ void* unkF7160; // file buffer (the same value as D_0058F9DC, 64 bit aligned)
} Unk0058F9E0;                    // size: 0xF7164

// Likely the script call's argument stack (inferred): func_0013CEB8 reads a count at +0, values from +4 and
// type bytes at +0x54, which as { s32 count; s32 values[20]; u8 types[20]; } is 0x68 bytes.
typedef struct {
    s32 pad[26];
} UnkStructSize68; // size: 0x68

void func_00159630(void);

static s8 ipicture_flg = 0;
static s32 movie_ready = 0;

extern s32 D_0030D070;
extern s32 D_0030D074;
extern s32 D_0030D078;
extern s32 D_0030D07C; // flags
extern s32 D_0030D080;
extern s8 D_0030D084;
extern s8 D_0030D085;
extern s8 D_0030D086;
extern s8 D_0030D087;
extern s32 D_0030D088;
extern s32 D_0030D08C;
extern MovieState D_0030D090;
extern s32 D_0030D094;
extern SaTask* D_0030D098;
extern char D_0030D0B8[]; // a table of (fid, group) byte pairs, indexed by an even number

extern char D_0056B1A8[]; // "movie_buff_org!=NULL"
extern char D_0056B1C0[]; // "moviefunc.ac"
extern char D_0056B378[]; // "movie_buff_org==NULL"
extern char D_0056B3B0[]; // "ipicture_flg==0"

extern void* movie_buff_org;
extern MovieCtx* D_0058F9D4;
extern void* D_0058F9D8;        // raw Unk0058F9E0 allocation
extern u8* D_0058F9DC;          // raw file allocation
extern Unk0058F9E0* D_0058F9E0; // 64 bit aligned Unk0058F9E0 allocation
extern s32 D_0058F9E4;
extern s32 D_0058F9E8;
extern s32 D_0058F9EC;
extern u8 D_0058F9F0[0x2000];

const char* movie_ver_get(void) { return "Nov 28 2001  18:32:44"; }

void movie_err(const char* expr, const char* file, s32 line) {
    movie_ver_get();
    printf_write();
    dbgBreak();
}

s32 func_001577B0(void) { return func_002B3518(0x28F0); }

void func_001577D0(void) { func_002B3650(0x28F0); }

s8 func_001577D8(void) { return D_0030D086; }

void func_001577E8(void) { D_0030D086 = 1; }

void sa_cd_callback_init(s32 mode) {
    TaskGroupInit();
    sceCdInitEeCB(30, D_0058F9F0, sizeof(D_0058F9F0));
    func_0015B810(func_0015B7E8);

    if (FFXIsPC() == 1) {
        if (mode == 0) {
            CdEnvInit(0);
        } else {
            CdEnvInit(1);
        }

        if (FFXIsDebug()) {
            func_001AD0E8();
        }
    } else {
        CdEnvInit(1);
    }
}

void movie_init(void) {
    movie_ready = 0;
    D_0030D088 = 0;
    movie_buff_org = NULL;
    D_0058F9D4 = NULL;
    D_0058F9D8 = NULL;
    D_0058F9DC = NULL;
    D_0058F9E8 = 0;
    D_0058F9EC = 0;
    D_0030D090 = MOVIE_STATE_NONE;
    D_0030D094 = 0;
    ipicture_flg = 0;

    if (FFXIsDebug()) {
        func_206DB30(); // above retail PS2's addressable range (32mb)
    }

    func_001608B0();
}

void func_00157918(void) {}

void func_00157920(void) {}

void func_00157928(s32 arg0) {
    if (arg0) {
        D_0030D094 = 3;
    } else {
        D_0030D094 = 0;
    }
}

void func_00157948(void) {
    s32 unk;

    D_0030D086 = 0;
    read_err_disp_main();
    if (D_0030D094 == 3) {
        func_2070000(3);
    }
    func_00160958();

    if (D_0030D090 == MOVIE_STATE_NONE) {
        return;
    }

    switch (D_0030D090) {
    case MOVIE_STATE_MOVIE:
        if (movie_buff_org == NULL) {
            break;
        }

        func_0010E338();
        sceGsSyncPath(0, 0);

        if (FFXIsPC() == 1) {
            func_20727C8();
        }

        if (!movie_ready) {
            break;
        }

        func_0015C588(func_001577B0());
        func_0011A538(&unk);

        D_0058F9D4->unk50534 = unk & 1;
        D_0058F9D4->unk506C8 = D_0030D070;
        D_0058F9D4->unk50714 = D_0030D070;

        if (func_00116068()) {
            D_0058F9D4->unk505C0 &= ~0x4040;
        } else {
            D_0058F9D4->unk505C0 |= 0x4040;
        }

        D_0030D098->run();
        func_001577D0();

        if (D_0058F9D4->unk5076D) {
            func_00254500(D_0058F9D4);
            D_0030D085 = 1;
        }

        func_0011A5A0(D_0030D080, 0);
        if (D_0030D080 == 0 && D_0058F9D4->unk506DC) {
            func_00119028(1);
            func_00119038(1);
        }

        D_0030D08C = D_0058F9D4->unk50528 + 1;
        if (D_0058F9D4->unk50528 == D_0058F9D4->unk5052C) {
            u32 flags = D_0058F9D4->unk505C0;

            if (flags & 4) {
                if (!(flags & 0x40)) {
                    if (!(flags & 0x1000)) {
                        D_0058F9D4->unk50530++;
                        if (D_0058F9D4->unk50530 > 600) {
                            D_0058F9D4->unk505C0 |= 0x9000;
                            D_0030D08C = D_0058F9D4->unk50708 + 1;
                            movie_stop_prog();
                        }
                    }
                }
            }
        } else {
            D_0058F9D4->unk5052C = D_0058F9D4->unk50528;
            D_0058F9D4->unk50530 = 0;
        }
        break;
    case MOVIE_STATE_IPICTURE:
        if (D_0030D088) {
            D_0030D098->run();
        }
        break;
    }
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_00157BC8);

typedef union {
    u128 ul128;
    u64 ul64[2];
    u32 ui32[4];
} QWdata;

// DMA packet drawing one textured sprite: TEXFLUSH, TEX0_1, TEX1_1 (A+D), then a sprite with two
// UV/RGBAQ/XYZF2 vertices (PACKED)
typedef struct {
    /* 0x00 */ QWdata dmatag; // cnt, 11 qwords
    /* 0x10 */ u64 giftag0[2];
    /* 0x20 */ u64 texflush;
    /* 0x28 */ u64 texflushaddr;
    /* 0x30 */ u64 tex0;
    /* 0x38 */ u64 tex0addr;
    /* 0x40 */ u64 tex1;
    /* 0x48 */ u64 tex1addr;
    /* 0x50 */ u64 giftag1[2];
    /* 0x60 */ sceVu0IVECTOR uv0;
    /* 0x70 */ sceVu0IVECTOR rgbaq0;
    /* 0x80 */ sceVu0IVECTOR xyzf0;
    /* 0x90 */ sceVu0IVECTOR uv1;
    /* 0xA0 */ sceVu0IVECTOR rgbaq1;
    /* 0xB0 */ sceVu0IVECTOR xyzf1;
    /* 0xC0 */ QWdata endtag; // end
} SpritePacket;               // size: 0xD0

void func_001581E0(SpritePacket* p, u32 tbp, s32 x, s32 y, s32 w, s32 h, s32 psm) {
    // TEX0 TW/TH: log2 of the texture size, w rounded up to a power of 2. w <= 16 gives 1, not 4, as in
    // the original code.
    s32 tw = 1;
    if (w > 16) {
        tw = 5;
    }
    if (w > 32) {
        tw = 6;
    }
    if (w > 64) {
        tw = 7;
    }
    if (w > 128) {
        tw = 8;
    }
    if (w > 256) {
        tw = 9;
    }
    if (w > 512) {
        tw = 10;
    }

    x += 0x800;
    y += 0x800;
    x -= w / 2;
    y -= h / 2;

    p->dmatag.ul128 = 0;
    p->dmatag.ui32[0] = 0x1000000B;
    p->giftag0[0] = SCE_GIF_SET_TAG(3, 0, 0, 0, SCE_GIF_PACKED, 1);
    p->giftag0[1] = SCE_GIF_PACKED_AD;
    p->texflush = 0;
    p->texflushaddr = SCE_GS_TEXFLUSH;
    p->tex0 = SCE_GS_SET_TEX0_1(tbp, w / 64, psm, tw, tw, 0, 0, 0, 0, 0, 0, 0);
    p->tex0addr = SCE_GS_TEX0_1;
    p->tex1 = SCE_GS_SET_TEX1_1(0, 0, SCE_GS_LINEAR, SCE_GS_LINEAR, 0, 0, 0);
    p->tex1addr = SCE_GS_TEX1_1;
    p->giftag1[0] =
        SCE_GIF_SET_TAG(1, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 0, 0, 1, 0, 0), SCE_GIF_PACKED, 6);
    p->giftag1[1] = SCE_GS_UV | (SCE_GS_RGBAQ << 4) | (SCE_GS_XYZF2 << 8) | (SCE_GS_UV << 12) | (SCE_GS_RGBAQ << 16) |
                    (SCE_GS_XYZF2 << 20);
    p->uv0[0] = 16;
    p->uv0[1] = 16;
    p->uv0[2] = 0x3F800000; // 1.0f, unused: the GS ignores words 2-3 of a PACKED UV qword
    p->uv0[3] = 0;
    p->rgbaq0[0] = 0x80;
    p->rgbaq0[1] = 0x80;
    p->rgbaq0[2] = 0x80;
    p->rgbaq0[3] = 0x80;
    p->xyzf0[0] = x << 4;
    p->xyzf0[1] = y << 4;
    p->xyzf0[2] = 0xFFFFFF;
    p->xyzf0[3] = 0;
    p->uv1[0] = w << 4;
    p->uv1[1] = h << 4;
    p->uv1[2] = 0x3F800000; // 1.0f, unused: the GS ignores words 2-3 of a PACKED UV qword
    p->uv1[3] = 0;
    p->rgbaq1[0] = 0x80;
    p->rgbaq1[1] = 0x80;
    p->rgbaq1[2] = 0x80;
    p->rgbaq1[3] = 0x80;
    p->xyzf1[0] = (x + w) << 4;
    p->xyzf1[1] = (y + h) << 4;
    p->xyzf1[2] = 0xFFFFFF;
    p->xyzf1[3] = 0;
    p->endtag.ul128 = 0;
    p->endtag.ui32[0] = 0x70000000;
}

void func_001583F0(void) {
    void* buffer;
    sceDmaChan* ch;
    s32 psm;

    if (D_0030D090 == MOVIE_STATE_IPICTURE && D_0030D088 && D_0058F9E0->unkF7144 && D_0058F9E0->unkF7148) {
        sceGsSyncPath(0, 0);
        ch = sceDmaGetChan(SCE_DMA_GIF);
        psm = !D_0058F9E0->unkF7130 ? SCE_GS_PSMCT32 : SCE_GS_PSMCT16;
        buffer = func_001038F8();

        func_001581E0(buffer, D_0058F9E4, D_0058F9E0->unkF714C, D_0058F9E0->unkF7150, D_0058F9E0->unkF7154,
                      D_0058F9E0->unkF7158, psm);

        FlushCache(0);
        sceDmaSend(ch, buffer);
        sceGsSyncPath(0, 0);
    }
    FileReadMain();
}

void func_001584E0(void) {}

void func_001584E8(u32 arg0) {
    if (movie_buff_org == NULL) {
        movie_err(D_0056B1A8, D_0056B1C0, 799);
    }
    D_0058F9D4->unk505C0 |= arg0;
}

void func_00158548(s32 arg0) {
    if (movie_buff_org == NULL) {
        movie_err(D_0056B1A8, D_0056B1C0, 804);
    }
    D_0058F9D4->unk505C0 &= ~arg0;
}

void func_001585B0(void) {
    if (movie_buff_org == NULL) {
        movie_err(D_0056B1A8, D_0056B1C0, 809);
    }

    movie_buff_org = NULL;
    if (D_0058F9E8 != 0) {
        D_0058F9E8 = 0;
        D_0058F9EC = 0;
    }

    D_0030D098->remove();
    D_0030D098 = NULL;
    movie_ready = 0;
    D_0030D090 = MOVIE_STATE_NONE;
    D_0058F9D4 = NULL;
}

void func_00158640(void) {
    if (D_0030D084) {
        D_0030D084 = 0;
        func_0020D2A0();
    }

    if (D_0058F9D4 != NULL) {
        D_0058F9D4->unk5076D = 0;
        if (D_0058F9D4->unk50773) {
            func_00173A70(0x800);
        }
    }

    if (D_0030D085) {
        func_001A9F98(0, 0, 0, 0, 0, 0);
        D_0030D085 = 0;
    }
}

void func_001586D8(void) {
    if (D_0030D085) {
        if (D_0058F9D4 != NULL) {
            D_0058F9D4->unk5076D = 0;
        }

        func_001A9F98(0, 0, 0, 0, 0, 0);
        D_0030D085 = 0;
    }
}

void func_00158738(s32* arg0) {
    arg0[0] = 0;
    arg0[1] = 0;
}

void func_00158748(void) {
    D_0058F9E0->unkF715D = 1;
    do {
        D_0030D098->run();
    } while (D_0058F9E0->unkF715D);

    func_00160098();
    if (D_0058F9E0->unkF715C) {
        Mem_Free(D_0058F9DC, 10);
        Mem_Free(D_0058F9D8, 10);
    }

    D_0030D098->remove();
    D_0030D098 = NULL;
    D_0058F9D8 = NULL;
    D_0058F9DC = NULL;
    D_0058F9E0 = NULL;
    D_0030D088 = 0;
    D_0030D090 = MOVIE_STATE_NONE;
    ipicture_flg = 0;
}

u32 movie_status_resulti(void) {
    switch (D_0030D090) {
    case MOVIE_STATE_MOVIE:
        if (movie_buff_org == NULL || !movie_ready) {
            return 0;
        }
        return D_0058F9D4->unk505C0;
    case MOVIE_STATE_IPICTURE:
        if (D_0058F9D8 == NULL) {
            return 0;
        }
        if (D_0058F9DC == NULL) {
            return 0;
        }
        return D_0058F9E0->unkF7140;
    }

    return 0;
}

s32 func_001588D8(void) {
    if (!FFXGetVideoMode()) {
        return D_0030D08C;
    }
    return D_0030D08C * FPS_NTSC / FPS_PAL;
}

s32 movie_frame_pal_resulti(void) { return D_0030D08C; }

s32 func_00158938(void) {
    if (!FFXGetVideoMode()) {
        return D_0030D08C;
    }
    return D_0030D08C * FPS_NTSC / FPS_PAL; // PAL mode: scale from 25 -> 30 frames a second
}

s32 func_00158988(void) {
    if (movie_buff_org == NULL || !movie_ready) {
        return 0xFFFF;
    }
    return D_0058F9D4->unk50708;
}

s32 func_001589C0(void) {
    if (movie_buff_org == NULL || !movie_ready) {
        return 0xFFFF;
    }
    return D_0058F9D4->unk50708;
}

s32 func_001589F8(void) {
    func_00159630();
    return 1;
}

s32 movie_op_frame_draw_acc_path3_resulti(void) {
    s32 out;
    func_0011A538(&out);
    func_002B2DF8(out & 1);
    return 1;
}

void func_00158A48(void) {
    if (D_0030D090 == MOVIE_STATE_MOVIE && movie_buff_org != NULL && movie_ready) {
        func_001584E8(8);
    }
}

INCLUDE_RODATA("asm/jp_intl/nonmatchings/lib/moviefunc_ac", D_0056B1A8);

INCLUDE_RODATA("asm/jp_intl/nonmatchings/lib/moviefunc_ac", D_0056B1C0);

s32 func_00158A88(void) {
    s32 out;

    switch (D_0030D090) {
    case MOVIE_STATE_MOVIE:
        if (movie_buff_org == NULL) {
            movie_err(D_0056B1A8, D_0056B1C0, 1096);
        }
        if (!movie_ready) {
            movie_err("movie_ready!=0", D_0056B1C0, 1097);
        }

        D_0058F9D4->unk50772 = 0;
        switch (D_0030D087) {
        case 0:
            func_0015A6A8(D_0058F9D4, 0);
            D_0030D087 = 1;
        case 1:
            if (D_0058F9D4->fd < 0) {
                D_0030D087 = 40;
                goto step40;
            }
            D_0030D087 = 2;
        case 2:
            if (D_0058F9D4->unk5075D) {
                D_0030D087 = 10;
                goto step10;
            }
            if (D_0058F9D4->unk5075C) {
                D_0030D087 = 30;
                goto step30;
            }
            D_0030D087 = 3;
        case 3:
            if (func_0015C990(D_0058F9D4)) {
                break;
            }
            func_206C538(D_0058F9D4->fd);
            D_0030D087 = 40;
            goto step40;
        case 10:
        step10:
            if (func_0015C948(D_0058F9D4)) {
                break;
            }
            func_206C538(D_0058F9D4->fd);
            D_0030D087 = 40;
            goto step40;
        case 30:
        step30:
            if (!sceCdPause()) {
                break;
            }
            D_0030D087 = 35;
        case 35:
            if (func_0015C990(D_0058F9D4)) {
                break;
            }
            D_0030D087 = 40;
        case 40:
        step40:
            D_0058F9D4->fd = -1;
            if (!D_0058F9D4->unk50714) {
                D_0030D087 = 100;
                goto step100;
            }
            func_002D5BE8(1);
            D_0030D087 = 50;
        case 50:
            if (func_002D6170(0)) {
                break;
            }
            D_0030D087 = 100;
            D_0058F9D4->unk50714 = 0;
        case 100:
        step100:
            func_0011A538(&out);
            if (!(out & 1)) {
                break;
            }
            if (D_0030D080) {
                func_0011A5A0(0, 0);
                D_0030D080 = 0;
            }
            func_00158640();
            func_001585B0();
            if (D_0030D07C & 0x01000000) {
                func_00173A50(0x01000000);
            }
            return 1;
        }
        return 0;
    case MOVIE_STATE_IPICTURE:
        if (D_0058F9D8 == NULL) {
            return 1;
        }
        if (D_0058F9DC == NULL) {
            return 1;
        }
        func_00158748();
        return 1;
    }
    return 1;
}

void movie_stop_prog(void) {
    switch (D_0030D090) {
    case MOVIE_STATE_MOVIE:
        if (movie_buff_org == NULL || !movie_ready) {
            return;
        }

        D_0058F9D4->unk50772 = 0;
        func_0015D570(D_0058F9D4, 0);

        if (D_0030D080) {
            func_0011A5A0(0, 0);
            D_0030D080 = 0;
            func_00158640();
            func_001585B0();
        } else {
            func_00158640();
            func_001585B0();
        }

        if (D_0030D07C & 0x01000000) {
            func_00173A50(0x01000000);
        }
        break;
    case MOVIE_STATE_IPICTURE:
        if (D_0058F9D8 == NULL || D_0058F9DC == NULL) {
            return;
        }
        func_00158748();
        break;
    }

    movie_ready = 0;
    D_0030D090 = MOVIE_STATE_NONE;
}

// Block copy of UnkStructSize68 creates an inline memcpy to the local stack frame
s32 func_00158E60(s32 unused1, s32 unused2, UnkStructSize68 unk) { return 0; }

s32 movie_pause_resulti(s32 arg0, s32 arg1, s32 arg2) {
    if (movie_buff_org == NULL || !movie_ready) {
        return 0;
    }

    if (func_0013CEB8(arg0, arg2) == 0) {
        func_00158548(0x40);
    } else {
        func_001584E8(0x40);
    }
    return 0;
}

s32 movie_ch_resulti(s32 arg0, s32 arg1, s32 arg2) {
    s32 result = func_0013CEB8(arg0, arg2);
    D_0030D070 = result % 2;
    return 0;
}

void func_00158FC8(void) {
    if (func_001BF2B8()->unk0_7) {
        D_0030D070 = 1;
    } else {
        D_0030D070 = 0;
    }

    if (movie_buff_org != NULL) {
        D_0058F9D4->unk50714 = D_0030D070;
        D_0058F9D4->unk506C8 = D_0030D070;
    }
}

s32 movie_vol_resulti(s32 arg0, s32 arg1, s32 arg2) {
    s32 val1 = func_0013CEB8(arg0, arg2);
    s32 val2 = func_0013CEB8(arg0, arg2);
    D_0030D078 = val1;
    D_0030D074 = val2;
    return 0;
}

void movie_start_debug_init(s32 arg0, s32* arg1, s32 arg2) {
    s32 val1 = func_0013CEB8(arg0, arg2);
    s32 val2 = func_0013AD80(arg0, func_0013CEB8(arg0, arg2));

    arg1[0] = val1;
    arg1[1] = val2;
}

s32 movie_start_debug_exec(void) { return func_002D6418() ? 0 : 5; }

INCLUDE_RODATA("asm/jp_intl/nonmatchings/lib/moviefunc_ac", D_0056B378);

void func_00159128(u8* arg0, u8* arg1, s32 flags) {
    s32 size;

    if (movie_buff_org != NULL) {
        movie_err(D_0056B378, D_0056B1C0, 1380);
    }

    if (cd_read.mode != 0) {
        movie_err("cd_read.m_mode==READ_MODE_PC", D_0056B1C0, 1381);
    }

    if (ipicture_flg) {
        movie_err(D_0056B3B0, D_0056B1C0, 1382);
    }

    D_0030D085 = 0;
    D_0030D087 = 0;
    D_0030D084 = 1;
    D_0030D086 = 0;

    size = TaskBuffSize(1);
    D_0030D098 = TaskBuffInit(1, OVERLAY_MEM_ADDR, 0);

    D_0058F9D4 = movie_buff_org = OVERLAY_MEM_ADDR + size;
    D_0058F9E8 = 0;
    D_0058F9EC = 0;

    cd_read.group_set(21);
    D_0058F9D4->unk50764 = 21;

    func_0015C598(arg1, arg0, D_0058F9D4, D_0030D080);

    D_0058F9D4->unk505C0 |= flags & 0x12000;
    D_0058F9D4->unk5075F = D_0030D080;
    D_0058F9D4->unk50760 = -1;
    D_0058F9D4->unk50761 = 0;
    D_0058F9D4->unk5076C = 1;
    D_0058F9D4->unk5076E = (flags >> 11) & 1;

    D_0030D098->create(func_0015CAC0, 1, 0);

    func_001584E8(0x100);

    movie_ready = 1;
    D_0030D090 = MOVIE_STATE_MOVIE;
}

INCLUDE_RODATA("asm/jp_intl/nonmatchings/lib/moviefunc_ac", D_0056B3B0);

typedef struct {
    s32 flags;
    u8* ptr;
} Unk;

s32 movie_start_debug_resulti(s32 unused, s32* arg1) {
    u8 sz[0x40];
    u8 dat[0x40];
    CdRead* cd;
    u8* ptr;
    s32 flags;
    s32 size;
    s32 i;
    s32 j;
    s32* args = arg1;

    cd = GetCD();
    if (movie_buff_org != NULL) {
        movie_err(D_0056B378, D_0056B1C0, 1440);
    }

    if (cd->mode != 0) {
        movie_err("cd->m_mode==READ_MODE_PC", D_0056B1C0, 1441);
    }

    if (ipicture_flg != 0) {
        movie_err(D_0056B3B0, D_0056B1C0, 1442);
    }

    D_0030D085 = 0;
    D_0030D087 = 0;
    D_0030D084 = 1;
    D_0030D08C = 0;
    D_0030D086 = 0;

    size = TaskBuffSize(1);
    D_0030D098 = TaskBuffInit(1, OVERLAY_MEM_ADDR, 0);
    D_0058F9D4 = movie_buff_org = OVERLAY_MEM_ADDR + size;

    flags = *args++;
    ptr = (u8*)*args;

    if (ptr == NULL) {
        movie_err("ptr!=NULL", D_0056B1C0, 1468);
    }

    if (ptr[0] == 0) {
        movie_err("ptr[0]!=0", D_0056B1C0, 1469);
    }

    D_0058F9E8 = 0;
    D_0058F9EC = 0;
    cd->group_set(21);
    D_0058F9D4->unk50764 = 21;

    i = 0;
    sz[i] = ptr[i];
    dat[i] = ptr[i];
    if (ptr[i] != 0) {
        do {
            i++;
            sz[i] = ptr[i];
            dat[i] = ptr[i];
        } while (ptr[i] != 0);
    }

    j = i;
    if (j != 0) {
        for (j--; j > 0 && dat[j] != '/' && dat[j] != '.'; j--) {
        }
        if (dat[j] != '.') {
            dat[i] = '.';
            sz[i] = '.';
            j = i;
        }
    }

    dat[j + 1] = 'd';
    dat[j + 2] = 'a';
    dat[j + 3] = 't';
    dat[j + 4] = '\0';

    sz[j + 1] = 's';
    sz[j + 2] = 'z';
    sz[j + 3] = '\0';

    func_00159128(sz, dat, flags);
    return 0;
}

void func_00159620(s32 arg0) { D_0030D080 = arg0; }

void func_00159630(void) {
    if (movie_buff_org != NULL) {
        D_0058F9D4->unk505C0 &= ~0x10000;
    }
}

void func_00159668(void) {
    D_0030D07C = func_00173A98();
    if (D_0030D07C & 0x01000000) {
        func_00173A70(0x01000000);
    }
}

void func_001596A8(s32 id, s32 flags);

// Not matching yet: with NON_MATCHING the C below is one register off (2 words). In the else
// branch the target loads both cd->file_size_get(nextFid) and the next cd->file_lsn_get into v1;
// ours puts the first in a1. gcse hoists the tail's flags >> 11 and %hi values into the branch and
// sched1 spreads them between the calls; our order leaves the second call directly followed by the
// third function-pointer load, and local-alloc pads lifetimes by one insn when sched2 runs, so the
// two pointers can't share v1.
#ifndef NON_MATCHING
INCLUDE_ASM("asm/jp_intl/nonmatchings/lib/moviefunc_ac", func_001596A8);
#else
void func_00159E60(s32 id, s32* group, s32* fid);

void func_001596A8(s32 id, s32 flags) {
    u8 buffer[0x40];
    u8 dat[0x40];
    CdRead* cd;
    u8* name;
    s32 size;
    s32 group;
    s32 fid;
    s32 i;

    if (movie_buff_org != NULL) {
        movie_err(D_0056B378, D_0056B1C0, 1535);
    }
    if (ipicture_flg != 0) {
        movie_err(D_0056B3B0, D_0056B1C0, 1537);
    }

    D_0030D085 = 0;
    D_0030D087 = 0;
    D_0030D084 = 1;
    D_0030D08C = 0;
    D_0030D086 = 0;

    size = TaskBuffSize(1);
    D_0030D098 = TaskBuffInit(1, OVERLAY_MEM_ADDR, 0);
    D_0058F9D4 = movie_buff_org = OVERLAY_MEM_ADDR + size;

    cd = GetCD();
    func_00159E60(id, &group, &fid);
    cd->group_set(group);

    D_0058F9E8 = 0;
    D_0058F9EC = 0;

    if (cd->mode == 0 && ffx_hddmode == 0) {
        name = (u8*)cd->file_name_get(fid);
        for (i = 0;; i++) {
            buffer[i] = name[i];
            dat[i] = name[i];

            if (name[i] == 0) {
                break;
            }
        }

        for (i--; dat[i] != '.'; i--) {
        }

        dat[i + 1] = 'd';
        dat[i + 2] = 'a';
        dat[i + 3] = 't';
        dat[i + 4] = '\0';

        func_0015C598(dat, buffer, D_0058F9D4, D_0030D080);
    } else {
        s32 nextFid = fid + 1;
        s32 nextLsn = cd->file_lsn_get(nextFid);
        s32 nextSize = cd->file_size_get(nextFid);
        s32 lsn = cd->file_lsn_get(fid);
        s32 size = cd->file_size_get(fid);

        func_0015C6F8(nextLsn, nextSize, lsn, size, D_0058F9D4, D_0030D080);
    }

    if (id == 0x2E) {
        D_0058F9D4->unk50773 = 1;
    } else {
        D_0058F9D4->unk50773 = 0;
    }

    D_0058F9D4->unk50764 = group;
    D_0058F9D4->unk505C0 |= flags & 0x12000;
    D_0058F9D4->unk5075F = D_0030D080;
    D_0058F9D4->unk50760 = -1;
    D_0058F9D4->unk50761 = 0;

    if (id == 0x20) {
        D_0058F9D4->unk5076C = 0;
    } else {
        D_0058F9D4->unk5076C = 1;
    }

    D_0058F9D4->unk5076E = (flags >> 11) & 1;
    D_0030D098->create(func_0015CAC0, 1, 0);

    func_001584E8(0x100);

    D_0030D090 = MOVIE_STATE_MOVIE;
    movie_ready = 1;
}
#endif

void func_00159A68(s32 arg0, s32* arg1, s32 arg2) {
    s32 val1;
    s32 val2;

    func_002D6418();

    val1 = func_0013CEB8(arg0, arg2);
    val2 = func_0013CEB8(arg0, arg2);
    arg1[0] = val1;
    arg1[1] = val2;
}

s32 func_00159AD0(void) { return func_002D6418() ? 0 : 5; }

s32 func_00159AF8(s32 unused, s32* args) {
    func_001596A8(args[1], args[0]);
    return 0;
}

void func_00159B20(void) {}

s32 func_00159B28(void) {
    if (movie_buff_org == NULL || !movie_ready) {
        return 5;
    }

    if (D_0058F9D4->unk505C0 & 0x8000) {
        return 5;
    }

    if (!(D_0058F9D4->unk505C0 & 0x100)) {
        return 5;
    }

    if (D_0058F9D4->unk505C0 & 0x200) {
        func_00158548(0x100);
    }
    return 0;
}

s32 func_00159BA0(s32 unused1, s32 unused2, UnkStructSize68 unk) { return 0; }

void func_00159C68(void) {
    if (movie_buff_org != NULL && movie_ready) {
        if (!(D_0058F9D4->unk505C0 & 0x8000)) {
            if (D_0058F9D4->unk505C0 & 0x100) {
                func_00158548(0x100);
            }
        }
    }
}

s32 func_00159CB8(void) { return ALIGN_64(ALLOC_ALIGN_TYPE_64(Unk0058F9E0)); }

void func_00159CC8(s32 flags, void* buff, s32 size, Unk0058F9E0* arg3, void* task_buff) {
    if (ipicture_flg) {
        movie_err(D_0056B3B0, D_0056B1C0, 1740);
    }

    ipicture_flg = 1;
    D_0030D098 = TaskBuffInit(1, task_buff, 0);
    D_0058F9DC = buff;
    D_0058F9D8 = arg3;
    D_0058F9E0 = arg3;

    arg3->unkF7160 = buff;
    arg3->unkF7124 = size;
    arg3->unkF715D = 0;

    D_0058F9E0->unkF715C = 0;
    D_0030D098->create(func_0015FC88, 0, 0)->args[0] = (s32)D_0058F9E0;

    if (flags & 0x400) {
        D_0058F9E4 = D_0058F9E0->unkF7128 = 0;
        D_0058F9E4 = D_0058F9E0->unkF712C = 0xD00;
    } else {
        D_0058F9E4 = D_0058F9E0->unkF7128 = 0x2F00;
        D_0058F9E4 = D_0058F9E0->unkF712C = 0x2F00;
    }

    D_0058F9E0->unkF7120 = -1;
    D_0058F9E0->unkF7140 = flags & 0x480;
    D_0058F9E0->unkF7144 = 0;
    D_0058F9E0->unkF713C = 0;
    D_0058F9E0->unkF7134 = 0;

    if (flags & 0x800) {
        D_0058F9E0->unkF7130 = 1;
        if (flags & 0x1000) {
            D_0058F9E0->unkF7134 = 1;
        }
    } else {
        D_0058F9E0->unkF7130 = 0;
    }

    D_0030D088 = 1;
    D_0030D090 = MOVIE_STATE_IPICTURE;
}

void func_00159E60(s32 id, s32* group, s32* fid) {
    if (id >= 0x68 && id <= 0x78) {
        *fid = id - 0x32;
        *group = 0x31;
    } else {
        *fid = D_0030D0B8[id];
        *group = D_0030D0B8[id + 1];
    }
}

s32 func_00159EA8(s32 arg0, s32 arg1, s32 arg2) {
    CdRead* archive;
    s32 group;
    s32 fid;
    s32 size;
    s32 id;
    s32 flags;

    flags = func_0013CEB8(arg0, arg2);
    id = func_0013CEB8(arg0, arg2);

    if (ipicture_flg) {
        movie_err(D_0056B3B0, D_0056B1C0, 1907);
    }

    ipicture_flg = 1;
    archive = GetCD();
    func_00159E60(id, &group, &fid);
    archive->group_set(group);
    size = archive->file_size_get(fid);

    D_0030D098 = TaskBuffAlloc(1);
    D_0058F9D8 = Mem_Alloc(ALLOC_ALIGN_TYPE_64(Unk0058F9E0), 10, D_0056B1C0, 1921);
    D_0058F9DC = Mem_Alloc(ALLOC_ALIGN_SIZE_64(size), 10, D_0056B1C0, 1922);
    D_0058F9E0 = (Unk0058F9E0*)ALIGN_64((u32)D_0058F9D8);
    D_0058F9E0->unkF7160 = (void*)ALIGN_64((u32)D_0058F9DC);
    D_0058F9E0->unkF7124 = size;
    D_0058F9E0->unkF715D = 0;

    D_0058F9E0->unkF715C = 1;
    D_0058F9E0->unkF7138 = group;
    D_0030D098->create(func_0015FC00, 0, 0)->args[0] = (s32)D_0058F9E0;

    if (flags & 0x400) {
        D_0058F9E4 = D_0058F9E0->unkF7128 = 0;
        D_0058F9E4 = D_0058F9E0->unkF712C = 0xD00;
    } else {
        D_0058F9E4 = D_0058F9E0->unkF7128 = 0x2F00;
        D_0058F9E4 = D_0058F9E0->unkF712C = 0x2F00;
    }

    D_0058F9E0->unkF7144 = 0;
    D_0058F9E0->unkF7120 = fid;
    D_0058F9E0->unkF7140 = flags & 0x480;
    D_0058F9E0->unkF713C = 0;
    D_0058F9E0->unkF7134 = 0;

    if (flags & 0x800) {
        D_0058F9E0->unkF7130 = 1;
        if (flags & 0x1000) {
            D_0058F9E0->unkF7134 = 1;
        }
    } else {
        D_0058F9E0->unkF7130 = 0;
    }

    D_0030D088 = 1;
    D_0030D090 = MOVIE_STATE_IPICTURE;
    return 0;
}

s32 func_0015A100(void) {
    switch (D_0030D090) {
    case MOVIE_STATE_MOVIE:
        if (movie_buff_org != NULL) {
            if (!(D_0058F9D4->unk505C0 & 0x8000)) {
                return 0;
            }

            if (D_0030D080) {
                func_0011A5A0(0, 0);
                D_0030D080 = 0;
                func_00158640();
                func_001585B0();
                if (D_0030D07C & 0x01000000) {
                    func_00173A50(0x01000000);
                }
                return 0;
            }

            func_00158640();
            func_001585B0();
            if (D_0030D07C & 0x01000000) {
                func_00173A50(0x01000000);
            }
        }
        return 1;
    case MOVIE_STATE_IPICTURE:
        if (D_0058F9D8 == NULL) {
            return 1;
        }

        if (D_0058F9E0->unkF7140 & 0x80) {
            return 0;
        }

        if (D_0058F9E0->unkF7140 & 0x2000) {
            func_00158748();
            return 1;
        }
        return 0;
    default:
        return 1;
    }
}

void func_0015A238(void) {}

s32 func_0015A240(void) {
    if (movie_buff_org == NULL) {
        return 5;
    }
    return (D_0058F9D4->unk505C0 & 0x1000) ? 5 : 0;
}

s32 func_0015A278(s32 unused1, s32 unused2, UnkStructSize68 unk) { return 0; }

void func_0015A340(s32 unused, s32* arg1) { *arg1 = 0; }

s32 func_0015A348(s32 arg0, s32* arg1) {
    switch (D_0030D090) {
    case MOVIE_STATE_MOVIE:
        if (movie_buff_org != NULL) {
            if (*arg1 == 0) {
                if (D_0058F9D4->unk505C0 & 0x8000) {
                    *arg1 = D_0030D090;
                    if (D_0030D080) {
                        func_0011A5A0(0, 0);
                        D_0030D080 = 0;
                    }
                    func_00158640();
                    func_001585B0();
                }
                return 0;
            }

            if (D_0030D07C & 0x01000000) {
                func_00173A50(0x01000000);
            }
        }
        return 5;
    case MOVIE_STATE_IPICTURE:
        if (D_0058F9D8 == NULL) {
            return 5;
        }

        if (D_0058F9E0->unkF7140 & 0x80) {
            return 0;
        }

        if (D_0058F9E0->unkF7140 & 0x2000) {
            func_00158748();
            return 5;
        }
        return 0;
    default:
        return 5;
    }
}

s32 func_0015A468(s32 unused1, s32 unused2, UnkStructSize68 unk) { return 0; }

s32 func_0015A530(void) { return movie_buff_org != NULL; }
