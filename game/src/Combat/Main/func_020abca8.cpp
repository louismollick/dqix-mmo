#include <globaldefs.h>
#if defined(jpn)
enum { Enum_020abca8_23752 = 0x5a68 };
#else
enum { Enum_020abca8_23752 = 0x5cc8 };
#endif

#include "NitroSDK/Memory/AllocatorUnion.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_02012da4(AllocatorUnion* allocator, void* block);
extern AllocatorUnion gMainHeap_02114e20;

extern "C" int ReadSaveMemory_02075910(int offset, void* destination, unsigned int length, int isAsync);
extern "C" int WriteSaveMemory_02075acc(int offset, void* source, unsigned int length, int isAsync);

// USA: func_020abca8
extern "C" ARM int func_020abca8() {
    GameState* var0 = GameState::GetInstance();
    int var1 = 0;
    *(unsigned char*)((char*)var0 + Enum_020abca8_23752) = var1;

    void* var2 = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x6fe4);
    if (var2 != NULL) {
        var1 = ReadSaveMemory_02075910(0x10, var2, 0x6fe4, var1);
        if (var1 != 0) {
            WriteSaveMemory_02075acc(0x8010, var2, 0x6fe4, 0);
        }
        func_02012da4(&gMainHeap_02114e20, var2);
    }
    return var1;
}
