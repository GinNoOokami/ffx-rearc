#ifndef EESTRUCT_H
#define EESTRUCT_H

#include <sys/types.h>

/*
 * GS register and GIF tag layouts, as the SDK's eestruct.h defines them. Only what FFX is shown
 * to use (the libgraph structures). The SDK 2.0 and 2.5.1 definitions are identical, and libgraph
 * functions built against them match FFX exactly.
 */

typedef struct {
    unsigned long NLOOP : 15;
    unsigned long EOP : 1;
    unsigned long pad16 : 16;
    unsigned long id : 14;
    unsigned long PRE : 1;
    unsigned long PRIM : 11;
    unsigned long FLG : 2;
    unsigned long NREG : 4;
    unsigned long REGS0 : 4;
    unsigned long REGS1 : 4;
    unsigned long REGS2 : 4;
    unsigned long REGS3 : 4;
    unsigned long REGS4 : 4;
    unsigned long REGS5 : 4;
    unsigned long REGS6 : 4;
    unsigned long REGS7 : 4;
    unsigned long REGS8 : 4;
    unsigned long REGS9 : 4;
    unsigned long REGS10 : 4;
    unsigned long REGS11 : 4;
    unsigned long REGS12 : 4;
    unsigned long REGS13 : 4;
    unsigned long REGS14 : 4;
    unsigned long REGS15 : 4;
} sceGifTag __attribute__((aligned(16)));

/* GIF tag, first 64 bits (func_001581E0) */
#define SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg)                                                              \
    ((long)(nloop) | ((long)(eop) << 15) | ((long)(pre) << 46) | ((long)(prim) << 47) | ((long)(flg) << 58) |          \
     ((long)(nreg) << 60))

/* GIF tag FLG: data format */
#define SCE_GIF_PACKED 0
#define SCE_GIF_REGLIST 1
#define SCE_GIF_IMAGE 2
#define SCE_GIF_PACKED_AD 0x0E /* REGS value for A+D */

typedef struct {
    unsigned long SBP : 14;
    unsigned long pad14 : 2;
    unsigned long SBW : 6;
    unsigned long pad22 : 2;
    unsigned long SPSM : 6;
    unsigned long pad30 : 2;
    unsigned long DBP : 14;
    unsigned long pad46 : 2;
    unsigned long DBW : 6;
    unsigned long pad54 : 2;
    unsigned long DPSM : 6;
    unsigned long pad62 : 2;
} sceGsBitbltbuf;

typedef struct {
    unsigned long ATE : 1;
    unsigned long ATST : 3;
    unsigned long AREF : 8;
    unsigned long AFAIL : 2;
    unsigned long DATE : 1;
    unsigned long DATM : 1;
    unsigned long ZTE : 1;
    unsigned long ZTST : 2;
    unsigned long pad19 : 45;
} sceGsTest;

typedef struct {
    unsigned long PRIM : 3;
    unsigned long IIP : 1;
    unsigned long TME : 1;
    unsigned long FGE : 1;
    unsigned long ABE : 1;
    unsigned long AA1 : 1;
    unsigned long FST : 1;
    unsigned long CTXT : 1;
    unsigned long FIX : 1;
    unsigned long pad11 : 53;
} sceGsPrim;

typedef struct {
    u_int R : 8;
    u_int G : 8;
    u_int B : 8;
    u_int A : 8;
    float Q;
} sceGsRgbaq;

typedef struct {
    unsigned long X : 16;
    unsigned long Y : 16;
    unsigned long Z : 32;
} sceGsXyz;

typedef struct {
    unsigned long CLAMP : 1;
    unsigned long pad01 : 63;
} sceGsColclamp;

typedef struct {
    unsigned long FBP : 9;
    unsigned long pad09 : 7;
    unsigned long FBW : 6;
    unsigned long pad22 : 2;
    unsigned long PSM : 6;
    unsigned long pad30 : 2;
    unsigned long FBMSK : 32;
} sceGsFrame;

typedef struct {
    unsigned long ZBP : 9;
    unsigned long pad09 : 15;
    unsigned long PSM : 4;
    unsigned long pad28 : 4;
    unsigned long ZMSK : 1;
    unsigned long pad33 : 31;
} sceGsZbuf;

typedef struct {
    unsigned long OFX : 16;
    unsigned long pad16 : 16;
    unsigned long OFY : 16;
    unsigned long pad48 : 16;
} sceGsXyoffset;

typedef struct {
    unsigned long SCAX0 : 11;
    unsigned long pad11 : 5;
    unsigned long SCAX1 : 11;
    unsigned long pad27 : 5;
    unsigned long SCAY0 : 11;
    unsigned long pad43 : 5;
    unsigned long SCAY1 : 11;
    unsigned long pad59 : 5;
} sceGsScissor;

typedef struct {
    unsigned long AC : 1;
    unsigned long pad01 : 63;
} sceGsPrmodecont;

typedef struct {
    unsigned long DTHE : 1;
    unsigned long pad01 : 63;
} sceGsDthe;

typedef struct {
    unsigned long pad00;
} sceGsFinish;

