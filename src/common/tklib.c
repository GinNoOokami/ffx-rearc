#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sdk/eekernel.h>
#include <sdk/libgraph.h>
#include <sdk/libdma.h>

#include "common.h"
#include "common/tklib.h"
#include "common/2D19F8.h"
#include "common/2D2258.h"
#include "common/2D3A08.h"
#include "common/2D5820.h"
#include "common/2D8570.h"
#include "common/2D8658.h"
#include "common/2D8E28.h"
#include "common/2D93C0.h"
#include "common/2D9430.h"
#include "devkit.h"
#include "lib/hddcopy.h"
#include "lib/libmscd.h"
#include "lib/sasa.h"
#include "mem.h"
#include "extern.h"

#define MENU_RATIO_STEPS 64

extern const s8 ffx_pcmode; // dev build

extern char D_00308598[]; // "/ffx/proj/event/startmap.txt"

extern u8 D_003085B5; // gTkBootFlag?
extern void* TkVoicePtr;
extern void* D_003085BC;
extern u16 TkMenuRatioList[65];
extern u8 TkTGSFlag;
extern s32 D_005809C0;       // gTkUpdateFrame?
extern s32 D_005809C4;       // gTkSceneChangePending?
extern s32 D_005809C8;       // gTkSceneChangeDelay?
extern s32 D_005809CC;       // gTkSceneLoaded?
extern s32 D_005809D0;       // gTkStartMapEventId?
extern s32 D_005809D4;       // gTkStartMapEventIndex?
extern s32 D_005809D8;       // gTkLocalStartMapEventId?
extern s32 D_005809DC;       // gTkLocalStartMapEventIndex?
extern s32 D_005809E0;       // gTkEncountCounterEventStart?
extern s8 D_005809E4;        // gTkDebugMenuStatus?
extern s8 D_005809E5;        // gTkOutputEncount?
extern s8 D_005809E6;        // gTkDebugDrawFlag?
extern u8 D_005809E7;        // gTkHddErrorFlag?
extern u8 D_005809E8;        // gFFXWakeupLang?
extern s32 D_005809EC;       // gTkyiAssertPos?
extern s32 D_005809F0;       // gTkyiAssertCount?
extern u8 D_00580A00[];      // gTkBattleMusicBuffer?
extern FFXConfig D_00588A00; // gFFXConfig?
extern u8 D_00588A40[];      // gTkCommonVibrate?
extern s32 D_0058CA40;       // gTkBattleMusicSize?

EventSave* func_00124828(void);
void func_00124D70(s32 priority);

s32 TksceGsSyncPath(s32, u16);

// FFXInitWakeupLang?
void func_00124440(void) { D_005809E8 = FFXGetLang(); }

GameRegion FFXGetWakeupLang(void) { return D_005809E8; }

void TkSetHddErrorFlag(u8 flag) { D_005809E7 = flag; }

u8 TkGetHddErrorFlag(void) { return D_005809E7; }

u8* TkGetCommonVibrate(void) { return D_00588A40; }

void TkSetTGS(u8 flag) { TkTGSFlag = flag; }

void TkGetAsia(void) {
    // bug: doesn't actually return anything, undefined behaviour with non-void return type
    FFXGetAsiaMode();
}

s32 TkGetTGS(void) { return TkTGSFlag; }

FFXConfig* TkGetFFXCofingAdrs(void) { return &D_00588A00; }

void TkMsImportantSet(s32 id) {
    u32 primer;

    func_001DD808(id);
    primer = id - 0xA004; // item index of first primer?
    if (primer < 26) {
        func_00202228(primer);
    }
}

void TkMsImportantClear(s32 id) { func_001DD860(id); }

u8 TkIsBoot(void) {
    u8 isBoot = D_003085B5;

    D_003085B5 = 0;
    return isBoot;
}

u8 TkIsBoot2(void) { return D_003085B5; }

void TkPushEvStatus(EventSave* arg0) {
    arg0->unkC0 = arg0->unk0;
    arg0->unkC2 = arg0->unk2;
    arg0->unkC4 = arg0->unk4;
    arg0->unkC6 = arg0->unk6;
    arg0->unkC8 = arg0->unk8;
    arg0->unkCA = arg0->unkA;
    arg0->unkCC = arg0->unkC;
    arg0->unkCE = arg0->unkD;
}

