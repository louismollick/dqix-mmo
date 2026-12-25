#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Resource/TextQueue.h"
#include <std_library_functions.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "World/ZoneLootableRecord.h"
#include "Resource/GameResources.h"
#include "Graphics/SPRSprite.h"
#include "Graphics/TextureArena.h"

#if defined(jpn)
#define func_0202ec84 func_0202e7f4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct Struct_02010604;
struct Struct_02018300_3;
struct Struct_02033b68;
struct SoundEffectManager_02108760;
struct Struct_02015ef4;
struct SPRSprite_0203a46c;
struct SPRSprite_02015ef4_2;
struct ItemTable_0201099c_10 { unsigned int unknown_0_[4]; };
struct ItemData_02015ef4_4 {
    int unknown_0_[4]; unsigned int unknown_10_0_:10, femaleGraphicNumber_11_2_:10, unknown_12_4_:8, unknown_13_4_:4;
};
struct TextureVRAMArea_02015ef4_5 { unsigned int unknown_0_[28]; };
struct Struct_ov017_021ae85c_4 { char unknown_0_[0x230]; TextureVRAMArea_02015ef4_5 textureArena_230_; };
struct Struct_ov017_021ae85c_5 {
#if defined(jpn)
    char unknown_0_[0x620];
#else
    char unknown1_0_[0x600];
#endif
    Struct_02012fa4 sprites_600_[6];
#if defined(jpn)
    char unknown_950_[0x2794 - 0x950];
#else
    char unknown_930_[0x2754 - 0x930];
#endif
    ItemTable_0201099c_10 itemTable_2754_;
};
struct Struct_ov017_021ae85c {
#if defined(jpn)
    char unknown_0_[0x228];
#else
    char unknown1_0_[0x2d8];
#endif
    int pSpriteSet_2d8_; char unknown_2dc_[0xa]; unsigned char isAnimationUpdateEnabled_2e6_;
};
struct Struct_ov017_021ae85c_2 {
    unsigned char unknown_0_, isFinished_1_; char unknown_2_[6]; unsigned char step_8_, hostReply_9_;
    unsigned short stepTimer_a_; short itemId_c_; char unknown_e_[2]; int loadTaskId_10_;
    Vector3fix position_14_; int riseAngle_20_, fadeTimer_24_; Struct_02012fa4* pSprite_28_; SafeAllocator spriteAllocator_2c_;
};
struct Struct_ov017_021ae85c_3 {
    SafeAllocator unknown_0_; char itemTable_14_[0x18]; ItemTable_0201099c_10* pItemTable_2c_;
    int unknown_30_, unknown_34_;
};
extern "C" Struct_ov017_021ae85c_5* GetZone3D_02012fe4();
extern "C" void* func_0202ae18();
extern "C" int IsLocalWirelessGuest_0202c540(void*);
extern "C" void FreeFieldItemSpotPickupAllocator_ov017_021aeea8(Struct_ov017_021ae85c_2*);
extern "C" void SetMotion_02033b88(Struct_02010604*, int);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" void SetMotionIfDifferent_02033b68(Struct_02033b68*, int);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" ItemData_02015ef4_4* FindItemData_020dedd0(ItemTable_0201099c_10*, int);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" unsigned short GetItemGraphicNumber_020de234(ItemData_02015ef4_4*, int);
extern "C" void EnablePlayerControl_020397c0(void*);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" Struct_ov017_021ae85c* GetMessageWindow_020421a0();
extern "C" void __clear(void*, int);
extern "C" void* InitItemTable_020de824(void*);
extern "C" void ResetItemContext_0207cbe8(char*);
extern "C" int CollectLoot_0207d538(void*, int, int, char*, int);
extern "C" void* GetTimedMessageQueue_020d7a50();
extern "C" void* func_020100bc(GameState*);
extern "C" void func_0202ec84(void*, Struct_02015ef4*, int*, int*);
extern "C" void SetSPRSpritePosition_0203a46c(SPRSprite_0203a46c*, int, int, int);
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
#if defined(jpn)
#define data_ov017_021d79a8 data_ov017_021d80dc
#endif
extern const char data_ov017_021d79a8[];
extern AllocatorUnion gMainHeap_02114e20;
static inline Struct_ov017_021ae85c_4* inline_ov017_021ae85c(GameResources* arg0) {
    return (Struct_ov017_021ae85c_4*)arg0->unknown_2cc_;
}

