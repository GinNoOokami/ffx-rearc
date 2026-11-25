#include "common.h"
#include "game/battle.h"

void MsBtlListInit(void) {
    s32 encountOffset = D_00316F70.listData->encountOffset;
    s32 fieldOffset = D_00316F70.listData->fieldOffset;
    u8* data = (u8*)D_00316F70.listData;

    D_00316F70.listFieldNum = (encountOffset - fieldOffset) / sizeof(BtlListField);
    D_00316F70.listField = (BtlListField*)(data + fieldOffset);
    D_00316F70.listEncount = data + encountOffset;
}

BtlListField* MsBtlListField(s32 index) {
    if (index < 0 || index >= D_00316F70.listFieldNum) {
        index = 0;
    }

    return &D_00316F70.listField[index];
}

BtlListEncountData* MsBtlListEncount(s32 index) {
    return (BtlListEncountData*)(D_00316F70.listEncount + MsBtlListField(index)->unk2);
}

BtlListGroup* MsBtlListGroup(s32 fieldIndex, s32 groupIndex) {
    BtlListEncountData* encounter;
    BtlListGroup* group;
    s32 i;

    encounter = MsBtlListEncount(fieldIndex);
    if (groupIndex < 0 || groupIndex >= encounter->groupCount) {
        groupIndex = 0;
    }

    group = encounter->groups;
    for (i = 0; i < groupIndex; i++) {
        s32 entryCount = group->entryCount;
        BtlListEntry* entries = group->entries;

        // Step one past the end of the last entry, which is the start of the next group
        group = (BtlListGroup*)&entries[entryCount];
    }

    return group;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3250", func_001B3380);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3250", func_001B3478);
