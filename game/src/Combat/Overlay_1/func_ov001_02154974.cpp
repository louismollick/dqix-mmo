#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

struct Struct_ov001_02154974 {
    unsigned char actorType_0_0_ : 4;
    unsigned char actorIndex_1_;
    short index_2_;
    char unknown_4_[4];
    int npcId_8_;
    char unknown_c_[0x11 - 0xc];
    char spriteFileName_11_[0x34 - 0x11];
    struct Struct_ov001_02154974* pNext_34_;
};

struct Struct_ov001_02154974_2 {
    unsigned char actorIndex_0_;
    char unknown_1_[0x28 - 1];
    struct Struct_ov001_02154974_2* pNext_28_;
};

struct Struct_ov001_02154974_3 {
#if defined(jpn)
    char unknown_0_[0xcc];
#else
    char unknown1_0_[0xd0];
#endif
    struct Struct_ov001_02154974* pActorEntries_d0_;
    struct Struct_ov001_02154974_2* pAnimationFiles_d4_;
    char unknown_d8_[0xf8 - 0xd8];
    unsigned int unknown_f8_0_ : 27;
};

struct Struct_ov001_02154974_4 {
    char unknown_0_[0x98];
    unsigned int hideFlags_98_;
};

struct Struct_ov001_02154974_5 {
    unsigned int flags_0_;
    char unknown_4_[0x18 - 4];
    GameObject* pModelObject_18_;
};

struct Struct_ov001_02154974_6 {
    char unknown_0_[0xd4];
    unsigned char unknown_d4_0_ : 1;
};

extern "C" {
struct Struct_ov001_02154974_4* GetNPCManager_0203cf4c(void);
void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index);
struct Struct_ov001_02154974_5* FindNPCById_0203df78(void* npcManager, int id);
int* GetNPCByIndex_0203dce4(void* npcManager, int index);
int FindNPCSpriteSlotByName_02040404(void* spriteCache, const char* name);
void ReleaseNPCSpriteSlot_0204039c(void* spriteCache, int spriteSlotIndex);
void ResetNPC_02040504(int* npc);
void SetNPCByIndex_0203dd10(void* npcManager, int index, int npc);
void func_ov001_0215acd4(int arg0);
}

extern "C" void* GetNPCSpriteCache_0203d004(void* npcManager);

extern char gStandAnimationName_ov001_02164bd1[];

// USA: TearDownEventActors_ov001_02154974
extern "C" ARM void TearDownEventActors_ov001_02154974(struct Struct_ov001_02154974_3* eventTask) {
    GameState* gameState = GameState::GetInstance();
    struct Struct_ov001_02154974_4* npcManager = GetNPCManager_0203cf4c();
    GameResources* gameResources = GetGameResources();
    struct Struct_ov001_02154974_2* animationFile;
    struct Struct_ov001_02154974* actorEntry;
    struct Struct_ov001_02154974* targetEntry;
    int noNPC;

    for (animationFile = eventTask->pAnimationFiles_d4_; animationFile != 0; animationFile = animationFile->pNext_28_) {
        for (targetEntry = eventTask->pActorEntries_d0_; targetEntry != 0; targetEntry = targetEntry->pNext_34_) {
            if (targetEntry->actorIndex_1_ != animationFile->actorIndex_0_) {
                continue;
            }
            if (targetEntry->actorType_0_0_ == 0 || targetEntry->actorType_0_0_ == 1 || targetEntry->actorType_0_0_ == 9 || targetEntry->actorType_0_0_ == 0xb || targetEntry->actorType_0_0_ == 0xc ||
                targetEntry->actorType_0_0_ == 0xd || targetEntry->actorType_0_0_ == 0xa || targetEntry->actorType_0_0_ == 4) {
                GameObject* object = gameState->GetGameObjectByIndex(targetEntry->index_2_);
                if (object != 0) {
                    Object3D* object3D = &object->obj3D_;
                    unsigned char animationFlags = object3D->animationFlags_;
                    const char* activeAnimationName = (const char*)object3D->activeAnimationRecord_;
                    object3D->RemoveAnimationPackageByID(3);
                    if (object3D->MaybeSetRegularAnimation(activeAnimationName, animationFlags) == false) {
                        object3D->MaybeSetRegularAnimation(gStandAnimationName_ov001_02164bd1, 0);
                    }
                }
            }
            break;
        }
    }

    noNPC = 0;
    for (actorEntry = eventTask->pActorEntries_d0_; actorEntry != 0; actorEntry = actorEntry->pNext_34_) {
        switch (actorEntry->actorType_0_0_) {
        case 5: {
            struct Struct_ov001_02154974_5* spriteNPC = FindNPCById_0203df78(npcManager, actorEntry->npcId_8_);
            if (spriteNPC != 0) {
                spriteNPC->flags_0_ &= ~0x10000;
            }
            break;
        }
        case 4: {
            ClearGameObjectByIndex_0200fd48(gameState, actorEntry->index_2_);
            struct Struct_ov001_02154974_5* modelNPC = FindNPCById_0203df78(npcManager, actorEntry->npcId_8_);
            if (modelNPC != 0 && modelNPC->pModelObject_18_ != 0) {
                ((struct Struct_ov001_02154974_6*)modelNPC->pModelObject_18_)->unknown_d4_0_ = 0;
                modelNPC->flags_0_ &= ~0x10000;
            }
            break;
        }
        case 2:
        case 6:
        case 7:
        case 8:
            if (gameState->GetGameObjectByIndex(actorEntry->index_2_) != 0) {
                ClearGameObjectByIndex_0200fd48(gameState, actorEntry->index_2_);
            }
            break;
        case 3: {
            int* npc = GetNPCByIndex_0203dce4(npcManager, actorEntry->index_2_);
            if (npc != 0) {
                void* spriteCache = GetNPCSpriteCache_0203d004(npcManager);
                ReleaseNPCSpriteSlot_0204039c(
                    spriteCache, FindNPCSpriteSlotByName_02040404(spriteCache, actorEntry->spriteFileName_11_));
                ResetNPC_02040504(npc);
                SetNPCByIndex_0203dd10(npcManager, actorEntry->index_2_, noNPC);
            }
            break;
        }
        case 13:
        case 12:
        case 11:
        case 10:
            break;
        }
        func_ov001_0215acd4(actorEntry->actorIndex_1_);
    }

    if (eventTask->unknown_f8_0_ == 0) {
        return;
    }
    if (eventTask->unknown_f8_0_ & 1) {
        ClearFlags04(gameResources, 8);
    }
    if (eventTask->unknown_f8_0_ & 2) {
        ClearFlags04(gameResources, 0x10);
    }
    if (eventTask->unknown_f8_0_ & 4) {
        int i;
        for (i = 0; i < 4; i++) {
            GameObject* partyObject = gameState->GetGameObjectByIndex(i);
            if (partyObject != 0) {
                partyObject->obj3D_.DisableFlag(1);
            }
        }
    }
    if (eventTask->unknown_f8_0_ & 8) {
        ClearFlags04(gameResources, 0x400);
    }
    if (eventTask->unknown_f8_0_ & 0x20) {
        GetNPCManager_0203cf4c()->hideFlags_98_ &= ~2;
    }
}