// USA: UpdateFieldItemSpotPickupTask_ov017_021ae85c
extern "C" ARM void UpdateFieldItemSpotPickupTask_ov017_021ae85c(Struct_ov017_021ae85c_2* task) {
    GameState* gameState = GameState::GetInstance();
    GetZone3D_02012fe4();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    void* wireless = func_0202ae18();
    GameResources* gameResources = GetGameResources();
    if (IsLocalWirelessGuest_0202c540(wireless)) {
        if (gameResources->unknown_42e2_) {
            FreeFieldItemSpotPickupAllocator_ov017_021aeea8(task); task->isFinished_1_ = 1; return;
        }
        if (task->hostReply_9_ != 1) {
            if (task->hostReply_9_ == 0) return;
            if (task->hostReply_9_ == 2) { task->isFinished_1_ = 1; return; }
        }
    }
    if (task->step_8_ == 0) {
        GameObject* currentLeader = gameState->GetUnknownGameObject();
        if (!currentLeader) { FreeFieldItemSpotPickupAllocator_ov017_021aeea8(task); task->isFinished_1_ = 1; return; }
        SetMotion_02033b88((Struct_02010604*)currentLeader, 0);
        DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
        task->stepTimer_a_ = 5; task->step_8_ = 1;
    } else if (task->step_8_ == 1) {
        task->stepTimer_a_--;
        if (task->stepTimer_a_) return;
        GameObject* currentLeader = gameState->GetUnknownGameObject();
        if (currentLeader) SetMotionIfDifferent_02033b68((Struct_02033b68*)currentLeader, 8);
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x5b, 0);
        task->step_8_ = 2; task->stepTimer_a_ = 30;
    } else if (task->step_8_ == 2) {
        task->stepTimer_a_--;
        if (task->stepTimer_a_) return;
        Struct_ov017_021ae85c_5* zone = GetZone3D_02012fe4();
        ItemData_02015ef4_4* item = FindItemData_020dedd0(&zone->itemTable_2754_, task->itemId_c_);
        if (item) {
            task->pSprite_28_ = &zone->sprites_600_[GetProtagonistObjectIndex_020100a8(gameState)];
            ((SPRSprite*)(task->pSprite_28_))->Release();
            char path[0x80];
            sprintf(path, data_ov017_021d79a8, (signed char)item->unknown_12_4_, GetItemGraphicNumber_020de234(item, 0));
            task->loadTaskId_10_ = loader->QueueLoadFile(path, 0);
        } else {
            FreeFieldItemSpotPickupAllocator_ov017_021aeea8(task); task->isFinished_1_ = 1;
            EnablePlayerControl_020397c0(gameState->GetUnknownGameObject()); return;
        }
        task->step_8_ = 3;
    } else if (task->step_8_ == 3) {
        if (!loader->GetTaskStatus(task->loadTaskId_10_)) return;
        void* fileData = 0; unsigned int fileSize = 0;
        loader->GetLoadedFileByID(task->loadTaskId_10_, &fileData, &fileSize);
        if (fileData) {
            void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x100);
            if (bufferStart) {
                task->spriteAllocator_2c_.ResetAllocatorPointer();
                task->spriteAllocator_2c_.CreateTypeA(bufferStart, 0x100); task->spriteAllocator_2c_.Reset();
                ((SPRSprite*)(task->pSprite_28_))->Release(); ((SPRSprite*)(task->pSprite_28_))->Reset();
                TextureVRAMArea_02015ef4_5 textureArena;
                ((TextureArena*)(&inline_ov017_021ae85c(gameResources)->textureArena_230_))->CreateDescendant((TextureArena*)(&textureArena));
                ((TextureArena*)((char*)&textureArena))->Restore();
                ((SPRSprite*)(task->pSprite_28_))->LoadFromSPR((const void*)((int)fileData), fileSize, (SafeAllocator*)((int)&task->spriteAllocator_2c_));
                ((TextureArena*)((char*)&textureArena))->Save();
            } else {
                FreeFieldItemSpotPickupAllocator_ov017_021aeea8(task); task->isFinished_1_ = 1;
                EnablePlayerControl_020397c0(gameState->GetUnknownGameObject());
                loader->RemoveTask(task->loadTaskId_10_); return;
            }
        }
        loader->RemoveTask(task->loadTaskId_10_);
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSetForSize_02094b3c(fontLoader, 10);
        RequestSingleFontLoad_02094b30(fontLoader, 0x1f9, 0);
        task->step_8_ = 4;
    } else if (task->step_8_ == 4) {
        if (!UpdateFontLoad_02094b4c(GetFontLoader_02094a00())) return;
        GetMessageWindow_020421a0();
        char message[0x80] = {};
        Struct_ov017_021ae85c_5* zone = GetZone3D_02012fe4();
        Struct_ov017_021ae85c_3 itemContext;
        InitItemTable_020de824(itemContext.itemTable_14_);
        ResetItemContext_0207cbe8((char*)&itemContext); ResetItemContext_0207cbe8((char*)&itemContext);
        itemContext.pItemTable_2c_ = &zone->itemTable_2754_;
        if (CollectLoot_0207d538(&itemContext, 2, (unsigned short)task->itemId_c_, message, 1))
#if defined(jpn)
            func_020d7e10(GetTimedMessageQueue_020d7a50(), message, 0, 0, 1);
#else
            func_020d7e10(GetTimedMessageQueue_020d7a50(), message, 0, 0, 1, 1);
#endif
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 14, 0);
        task->step_8_ = 5; task->stepTimer_a_ = 20; task->fadeTimer_24_ = 61;
    } else if (task->step_8_ == 5) {
        task->stepTimer_a_--;
        int tickCount = gameState->GetTickCount();
        void* camera = func_020100bc(gameState);
        Vector3fix position = task->position_14_;
        if (task->riseAngle_20_ < 0x191e) task->riseAngle_20_ += tickCount * 0x199;
        position.y += fix32sin(task->riseAngle_20_);
        int screenX, screenY;
        if (camera) {
            func_0202ec84(camera, (Struct_02015ef4*)&position, &screenX, &screenY);
        }
        SetSPRSpritePosition_0203a46c((SPRSprite_0203a46c*)task->pSprite_28_, (screenX - 12) << 12, (screenY - 40) << 12, 0);
        ((SPRSprite*)((SPRSprite_02015ef4_2*)task->pSprite_28_))->DrawAnimatedNoRotation(1);
        if (!task->stepTimer_a_) { task->step_8_ = 6; task->stepTimer_a_ = 7; }
    } else if (task->step_8_ == 6) {
        task->stepTimer_a_--;
        int tickCount = gameState->GetTickCount();
        void* camera = func_020100bc(gameState);
        Vector3fix position = task->position_14_;
        position.y += fix32sin(task->riseAngle_20_);
        if (task->fadeTimer_24_) {
            int screenX, screenY;
            if (camera) {
                func_0202ec84(camera, (Struct_02015ef4*)&position, &screenX, &screenY);
            }
            SetSPRSpritePosition_0203a46c((SPRSprite_0203a46c*)task->pSprite_28_, (screenX - 12) << 12, (screenY - 40) << 12, 0);
            ((SPRSprite*)((SPRSprite_02015ef4_2*)task->pSprite_28_))->DrawAnimatedNoRotation(1);
            task->fadeTimer_24_ -= tickCount;
            task->pSprite_28_->alpha_82_ = task->fadeTimer_24_ > 31 ? 31 : task->fadeTimer_24_;
            if (task->fadeTimer_24_ < 0) task->fadeTimer_24_ = 0;
        }
        if (!task->stepTimer_a_) { GetMessageWindow_020421a0(); task->step_8_ = 7; }
        else if (task->stepTimer_a_ == 5) {
            GameObject* currentLeader = gameState->GetUnknownGameObject();
            EnablePlayerControl_020397c0(currentLeader); SetMotionIfDifferent_02033b68((Struct_02033b68*)currentLeader, 0);
        }
    } else if (task->step_8_ == 7) {
        Struct_ov017_021ae85c* messageWindow = GetMessageWindow_020421a0();
        messageWindow->pSpriteSet_2d8_ = 0; messageWindow->isAnimationUpdateEnabled_2e6_ = 1;
        CancelFontLoad_02094ab0(GetFontLoader_02094a00());
        FreeFieldItemSpotPickupAllocator_ov017_021aeea8(task); task->isFinished_1_ = 1;
    }
}
