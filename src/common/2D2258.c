#include <stdio.h>
#include <sdk/libpad.h>

#include "common.h"
#include "common/2D2258.h"
#include "common/2D3A08.h"

// one frame of controller input?
typedef struct {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 press;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 buttons;     // buttons held this frame?
    /* 0x06 */ u16 trig;        // buttons newly pressed this frame?
    /* 0x08 */ u16 trigR;       // buttons released this frame?
    /* 0x0A */ u16 rept;        // buttons with auto-repeat (re-fire while held)?
    /* 0x0C */ u8 analog[0x10]; // stick axes and button pressures this frame?
    /* 0x1C */ u16 rept2;       // a second auto-repeat set (another rate)?
    /* 0x1E */ u16 unk1E;
} Unk0078A7C8Entry; // size:0x20

typedef struct {
    /* 0x00 */ Unk0078A7C8Entry entries[4];
    /* 0x80 */ u8 id; // the controller type ID libpad reports?
    /* 0x81 */ u8 unk81;
    /* 0x82 */ u8 press; // pressure-sensitive buttons on (DualShock 2)?
    /* 0x83 */ s8 unk83;
    /* 0x84 */ u8 analog[0x10]; // stick axes and button pressures (current)?
    /* 0x94 */ s16 repeatDelay; // first-repeat delay?
    /* 0x96 */ s16 repeatInterval;
    /* 0x98 */ u16 unk98;
    /* 0x9A */ u16 unk9A;
    /* 0x9C */ u8 index;
    /* 0x9D */ u8 actuatorMode;
    /* 0x9E */ u8 unk9E;
    /* 0x9F */ u8 unk9F;
    /* 0xA0 */ u16 unkA0[2][4];
    /* 0xB0 */ u8 unkB0[6];
    /* 0xB6 */ u8 unkB6;
    /* 0xB7 */ u8 unkB7;
    /* 0xB8 */ u8 unkB8[6];
    /* 0xBE */ u8 actuatorLow;
    /* 0xBF */ u8 actuatorHigh;
} Unk0078A7C8; // size:0xC0

extern s8 D_00561B10[];
extern u16 D_00561B20[4];
extern s32 D_0078A7C0[2]; // bit n set while this port's slot n is open?

extern Unk0078A7C8 D_0078A7C8[2][1];
extern u_long128 D_0078A9C0[2][1][scePadDmaBufferMax]; // [port][slot]
extern u8 D_0078ABC0[2][1][16];

void TkSetControlerBindList(s32 port, s32 slot, s32 index, s32 button) { D_0078ABC0[port][slot][index] = button; }

static s32 func_002D2280(s32 port, s32 slot, s32 code) {
    s32 i;
    u8 target = D_00561B10[code];

    for (i = 0; i < 16; i++) {
        if (D_0078ABC0[port][slot][i] == target) {
            return i;
        }
    }
    return -1;
}

s32 TkGetControlerBindAnalogIndex(s32 port, s32 slot, s32 code) {
    s32 index;
    s32 i;
    s8* ptr;

    if (code < 4) {
        return code;
    }

    if (code >= 12) {
        return code;
    }

    code -= 4;
    index = func_002D2280(port, slot, code);
    if (index < 0) {
        printf("FFX pad:Illigal Contoroler Code(1):%d\n", code);
        return 0;
    }

    for (i = 0, ptr = D_00561B10;; i++) {
        if (index == *ptr++) {
            return i + 4;
        }
    }
}

s32 TkGetControlerBind(s32 port, s32 slot, u16 bindMask) {
    u8* map = D_0078ABC0[port][slot];
    u16 buttonMask = 0;
    s32 i;

    for (i = 0; i < 16; i++) {
        if ((bindMask >> i) & 1) {
            buttonMask |= (1 << map[i]);
        }
    }

    return buttonMask;
}

static inline Unk0078A7C8* GetUnk0078A7C8(s32 port, s32 slot) { return &D_0078A7C8[port][slot]; }

Unk0078A7C8Entry* func_002D23C0(s32 port, s32 slot, s32 n) {
    s32 index = (GetUnk0078A7C8(port, slot)->index + n) & 3;
    return &GetUnk0078A7C8(port, slot)->entries[index];
}

void TkSetControlerActuatorMode(s32 port, s32 slot, u8 mode) { GetUnk0078A7C8(port, slot)->actuatorMode = mode; }

u8 TkGetControlerActuatorMode(s32 port, s32 slot) { return GetUnk0078A7C8(port, slot)->actuatorMode; }

s32 TkGetControlerActuatorNumber(s32 port, s32 slot) {
    Unk0078A7C8* ptr = GetUnk0078A7C8(port, slot);
    s32 count = 0;

    if (ptr->unk9F == 5) {
        if (ptr->unkB6 != 8) {
            count++;
        }
        if (ptr->unkB7 != 8) {
            count++;
        }
    }
    return count;
}