void TkSetEvSaveStatus(EventSave* arg0) { arg0->saveStatus = 1; }

void TkPopEvStatus(EventSave* arg0) {
    arg0->unk2 = arg0->unkC2;
    arg0->unkD = arg0->unkCE;
}

void TkPopEvMapStatus(EventSave* arg0) {
    arg0->unk6 = arg0->unkC6;
    arg0->unkA = arg0->unkCA;
}

u8* TkGetBattleMusicBuffer(void) { return D_00580A00; }

s32 TkGetBattleMusicSize(void) { return D_0058CA40; }

void TkSetDebugDrawFlag(s8 flag) { D_005809E6 = flag; }

u8 TkGetDebugDrawFlag(void) { return D_005809E6; }

void TkSetOutputEncount(s8 flag) { D_005809E5 = flag; }

u8 TkGetOutputEncount(void) { return D_005809E5; }

s32 TkGetEncountCounterEventStart(void) { return D_005809E0; }

u8 TkGetEventNewGame(void) { return func_00124828()->newGame; }

void TkSetEventNewGame(s32 flag) { func_00124828()->newGame = flag; }

void TkSetDebugMenuStatus(s32 flag) { D_005809E4 = flag != 0; }

u8 TkGetDebugMenuStatus(void) { return D_005809E4; }

void* TkMalloc(s32 size) {
    size = ROUND_UP(size, CD_SECTOR_SIZE);

    Mem_SetAlignment(64);
    return Mem_Alloc(size, 4, NULL, -1);
}

void TkMemLock(void) {
    Mem_CheckHeap(0, "tklib.c", 0x173);
    Mem_CheckHeap(1, "tklib.c", 0x174);
}

void TkMemUnlock(void) {
    Mem_CheckHeap(0, "tklib.c", 0x17E);
    Mem_CheckHeap(1, "tklib.c", 0x17F);
}

void TkFree(void* arg0) {
    Mem_Free(arg0, 4);
    Mem_CheckHeap(0, "tklib.c", 0x18E);
    Mem_CheckHeap(1, "tklib.c", 0x18F);
}

void TkSetMapGroupDrawStatus(s32 group, s32 draw) {
    s32 mask = func_001736E8();

    if (draw) {
        mask |= 1 << group;
    } else {
        mask &= ~(1 << group);
    }
    func_001736D0(mask);
}

EventSave* func_00124828(void) { return func_001BE200(); }

void func_00124848(s32 arg0) { D_005809C8 = arg0; }

void TkSetStartMapIndex(s32 eventId, s32 eventIndex) {
    D_005809D0 = eventId;
    D_005809D4 = eventIndex;
}

void TkSetLocalStartMapIndex(s32 eventId, s32 eventIndex) {
    D_005809D8 = eventId;
    D_005809DC = eventIndex;
}

s32 TkGetStartMapEventId(void) { return D_005809D0; }

s32 TkGetStartMapEventIndex(void) { return D_005809D4; }

s32 TkGetLocalStartMapEventId(void) { return D_005809D8; }

s32 TkGetLocalStartMapEventIndex(void) { return D_005809DC; }

// TkParseLocalStartMapList?
void func_001248C8(char* text) {
    char name[0x200];
    char token[0x1000];
    char* p;
    s32 field;
    s32 eventId;
    s32 eventIndex;
    s32 enabled;
    u8 c;

    name[0] = '\0';
    p = token;
    field = 0;
    eventId = -1;
    eventIndex = 0;
    enabled = 1;

    if (func_0011A470() == 0) {
        return;
    }

    while (1) {
        c = *text++;

        // 0x1A: DOS end-of-file (Ctrl-Z)
        if (c == '\t' || c == ' ' || c == '\r' || c == '\n' || c == 0x1A || c == '\0') {
            if (p != token) {
                *p = '\0';
                switch (field) {
                case 0:
                    strcpy(name, token);
                    break;
                case 1:
                    eventId = atoi(token);
                    break;
                case 2:
                    eventIndex = atoi(token);
                    break;
                }
                field++;
            }
            p = token;
            token[0] = '\0';

            if (c == '\r' || c == '\n' || c == 0x1A || c == '\0') {
                if (enabled && strcmp(name, func_0011A470()) == 0 && eventId >= 0) {
                    TkSetLocalStartMapIndex(eventId, eventIndex);
                }
                enabled = 1;
                eventIndex = 0;
                eventId = -1;
                field = 0;
                p = token;
                if (c == 0x1A) {
                    break;
                }
                if (c == '\0') {
                    break;
                }
            }
        } else {
            if (c == '#') { // the rest of the line is a comment
                enabled = 0;
            }
            if (enabled) {
                *p++ = c;
            }
        }
    }
}

