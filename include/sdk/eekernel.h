#ifndef EEKERNEL_H
#define EEKERNEL_H

/* EE kernel declarations and macros from the SDK's eekernel.h. Only what FFX is shown to use. */
#define ExitHandler() asm volatile("sync.l; ei")

/* INTC interrupt sources (SDK 2.4.2) */
#define INTC_GS 0
#define INTC_SBUS 1
#define INTC_VBON 2 /* legacy name */
#define INTC_VBLANK_S 2
#define INTC_VBOF 3 /* legacy name */
#define INTC_VBLANK_E 3
#define INTC_VIF0 4
#define INTC_VIF1 5
#define INTC_VU0 6
#define INTC_VU1 7
#define INTC_IPU 8
#define INTC_TIM0 9
#define INTC_TIM1 10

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

extern void* _gp;

void FlushCache(int);                            /* 0x002F8320 */
int CreateThread(struct ThreadParam*);           /* 0x002F7EA0 */
int DeleteThread(int);                           /* 0x002F7EB0 */
int StartThread(int, void* arg);                 /* 0x002F7EC0 */
int TerminateThread(int);                        /* 0x002F7EF0 */
int ChangeThreadPriority(int, int);              /* 0x002F7F30 */
int GetThreadId(void);                           /* 0x002F7F90 */
int ReferThreadStatus(int, struct ThreadParam*); /* 0x002F7FA0 */
int CreateSema(struct SemaParam*);               /* 0x002F80A0 */
int DeleteSema(int);                             /* 0x002F80B0 */
int SignalSema(int);                             /* 0x002F80C0 */
int iSignalSema(int);                            /* 0x002F80D0 */
int WaitSema(int);                               /* 0x002F80E0 */
int ReferSemaStatus(int, struct SemaParam*);     /* 0x002F8110 */

int AddIntcHandler(int, int (*)(int), int); /* 0x002F7D80 */
int RemoveIntcHandler(int, int);            /* 0x002F7DA0 */
int DisableIntc(int);                       /* 0x002F8AC8 */
int EnableIntc(int);                        /* 0x002F8B30 */

#endif