void TkSetControlerActuatorLow(s32 port, s32 slot, u8 level) { GetUnk0078A7C8(port, slot)->actuatorLow = level; }

void TkSetControlerActuatorHigh(s32 port, s32 slot, u8 level) { GetUnk0078A7C8(port, slot)->actuatorHigh = level; }

u8 TkGetControlerId(s32 port, s32 slot) { return GetUnk0078A7C8(port, slot)->id; }

u8 TkGetControlerPress(s32 port, s32 slot) { return GetUnk0078A7C8(port, slot)->press; }

u8 TkGetControlerIdHist(s32 port, s32 slot, s32 n) { return func_002D23C0(port, slot, n)->id; }

u8 TkGetControlerPressHist(s32 port, s32 slot, s32 n) { return func_002D23C0(port, slot, n)->press; }

u16 TkGetControlerHist(s32 port, s32 slot, s32 n) { return func_002D23C0(port, slot, n)->buttons; }

void TkClearControlerHist(s32 port, s32 slot, s32 n) {
    Unk0078A7C8Entry* entry = func_002D23C0(port, slot, n);

    entry->buttons = 0;
    entry->trig = 0;
    entry->rept = 0;
    entry->rept2 = 0;
}

u16 TkGetControlerReptHist(s32 port, s32 slot, s32 n) { return func_002D23C0(port, slot, n)->rept; }

u16 TkGetControlerRept2Hist(s32 port, s32 slot, s32 n) { return func_002D23C0(port, slot, n)->rept2; }

u16 TkGetControlerTrigHist(s32 port, s32 slot, s32 n) { return func_002D23C0(port, slot, n)->trig; }

u16 TkGetControlerTrigRHist(s32 port, s32 slot, s32 n) { return func_002D23C0(port, slot, n)->trigR; }

u8 TkGetControlerAnalogHist(s32 port, s32 slot, s32 index, s32 n) {
    return func_002D23C0(port, slot, n)->analog[index];
}

u8 TkGetControlerAnalog(s32 port, s32 slot, s32 index) { return GetUnk0078A7C8(port, slot)->analog[index]; }

void func_002D26A0(Unk0078A7C8Entry* entry) {
    s32 i;

    for (i = 0; i < 4; i++) {
        entry->analog[i] = 0x80;
    }
    for (i = 4; i < 12; i++) {
        entry->analog[i] = 0;
    }
    for (; i < 16; i++) {
        entry->analog[i] = 0x80;
    }
}

void func_002D2730(Unk0078A7C8* ptr) {
    s32 i;

    for (i = 0; i < 4; i++) {
        ptr->analog[i] = 0x80;
    }
    for (i = 4; i < 12; i++) {
        ptr->analog[i] = 0;
    }
    for (; i < 16; i++) {
        ptr->analog[i] = 0x80;
    }
}

void func_002D27C0(Unk0078A7C8Entry* entry) {
    entry->id = 0xFF;
    entry->buttons = 0;
    entry->trig = 0;
    entry->trigR = 0;
    entry->rept = 0;
    entry->rept2 = 0;
    func_002D26A0(entry);
}

void func_002D27E8(Unk0078A7C8* ptr) {
    ptr->unkB6 = 8;
    ptr->unkB7 = 8;
}

void func_002D27F8(Unk0078A7C8* ptr) {
    s32 i;

    ptr->actuatorLow = 0;
    ptr->actuatorHigh = 0;
    ptr->unkB6 = 8;
    ptr->unkB7 = 8;

    for (i = 0; i < 6; i++) {
        ptr->unkB0[i] = 0xFF;
        ptr->unkB8[i] = 0;
    }
}

void func_002D2848(Unk0078A7C8Entry* table) {
    s32 i;

    for (i = 0; i < 4; i++) {
        func_002D27C0(&table[i]);
        table[i].unk2 = 0;
        table[i].unk1E = 0;
    }
}

// 11 words off, all from one missing andi 0xffff on repeatMask in the loop tail. cse sees
// trigger == 0 in the else branch and turns the movn into released ? 0 : current, so combine
// knows trigger fits in 16 bits and drops the zero-extend; the target's movn still reads an
// unknown trigger.
#ifndef NON_MATCHING
INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2890);
#else
s32 func_002D2890(Unk0078A7C8* ptr, s32 arg1, u16 curr, u16 prev, s32 arg4) {
    u16 repeatMask = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 mask = D_00561B20[i];
        s32 trigger = 0;
        s32 timer = ptr->unkA0[arg4][i];
        u16 previous = mask & prev;
        u16 current = mask & curr;
        s32 released = previous & (previous ^ current);

        if (current) {
            if (current == previous) {
                if (--timer <= 0) {
                    timer = ptr->repeatInterval;
                    trigger = current;
                }
            } else {
                timer = ptr->repeatDelay;
                if (!released) {
                    trigger = current;
                }
            }
        }

        ptr->unkA0[arg4][i] = timer;
        repeatMask |= trigger;
    }

    return repeatMask;
}
#endif

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2928);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2BB0);

