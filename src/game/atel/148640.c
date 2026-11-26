#include "common.h"
#include "game/atel.h"

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00148640);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_001486B0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_001486E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00148738);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00148760);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00148790);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_001487B0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_001487E0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00148850);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00148870);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00148898);

u8 AtelGetEventActorLinkWork(s32 actorId) {
    void* prevCtrl = func_0013A590(0);
    AtelBasicWork* work = func_0013ABF0(actorId);

    func_0013A580(prevCtrl);
    return work->unk33;
}

void AtelSetEventActorLinkWork(s32 actorId, u8 value) {
    void* prevCtrl = func_0013A590(0);

    func_0013ABF0(actorId)->unk33 = value;
    func_0013A580(prevCtrl);
}

s32 AtelGetEventActorTotal(void) {
    void* prevCtrl = func_0013A590(0);
    s32 total = func_0013ABB8();

    func_0013A580(prevCtrl);
    return total;
}

u8 AtelGetEventActorType(s32 actorId) {
    void* prevCtrl = func_0013A590(0);
    u8 type = func_00142AD8(actorId);

    func_0013A580(prevCtrl);
    return type;
}

void* AtelGetEventCharHandleFromID(s32 actorId) {
    void* prevCtrl = func_0013A590(0);
    void* handle = func_0013B2F0(func_0013ABF0(actorId));

    func_0013A580(prevCtrl);
    return handle;
}

void* AtelGetEventElemHandleFromID(s32 actorId, s32 elemIndex) {
    void* prevCtrl = func_0013A590(0);
    void* handle = func_0013B2F8(func_0013ABF0(actorId), elemIndex);

    func_0013A580(prevCtrl);
    return handle;
}

s32 AtelGetEventElemStatus(s32 actorId, s32 elemIndex) {
    void* prevCtrl = func_0013A590(0);
    s32 statusBit = func_0013ABF0(actorId)->unkB14 & (1 << elemIndex);
    s32 result = 0;

    func_0013A580(prevCtrl);

    if (statusBit) {
        result = 1;
    }
    return result;
}

void AtelSetEventElemStatus(s32 actorId, s32 elemIndex, s32 on) {
    void* prevCtrl = func_0013A590(0);
    AtelBasicWork* work = func_0013ABF0(actorId);

    if (on) {
        work->unkB14 |= 1 << elemIndex;
    } else {
        work->unkB14 &= ~(1 << elemIndex);
    }
    func_0013A580(prevCtrl);
}

void AtelSetEventElemHandleFromID(s32 actorId, s32 elemIndex, void* handle) {
    void* prevCtrl = func_0013A590(0);

    func_0013B308(func_0013ABF0(actorId), elemIndex, handle);
    func_0013A580(prevCtrl);
}

s32 AtelGetEventElemPosFromID(s32 actorId, s32 elemIndex) {
    void* prevCtrl = func_0013A590(0);
    s32 pos = func_0013ABF0(actorId)->unkAFC[elemIndex];

    func_0013A580(prevCtrl);
    return pos;
}

void AtelSetEventElemPosFromID(s32 actorId, s32 elemIndex, s32 pos) {
    void* prevCtrl = func_0013A590(0);

    func_0013ABF0(actorId)->unkAFC[elemIndex] = pos;
    func_0013A580(prevCtrl);
}

u16 AtelGetEventElemCharIDFromID(s32 actorId, s32 elemIndex) {
    void* prevCtrl = func_0013A590(0);
    u16 charId = func_0013ABF0(actorId)->unkB04[elemIndex];

    func_0013A580(prevCtrl);
    return charId;
}

void AtelSetEventElemCharIDFromID(s32 actorId, s32 elemIndex, s32 charId) {
    void* prevCtrl = func_0013A590(0);

    func_0013ABF0(actorId)->unkB04[elemIndex] = charId;
    func_0013A580(prevCtrl);
}

u8 AtelGetEventBindIdFromID(s32 actorId) {
    void* prevCtrl = func_0013A590(0);
    u8 bindId = func_0013ABF0(actorId)->unkAA;

    func_0013A580(prevCtrl);
    return bindId;
}

u16 AtelGetEventCharIDFromID(s32 actorId) {
    void* prevCtrl = func_0013A590(0);
    u16 charId = func_0013ABF0(actorId)->unkA8;

    func_0013A580(prevCtrl);
    return charId;
}

void AtelSetEventCharHandleFromID(s32 actorId, void* handle) {
    void* prevCtrl = func_0013A590(0);
    AtelBasicWork* work = func_0013ABF0(actorId);

    if (work->unkAA == 1) {
        work->unk9C = handle;
    }
    func_0013A580(prevCtrl);
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00148F20);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00149060);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_001491A0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_001491E0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_001491F0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_001492E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_001493A8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00149418);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00149448);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_001494E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00149588);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00149658);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_001496D0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00149750);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_001497C0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_001497E0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00149988);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_001499A8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00149A10);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00149A78);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00149AE0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00149DE0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00149E68);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_00149FE0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A048);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A170);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A240);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A310);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A330);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A348);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A3F0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A478);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A4E0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A540);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A630);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A710);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A7E0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A860);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A888);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A8E8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A948);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A9B8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A9E0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014A9F0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AA10);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AA30);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AA48);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AAB0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AB90);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014ABB0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014ABE0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AC00);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AC28);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AC58);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014ACA0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014ACE8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014ACF8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AD08);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AD38);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AD68);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AD88);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AD98);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014ADA8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014ADE0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014ADF8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AE10);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AE78);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AE80);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AEA0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AED8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AF00);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AF20);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AF38);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AF48);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AF58);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014AFD0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014B070);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014B080);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014B090);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014B130);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014B150);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014B168);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/atel/148640", func_0014B220);