// TkLoadLocalStartMapList?
void func_00124A98(void) {
    s32 fd;
    s32 size;
    char* text;

    fd = func_2058368(D_00308598);
    if (fd < 0) {
        return;
    }

    size = func_2058538(fd);
    text = TkMalloc(size + 4);
    memset(text, 0, size + 4);

    func_20584C0(fd, text, size);
    func_20585A0(fd);
    func_001248C8(text);

    TkFree(text);
}

s32 TkIsUpdateFrame(void) { return D_005809C0; }

void func_00124B60(s32 arg0, s32 arg1) {
    EventSave* unk = func_00124828();

    unk->unk6 = unk->unk4;
    unk->unkA = unk->unk8;

    if (unk->saveStatus) {
        TkPopEvMapStatus(unk);
    }

    unk->unk8 = arg1;
    unk->unk4 = arg0;
    unk->saveStatus = 0;
}

u16 func_00124BC8(void) { return func_00124828()->unk2; }

u16 func_00124BE8(void) { return func_00124828()->unk6; }

u16 func_00124C08(void) { return func_00124828()->unkA; }

u8 func_00124C28(void) { return func_00124828()->unkD; }

u16 func_00124C48(void) { return func_00124828()->unk0; }

u16 func_00124C68(void) { return func_00124828()->unk4; }

u16 func_00124C88(void) { return func_00124828()->unk8; }

u8 func_00124CA8(void) { return func_00124828()->unkC; }

void func_00124CC8(s32 arg0, s32 arg1) {
    EventSave* unk = func_00124828();
    s32 orig = arg0;

    if (arg0 < 0) {
        arg1 = unk->unkB8;
        arg0 = unk->unkBA;
        unk->unkB8 = 0;
    }

    unk->unkD = unk->unkC;
    unk->unk2 = unk->unk0;
    unk->unk0 = arg0;
    unk->unkC = arg1;

    if (orig < 0) {
        TkPopEvStatus(unk);
    }

    D_005809C4 = 1;
}

void func_00124D40(void) {
    D_005809C8 = 0;
    func_00124CC8(-1, 0);
    D_005809CC = 0;
}

void func_00124D70(s32 priority) { ChangeThreadPriority(GetThreadId(), priority); }

void TkRemoveScene(void) {
    if (D_005809CC) {
        func_0020A738();
        func_0014EF00();
        D_005809CC = 0;
    }
}

s32 TkAlignment(s32 value, u32 align) { return (value + align - 1) / align * align; }

void TkInitScene(s32 arg0) {
    func_001A55F0();
    func_0020AD98();
    func_0020A738();
    TkRemoveScene();
    func_0014E828(arg0);

    D_005809C4 = 0;
    D_005809CC = 1;
    D_005809C8 = 0;
    D_005809E0 = func_001BE3B8();
}

void TkMove(void) {
    func_0014E6D8();
    D_005809C0 = 1;
}

s32 TkCheckSum(void) { return 0; }

// Event tick - loads a queued scene once its delay runs out, then runs the event scripts and the sound update
void TkCtrl(void) {
    if (D_005809C4) {
        if (D_005809C8 <= 0) {
            TkInitScene(func_00124828()->unk0);
        } else {
            D_005809C8 -= 1;
        }
    }

    func_0014E618();
    D_005809C0 = 0;

    TkMove();
    func_0013ABB0(1);
    func_002D62E0();
}

void TkVU1SyncPath(void) { TksceGsSyncPath(0, 0); }

