#include "common.h"
#include "game/battle.h"

void MsBtlListInit(void) {
    s32 encountOffset = D_00316F70.listData->encountOffset;
    s32 fieldOffset = D_00316F70.listData->fieldOffset;
    u8* data = (u8*)D_00316F70.listData;

    D_00316F70.listFieldCount = (encountOffset - fieldOffset) / sizeof(BtlListField);
    D_00316F70.listField = (BtlListField*)(data + fieldOffset);
    D_00316F70.listEncount = data + encountOffset;
}

BtlListField* MsBtlListField(s32 fieldIndex) {
    if (fieldIndex < 0 || fieldIndex >= D_00316F70.listFieldCount) {
        fieldIndex = 0;
    }

    return &D_00316F70.listField[fieldIndex];
}

BtlListEncountData* MsBtlListEncount(s32 fieldIndex) {
    return (BtlListEncountData*)(D_00316F70.listEncount + MsBtlListField(fieldIndex)->encountDataOffset);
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

s32 MsBtlListCDpos(s32 fieldIndex, s32* groupIndex, s32* entryIndex) {
    BtlListEncountData* encounter;
    BtlListField* field;
    BtlListGroup* group;
    s32 groupStart;
    s32 i;

    field = MsBtlListField(fieldIndex);
    encounter = MsBtlListEncount(fieldIndex);

    if (*groupIndex < 0 || *groupIndex >= encounter->groupCount) {
        *groupIndex = 0;
    }

    groupStart = 0;
    for (i = 0; i < *groupIndex; i++) {
        groupStart += MsBtlListGroup(fieldIndex, i)->entryCount;
    }

    group = MsBtlListGroup(fieldIndex, *groupIndex);
    if (*entryIndex < 0 || *entryIndex >= group->entryCount) {
        *entryIndex = 0;
    }
    return field->unk4 + groupStart + *entryIndex;
}

s32 MsBtlListFieldNum(s32 id) {
    s32 result = -1;
    s32 i;

    for (i = 0; i < D_00316F70.listFieldCount; i++) {
        if (D_00316F70.listField[i].id == id && id > 0) { // field ids start at 1?
            result = i;
            break;
        }
    }
    return result;
}
