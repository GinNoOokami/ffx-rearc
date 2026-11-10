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

/* GS register masks and bit offsets */
#define GS_PMODE_EN1_M (0x01 << 0)
#define GS_PMODE_EN2_M (0x01 << 1)
#define GS_PMODE_CRTMD_M (0x07 << 2)
#define GS_PMODE_MMOD_M (0x01 << 5)
#define GS_PMODE_AMOD_M (0x01 << 6)
#define GS_PMODE_SLBG_M (0x01 << 7)
#define GS_PMODE_ALP_M (0xFF << 8)
#define GS_PMODE_EN1_O (0)
#define GS_PMODE_EN2_O (1)
#define GS_PMODE_CRTMD_O (2)
#define GS_PMODE_MMOD_O (5)
#define GS_PMODE_AMOD_O (6)
#define GS_PMODE_SLBG_O (7)
#define GS_PMODE_ALP_O (8)

#define GS_SMODE2_INT_M (0x01 << 0)
#define GS_SMODE2_FFMD_M (0x01 << 1)
#define GS_SMODE2_DPMS_M (0x03 << 2)
#define GS_SMODE2_INT_O (0)
#define GS_SMODE2_FFMD_O (1)
#define GS_SMODE2_DPMS_O (2)

#define GS_DISPFB1_FBP_M (0x1FF << 0)
#define GS_DISPFB1_FBW_M (0x3F << 9)
#define GS_DISPFB1_PSM_M (0x1F << 15)
#define GS_DISPFB1_DBX_M (0x7FFL << 32)
#define GS_DISPFB1_DBY_M (0x7FFL << 43)
#define GS_DISPFB1_FBP_O (0)
#define GS_DISPFB1_FBW_O (9)
#define GS_DISPFB1_PSM_O (15)
#define GS_DISPFB1_DBX_O (32)
#define GS_DISPFB1_DBY_O (43)

#define GS_DISPLAY1_DX_M (0xFFF << 0)
#define GS_DISPLAY1_DY_M (0x7FF << 12)
#define GS_DISPLAY1_MAGH_M (0x0F << 23)
#define GS_DISPLAY1_MAGV_M (0x03 << 27)
#define GS_DISPLAY1_DW_M (0xFFFL << 32)
#define GS_DISPLAY1_DH_M (0x7FFL << 44)
#define GS_DISPLAY1_DX_O (0)
#define GS_DISPLAY1_DY_O (12)
#define GS_DISPLAY1_MAGH_O (23)
#define GS_DISPLAY1_MAGV_O (27)
#define GS_DISPLAY1_DW_O (32)
#define GS_DISPLAY1_DH_O (44)

#define GS_DISPFB2_FBP_M (0x1FF << 0)
#define GS_DISPFB2_FBW_M (0x3F << 9)
#define GS_DISPFB2_PSM_M (0x1F << 15)
#define GS_DISPFB2_DBX_M (0x7FFL << 32)
#define GS_DISPFB2_DBY_M (0x7FFL << 43)
#define GS_DISPFB2_FBP_O (0)
#define GS_DISPFB2_FBW_O (9)
#define GS_DISPFB2_PSM_O (15)
#define GS_DISPFB2_DBX_O (32)
#define GS_DISPFB2_DBY_O (43)

#define GS_DISPLAY2_DX_M (0xFFF << 0)
#define GS_DISPLAY2_DY_M (0x7FF << 12)
#define GS_DISPLAY2_MAGH_M (0x0F << 23)
#define GS_DISPLAY2_MAGV_M (0x03 << 27)
#define GS_DISPLAY2_DW_M (0xFFFL << 32)
#define GS_DISPLAY2_DH_M (0x7FFL << 44)
#define GS_DISPLAY2_DX_O (0)
#define GS_DISPLAY2_DY_O (12)
#define GS_DISPLAY2_MAGH_O (23)
#define GS_DISPLAY2_MAGV_O (27)
#define GS_DISPLAY2_DW_O (32)
#define GS_DISPLAY2_DH_O (44)

#define GS_EXTBUF_EXBP_M (0x3FFF << 0)
#define GS_EXTBUF_EXBW_M (0x003F << 14)
#define GS_EXTBUF_FBIN_M (0x0003 << 20)
#define GS_EXTBUF_WFFMD_M (0x0001 << 22)
#define GS_EXTBUF_EMODA_M (0x0003 << 23)
#define GS_EXTBUF_EMODC_M (0x0003 << 25)
#define GS_EXTBUF_WDX_M (0x7FFL << 32)
#define GS_EXTBUF_WDY_M (0x7FFL << 43)
#define GS_EXTBUF_EXBP_O (0)
#define GS_EXTBUF_EXBW_O (14)
#define GS_EXTBUF_FBIN_O (20)
#define GS_EXTBUF_WFFMD_O (22)
#define GS_EXTBUF_EMODA_O (23)
#define GS_EXTBUF_EMODC_O (25)
#define GS_EXTBUF_WDX_O (32)
#define GS_EXTBUF_WDY_O (43)

#define GS_EXTDATA_SX_M (0xFFF << 0)
#define GS_EXTDATA_SY_M (0x7FF << 12)
#define GS_EXTDATA_SMPH_M (0x0F << 23)
#define GS_EXTDATA_SMPV_M (0x03 << 27)
#define GS_EXTDATA_WW_M (0xFFFL << 32)
#define GS_EXTDATA_WH_M (0x7FFL << 44)
#define GS_EXTDATA_SX_O (0)
#define GS_EXTDATA_SY_O (12)
#define GS_EXTDATA_SMPH_O (23)
#define GS_EXTDATA_SMPV_O (27)
#define GS_EXTDATA_WW_O (32)
#define GS_EXTDATA_WH_O (44)

