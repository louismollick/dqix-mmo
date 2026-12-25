#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Resource/GameResources.h"
#include "Combat/CombatantRecovery.h"
#include "Graphics/TextureArena.h"

struct TextureVRAMArea_0203d028 { unsigned char unknown_0_[0x70]; };
struct Struct_ov017_0218f064_6;
struct Struct_ov017_021bdc34 {
    unsigned char unknown_0_[4];
    SafeAllocator modelAllocator_4_;
    unsigned char unknown_18_[0xcc - 0x18];
    TextureVRAMArea_0203d028 modelTextureArena_cc_;
    unsigned char unknown_13c_[0x1ac - 0x13c];
    TextureVRAMArea_0203d028 menuWingsTextureArena_1ac_;
    unsigned char unknown_21c_[0x52c - 0x21c];
    SafeAllocator animationAllocator_52c_;
};
struct Struct_ov017_021bdc34_2 {
#if defined(jpn)
    unsigned char unknown_0_[0x4114];
#else
    unsigned char unknown1_0_[0x4334];
#endif
    Object3D* pWingsObject_4334_;
    Object3D* pHaloObject_4338_;
    Object3D* pMenuWingsObject_433c_;
    Object3D* pMenuHaloObject_4340_;
};
struct Struct_ov017_021bdc34_3 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    unsigned char unknown_2_[6];
    short loadTaskIds_8_[4];
    unsigned char step_10_;
    unsigned char appearanceMode_11_;
};
extern "C" Struct_ov017_021bdc34* func_ov017_021a11b4(Struct_ov017_0218f064_6*);
extern "C" void func_ov017_021bdb78(int);
extern "C" void TintPartyMemberPalettes_ov017_0218fcf8(int, int, int);
extern "C" void QueuePartyMemberModelLoad_ov017_0218f5a4(void*, int, int, int, int);
#if defined(jpn)
extern const char gWingsModelPath_ov017_jpn_021d85ec[], gHaloModelPath_ov017_jpn_021d8606[], gCharacterModelArchivePath_ov017_jpn_021d861e[];
extern const char gMenuWingsModelFileName_ov017_jpn_021d8639[], gMenuHaloModelFileName_ov017_jpn_021d8644[], gStandAnimationName_ov017_jpn_021d864d[], gRunAnimationName_ov017_jpn_021d8653[];
#else
extern const char gWingsModelPath_ov017_021d7e14[], gHaloModelPath_ov017_021d7e2e[], gCharacterModelArchivePath_ov017_021d7e46[];
extern const char gMenuWingsModelFileName_ov017_021d7e61[], gMenuHaloModelFileName_ov017_021d7e6c[], gStandAnimationName_ov017_021d7e75[], gRunAnimationName_ov017_021d7e7b[];
#endif

