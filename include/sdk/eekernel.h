#ifndef EEKERNEL_H
#define EEKERNEL_H

/* EE kernel declarations and macros from the SDK's eekernel.h. Only what FFX is shown to use. */
#define ExitHandler() asm volatile("sync.l; ei")

struct ThreadParam {
    int status;
    void* entry;
    void* stack;
    int stackSize;
    void* gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
};

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

void FlushCache(int);                        /* 0x002F8320 */
int CreateThread(struct ThreadParam*);       /* 0x002F7EA0 */
int StartThread(int, void* arg);             /* 0x002F7EC0 */
int CreateSema(struct SemaParam*);           /* 0x002F80A0 */
int SignalSema(int);                         /* 0x002F80C0 */
int iSignalSema(int);                        /* 0x002F80D0 */
int WaitSema(int);                           /* 0x002F80E0 */
int ReferSemaStatus(int, struct SemaParam*); /* 0x002F8110 */

#endif