// TkSendVif1Packet?
void func_00124F18(void* tag) {
    sceDmaChan* chVif1;

    TkVU1SyncPath();
    FlushCache(0);
    TK_SYNCP();

    chVif1 = sceDmaGetChan(SCE_DMA_VIF1);
    chVif1->chcr.TTE = 1;
    sceDmaSend(chVif1, tag);
}

// TkDrawDebugPacket?
void func_00124F68(void) {
    void* packet;

    func_0014E7D8();
    packet = func_2065AB0(0, 0, 0);
    if (TkGetDebugDrawFlag()) {
        func_00124F18(packet);
        TksceGsSyncPath(0, 0);
    }
    TkSetDebugDrawFlag(0);
}

void TkDrawNoTrans(void) {
    func_0014E6E0();
    func_002D62E0();
}

s32 TksceGsSyncPath(s32 mode, u16 timeout) { return sceGsSyncPath(mode, timeout); }

void TkDrawDebug(void) {}

void TkDrawSemiTrans(void) { func_0014E700(); }

void TkRestartFromMenu(void) {}

void TkRestartFromBattle(void) {}

void TkReset(void) {
    TkClearAlarm();
    TkResetControlerWork();
    func_00124D40();
    D_005809C0 = 1;
}

void func_00125060(void) { TkResetControlerWork(); }

void func_00125068(void) {
    func_00125060();
    TkReset();
}

void TkRemove(void) {
    func_00145888();
    TkRemoveMc();
    TkCloseControler(-1, 0);
    TkRemoveAllSyncVCallback();

    if (TkIsDebug()) {
        func_2064548();
    }

    scePadEnd();
    func_00124D70(0);
    func_0020A798();
}

void* TkCdReadWithMalloc(s32 group, s32 fid) {
    CdRead* archive = GetCD();
    u8* buf;

    archive->group_set(group);
    buf = TkMalloc(archive->file_size_get(fid));
    buf[0] = 0;
    buf[1] = 0;
    buf[2] = 0;
    buf[3] = 0;
    FlushCache(0);

    archive->read_q_file_add(fid, buf, NULL, NULL);
    archive->read_q_sync(0);

    return buf;
}

void* TkCdReadWithMallocWithMessage(s32 group, s32 fid) {
    CdRead* archive = GetCD();
    u8* buf;
    s32 size;

    archive->group_set(group);
    size = archive->file_size_get(fid);
    func_0014D790("EVENT MALLOC");
    buf = TkMalloc(size);
    func_0014D790("EVENT MALLOC DONE");
    buf[0] = 0;
    buf[1] = 0;
    buf[2] = 0;
    buf[3] = 0;
    FlushCache(0);

    func_0014D790("EVENT READ");
    archive->read_q_file_add(fid, buf, NULL, NULL);

    func_0014D790("EVENT READ SYNC");
    archive->read_q_sync(0);
    FlushCache(0);

    return buf;
}

void TkCdRead(s32 group, s32 fid, void* buf) {
    CdRead* archive = GetCD();

    archive->group_set(group);
    archive->file_size_get(fid);
    FlushCache(0);

    archive->read_q_file_add(fid, buf, NULL, NULL);
    archive->read_q_sync(0);
    FlushCache(0);
}

void TkCdReadNB(s32 group, s32 fid, void* buf) {
    CdRead* archive = GetCD();

    archive->group_set(group);
    FlushCache(0);

    archive->read_q_file_add(fid, buf, NULL, NULL);
}

s32 TkCdReadSync(s32 mode) { return GetCD()->read_q_sync(mode); }

void* TkCdReadWithMalloc2(s32 group, s32 fid, s32 minSize) {
    CdRead* archive = GetCD();
    s32 size;
    u8* buf;

    archive->group_set(group);
    size = archive->file_size_get(fid);
    buf = TkMalloc(size >= minSize ? size : minSize);
    buf[0] = 0;
    buf[1] = 0;
    buf[2] = 0;
    buf[3] = 0;
    FlushCache(0);

    archive->read_q_file_add(fid, buf, NULL, NULL);
    archive->read_q_sync(0);
    FlushCache(0);

    return buf;
}

s32 TkCdSize(s32 group, s32 fid) {
    CdRead* archive = GetCD();

    archive->group_set(group);
    return archive->file_size_get(fid);
}

