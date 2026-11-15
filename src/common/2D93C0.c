#include "common.h"
#include "common/tklib.h"

extern s8 D_00565DF0;       // debug mode
extern const s8 D_00576029; // dev build

s32 func_002D93C0(void) { return D_00576029 && D_00565DF0; }

s32 func_002D93E8(void) { return D_00576029; }

s32 func_002D93F8(void) { return D_00565DF0; }

// Sets debug mode (non-zero → 1). Only takes effect in a dev build
void func_002D9408(s32 enabled) {
    if (D_00576029) {
        if (enabled != 0) {
            enabled = 1;
        }
        D_00565DF0 = enabled;
    }
}
