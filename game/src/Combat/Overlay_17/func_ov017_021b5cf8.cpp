#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "std_library_functions.h"
#include "Resource/GameResources.h"

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void func_ov017_0218d510(int arg0, void* arg1);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern AllocatorUnion gMainHeap_02114e20;
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
struct Struct_020159c0_2;
extern "C" void func_020159c0(struct Struct_020159c0_2* arg0, int arg1);
extern char gItemSpritePathFormat_ov017_021d7bf8[];

// USA: StartPotOrBarrelLootGraphicLoad_ov017_021b5cf8
extern "C" ARM int StartPotOrBarrelLootGraphicLoad_ov017_021b5cf8(char* task) {
    if (*(unsigned short*)(task + 0x12) == 0x5617) {
        task[0x54] = 1;
        ((SafeAllocator*)(task + 0x58))->ResetAllocatorPointer();
        ((SafeAllocator*)(task + 0x58))->CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x4000), 0x4000);
        ((SafeAllocator*)(task + 0x58))->Reset();
        func_ov017_0218d510(((int)GetGameResources()), task + 0x58);
    } else {
        GameState* gameState = GameState::GetInstance();
        void* zone = GetZone3D_02012fe4();
        func_020159c0((struct Struct_020159c0_2*)zone, (signed char)GetProtagonistObjectIndex_020100a8(gameState));
        char itemSpritePath[0x80];
        sprintf(itemSpritePath, gItemSpritePathFormat_ov017_021d7bf8, *(signed char*)(task + 0x17), *(signed short*)(task + 0x14));
        *(int*)(task + 0x28) = ((BackgroundLoader*)((int)BackgroundLoader::GetInstance()))->QueueLoadFile((const char*)((int)itemSpritePath), (SafeAllocator*)(0));
    }
    return 3;
}
