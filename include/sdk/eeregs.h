#ifndef EEREGS_H
#define EEREGS_H

#include <sys/types.h>

/* EE registers and layouts, as defined by the SDK. Constants are imported in complete groups. */

/* IPU register masks and bit offsets */
#define IPU_CMD_OPTION_M (0xFFFFFFF << 0)
#define IPU_CMD_CODE_M (0x0F << 28)
#define IPU_CMD_OPTION_O (0)
#define IPU_CMD_CODE_O (28)
#define IPU_CMD_DATA_M (0xFFFFFFFF << 0)
#define IPU_CMD_BUSY_M (0x01L << 63)
#define IPU_CMD_DATA_O (0)
#define IPU_CMD_BUSY_O (63)
#define IPU_TOP_BSTOP_M (0xFFFFFFFFL << 0)
#define IPU_TOP_BUSY_M (0x1L << 63)
#define IPU_TOP_BSTOP_O (0)
#define IPU_TOP_BUSY_O (63)
#define IPU_CTRL_IFC_M (0x0F << 0)
#define IPU_CTRL_OFC_M (0x0F << 4)
#define IPU_CTRL_CBP_M (0x3F << 8)
#define IPU_CTRL_ECD_M (0x01 << 14)
#define IPU_CTRL_SCD_M (0x01 << 15)
#define IPU_CTRL_IDP_M (0x03 << 16)
#define IPU_CTRL_AS_M (0x01 << 20)
#define IPU_CTRL_IVF_M (0x01 << 21)
#define IPU_CTRL_QST_M (0x01 << 22)
#define IPU_CTRL_MP1_M (0x01 << 23)
#define IPU_CTRL_PCT_M (0x07 << 24)
#define IPU_CTRL_RST_M (0x01 << 30)
#define IPU_CTRL_BUSY_M (0x01 << 31)
#define IPU_CTRL_IFC_O (0)
#define IPU_CTRL_OFC_O (4)
#define IPU_CTRL_CBP_O (8)
#define IPU_CTRL_ECD_O (14)
#define IPU_CTRL_SCD_O (15)
#define IPU_CTRL_IDP_O (16)
#define IPU_CTRL_AS_O (20)
#define IPU_CTRL_IVF_O (21)
#define IPU_CTRL_QST_O (22)
#define IPU_CTRL_MP1_O (23)
#define IPU_CTRL_PCT_O (24)
#define IPU_CTRL_RST_O (30)
#define IPU_CTRL_BUSY_O (31)
#define IPU_BP_BP_M (0x7F << 0)
#define IPU_BP_IFC_M (0x0F << 8)
#define IPU_BP_FP_M (0x03 << 16)
#define IPU_BP_BP_O (0)
#define IPU_BP_IFC_O (8)
#define IPU_BP_FP_O (16)

/* DMA channel control masks and bit offsets */
#define D_CHCR_DIR_M (0x01 << 0)
#define D_CHCR_MOD_M (0x03 << 2)
#define D_CHCR_ASP_M (0x03 << 4)
#define D_CHCR_TTE_M (0x01 << 6)
#define D_CHCR_TIE_M (0x01 << 7)
#define D_CHCR_STR_M (0x01 << 8)
#define D_CHCR_TAG_M (0xFFFF << 16)
#define D_CHCR_DIR_O (0)
#define D_CHCR_MOD_O (2)
#define D_CHCR_ASP_O (4)
#define D_CHCR_TTE_O (6)
#define D_CHCR_TIE_O (7)
#define D_CHCR_STR_O (8)
#define D_CHCR_TAG_O (16)

/* IPU registers and FIFOs */
#define IPU_CMD ((volatile u_int*)(0x10002000))
#define IPU_CTRL ((volatile u_int*)(0x10002010))
#define IPU_BP ((volatile u_int*)(0x10002020))
#define IPU_TOP ((volatile u_int*)(0x10002030))
#define IPU_out_FIFO ((volatile u_long*)(0x10007000))
#define IPU_in_FIFO ((volatile u_long*)(0x10007010))

