#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "World/LootableContainer.h"
#include "std_library_functions.h"
#include "Resource/GameResources.h"
#include "Graphics/SPRSprite.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct ItemData_02015ef4_4 {
    int unknown_0_, unknown_4_, unknown_8_, unknown_c_;
    unsigned int unknown_10_0_ : 10;
    unsigned int femaleGraphicNumber_11_2_ : 10;
    unsigned int unknown_12_4_ : 8;
    unsigned int unknown_13_4_ : 4;
    short unknown_14_, unknown_16_, itemId_18_, unknown_1a_, unknown_1c_;
};

struct Zone3D_02019508_3;
struct ItemTable_0201099c_10;
struct Struct_02012fa4;

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void func_0201ba1c(struct Zone3D_02019508_3* arg0, int arg1, int arg2);
extern "C" void func_ov017_021cfe40(unsigned short arg0, unsigned short arg1, unsigned short arg2);
extern "C" unsigned char* func_0205ec34(void);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" ItemData_02015ef4_4* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_ov017_0218d510(int arg0, void* arg1);
extern "C" unsigned short GetItemGraphicNumber_020de234(struct ItemData_02015ef4_4* item, int gender);

struct Struct_ov017_021d6ca4 {
    char path_0_[0x20];
};

extern AllocatorUnion gMainHeap_02114e20;
extern const Struct_ov017_021d6ca4 gGoldSpritePath_ov017_021d6ca4;
extern const char gItemSpritePathFormat_ov017_021d7ee8[];

struct Struct_ov017_021bf7ac {
    char unknown_0_[0x2c];
    unsigned short bmdjId_2c_;
    unsigned short entryId_2e_;
    unsigned short containerId_30_;
};

struct Struct_ov017_021bf7ac_2 {
    char unknown_0_[8];
    short waitTime_8_;
    char unknown_a_[2];
    struct Struct_ov017_021bf7ac* pFeature_c_;
    struct Struct_02012fa4* pSprite_10_;
    short loadTaskId_14_;
    char unknown_16_[0x48 - 0x16];
    unsigned char isMiniMedal_48_;
    char unknown_49_[3];
    SafeAllocator effectAllocator_4c_;
};

// USA: OpenLootContainer_ov017_021bf7ac
extern "C" ARM int OpenLootContainer_ov017_021bf7ac(struct Struct_ov017_021bf7ac_2* task) {
#if defined(jpn)
 enum {Enum_ov017_021bf7ac_852=0x394, Enum_ov017_021bf7ac_1536=0x620};
#else
 enum {Enum_ov017_021bf7ac_852=0x354, Enum_ov017_021bf7ac_1536=0x600};
#endif
    GameState* gameState = GameState::GetInstance();
    gameState->GetUnknownGameObject();
    unsigned short* zone = (unsigned short*)GetZone3D_02012fe4();
    struct Struct_ov017_021bf7ac* feature = task->pFeature_c_;
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    unsigned short bmdjId = feature->bmdjId_2c_;
    unsigned short entryId = feature->entryId_2e_;
    func_0201ba1c((struct Zone3D_02019508_3*)zone, bmdjId, entryId);
    func_ov017_021cfe40(*zone, bmdjId, entryId);

    LootableContainerManager* containerManager = LootableContainerManager::GetMainInstance();
    unsigned char* flagManager = func_0205ec34();
    if (containerManager == 0 || flagManager == 0) {
        return 3;
    }

    unsigned short listPosition = 0;
    LootableContainerManager::Container* container = containerManager->GetContainerByID(feature->containerId_30_, &listPosition);
    if (container != 0 && !func_0206dfb0((int)flagManager, flagManager + 0x8c, container->uniqueID + 0x79e)) {
        char* zoneBytes = (char*)GetZone3D_02012fe4();
        char* itemTableBase = zoneBytes + Enum_ov017_021bf7ac_852;
        task->pSprite_10_ = (struct Struct_02012fa4*)(zoneBytes + Enum_ov017_021bf7ac_1536 + GetProtagonistObjectIndex_020100a8(gameState) * 0x88);
        ((SPRSprite*)(task->pSprite_10_))->Release();
        if (container->lootType == 1) {
            Struct_ov017_021d6ca4 goldSpritePath = gGoldSpritePath_ov017_021d6ca4;
            task->loadTaskId_14_ = backgroundLoader->QueueLoadFile(goldSpritePath.path_0_, 0);
        } else {
            ItemData_02015ef4_4* item = FindItemData_020dedd0((struct ItemTable_0201099c_10*)(itemTableBase + 0x2400), (short)container->itemIDOrRank);
            if (item != 0) {
                if (item->itemId_18_ == 0x5617) {
                    task->isMiniMedal_48_ = 1;
                    task->effectAllocator_4c_.ResetAllocatorPointer();
                    task->effectAllocator_4c_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x4000), 0x4000);
                    task->effectAllocator_4c_.Reset();
                    func_ov017_0218d510((int)GetGameResources(), &task->effectAllocator_4c_);
                } else {
                    char itemSpritePath[0x80];
                    sprintf(itemSpritePath, gItemSpritePathFormat_ov017_021d7ee8, (signed char)item->unknown_12_4_, GetItemGraphicNumber_020de234(item, 0));
                    task->loadTaskId_14_ = backgroundLoader->QueueLoadFile(itemSpritePath, 0);
                }
            }
        }
    }
    task->waitTime_8_ = 0x12c;
    return 3;
}