void func_001254B8(void) { D_003085BC = TkCdReadWithMalloc(24, 4); }

void func_001254E0(void) {}

void TkSetyiAssert(s32 arg0) { TkGetFFXCofingAdrs()->unkC = arg0; }

void TkFlushyiAssertPos(void) { D_005809EC = 0; }

void TkIncyiAssert(void) {
    D_005809F0++;
    if (D_005809EC < 0x14C) {
        D_005809EC += 0x14;
    } else {
        D_005809EC = 0;
    }
}

void TkyiAssert(const char* str) {}

// TkLoadVoice?
void func_00125560(void) {
    if (TkVoicePtr != NULL) {
        TkFree(TkVoicePtr);
    }
    TkVoicePtr = TkCdReadWithMalloc2(25, 0, 0x8000);
}

// TkInitWork?
void func_001255A8(void) {
    EventSave* eventSave;

    TkFlushyiAssertPos();
    D_005809F0 = 0;

    TkInitAlarm();
    TkInitControlerWork();
    TkInitSyncV();

    D_005809E4 = 1;
    D_005809E5 = 0;
    TkVoicePtr = NULL;

    TkSetHddErrorFlag(0);
    TkSetEventNewGame(0);
    TkSetDebugDrawFlag(0);

    eventSave = func_00124828();
    eventSave->unk10 |= 0x02000000;
    eventSave->unk10 &= ~0x04000000;
}

void func_00125638(void) {
    if (TkGetTGS()) {
        const char* paths[] = {
            "\\FFXDEMO\\FFXDEMO.BIN;1", // base image
            "\\FFXDEMO\\CDROM.MDG;1",   // file table
            "\\FFXDEMO\\CDROM.FID;1"    // group table
        };

        if (ffx_pcmode == 0) {
            printf("DISCINFO 0:%s\n", paths[0]);
            printf("DISCINFO 1:%s\n", paths[1]);
            printf("DISCINFO 2:%s\n", paths[2]);
            file_offset_get(paths);
        }
    }

    CdStandbySet(0);
    func_001577F8(0);
    TkSetStartMapIndex(0x17, 0);
    TkSetLocalStartMapIndex(0x17, 0);
    D_003085BC = NULL;
}

// TkLoadShout?
void func_001256F0(void) {
    s32 size;
    void* buf;

    TkyiAssert("SHOUT 1");
    size = TkCdSize(24, 5);
    buf = TkCdReadWithMalloc(24, 5);

    TkyiAssert("SHOUT 2");
    func_002D73C8(buf, size);

    TkyiAssert("SHOUT 3");
    func_002D8238(1);
    if (buf != NULL) {
        TkFree(buf);
    }

    TkyiAssert("SHOUT 4");
}

// TkLoadBattleMusic?
void func_00125788(void) {
    s32 size;

    TkyiAssert("BATTLE MUSIC 1");
    size = TkCdSize(38, 16);
    TkyiAssert("BATTLE MUSIC 2");
    TkCdRead(38, 16, TkGetBattleMusicBuffer());
    D_0058CA40 = size;
}

// TkLoadSeBlock?
void func_001257F0(void) {
    void* buf;

    TkyiAssert("SND SAVE INIT");
    TkCdSize(24, 0);
    buf = TkCdReadWithMalloc(24, 0);

    TkyiAssert("SND BLOCK");
    func_002524B8(buf);

    TkyiAssert("SND BLOCK1");
    func_002D8238(1);
    func_002517E8(1);

    TkyiAssert("SEND SYNC DONE");
    TkFree(buf);
}

// TkStandbySeBlockWave?
void func_00125878(void) {
    s32 i;

    TkyiAssert("SND SAVE STB");
    for (i = 0; i < 98; i++) {
        func_00252688(i, 1);
        func_002517E8(1);
    }
    TkyiAssert("SND SAVE STB DONE");
}