/* DMA channels 3 (from IPU) and 4 (to IPU) */
#define D3_CHCR ((volatile u_int*)(0x1000B000))
#define D3_MADR ((volatile u_int*)(0x1000B010))
#define D3_QWC ((volatile u_int*)(0x1000B020))
#define D4_CHCR ((volatile u_int*)(0x1000B400))
#define D4_MADR ((volatile u_int*)(0x1000B410))
#define D4_QWC ((volatile u_int*)(0x1000B420))
#define D4_TADR ((volatile u_int*)(0x1000B430))

/* IPU register access */
#define DGET_IPU_CMD() (*IPU_CMD)
#define DGET_IPU_CTRL() (*IPU_CTRL)
#define DGET_IPU_BP() (*IPU_BP)
#define DPUT_IPU_CMD(x) (*IPU_CMD = x)
#define DPUT_IPU_CTRL(x) (*IPU_CTRL = x)
#define DGET_IPU_out_FIFO() (*IPU_out_FIFO)
#define DPUT_IPU_in_FIFO(x) (*IPU_in_FIFO = x)

/* IPU DMA register access */
#define DGET_D3_CHCR() (*D3_CHCR)
#define DGET_D3_MADR() (*D3_MADR)
#define DGET_D3_QWC() (*D3_QWC)
#define DGET_D4_CHCR() (*D4_CHCR)
#define DGET_D4_MADR() (*D4_MADR)
#define DGET_D4_QWC() (*D4_QWC)
#define DGET_D4_TADR() (*D4_TADR)
#define DPUT_D3_CHCR(x) (*D3_CHCR = x)
#define DPUT_D3_MADR(x) (*D3_MADR = x)
#define DPUT_D3_QWC(x) (*D3_QWC = x)
#define DPUT_D4_CHCR(x) (*D4_CHCR = x)
#define DPUT_D4_MADR(x) (*D4_MADR = x)
#define DPUT_D4_QWC(x) (*D4_QWC = x)
#define DPUT_D4_TADR(x) (*D4_TADR = x)

/* Dn_CHCR. libdma's code sets DIR (bit 0), MOD (bits 2-3) and STR (bit 8). */
typedef struct {
    unsigned DIR : 1; /* direction: 1 = from memory */
    unsigned p0 : 1;
    unsigned MOD : 2; /* mode: 0 normal, 1 chain, 2 interleave */
    unsigned ASP : 2; /* address stack pointer */
    unsigned TTE : 1; /* tag transfer enable */
    unsigned TIE : 1; /* tag interrupt enable */
    unsigned STR : 1; /* start */
    unsigned p1 : 7;
    unsigned TAG : 16; /* DMA tag */
} tD_CHCR;

/* GS privileged registers used by sceGsDispEnv (identical in SDK 2.0 and 2.5.1) */

typedef struct {
    unsigned EN1 : 1;
    unsigned EN2 : 1;
    unsigned CRTMD : 3;
    unsigned MMOD : 1;
    unsigned AMOD : 1;
    unsigned SLBG : 1;
    unsigned ALP : 8;
    unsigned p0 : 16;
    unsigned int p1;
} tGS_PMODE;

typedef struct {
    unsigned INT : 1;
    unsigned FFMD : 1;
    unsigned DPMS : 2;
    unsigned p0 : 28;
    unsigned int p1;
} tGS_SMODE2;

typedef struct {
    unsigned FBP : 9;
    unsigned FBW : 6;
    unsigned PSM : 5;
    unsigned p0 : 12;
    unsigned DBX : 11;
    unsigned DBY : 11;
    unsigned p1 : 10;
} tGS_DISPFB2;

typedef struct {
    unsigned DX : 12;
    unsigned DY : 11;
    unsigned MAGH : 4;
    unsigned MAGV : 2;
    unsigned p0 : 3;
    unsigned DW : 12;
    unsigned DH : 11;
    unsigned p1 : 9;
} tGS_DISPLAY2;

typedef struct {
    unsigned R : 8;
    unsigned G : 8;
    unsigned B : 8;
    unsigned p0 : 8;
    unsigned int p1;
} tGS_BGCOLOR;

#endif
