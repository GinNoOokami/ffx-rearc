#ifndef EEKERNEL_H
#define EEKERNEL_H

/* EE kernel declarations and macros from the SDK's eekernel.h. Only what FFX is shown to use. */
#define ExitHandler() asm volatile("sync.l; ei")

void FlushCache(int); /* 0x002F8320 */
int iSignalSema(int); /* 0x002F80D0 */
int WaitSema(int);    /* 0x002F80E0 */

#endif
