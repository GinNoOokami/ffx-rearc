#include <string.h>

#include "common.h"
#include "common/tklib.h"
#include "devkit.h"

// Message to the host PC over the dev kit's DECI2 link. func_002D8608 fills the header through
// devkit 0x2064180 (Switch TkCreateDECI2Header?): length 0x10C, protocol 0xEFFA,
// nodes 'E' -> 'H'.
//
//   +0x0          +0xA       +0xC              +0x10C
//   | header      | textLen  | text[0x100]     |
typedef struct {
    u8 unk0[10];
    u16 textLen;
    char text[256];
} DebugPacket;

// Switch TkClipBuf?
DebugPacket D_00565B50 = {0};

// Switch TkSendClip? Same logic and callees.
void func_002D8570(char* arg0) {
    s32 i;

    if (TkIsDebug()) {
        strcpy(D_00565B50.text, arg0);
        D_00565B50.textLen = strlen(D_00565B50.text);

        while (func_20644B8()) {
        }

        for (i = 0; i < 128; i++) {
            if (func_2064408(&D_00565B50, sizeof(D_00565B50)) >= 0) {
                break;
            }
            while (func_20644B8()) {
            }
        }
    }
}

// Switch TkResetClip? Same TkCreateDECI2Header call and arguments, then 0 at +8.
INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D8570", func_002D8608);
