#include <globaldefs.h>
#include "Resource/TextQueue.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "World/LootableContainer.h"
#include "Resource/GameResources.h"
#include "Graphics/SPRSprite.h"
#include "Graphics/TextureArena.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif



struct TextureVRAMArea_02015ef4_5 { unsigned int unknown_0_[28]; };
struct MessageWindow_020465c0;
struct Struct_ov017_0218d618_2;
struct SoundEffectManager_02108760;
struct ItemTable_0201099c_10;
struct Struct_ov017_021bf9a0 { char unknown_0_[0x30]; unsigned short containerId_30_; };
struct Struct_ov017_021bf9a0_2 {
    char unknown_0_[8]; unsigned short waitTime_8_; short unknown_a_;
    Struct_ov017_021bf9a0* pFeature_c_; Struct_02012fa4* pSprite_10_; short loadTaskId_14_;
    char unknown_16_[0x28 - 0x16]; Vector3fix position_28_; SafeAllocator spriteAllocator_34_;
    unsigned char isMiniMedal_48_;
};
#if defined(jpn)
struct Struct_ov017_021bf9a0_3 { char unknown_0_[0x2794]; char itemTable_2754_[4]; };
#else
struct Struct_ov017_021bf9a0_3 { char unknown_0_[0x2754]; char itemTable_2754_[4]; };
#endif
struct Struct_ov017_021a7e14_4 {
    SafeAllocator unknown_0_; char itemTable_14_[0x18]; ItemTable_0201099c_10* pItemTable_2c_;
    int unknown_30_; int unknown_34_;
};
extern "C" MessageWindow_020465c0* GetMessageWindow_020421a0();
extern "C" Struct_ov017_021bf9a0_3* GetZone3D_02012fe4();
extern "C" unsigned char* func_0205ec34();
extern "C" int func_ov017_0218d618(Struct_ov017_0218d618_2*);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);
extern "C" void func_ov017_021cdb00(int, int, int, int);
extern "C" void __clear(void*, int);
extern "C" void* InitItemTable_020de824(void*);
extern "C" void ResetItemContext_0207cbe8(char*);
extern "C" int CollectLoot_0207d538(void*, int, int, char*, int);
extern "C" void* GetTimedMessageQueue_020d7a50();
extern "C" void func_ov017_0218d644(GameResources*, Vector3fix*, int);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern AllocatorUnion gMainHeap_02114e20;
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;

static inline char& inline_ov017_021bf9a0(GameResources* arg0, int arg1) {
    return arg0->unknown_2cc_[arg1];
}

// USA: CollectContainerLoot_ov017_021bf9a0
extern "C" ARM int CollectContainerLoot_ov017_021bf9a0(Struct_ov017_021bf9a0_2* task) {
    unsigned int deltaTime = GameState::GetInstance()->GetEffectiveDeltaTime();
    if (deltaTime < task->waitTime_8_) { task->waitTime_8_ -= deltaTime; return 3; }
    task->waitTime_8_ = 0;
    GetMessageWindow_020421a0();
    Struct_ov017_021bf9a0* feature = task->pFeature_c_;
    GetZone3D_02012fe4();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    LootableContainerManager* containerManager = LootableContainerManager::GetMainInstance();
    unsigned char* flagManager = func_0205ec34();
    if (!containerManager || !flagManager) return 3;
    if (task->isMiniMedal_48_) {
        if (!func_ov017_0218d618((Struct_ov017_0218d618_2*)GetGameResources())) return 5;
    } else if (task->loadTaskId_14_ >= 0) {
        if (backgroundLoader->GetTaskStatus(task->loadTaskId_14_)) {
            void* fileData = 0;
            unsigned int fileSize = 0;
            backgroundLoader->GetLoadedFileByID(task->loadTaskId_14_, &fileData, &fileSize);
            void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 256);
            if (fileData && bufferStart) {
                task->spriteAllocator_34_.CreateTypeA(bufferStart, 256);
                ((SPRSprite*)(task->pSprite_10_))->Release();
                ((SPRSprite*)(task->pSprite_10_))->Reset();
                TextureVRAMArea_02015ef4_5 textureArena;
                ((TextureArena*)((TextureVRAMArea_02015ef4_5*)&inline_ov017_021bf9a0(GetGameResources(), 0x230)))->CreateDescendant((TextureArena*)(&textureArena));
                ((TextureArena*)((char*)&textureArena))->Restore();
                ((SPRSprite*)(task->pSprite_10_))->LoadFromSPR((const void*)((int)fileData), fileSize, (SafeAllocator*)((int)&task->spriteAllocator_34_));
                ((TextureArena*)((char*)&textureArena))->Save();
            }
            backgroundLoader->RemoveTask(task->loadTaskId_14_);
            task->loadTaskId_14_ = -1;
        } else return 3;
    }
    task->waitTime_8_ = 300;
    unsigned short listPosition = 0;
    LootableContainerManager::Container* container = containerManager->GetContainerByID(feature->containerId_30_, &listPosition);
    if (container) {
        int containerId = container->uniqueID;
        int flagIndex = containerId + 0x79e;
        if (!func_0206dfb0((int)flagManager, flagManager + 0x8c, flagIndex)) {
            SetFlag_0206df6c(flagManager, flagManager + 0x8c, flagIndex, 1);
            func_ov017_021cdb00(8, containerId, 1, -1);
            char message[128] = {};
            Struct_ov017_021bf9a0_3* zone = GetZone3D_02012fe4();
            Struct_ov017_021a7e14_4 itemContext;
            InitItemTable_020de824(itemContext.itemTable_14_);
            ResetItemContext_0207cbe8((char*)&itemContext);
            ResetItemContext_0207cbe8((char*)&itemContext);
            itemContext.pItemTable_2c_ = (ItemTable_0201099c_10*)zone->itemTable_2754_;
            if (CollectLoot_0207d538(&itemContext, container->lootType, container->itemIDOrRank, message, 1)) {
#if defined(jpn)
                func_020d7e10(GetTimedMessageQueue_020d7a50(), message, 0, 0, 1);
#else
                func_020d7e10(GetTimedMessageQueue_020d7a50(), message, 0, 0, 1, 0);
#endif
                GameResources* gameResources = GetGameResources();
                if (task->isMiniMedal_48_) func_ov017_0218d644(gameResources, &task->position_28_, 0);
                else PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 14, 0);
                return 4;
            }
        }
    }
    return 5;
}
