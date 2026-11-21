#include "common.h"
#include "common/2D8E28.h"
#include "common/2D93C0.h"
#include "common/2D9430.h"

s32 TkIsDebug(void) { return ffx_pcmode && ffx_debugmode; }

s32 FFXIsPC(void) { return ffx_pcmode; }

s32 FFXIsDebug(void) { return ffx_debugmode; }

// Sets debug mode (non-zero → 1). Only takes effect in a dev build
void FFXSetDebug(s32 enabled) {
    if (ffx_pcmode) {
        if (enabled != 0) {
            enabled = 1;
        }
        ffx_debugmode = enabled;
    }
}