typedef struct {
    unsigned long SSAX : 11;
    unsigned long pad11 : 5;
    unsigned long SSAY : 11;
    unsigned long pad27 : 5;
    unsigned long DSAX : 11;
    unsigned long pad43 : 5;
    unsigned long DSAY : 11;
    unsigned long DIR : 2;
    unsigned long pad61 : 3;
} sceGsTrxpos;

typedef struct {
    unsigned long RRW : 12;
    unsigned long pad12 : 20;
    unsigned long RRH : 12;
    unsigned long pad44 : 20;
} sceGsTrxreg;

typedef struct {
    unsigned long XDR : 2;
    unsigned long pad02 : 62;
} sceGsTrxdir;

/* GS register values (func_001581E0) */
#define SCE_GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix)                                                 \
    ((u_long)(prim) | ((u_long)(iip) << 3) | ((u_long)(tme) << 4) | ((u_long)(fge) << 5) | ((u_long)(abe) << 6) |      \
     ((u_long)(aa1) << 7) | ((u_long)(fst) << 8) | ((u_long)(ctxt) << 9) | ((u_long)(fix) << 10))

#define SCE_GS_SET_TEX0_1 SCE_GS_SET_TEX0
#define SCE_GS_SET_TEX0_2 SCE_GS_SET_TEX0
#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld)                                     \
    ((u_long)(tbp) | ((u_long)(tbw) << 14) | ((u_long)(psm) << 20) | ((u_long)(tw) << 26) | ((u_long)(th) << 30) |     \
     ((u_long)(tcc) << 34) | ((u_long)(tfx) << 35) | ((u_long)(cbp) << 37) | ((u_long)(cpsm) << 51) |                  \
     ((u_long)(csm) << 55) | ((u_long)(csa) << 56) | ((u_long)(cld) << 61))

#define SCE_GS_SET_TEX1_1 SCE_GS_SET_TEX1
#define SCE_GS_SET_TEX1_2 SCE_GS_SET_TEX1
#define SCE_GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k)                                                              \
    ((u_long)(lcm) | ((u_long)(mxl) << 2) | ((u_long)(mmag) << 5) | ((u_long)(mmin) << 6) | ((u_long)(mtba) << 9) |    \
     ((u_long)(l) << 19) | ((u_long)(k) << 32))

/* GS register addresses (A+D) and GIF REGS descriptors */
#define SCE_GS_PRIM 0x00
#define SCE_GS_RGBAQ 0x01
#define SCE_GS_ST 0x02
#define SCE_GS_UV 0x03
#define SCE_GS_XYZF2 0x04
#define SCE_GS_XYZ2 0x05
#define SCE_GS_FOG 0x0A
#define SCE_GS_XYZF3 0x0C
#define SCE_GS_XYZ3 0x0D
#define SCE_GS_XYOFFSET_1 0x18
#define SCE_GS_XYOFFSET_2 0x19
#define SCE_GS_PRMODECONT 0x1A
#define SCE_GS_PRMODE 0x1B
#define SCE_GS_TEX0_1 0x06
#define SCE_GS_TEX0_2 0x07
#define SCE_GS_TEX1_1 0x14
#define SCE_GS_TEX1_2 0x15
#define SCE_GS_TEX2_1 0x16
#define SCE_GS_TEX2_2 0x17
#define SCE_GS_TEXCLUT 0x1C
#define SCE_GS_SCANMSK 0x22
#define SCE_GS_MIPTBP1_1 0x34
#define SCE_GS_MIPTBP1_2 0x35
#define SCE_GS_MIPTBP2_1 0x36
#define SCE_GS_MIPTBP2_2 0x37
#define SCE_GS_CLAMP_1 0x08
#define SCE_GS_CLAMP_2 0x09
#define SCE_GS_TEXA 0x3B
#define SCE_GS_FOGCOL 0x3D
#define SCE_GS_TEXFLUSH 0x3F
#define SCE_GS_SCISSOR_1 0x40
#define SCE_GS_SCISSOR_2 0x41
#define SCE_GS_ALPHA_1 0x42
#define SCE_GS_ALPHA_2 0x43
#define SCE_GS_DIMX 0x44
#define SCE_GS_DTHE 0x45
#define SCE_GS_COLCLAMP 0x46
#define SCE_GS_TEST_1 0x47
#define SCE_GS_TEST_2 0x48
#define SCE_GS_PABE 0x49
#define SCE_GS_FBA_1 0x4A
#define SCE_GS_FBA_2 0x4B
#define SCE_GS_FRAME_1 0x4C
#define SCE_GS_FRAME_2 0x4D
#define SCE_GS_ZBUF_1 0x4E
#define SCE_GS_ZBUF_2 0x4F
#define SCE_GS_BITBLTBUF 0x50
#define SCE_GS_TRXPOS 0x51
#define SCE_GS_TRXREG 0x52
#define SCE_GS_TRXDIR 0x53
#define SCE_GS_HWREG 0x54
#define SCE_GS_SIGNAL 0x60
#define SCE_GS_FINISH 0x61
#define SCE_GS_LABEL 0x62
#define SCE_GS_NOP 0x7F

#endif
