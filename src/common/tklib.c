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
#include "game/atel.h"
#include "game/battle.h"
#include "game/game.h"
#include "lib/hddcopy.h"
#include "lib/libmscd.h"
#include "lib/sasa.h"
#include "lib/sqs.h"
#include "mem.h"
#include "extern.h"

#define MENU_RATIO_STEPS 64

extern u8 TkTGSFlag;

static char TkStartMapListPath[] = "/ffx/proj/event/startmap.txt";

static u8 TkBootFlag = 1;
void* TkVoicePtr = NULL;
void* TkEventMapInfo = NULL;
u16 TkMenuRatioList[65] = {0};

static s32 TkUpdateFrame;
static s32 TkEventJumpPending;
static s32 TkFadeOutFrames;
static s32 TkSceneLoaded;
static s32 TkStartMapEventId;
static s32 TkStartMapEventIndex;
static s32 TkLocalStartMapEventId;
static s32 TkLocalStartMapEventIndex;
static s32 TkEncountCounterEventStart;
static s8 TkDebugMenuStatus;
static s8 TkOutputEncount;
static s8 TkDebugDrawFlag;
static u8 TkHddErrorFlag;
static u8 FFXWakeupLang;
static s32 TkyiAssertPos;
static s32 TkyiAssertCount;
static u8 TkBattleMusicBuffer[0x8000] __attribute__((aligned(64)));
static FFXConfig TkFFXConfig;
static u8 TkCommonVibrate[0x4000];
static s32 TkBattleMusicSize;

static void func_00124D70(s32 priority);

s32 TksceGsSyncPath(s32, u16);

// FFXInitWakeupLang?
static void func_00124440(void) { FFXWakeupLang = FFXGetLang(); }

GameRegion FFXGetWakeupLang(void) { return FFXWakeupLang; }

void TkSetHddErrorFlag(u8 flag) { TkHddErrorFlag = flag; }

u8 TkGetHddErrorFlag(void) { return TkHddErrorFlag; }

u8* TkGetCommonVibrate(void) { return TkCommonVibrate; }

void TkSetTGS(u8 flag) { TkTGSFlag = flag; }

void TkGetAsia(void) {
    // bug: doesn't actually return anything, undefined behaviour with non-void return type
    FFXGetAsiaMode();
}

s32 TkGetTGS(void) { return TkTGSFlag; }

FFXConfig* TkGetFFXCofingAdrs(void) { return &TkFFXConfig; }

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
    u8 isBoot = TkBootFlag;

    TkBootFlag = 0;
    return isBoot;
}

u8 TkIsBoot2(void) { return TkBootFlag; }

void TkPushEvStatus(EventSave* eventSave) {
    eventSave->unkC0 = eventSave->nowJumpId;
    eventSave->unkC2 = eventSave->lastJumpId;
    eventSave->unkC4 = eventSave->nowJumpMapNo;
    eventSave->unkC6 = eventSave->lastJumpMapNo;
    eventSave->unkC8 = eventSave->nowJumpMapIdNo;
    eventSave->unkCA = eventSave->lastJumpMapIdNo;
    eventSave->unkCC = eventSave->nowJumpIndex;
    eventSave->unkCE = eventSave->lastJumpIndex;
}

void TkSetEvSaveStatus(EventSave* eventSave) { eventSave->saveStatus = 1; }

void TkPopEvStatus(EventSave* eventSave) {
    eventSave->lastJumpId = eventSave->unkC2;
    eventSave->lastJumpIndex = eventSave->unkCE;
}

void TkPopEvMapStatus(EventSave* eventSave) {
    eventSave->lastJumpMapNo = eventSave->unkC6;
    eventSave->lastJumpMapIdNo = eventSave->unkCA;
}

u8* TkGetBattleMusicBuffer(void) { return TkBattleMusicBuffer; }

s32 TkGetBattleMusicSize(void) { return TkBattleMusicSize; }

