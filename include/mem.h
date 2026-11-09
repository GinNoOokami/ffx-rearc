#ifndef MEM_H
#define MEM_H

#include "common.h"

// Allocation size with 63 spare bytes, so the returned pointer can be rounded up with ALIGN_64
#define ALLOC_ALIGN_SIZE_64(n) ((n) + 64 - 1)
#define ALLOC_ALIGN_TYPE_64(t) ALLOC_ALIGN_SIZE_64(sizeof(t))

// main/mem

void Mem_SetDebugName(void* ptr, const char* file, s32 line);
void Mem_SetBlockRA(void* ptr);
void Mem_SetUnk54(s8);
void Mem_SetUnk55(s8);
void Mem_Init(void);
ptrdiff_t Mem_GetSize(void* ptr);
void Mem_SetDebugFailedAlloc(s32 flag);
void Mem_MergeFreeBlocksMain(void);
void Mem_SaveRA(void* ra);
void Mem_CheckHeap(s32 heapIdx, const char* file, s32 line);
void Mem_SetAlignment(s32);
void* Mem_AllocBlock(s32 fromEnd, s32 heapIdx, s32 owner, s32 size, const char* name);
void* Mem_ReallocBlock(s32 heapIdx, s32 owner, void* ptr, u32 size);
void Mem_FreeBlock(void* ptr, s32 owner);
void Mem_Dump(s32 heapIdx);
void* Mem_FindFreeBlockAbove(void* ptr);
void* Mem_SlideUp(void* ptr);
void* Mem_MoveIntoFreeBlock(void* freePtr, void* ptr);
void Mem_SetCompactCursor(void* ptr);
s32 Mem_CompactBlock(void** handle, u32* movedBytes);
void Mem_SetSubType(void* ptr, s32 subType);
void Mem_SetOwner(void* ptr, s32 owner);
u32 Mem_GetLargestFree(s32 mode);

// main/mem2

/* Allocator: (size, 10 at every call so far, file name, line). */
void* Mem_Alloc(s32, s32, const char*, s32);
void* Mem_AllocDebug(s32, s32, const char*, s32);
void* Mem_AllocFromEnd(s32 size, s32 owner, const char* file, s32 line);
void Mem_Free(void*, s32);
void* Mem_AllocDefault(s32 size);
void Mem_FreeDefault(void* ptr);
void* Mem_ReallocDefault(void* ptr, u32 size);
char* Mem_StrDupDebug(const char* str);
void* Mem_Malloc(s32 size);
char* Mem_StrDup(const char* str);
void* Mem_ReallocOwnerD(void* ptr, s32 size);

#endif
