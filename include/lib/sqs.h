#ifndef SQS_H
#define SQS_H

#include "common.h"

// EE side of the sound driver (Switch Sqs* names; "SQuare Sound"?), 0x251098-0x253F44: requests
// and data to the IOP over SIF RPC. The game calls it through TK's Snd* layer.
s32 func_002517E8(s32);                            // SqsReportStandbyStatus?
void func_00251E08(void* data, s32 size, s32 lsn); // SqsInitWaveInfo?
void func_00251E80(void* data, s32 size, s32 lsn); // SqsInitMusicInfo?
void func_00251EF8(char* path);                    // SqsInitWaveInfoHdd?
void func_00251F28(char* path);                    // SqsInitMusicInfoHdd?
void func_002524B8(void* data);                    // SqsSeBlockDataSend?
void func_00252688(s32, s32);                      // SqsSeBlockWaveStandby?

#endif