void TkSetDebugDrawFlag(s8 flag) { TkDebugDrawFlag = flag; }

u8 TkGetDebugDrawFlag(void) { return TkDebugDrawFlag; }

void TkSetOutputEncount(s8 flag) { TkOutputEncount = flag; }

u8 TkGetOutputEncount(void) { return TkOutputEncount; }

s32 TkGetEncountCounterEventStart(void) { return TkEncountCounterEventStart; }

u8 TkGetEventNewGame(void) { return func_00124828()->newGame; }

void TkSetEventNewGame(s32 flag) { func_00124828()->newGame = flag; }

void TkSetDebugMenuStatus(s32 flag) { TkDebugMenuStatus = flag != 0; }

u8 TkGetDebugMenuStatus(void) { return TkDebugMenuStatus; }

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

void TkFree(void* ptr) {
    Mem_Free(ptr, 4);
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

// TkMsGetSaveEventAddress?
EventSave* func_00124828(void) { return func_001BE200(); }

void TkSetFadeOut(s32 frames) { TkFadeOutFrames = frames; }

void TkSetStartMapIndex(s32 eventId, s32 eventIndex) {
    TkStartMapEventId = eventId;
    TkStartMapEventIndex = eventIndex;
}

void TkSetLocalStartMapIndex(s32 eventId, s32 eventIndex) {
    TkLocalStartMapEventId = eventId;
    TkLocalStartMapEventIndex = eventIndex;
}

s32 TkGetStartMapEventId(void) { return TkStartMapEventId; }

s32 TkGetStartMapEventIndex(void) { return TkStartMapEventIndex; }

s32 TkGetLocalStartMapEventId(void) { return TkLocalStartMapEventId; }

s32 TkGetLocalStartMapEventIndex(void) { return TkLocalStartMapEventIndex; }

// TkParseLocalStartMapList?
static void func_001248C8(char* text) {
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
static void func_00124A98(void) {
    s32 fd;
    s32 size;
    char* text;

    fd = func_2058368(TkStartMapListPath);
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

s32 TkIsUpdateFrame(void) { return TkUpdateFrame; }

void TkSetEventJumpMapNo(s32 mapNo, s32 mapIdNo) {
    EventSave* eventSave = func_00124828();

    eventSave->lastJumpMapNo = eventSave->nowJumpMapNo;
    eventSave->lastJumpMapIdNo = eventSave->nowJumpMapIdNo;

    if (eventSave->saveStatus) {
        TkPopEvMapStatus(eventSave);
    }

    eventSave->nowJumpMapIdNo = mapIdNo;
    eventSave->nowJumpMapNo = mapNo;
    eventSave->saveStatus = 0;
}

u16 TkGetLastEventJumpId(void) { return func_00124828()->lastJumpId; }

u16 TkGetLastEventJumpMapNo(void) { return func_00124828()->lastJumpMapNo; }

u16 TkGetLastEventJumpMapIdNo(void) { return func_00124828()->lastJumpMapIdNo; }

u8 TkGetLastEventJumpIndex(void) { return func_00124828()->lastJumpIndex; }

u16 TkGetNowEventJumpId(void) { return func_00124828()->nowJumpId; }

u16 TkGetNowEventJumpMapNo(void) { return func_00124828()->nowJumpMapNo; }

u16 TkGetNowEventJumpMapIdNo(void) { return func_00124828()->nowJumpMapIdNo; }

u8 TkGetNowEventJumpIndex(void) { return func_00124828()->nowJumpIndex; }

void TkSetEventJump(s32 id, s32 index) {
    EventSave* eventSave = func_00124828();
    s32 prevId = id;

    if (id < 0) {
        index = eventSave->unkB8;
        id = eventSave->unkBA;
        eventSave->unkB8 = 0;
    }

    eventSave->lastJumpIndex = eventSave->nowJumpIndex;
    eventSave->lastJumpId = eventSave->nowJumpId;
    eventSave->nowJumpId = id;
    eventSave->nowJumpIndex = index;

    if (prevId < 0) {
        TkPopEvStatus(eventSave);
    }

    TkEventJumpPending = 1;
}

// TkResetEventJump?
static void func_00124D40(void) {
    TkFadeOutFrames = 0;
    TkSetEventJump(-1, 0);
    TkSceneLoaded = 0;
}

// TkChangeThreadPrior?
static void func_00124D70(s32 priority) { ChangeThreadPriority(GetThreadId(), priority); }

void TkRemoveScene(void) {
    if (TkSceneLoaded) {
        func_0020A738();
        func_0014EF00();
        TkSceneLoaded = 0;
    }
}

s32 TkAlignment(s32 value, u32 align) { return (value + align - 1) / align * align; }

void TkInitScene(s32 eventId) {
    func_001A55F0();
    func_0020AD98();
    func_0020A738();
    TkRemoveScene();
    func_0014E828(eventId);

    TkEventJumpPending = 0;
    TkSceneLoaded = 1;
    TkFadeOutFrames = 0;
    TkEncountCounterEventStart = func_001BE3B8();
}

void TkMove(void) {
    func_0014E6D8();
    TkUpdateFrame = 1;
}

s32 TkCheckSum(void) { return 0; }

// Event tick - loads a queued scene once its delay runs out, then runs the event scripts and the sound update
void TkCtrl(void) {
    if (TkEventJumpPending) {
        if (TkFadeOutFrames <= 0) {
            TkInitScene(func_00124828()->nowJumpId);
        } else {
            TkFadeOutFrames--;
        }
    }

    func_0014E618();
    TkUpdateFrame = 0;

    TkMove();
    func_0013ABB0(1);
    func_002D62E0();
}

void TkVU1SyncPath(void) { TksceGsSyncPath(0, 0); }

// TkSendVif1Packet?
static void func_00124F18(void* tag) {
    sceDmaChan* chVif1;

    TkVU1SyncPath();
    FlushCache(0);
    TK_SYNCP();

    chVif1 = sceDmaGetChan(SCE_DMA_VIF1);
    chVif1->chcr.TTE = 1;
    sceDmaSend(chVif1, tag);
}

// TkDrawDebugPacket?
static void func_00124F68(void) {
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
    TkUpdateFrame = 1;
}

// TkDisableDebugFont?
static void func_00125060(void) { TkResetControlerWork(); }

static void func_00125068(void) {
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

// TkLoadEventMapInfo?
static void func_001254B8(void) { TkEventMapInfo = TkCdReadWithMalloc(24, 4); }

static void func_001254E0(void) {}

void TkSetyiAssert(s32 enabled) { TkGetFFXCofingAdrs()->yiAssertEnabled = enabled; }

void TkFlushyiAssertPos(void) { TkyiAssertPos = 0; }

void TkIncyiAssert(void) {
    TkyiAssertCount++;
    if (TkyiAssertPos < 0x14C) {
        TkyiAssertPos += 0x14;
    } else {
        TkyiAssertPos = 0;
    }
}

void TkyiAssert(const char* str) {}

// TkLoadVoice?
static void func_00125560(void) {
    if (TkVoicePtr != NULL) {
        TkFree(TkVoicePtr);
    }
    TkVoicePtr = TkCdReadWithMalloc2(25, 0, 0x8000);
}

// TkInitWork?
static void func_001255A8(void) {
    EventSave* eventSave;

    TkFlushyiAssertPos();
    TkyiAssertCount = 0;

    TkInitAlarm();
    TkInitControlerWork();
    TkInitSyncV();

    TkDebugMenuStatus = 1;
    TkOutputEncount = 0;
    TkVoicePtr = NULL;

    TkSetHddErrorFlag(0);
    TkSetEventNewGame(0);
    TkSetDebugDrawFlag(0);

    eventSave = func_00124828();
    eventSave->unk10 |= 0x02000000;
    eventSave->unk10 &= ~0x04000000;
}

// TkInitStartMap?
static void func_00125638(void) {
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
    sa_cd_callback_init(0);
    TkSetStartMapIndex(0x17, 0);
    TkSetLocalStartMapIndex(0x17, 0);
    TkEventMapInfo = NULL;
}

static void TkInitReadSoundShoutFile(void) {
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

static void TkInitReadSoundBattleMusicFile(void) {
    s32 size;

    TkyiAssert("BATTLE MUSIC 1");
    size = TkCdSize(38, 16);
    TkyiAssert("BATTLE MUSIC 2");
    TkCdRead(38, 16, TkGetBattleMusicBuffer());
    TkBattleMusicSize = size;
}

static void TkInitSoundSave(void) {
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
static void func_00125878(void) {
    s32 i;

    TkyiAssert("SND SAVE STB");
    for (i = 0; i < 98; i++) {
        func_00252688(i, 1);
        func_002517E8(1);
    }
    TkyiAssert("SND SAVE STB DONE");
}

// TkInitSoundSetWaveInfo?
static void func_001258D0(s32 readDisk) {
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

// TkInitSoundSetMusicInfo?
static void func_001259B8(s32 readDisk) {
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
static void func_00125A90(void) {
    TkyiAssert("SND INIT");
    func_002D7CF8();

    TkyiAssert("WAVE INFO");
    func_001258D0(1);

    TkyiAssert("WAVE WITH SET");
    func_002D7C98(NULL);

    TkyiAssert("SOUND SAVE");
    TkInitSoundSave();

    TkyiAssert("SOUND SAVE 2");
    func_00125878();

    TkyiAssert("MUSIC INFO");
    func_001259B8(1);

    TkyiAssert("SHOUT");
    TkInitReadSoundShoutFile();

    TkyiAssert("BATTLE");
    TkInitReadSoundBattleMusicFile();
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

static void func_00125BA8(void) { func_001258D0(0); }

static void func_00125BB0(void) { func_00125BA8(); }

void TkInitSaveWork(void) {
    EventSave* eventSave;
    s32 i;

    eventSave = func_00124828();
    eventSave->nowJumpId = 0;
    eventSave->nowJumpIndex = 0;
    eventSave->nowJumpMapNo = 0xFFFF;
    eventSave->lastJumpMapNo = 0xFFFF;

    eventSave->unk10 &= 0x07FFFFFF;
    eventSave->unk10 |= 0x02000000;
    eventSave->unk10 &= ~0x04000000;

    eventSave->lastJumpId = 0;
    eventSave->lastJumpIndex = 0;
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

    if (func_00138220()) {
        func_001BD278(1);
    }
}

u16 TkMenuGetRatio(s32 progress) { return TkMenuRatioList[progress / MENU_RATIO_STEPS]; }

u16 TkMenuGetRatio2(s32 progress) { return TkMenuRatioList[(0x1000 - progress) / MENU_RATIO_STEPS]; }

// TkInitMenuRatio?
static void func_00125DC8(void) {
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
    // bug: one step too far, zeroes the halfword before TkMenuRatioList (in TkEventMapInfo), not [0]
    *--p = 0;
}

// TkLoadCommonVibrate?
static void func_00125E20(void) { TkCdRead(24, 8, TkCommonVibrate); }

// TkLoadVibrate?
static void func_00125E38(void) { func_00125E20(); }

static inline void TkInitFFXConfig(void) {
    FFXConfig* config = TkGetFFXCofingAdrs();
    s32 i;

    config->bootType = ffx_hddmode;
    config->movieRead = 1;
    config->threadMode = 1;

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

    func_002D5CC0(config->musicMute);
    ffx_hddmode = config->bootType;
}

static inline void TkSetCdSpin(CdRead* archive) {
    FFXConfig* config = TkGetFFXCofingAdrs();

    archive->read_spin_set(config->cdRead);
    archive->movie_spin_set(config->movieRead);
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