// TkInitWaveInfo?
void func_001258D0(s32 readDisk) {
    CdRead* archive;
    s32 lsn;
    s32 size;
    void* buf;

    if (ffx_pcmode) {
        return;
    }

    TkyiAssert("INIT WAVE INFO READ FILE");
    if (readDisk) {
        buf = TkCdReadWithMalloc(44, 1);
        size = TkCdSize(44, 1);
    } else {
        buf = NULL;
        size = 0;
    }

    TkyiAssert("INIT WAVE REGIST WAVE");
    archive = GetCD();
    archive->group_set(44);
    lsn = archive->file_lsn_get(0);

    TkyiAssert("INIT WAVE TRANS TO IOP");
    func_00251E08(buf, size, lsn);
    TkyiAssert("INIT WAVE TRANS DONE");

    if (buf != NULL) {
        TkFree(buf);
    }
}

// TkInitMusicInfo?
void func_001259B8(s32 readDisk) {
    CdRead* archive;
    s32 lsn;
    s32 size;
    void* buf;

    if (ffx_pcmode) {
        return;
    }

    TkyiAssert("MUSIC INFO READ FILE");
    if (readDisk) {
        buf = TkCdReadWithMalloc(45, 1);
        size = TkCdSize(45, 1);
    } else {
        buf = NULL;
        size = 0;
    }

    archive = GetCD();
    archive->group_set(45);
    lsn = archive->file_lsn_get(0);

    TkyiAssert("MUSIC INFO TRANS TO IOP");
    func_00251E80(buf, size, lsn);
    TkyiAssert("MUSIC INFO TRANS DONE");

    if (buf != NULL) {
        TkFree(buf);
    }
}

// TkInitSound?
void func_00125A90(void) {
    TkyiAssert("SND INIT");
    func_002D7CF8();

    TkyiAssert("WAVE INFO");
    func_001258D0(1);

    TkyiAssert("WAVE WITH SET");
    func_002D7C98(NULL);

    TkyiAssert("SOUND SAVE");
    func_001257F0();

    TkyiAssert("SOUND SAVE 2");
    func_00125878();

    TkyiAssert("MUSIC INFO");
    func_001259B8(1);

    TkyiAssert("SHOUT");
    func_001256F0();

    TkyiAssert("BATTLE");
    func_00125788();
}

void TkRefreshHDDMode(void) {
    char* path = "";

    if (ffx_hddmode) {
        path = func_001661F8(44);
    }
    func_00251EF8(path);

    path = "";
    if (ffx_hddmode) {
        path = func_001661F8(45);
    }
    func_00251F28(path);
}

void func_00125BA8(void) { func_001258D0(0); }

void func_00125BB0(void) { func_00125BA8(); }

void TkInitSaveWork(void) {
    EventSave* eventSave;
    s32 i;

    eventSave = func_00124828();
    eventSave->unk0 = 0;
    eventSave->unkC = 0;
    eventSave->unk4 = 0xFFFF;
    eventSave->unk6 = 0xFFFF;

    eventSave->unk10 &= 0x07FFFFFF;
    eventSave->unk10 |= 0x02000000;
    eventSave->unk10 &= ~0x04000000;

    eventSave->unk2 = 0;
    eventSave->unkD = 0;
    eventSave->unkE = 0;
    eventSave->unk14 = 0;
    eventSave->unk18 = 0;
    eventSave->unk1C = 0;
    eventSave->unkD2 = 0;
    eventSave->unkD3 = 0;
    eventSave->unkD4 = 0;
    eventSave->unkD6 = 0;
    eventSave->unkD7 = 0;

    for (i = 0; i < 0x38; i++) {
        eventSave->unk10C[i] = 0;
    }

    for (i = 0; i < 8; i++) {
        eventSave->unk2C[i] = 0;
    }

    for (i = 0; i < 20; i++) {
        eventSave->unk4C[i] = 0;
    }

    for (i = 0; i < 8; i++) {
        eventSave->unkAC[i] = i;
    }

    eventSave->unkD0 = 2;
    eventSave->unkEC = 0;
    eventSave->saveStatus = 0;
    eventSave->unkB8 = 0;
    eventSave->unkBA = 0;
    eventSave->unkB4 = 0;
    eventSave->unkB6 = 0;
    eventSave->unk20 = 0;
    eventSave->unk21 = 0xFF;
    eventSave->unk22 = 0xFF;
    eventSave->unk24 = 0;
    eventSave->unk28 = 0;
    eventSave->unk29 = 0;
    eventSave->newGame = 0;
    eventSave->unkE4 = 0;
    eventSave->unkE8 = 0;
    eventSave->unkEA = 0;
    eventSave->unk23 = 0xFF;

    func_00145BF0();
    func_0014AC58();

    if (func_00138220() != 0) {
        func_001BD278(1);
    }
}

