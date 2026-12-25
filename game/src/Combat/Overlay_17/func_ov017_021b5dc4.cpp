#if defined(jpn)
enum { Enum_ov017_021b5dc4_1536 = 0x620, Enum_ov017_021b5dc4_716 = 0x27c };
#else
enum { Enum_ov017_021b5dc4_1536 = 0x600, Enum_ov017_021b5dc4_716 = 0x2cc };
#endif

#include <globaldefs.h>
#include "World/ZoneLootableRecord.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Resource/GameResources.h"
#include "Graphics/SPRSprite.h"
#include "Graphics/TextureArena.h"

struct Struct_ov017_0218d618_2;
extern "C" int func_ov017_0218d618(struct Struct_ov017_0218d618_2* arg0);

extern "C" void* GetZone3D_02012fe4(void);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern AllocatorUnion gMainHeap_02114e20;

struct Struct_02012fa4;

struct TextureVRAMArea_02015ef4_5;

// USA: FinishPotOrBarrelLootGraphicLoad_ov017_021b5dc4
extern "C" ARM int FinishPotOrBarrelLootGraphicLoad_ov017_021b5dc4(char* task) {
    if (*(unsigned char*)(task + 0x54) != 0) {
        if (!func_ov017_0218d618((struct Struct_ov017_0218d618_2*)((char*)GetGameResources())))
            return 3;
    } else {
        BackgroundLoader* loader = BackgroundLoader::GetInstance();
        if (loader->GetTaskStatus(*(int*)(task + 0x28)) != 0) {
            if (loader->GetDetailedTaskStatus(*(int*)(task + 0x28)) == BackgroundLoader::TaskStatus_Complete) {
                void* fileData;
                unsigned int fileSize;
                loader->GetLoadedFileByID(*(int*)(task + 0x28), &fileData, &fileSize);
                void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x100);
                if (fileSize != 0 && bufferStart != 0) {
                    ((SafeAllocator*)(task + 0x40))->CreateTypeA(bufferStart, 0x100);
                    GameState* gameState = GameState::GetInstance();
                    char* zoneBytes = (char*)GetZone3D_02012fe4();
                    int protagonistObjectIndex = GetProtagonistObjectIndex_020100a8(gameState);
                    char* sprite = zoneBytes + Enum_ov017_021b5dc4_1536 + protagonistObjectIndex * 0x88;
                    *(int*)(task + 0x20) = (int)sprite;
                    ((SPRSprite*)((struct Struct_02012fa4*)*(int*)(task + 0x20)))->Release();
                    ((SPRSprite*)((struct Struct_02012fa4*)*(int*)(task + 0x20)))->Reset();
                    unsigned char textureArena[0x70];
                    short* textureArenas = (short*)(((char*)GetGameResources()) + Enum_ov017_021b5dc4_716);
                    ((TextureArena*)((struct TextureVRAMArea_02015ef4_5*)((char*)textureArenas + 0x230)))->CreateDescendant((TextureArena*)((struct TextureVRAMArea_02015ef4_5*)textureArena));
                    ((TextureArena*)((char*)textureArena))->Restore();
                    ((SPRSprite*)((void*)*(int*)(task + 0x20)))->LoadFromSPR((const void*)((int)fileData), (int)fileSize, (SafeAllocator*)((int)(task + 0x40)));
                    ((TextureArena*)((char*)textureArena))->Save();
                }
            }
            loader->RemoveTask(*(int*)(task + 0x28));
            *(int*)(task + 0x28) = -1;
        }
    }
    return (*(int*)(task + 0x28) < 0) ? 4 : 3;
}
