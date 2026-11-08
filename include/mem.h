#ifndef MEM_H
#define MEM_H

#include "common.h"

/* Allocator: (size, 10 at every call so far, file name, line). */
void* func_0011D370(s32, s32, const char*, s32);

// Allocation size with 63 spare bytes, so the returned pointer can be rounded up with ALIGN_64
#define ALLOC_ALIGN_SIZE_64(n) ((n) + 64 - 1)
#define ALLOC_ALIGN_TYPE_64(t) ALLOC_ALIGN_SIZE_64(sizeof(t))

void* func_0011D420(s32, s32, const char*, s32); // Mem_AllocDebug

// AllocFree
void func_0011D590(void*, s32);

#endif
