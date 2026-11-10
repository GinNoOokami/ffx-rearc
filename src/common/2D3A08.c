#include <sdk/eekernel.h>
#include <sdk/eeregs.h>

#include "common.h"
#include "common/tklib.h"

extern volatile s32 D_0078ABE0;
extern volatile s32 D_0078ABF0;
extern volatile s32 D_0078AC00;
extern volatile s64 D_0078AC10;
extern s32 D_0078AC24;
extern s32 D_0078AC28;
extern s32 D_0078AC2C;
extern volatile s32 D_0078AC34;

void func_002D3A08(void) { D_0078AC24 = 0; }

void func_002D3A18(void) { D_0078AC24 = 1; }

s32 func_002D3A28(void) { return D_0078AC24; }

void func_002D3A38(void) { D_0078AC28 = 0; }

void func_002D3A48(void) { D_0078AC28 = 1; }

s32 func_002D3A58(void) { return D_0078AC28; }

void func_002D3A68(void) { D_0078AC2C = 0; }

void func_002D3A78(void) { D_0078AC2C = 1; }

s32 func_002D3A88(void) { return D_0078AC2C; }

void func_002D3A98(void) {
    D_0078AC10 += 1;
    D_0078AC00 += 1;
}

s32 func_002D3AC0(void) { return D_0078AC00; }

void func_002D3AD0(void) {
    D_0078AC34 = DGET_GS_CSR();
    func_002D1CA0();
    func_002D34F8();
}

void func_002D3B08(void) {
    s32 enabled;
    s32 i;

    TK_SYNC();
    enabled = D_0078ABF0;
    func_002D3A98();

    if (enabled) {
        if (func_002D1BA8(0) >= 0) {
            func_002D1C48(0);
        }

        if (D_0078ABE0 == 0) {
            for (i = 1; i < 3; i++) {
                if (func_002D1BA8(i) >= 0) {
                    func_002D1C48(i);
                }
            }
        }
    }
    ExitHandler();
}

s32 func_002D3B98(s32 arg0) {
    TK_SYNCP();
    (void)D_0078ABF0; // discarded read, original intent unknown
    D_0078ABF0 = arg0;
    TK_SYNCP();
    return D_0078ABF0;
}

void func_002D3BC0(s32 arg0, s32 arg1) {
    func_002D3B98(0);
    func_002D1BA8(arg0);
    func_002D1BD8(arg0, arg1);
    func_002D3B98(1);
}

s32 func_002D3C10(void) {
    D_0078ABE0++;
    return func_002D3B98(0);
}

s32 func_002D3C40(void) {
    if (D_0078ABE0 > 0) {
        D_0078ABE0--;
    } else {
        D_0078ABE0 = 0;
    }
    return func_002D3B98(1);
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D3A08", func_002D3C80);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D3A08", func_002D3DA8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D3A08", func_002D3DB8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D3A08", func_002D3DC8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D3A08", func_002D3DD8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D3A08", func_002D3E38);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D3A08", func_002D3E68);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D3A08", func_002D3E70);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D3A08", func_002D3E78);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D3A08", func_002D3E80);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D3A08", func_002D3E88);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D3A08", func_002D3EA0);
