#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"
#include "Graphics/SPRSprite.h"

#if defined(jpn)
#define func_0202ec84 func_0202e7f4
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct Struct_0203de84 { int unknown_0_, unknown_4_, unknown_8_; };
struct Struct_02015ef4 { int unknown_0_, unknown_4_, unknown_8_; };
struct NPC_0203de84_2;
struct NPC_0203e0a0;

struct NPCManager_0203dce4_2;
struct SPRSprite_0203a46c;
struct Struct_020479fc;
struct Struct_020479b8_3;
struct Struct_ov017_0219aa7c { unsigned char kind_0_, spriteIndex_1_; unsigned short targetIndex_2_; };
#if defined(jpn)
#define data_ov017_021d64f4 data_ov017_021d6944
#endif
typedef void (GameResources::*Type_02000c9c_15)();
struct Struct_ov017_021d64f4 { Type_02000c9c_15 actions_0_[15]; };
extern const Struct_ov017_021d64f4 data_ov017_021d64f4;
extern const Type_02000c9c_15 gNullMemberFunctionPointer_020e6d5c;
extern "C" void* func_020100bc(GameState*);
extern "C" int IsPerformingGesture_020535c8(signed char*);
extern "C" NPCManager_0203dce4_2* GetNPCManager_0203cf4c();
extern "C" NPC_0203de84_2* GetNPCByIndex_0203dce4(NPCManager_0203dce4_2*, int);
extern "C" void GetNPCPosition_020406f8(Struct_0203de84*, NPC_0203de84_2*);
extern "C" void* GetNPCPlacement_02040538(NPC_0203e0a0*);
extern "C" void func_0202ec84(void*, Struct_02015ef4*, int*, int*);
extern "C" void SetSPRSpritePosition_0203a46c(SPRSprite_0203a46c*, int, int, int);
extern "C" int IsQueueEmpty_02046b08(void**);
extern "C" void __clear(void*, unsigned int);

// USA: UpdateInteractionPrompt_ov017_0219aa7c
extern "C" ARM void UpdateInteractionPrompt_ov017_0219aa7c(GameResources* gameResources) {
    GameState* gameState = GameState::GetInstance();
    void* camera = func_020100bc(gameState);
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    if (currentLeader == 0 || IsPerformingGesture_020535c8((signed char*)currentLeader) || ((Struct_ov017_0219aa7c*)gameResources->unknown_36b4_)->spriteIndex_1_ == 18) return;
    Struct_02012fa4* promptSprite = &gameResources->substruct_array_2b90[((Struct_ov017_0219aa7c*)gameResources->unknown_36b4_)->spriteIndex_1_];
    Vector3fix targetPosition;
    __clear(&targetPosition, 12);
    int spriteLeft = 0;
    int spriteTop = 0;
    gameResources->unknown_42e3_[3] = 0;
    int isTargetMissing = 1;
    if (((Struct_ov017_0219aa7c*)gameResources->unknown_36b4_)->kind_0_ == 0) {
        NPC_0203de84_2* npc = GetNPCByIndex_0203dce4(GetNPCManager_0203cf4c(), ((Struct_ov017_0219aa7c*)gameResources->unknown_36b4_)->targetIndex_2_);
        if (npc != 0) {
            Struct_0203de84 npcPosition;
            GetNPCPosition_020406f8(&npcPosition, npc);
            targetPosition = *(Vector3fix*)&npcPosition;
            targetPosition.y += 0x1800;
            void* npcPlacement = GetNPCPlacement_02040538((NPC_0203e0a0*)npc);
            if (npcPlacement != 0) targetPosition.y += *reinterpret_cast<int*>(static_cast<char*>(npcPlacement) + 0x60);
            isTargetMissing = 0;
        }
    } else if (((Struct_ov017_0219aa7c*)gameResources->unknown_36b4_)->kind_0_ == 10 || ((Struct_ov017_0219aa7c*)gameResources->unknown_36b4_)->kind_0_ == 13) {
        GameObject* partyMember = gameState->GetPartyMemberByIndex(((Struct_ov017_0219aa7c*)gameResources->unknown_36b4_)->targetIndex_2_);
        if (partyMember != 0) {
            targetPosition = partyMember->obj3D_.position_;
            targetPosition.y += 0x1800;
            isTargetMissing = 0;
        }
    } else if (((Struct_ov017_0219aa7c*)gameResources->unknown_36b4_)->kind_0_ == 9) {
        GameObject* fieldMonster = gameState->GetMaybeFieldMonsterByIndex(((Struct_ov017_0219aa7c*)gameResources->unknown_36b4_)->targetIndex_2_);
        if (fieldMonster != 0) {
            targetPosition = fieldMonster->obj3D_.position_;
            targetPosition.y += fieldMonster->obj3D_.GetHeight();
            isTargetMissing = 0;
        }
    }
    if (isTargetMissing) {
        targetPosition = currentLeader->obj3D_.position_;
        targetPosition.y += currentLeader->obj3D_.GetHeight();
    }
    func_0202ec84(camera, (Struct_02015ef4*)&targetPosition, &spriteLeft, &spriteTop);
    spriteLeft -= 12;
    spriteTop -= 24;
    SetSPRSpritePosition_0203a46c((SPRSprite_0203a46c*)promptSprite, spriteLeft << 12, spriteTop << 12, 0);
    if (!IsQueueEmpty_02046b08(static_cast<void**>(gameResources->unknown_ptr_array_36fc[0]))) return;
    int isActivated = 0;
    if (g_touchInput.released_ && (unsigned int)g_touchInput.prevTimeHeld_ < 10) {
        int spriteWidth = ((int)((SPRSprite*)((Struct_020479fc*)promptSprite))->GetCurrentTextureWidth());
        int spriteHeight = ((SPRSprite*)((Struct_020479b8_3*)promptSprite))->GetCurrentTextureHeight();
        int touchX = g_touchInput.prevX_;
        int touchY = g_touchInput.prevY_;
        if (spriteLeft < touchX && spriteTop < touchY && touchX < spriteLeft + spriteWidth && touchY < spriteTop + spriteHeight) isActivated = 1;
    }
    if (g_keyManager.TestKeysPressed(1)) isActivated = 1;
    if (isActivated) {
        Struct_ov017_021d64f4 promptActions = data_ov017_021d64f4;
        promptActions.actions_0_[3] = gNullMemberFunctionPointer_020e6d5c;
        if (promptActions.actions_0_[((Struct_ov017_0219aa7c*)gameResources->unknown_36b4_)->kind_0_] != 0) {
            (gameResources->*promptActions.actions_0_[((Struct_ov017_0219aa7c*)gameResources->unknown_36b4_)->kind_0_])();
            gameResources->unknown_42e3_[1] = 0;
        }
    }
}
