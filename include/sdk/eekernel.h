#ifndef EEKERNEL_H
#define EEKERNEL_H

/* EE kernel macros from the SDK's eekernel.h. Only what FFX is shown to use. */
#define ExitHandler() asm volatile("sync.l; ei")

#endif