// USA: UpdateWingsAndHaloTask_ov017_021bdc34
// JPN: func_ov017_021be22c
extern "C" ARM void UpdateWingsAndHaloTask_ov017_021bdc34(Struct_ov017_021bdc34_3* task) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov017_021bdc34_2* gameResources = (Struct_ov017_021bdc34_2*)GetGameResources();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    Struct_020236dc_2* partyMemberBase = (Struct_020236dc_2*)GetPartyMemberBaseByIndex_0200ff1c(gameState, 0);
    if (partyMemberBase == 0) return;
    Struct_ov017_021bdc34* freeSlot = func_ov017_021a11b4((Struct_ov017_0218f064_6*)gameResources);
    if (freeSlot == 0) {
        task->isFinished_1_ = 1;
        return;
    }
    SafeAllocator* allocators[4] = {&freeSlot->modelAllocator_4_, &freeSlot->modelAllocator_4_, &freeSlot->animationAllocator_52c_, &freeSlot->modelAllocator_4_};
    TextureVRAMArea_0203d028* textureArenas[4] = {&freeSlot->modelTextureArena_cc_, &freeSlot->modelTextureArena_cc_, &freeSlot->menuWingsTextureArena_1ac_, &freeSlot->modelTextureArena_cc_};
    if (task->step_10_ == 0) {
        if (task->appearanceMode_11_ == 1 && gameResources->pWingsObject_4334_ != 0 && gameResources->pHaloObject_4338_ != 0) {
            if (partyMemberBase->memberFlags_18c_ & 0x40) { task->isFinished_1_ = 1; return; }
        }
        if (task->appearanceMode_11_ == 2 && gameResources->pWingsObject_4334_ != 0 && gameResources->pHaloObject_4338_ != 0) {
            if (!(partyMemberBase->memberFlags_18c_ & 0x40)) { task->isFinished_1_ = 1; return; }
        }
        if (task->appearanceMode_11_ == 0 && gameResources->pWingsObject_4334_ == 0 && gameResources->pHaloObject_4338_ == 0) {
            if (!(partyMemberBase->memberFlags_18c_ & 0x40)) { task->isFinished_1_ = 1; return; }
        }
        if (task->appearanceMode_11_ == 1 || task->appearanceMode_11_ == 2) {
            if (gameResources->pWingsObject_4334_ == 0) {
#if defined(jpn)
                task->loadTaskIds_8_[0] = backgroundLoader->QueueLoadFile(gWingsModelPath_ov017_jpn_021d85ec, 0);
                task->loadTaskIds_8_[1] = backgroundLoader->QueueLoadFile(gHaloModelPath_ov017_jpn_021d8606, 0);
                task->loadTaskIds_8_[2] = backgroundLoader->QueueLoadFileInGP2(gCharacterModelArchivePath_ov017_jpn_021d861e, gMenuWingsModelFileName_ov017_jpn_021d8639, 0);
                task->loadTaskIds_8_[3] = backgroundLoader->QueueLoadFileInGP2(gCharacterModelArchivePath_ov017_jpn_021d861e, gMenuHaloModelFileName_ov017_jpn_021d8644, 0);
#else
                task->loadTaskIds_8_[0] = backgroundLoader->QueueLoadFile(gWingsModelPath_ov017_021d7e14, 0);
                task->loadTaskIds_8_[1] = backgroundLoader->QueueLoadFile(gHaloModelPath_ov017_021d7e2e, 0);
                task->loadTaskIds_8_[2] = backgroundLoader->QueueLoadFileInGP2(gCharacterModelArchivePath_ov017_021d7e46, gMenuWingsModelFileName_ov017_021d7e61, 0);
                task->loadTaskIds_8_[3] = backgroundLoader->QueueLoadFileInGP2(gCharacterModelArchivePath_ov017_021d7e46, gMenuHaloModelFileName_ov017_021d7e6c, 0);
#endif
                for (int i = 0; i < 4; i++) {
                    allocators[i]->Reset();
                    ((TextureArena*)(textureArenas[i]))->Reset();
                }
            } else {
                for (int i = 0; i < 4; i++) task->loadTaskIds_8_[i] = -1;
            }
            if (task->appearanceMode_11_ == 1) partyMemberBase->memberFlags_18c_ |= 0x40;
            else partyMemberBase->memberFlags_18c_ &= ~0x40;
            QueuePartyMemberModelLoad_ov017_0218f5a4(gameResources, 0, 1, 0, 0);
            task->step_10_ = 1;
        } else {
            gameResources->pWingsObject_4334_ = 0;
            gameResources->pHaloObject_4338_ = 0;
            gameResources->pMenuWingsObject_433c_ = 0;
            gameResources->pMenuHaloObject_4340_ = 0;
            if (partyMemberBase != 0) partyMemberBase->memberFlags_18c_ &= ~0x40;
            QueuePartyMemberModelLoad_ov017_0218f5a4(gameResources, 0, 1, 0, 0);
            task->step_10_ = 2;
        }
    } else if (task->step_10_ == 1) {
        int isLoading = 0;
        for (int i = 0; i < 4; i++) {
            if (task->loadTaskIds_8_[i] < 0) continue;
            if (backgroundLoader->GetTaskStatus(task->loadTaskIds_8_[i]) != 0 && backgroundLoader->GetDetailedTaskStatus(task->loadTaskIds_8_[i]) == 2) {
                void* chrFileData;
                unsigned int chrFileSize;
                backgroundLoader->GetLoadedFileByID(task->loadTaskIds_8_[i], &chrFileData, &chrFileSize);
                SafeAllocator* allocator = allocators[i];
                Object3D* modelObject = (Object3D*)allocator->Allocate(0xac);
                if (chrFileData != 0 && modelObject != 0) {
                    ObjectArchiveLoadInfo loadInfo;
                    loadInfo.fileData = chrFileData;
                    loadInfo.unk_0 = 0;
                    loadInfo.unk_14 = 0;
                    loadInfo.unk_18 = 0;
                    loadInfo.packageID = 0;
                    loadInfo.unk_10 = 1;
                    loadInfo.allocator = allocator;
                    loadInfo.unk_8 = chrFileSize;
                    TextureVRAMArea_0203d028* textureArena = textureArenas[i];
                    ((TextureArena*)((char*)textureArena))->Restore();
                    modelObject->Initialize();
                    modelObject->LoadFromCCHROrCMOTArchive(&loadInfo, 0);
                    ((TextureArena*)((char*)textureArena))->Save();
                    switch (i) {
                    case 0: gameResources->pWingsObject_4334_ = modelObject; break;
                    case 1: gameResources->pHaloObject_4338_ = modelObject; break;
                    case 2: gameResources->pMenuWingsObject_433c_ = modelObject; break;
                    case 3: gameResources->pMenuHaloObject_4340_ = modelObject; break;
                    }
                }
                backgroundLoader->RemoveTask(task->loadTaskIds_8_[i]);
                task->loadTaskIds_8_[i] = -1;
            } else isLoading = 1;
        }
        if (!isLoading) task->step_10_ = 2;
    } else if (task->step_10_ == 2) {
        if (task->appearanceMode_11_ == 1) func_ov017_021bdb78(0);
        else {
            partyMemberBase->obj3D_.unknown_9c_ = 0;
            TintPartyMemberPalettes_ov017_0218fcf8((int)gameResources, 0, 0);
        }
        if (gameResources->pWingsObject_4334_ != 0) {
#if defined(jpn)
            if (task->appearanceMode_11_ == 1) gameResources->pWingsObject_4334_->MaybeSetRegularAnimation(gStandAnimationName_ov017_jpn_021d864d, 0);
            else gameResources->pWingsObject_4334_->MaybeSetRegularAnimation(gRunAnimationName_ov017_jpn_021d8653, 0);
#else
            if (task->appearanceMode_11_ == 1) gameResources->pWingsObject_4334_->MaybeSetRegularAnimation(gStandAnimationName_ov017_021d7e75, 0);
            else gameResources->pWingsObject_4334_->MaybeSetRegularAnimation(gRunAnimationName_ov017_021d7e7b, 0);
#endif
        }
        task->isFinished_1_ = 1;
    }
}