u16 TkMenuGetRatio(s32 progress) { return TkMenuRatioList[progress / MENU_RATIO_STEPS]; }

u16 TkMenuGetRatio2(s32 progress) { return TkMenuRatioList[(0x1000 - progress) / MENU_RATIO_STEPS]; }

// TkInitMenuRatio?
void func_00125DC8(void) {
    u16* p;
    s32 value;
    s32 i;

    value = 0x1000;
    p = TkMenuRatioList;
    p += MENU_RATIO_STEPS;
    *p = 0x1000;

    for (i = 0; i < MENU_RATIO_STEPS; i++) {
        *--p = value;

        // 90% per step down: exponential from 0x1000, truncation makes the tail 7, 6, ... 1, 0 at [0]
        value = (value * 9) / 10;
    }
    // bug: one step too far, zeroes the halfword before TkMenuRatioList (in D_003085BC), not [0]
    *--p = 0;
}

// TkLoadCommonVibrate?
void func_00125E20(void) { TkCdRead(24, 8, D_00588A40); }

// TkLoadVibrate?
void func_00125E38(void) { func_00125E20(); }

static inline void TkInitFFXConfig(void) {
    FFXConfig* config = TkGetFFXCofingAdrs();
    s32 i;

    config->hddMode = ffx_hddmode;
    config->movieSpin = 1;
    config->unk10 = 1;

    for (i = 0; i < 8; i++) {
        config->unk11[i] = 0;
    }

    config->unk11[0] |= 2;
    config->unk11[2] |= 0x20;
    config->unk11[6] |= 2;
    config->unk11[3] |= 0xA;
}

static inline void TkApplyFFXConfig(void) {
    FFXConfig* config = TkGetFFXCofingAdrs();

    func_002D5CC0(config->unkD);
    ffx_hddmode = config->hddMode;
}

static inline void TkSetCdSpin(CdRead* archive) {
    FFXConfig* config = TkGetFFXCofingAdrs();

    archive->read_spin_set(config->cdSpin);
    archive->movie_spin_set(config->movieSpin);
}

void TkInit(void) {
    func_00124D70(32);
    func_001255A8();

    if (TkIsDebug()) {
        func_20644E8();
        func_002D8608();
    }

    TkInitAllSyncVCallback();
    TkReset();

    TkOpenControler(0, 0);
    TkOpenControler(1, 0);

    TkInitMc();
    TkSyncV(2);

    memset(TkGetFFXCofingAdrs(), 0, sizeof(FFXConfig));
    TkInitFFXConfig();
    TkApplyFFXConfig();

    func_00125638();
    read_thread_init(); // no prototype: a void one changes this function's codegen

    if (ffx_pcmode == 0) {
        printf_cut();
    }

    TkSetCdSpin(GetCD());

    TkyiAssert("MAP INFO");
    func_001254B8();

    TkyiAssert("TO INIT");
    func_00209738();
    func_001254E0();

    TkyiAssert("ATEL INIT");
    func_00145930();

    TkyiAssert("EVJMP");
    func_00125DC8();

    switch (FFXGetLang()) {
    case GAME_REGION_US:
    case GAME_REGION_DE:
    case GAME_REGION_FR:
    case GAME_REGION_IT:
    case GAME_REGION_ES:
    case GAME_REGION_UK:
        func_002D6048("/ffx/proj/sound/us");
        break;
    }

    switch (FFXGetVideoMode()) {
    case 0:
        func_002D6068(0);
        break;
    case 1:
        func_002D6068(1);
        break;
    }

    TkyiAssert("INIT SOUND");
    func_00125A90();

    TkyiAssert("INIT VOICE");
    func_00125560();

    TkyiAssert("HDD");
    TkRefreshHDDMode();

    TkyiAssert("VIBRATE");
    func_00125E38();

    TkyiAssert("ABMAP");
    func_00265A90();

    TkyiAssert("MENU ICON");
    func_00241F70();
    func_00124440();

    TkyiAssert("TK INIT DONE");
}
