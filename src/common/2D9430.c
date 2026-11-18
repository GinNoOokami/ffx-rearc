#include <stdio.h>

#include "common.h"
#include "common/2D5820.h"
#include "common/2D9430.h"

extern volatile u8 ffx_langmode;
extern volatile s8 ffx_videomode;
extern volatile u8 ffx_asiaflag;

extern char D_00576018[]; // "TK:VideoMode:%d"

void TkSetLang(GameRegion region) { ffx_langmode = region; }

s8 TkGetLang(void) { return ffx_langmode; }

void FFXSetLang(GameRegion region) { TkSetLang(region); }

GameRegion FFXGetLang(void) { return TkGetLang(); }

void FFXSetVideoMode(u32 mode) {
    s32 isValid = mode < 2;
    mode = isValid ? mode : 0;

    ffx_videomode = mode;
    switch (mode) {
    case 0:
        func_002D6068(0);
        break;
    case 1:
        func_002D6068(1);
        break;
    }
    printf(D_00576018, ffx_videomode);
}

s32 FFXGetVideoMode(void) { return ffx_videomode; }

s32 FFXGetAsiaMode(void) { return ffx_asiaflag; }

void FFXSetAsiaMode(s32 arg0) { ffx_asiaflag = arg0; }

// Switch TkGetEventMode (8 bytes, also just `return 1`)? It sits elsewhere in the Switch
// order (before TkIsDebug), and a constant return is a weak match.
s32 func_002D9530(void) { return 1; }
