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

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3250", func_001B32E0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3250", func_001B3310);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3250", func_001B3380);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3250", func_001B3478);