#define GS_EXTWRITE_WRITE_M (0x01 << 0)
#define GS_EXTWRITE_WRITE_O (0)

#define GS_BGCOLOR_R_M (0xFF << 0)
#define GS_BGCOLOR_G_M (0xFF << 8)
#define GS_BGCOLOR_B_M (0xFF << 16)
#define GS_BGCOLOR_R_O (0)
#define GS_BGCOLOR_G_O (8)
#define GS_BGCOLOR_B_O (16)

#define GS_CSR_SIGNAL_M (0x01 << 0)
#define GS_CSR_FINISH_M (0x01 << 1)
#define GS_CSR_HSINT_M (0x01 << 2)
#define GS_CSR_VSINT_M (0x01 << 3)
#define GS_CSR_EDWINT_M (0x01 << 4)
#define GS_CSR_FLUSH_M (0x01 << 8)
#define GS_CSR_RESET_M (0x01 << 9)
#define GS_CSR_NFIELD_M (0x01 << 12)
#define GS_CSR_FIELD_M (0x01 << 13)
#define GS_CSR_FIFO_M (0x03 << 14)
#define GS_CSR_REV_M (0xFF << 16)
#define GS_CSR_ID_M (0xFF << 24)
#define GS_CSR_SIGNAL_O (0)
#define GS_CSR_FINISH_O (1)
#define GS_CSR_HSINT_O (2)
#define GS_CSR_VSINT_O (3)
#define GS_CSR_EDWINT_O (4)
#define GS_CSR_FLUSH_O (8)
#define GS_CSR_RESET_O (9)
#define GS_CSR_NFIELD_O (12)
#define GS_CSR_FIELD_O (13)
#define GS_CSR_FIFO_O (14)
#define GS_CSR_REV_O (16)
#define GS_CSR_ID_O (24)

#define GS_IMR_SIGMSK_M (0x01 << 8)
#define GS_IMR_FINISHMSK_M (0x01 << 9)
#define GS_IMR_HSMSK_M (0x01 << 10)
#define GS_IMR_VSMSK_M (0x01 << 11)
#define GS_IMR_EDWMSK_M (0x01 << 12)
#define GS_IMR_SIGMSK_O (8)
#define GS_IMR_FINISHMSK_O (9)
#define GS_IMR_HSMSK_O (10)
#define GS_IMR_VSMSK_O (11)
#define GS_IMR_EDWMSK_O (12)

#define GS_BUSDIR_DIR_M (0x01 << 0)
#define GS_BUSDIR_DIR_O (0)

#define GS_SIGLBLID_SIGID_M (0xFFFFFFFF << 0)
#define GS_SIGLBLID_LBLID_M (0xFFFFFFFFL << 32)
#define GS_SIGLBLID_SIGID_O (0)
#define GS_SIGLBLID_LBLID_O (32)

/* GS Special */
#define GS_PMODE ((volatile u_long*)(0x12000000))
#define GS_SMODE2 ((volatile u_long*)(0x12000020))
#define GS_DISPFB1 ((volatile u_long*)(0x12000070))
#define GS_DISPLAY1 ((volatile u_long*)(0x12000080))
#define GS_DISPFB2 ((volatile u_long*)(0x12000090))
#define GS_DISPLAY2 ((volatile u_long*)(0x120000A0))
#define GS_EXTBUF ((volatile u_long*)(0x120000B0))
#define GS_EXTDATA ((volatile u_long*)(0x120000C0))
#define GS_EXTWRITE ((volatile u_long*)(0x120000D0))
#define GS_BGCOLOR ((volatile u_long*)(0x120000E0))
#define GS_CSR ((volatile u_long*)(0x12001000))
#define GS_IMR ((volatile u_long*)(0x12001010))
#define GS_BUSDIR ((volatile u_long*)(0x12001040))
#define GS_SIGLBLID ((volatile u_long*)(0x12001080))

#define DGET_GS_CSR() (*GS_CSR)
#define DGET_GS_SIGLBLID() (*GS_SIGLBLID)
#define DPUT_GS_PMODE(x) (*GS_PMODE = x)
#define DPUT_GS_SMODE2(x) (*GS_SMODE2 = x)
#define DPUT_GS_DISPFB1(x) (*GS_DISPFB1 = x)
#define DPUT_GS_DISPLAY1(x) (*GS_DISPLAY1 = x)
#define DPUT_GS_DISPFB2(x) (*GS_DISPFB2 = x)
#define DPUT_GS_DISPLAY2(x) (*GS_DISPLAY2 = x)
#define DPUT_GS_EXTBUF(x) (*GS_EXTBUF = x)
#define DPUT_GS_EXTDATA(x) (*GS_EXTDATA = x)
#define DPUT_GS_EXTWRITE(x) (*GS_EXTWRITE = x)
#define DPUT_GS_BGCOLOR(x) (*GS_BGCOLOR = x)
#define DPUT_GS_CSR(x) (*GS_CSR = x)
#define DPUT_GS_IMR(x) (*GS_IMR = x)
#define DPUT_GS_BUSDIR(x) (*GS_BUSDIR = x)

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