s32 func_002D2D70(s32 port, s32 slot, s32 state, Unk0078A7C8Entry* entry) {
    Unk0078A7C8* ptr = GetUnk0078A7C8(port, slot);
    if (scePadInfoPressMode(port, slot) == 1) {
        if ((entry->press & 0xF) != 9 && scePadEnterPressMode(port, slot)) {
            state = 7;
        }
    } else {
        ptr->press = 0;
    }
    return state;
}

s32 func_002D2E10(s32 port, s32 slot) {
    s32 actCount = scePadInfoAct(port, slot, -1, 0);
    s32 combCount;
    s32 combSize;
    s32 act;
    s32 sub;
    s32 act1 = 0xFF;
    s32 act2 = 0xFF;
    s32 i;
    s32 j;

    if (actCount != 0) {
        combCount = scePadInfoComb(port, slot, -1, 0);

        for (i = 0; i < combCount; i++) {
            act1 = 0xFF;
            act2 = 0xFF;
            combSize = scePadInfoComb(port, slot, i, -1);
            for (j = 0; j < combSize; j++) {
                act = scePadInfoComb(port, slot, i, j);
                sub = scePadInfoAct(port, slot, act, InfoActSub);
                if (sub == 1) {
                    act1 = act;
                }
                if (sub == 2) {
                    act2 = act;
                }
            }
            if ((act1 | act2) != 0xFF) {
                break;
            }
        }
    }

    return act1 | (act2 << 8);
}

void func_002D2F48(Unk0078A7C8* ptr) {
    s32 low;
    s32 high;

    if (ptr->actuatorMode) {
        low = ptr->actuatorLow;
        high = ptr->actuatorHigh;
        low >>= ptr->unkB6;
        high >>= ptr->unkB7;
    } else {
        low = 0;
        high = 0;
    }

    ptr->unkB8[0] = low;
    ptr->unkB8[1] = high;
}

// bits in the motor's level: 0 none, 1 on/off (small), 8 variable (large)?
s32 func_002D2F80(s32 port, s32 slot, s32 actno) {
    if (actno == 0xFF) {
        return 0;
    }
    return scePadInfoAct(port, slot, actno, InfoActSize) == 0 ? 1 : 8;
}

void func_002D2FC0(Unk0078A7C8* ptr, u8 lowActuator, u8 highActuator) {
    ptr->unkB0[0] = lowActuator;
    ptr->unkB0[1] = highActuator;
    ptr->unkB8[0] = 0;
    ptr->unkB8[1] = 0;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D2FD8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D30F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D3178);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D34F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D35B0);

void TkOpenControler(s32 port, s32 slot) {
    if (!(D_0078A7C0[port] & (1 << slot))) {
        while (scePadPortOpen(port, slot, D_0078A9C0[port][slot]) != 1) {
            TkSyncV(0);
        }

        D_0078A7C0[port] |= 1 << slot;
    }
}

void TkCloseControler(s32 port, s32 slot) {
    s32 i;
    s32 j;

    if (port < 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 1; j++) {
                TkCloseControler(i, j);
            }
        }
    }

    // bug: a negative port falls through to here and reads D_0078A7C0[-1] (gTkWaitFuncCount)
    if (D_0078A7C0[port] & (1 << slot)) {
        scePadPortClose(port, slot);
        D_0078A7C0[port] &= ~(1 << slot);
    }
}

void TkInitControlerWork(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        D_0078A7C0[i] = 0;
    }
}

void func_002D3850(s32 port, s32 slot) {
    Unk0078A7C8* ptr = GetUnk0078A7C8(port, slot);
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            ptr->unkA0[i][j] = 0;
        }
    }
}

void func_002D38C0(s32 port, s32 slot) {
    Unk0078A7C8* ptr = GetUnk0078A7C8(port, slot);
    s32 i;

    ptr->unk9E = 1;
    ptr->unk9F = 1;
    ptr->repeatDelay = 12;
    ptr->repeatInterval = 5;
    ptr->actuatorMode = 0;
    func_002D27E8(ptr);
    func_002D27F8(ptr);
    func_002D2848(ptr->entries);
    func_002D3850(port, slot);
    ptr->index = 0;
    ptr->unk83 = 0;

    for (i = 0; i < 16; i++) {
        TkSetControlerBindList(port, slot, i, i);
    }
}

void TkResetControlerWork(void) {
    s32 port;
    s32 slot;

    for (port = 0; port < 2; port++) {
        for (slot = 0; slot < 1; slot++) {
            func_002D38C0(port, slot);
        }
    }
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D39F8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/common/2D2258", func_002D3A00);
