#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov017_021c2b6c_434 = 0x1a6 };
#else
enum { Enum_ov017_021c2b6c_434 = 0x1b2 };
#endif

#include "Memory/SafeAllocator.h"
#include "Filesystem/FileIO.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Graphics/TextureArena.h"

struct AllocatorTypeB_02114e20;
struct TextureVRAMArea_02015ef4_5;

extern "C" void* GetEffectManager_02057924(void);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int);
extern "C" int AddEffectResource_02057e6c(void* effectManager, int effectId, SafeAllocator* allocator, int fileData, int fileSize, TextureVRAMArea_02015ef4_5* textureVRAMArea);
extern "C" unsigned int GetMaxPossibleAllocation_02012dd0(AllocatorTypeB_02114e20*);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" void PlayEffect_02057fb4(void*, int, void*);
extern "C" void func_ov017_021d24a8(int);

extern AllocatorUnion gMainHeap_02114e20;
extern char gSafePassageEffectPath_ov017_021d7f6c[];

struct Struct_ov017_021c2b6c_2 {
    unsigned char animName_0_;
    unsigned char unknown_1_[0xf];
    unsigned char animationFlags_10_;
    unsigned char isFixedView_11_0_ : 1;
    unsigned char isViewRelative_11_1_ : 1;
    unsigned char isClipped_11_2_ : 1;
    unsigned char isLoopDisabled_11_3_ : 1;
    unsigned char isLifetimeOverridden_11_4_ : 1;
    unsigned char isKeptAlive_11_5_ : 1;
    unsigned char isWrappedWithShip_11_6_ : 1;
    unsigned char isWrappedWithStarflight_11_7_ : 1;
    unsigned short startDelay_12_;
    short parentObjectIndex_14_, parentBoneIndex_16_, lifetime_18_, soundEffectIndex_1a_, soundEffectTime_1c_;
    short unknown_1e_;
    int velocity_20_[3];
    Vector3fix position_2c_;
    int rotation_38_[3];
    Vector3fix scale_44_;
};

struct Struct_ov017_021c2b6c {
    unsigned char unknown_0_[8];
    SafeAllocator allocator_8_;
    unsigned char textureVRAMArea_1c_[0x70];
    unsigned char state_8c_;
    unsigned char loadStep_8d_;
    unsigned char unknown_8e_[2];
    int isEffectPlayed_90_;
    unsigned char unknown_94_;
    unsigned char casterIndex_95_;
    unsigned char areFileTablesReleased_96_;
};

// USA: PlaySafePassageEffect_ov017_021c2b6c
extern "C" ARM void PlaySafePassageEffect_ov017_021c2b6c(Struct_ov017_021c2b6c* task) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    void* effectManager = GetEffectManager_02057924();
    Struct_ov017_021c2b6c_2 params[4];
    unsigned int fileSize;
    if (task->loadStep_8d_ == 0) {
        if (GetMaxPossibleAllocation_02012dd0((AllocatorTypeB_02114e20*)&gMainHeap_02114e20) < 0x8000) {
            ReleaseFileTablesForSpace_020a0cc4(0x8000);
            task->areFileTablesReleased_96_ = 1;
        }
        void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x8000);
        task->allocator_8_.CreateTypeA(bufferStart, 0x8000);
        task->allocator_8_.Reset();
        char* textureVRAMAreas = gameResources->unknown_2cc_;
        ((TextureArena*)((TextureVRAMArea_02015ef4_5*)(textureVRAMAreas + 0xc40)))->CreateDescendant((TextureArena*)((TextureVRAMArea_02015ef4_5*)task->textureVRAMArea_1c_));
        fileSize = 0;
        void* fileData = LoadFileIntoNewAllocation(gSafePassageEffectPath_ov017_021d7f6c, &task->allocator_8_, &fileSize);
        if (fileData == 0) {
            task->state_8c_ = 3;
            return;
        }
        AddEffectResource_02057e6c(effectManager, 0x11, &task->allocator_8_, (int)fileData, fileSize, (TextureVRAMArea_02015ef4_5*)task->textureVRAMArea_1c_);
        task->loadStep_8d_++;
    } else if (task->loadStep_8d_ == 1) {
        GameObject* caster = gameState->GetPartyMemberByIndex(task->casterIndex_95_);
        if (caster == 0) {
            task->state_8c_ = 3;
            return;
        }
        for (int i = 0; i < 4; i++) {
            GameObject* member = gameState->GetPartyMemberByIndex(i);
            if (member == 0) continue;
            if (member->obj3D_.GetInheritedAlpha() == 0) continue;
            if (caster->obj3D_.GetField06() != member->obj3D_.GetField06()) continue;
            if (*(unsigned short*)((char*)member + Enum_ov017_021c2b6c_434) != 0) continue;
            if (**(unsigned int**)((char*)member + 0x130) & 1) continue;
            params[i].animName_0_ = 0;
            params[i].animationFlags_10_ = 1;
            params[i].startDelay_12_ = 0;
            params[i].parentObjectIndex_14_ = -1;
            params[i].parentBoneIndex_16_ = -1;
            params[i].lifetime_18_ = -1;
            params[i].soundEffectIndex_1a_ = -1;
            params[i].soundEffectTime_1c_ = -0x1000;
            params[i].velocity_20_[0] = 0;
            params[i].velocity_20_[1] = 0;
            params[i].velocity_20_[2] = 0;
            params[i].position_2c_.x = 0;
            params[i].position_2c_.y = 0;
            params[i].position_2c_.z = 0;
            params[i].rotation_38_[0] = 0;
            params[i].rotation_38_[1] = 0;
            params[i].rotation_38_[2] = 0;
            params[i].scale_44_.x = 0x1000;
            params[i].scale_44_.y = 0x1000;
            params[i].scale_44_.z = 0x1000;
            Struct_ov017_021c2b6c_2* memberParams = &params[i];
            memberParams->isFixedView_11_0_ = 0;
            memberParams->isViewRelative_11_1_ = 0;
            memberParams->isClipped_11_2_ = 1;
            memberParams->isLoopDisabled_11_3_ = 0;
            memberParams->isLifetimeOverridden_11_4_ = 0;
            memberParams->isKeptAlive_11_5_ = 0;
            memberParams->isWrappedWithShip_11_6_ = 0;
            memberParams->isWrappedWithStarflight_11_7_ = 0;
            memberParams->position_2c_ = member->obj3D_.position_;
            memberParams->scale_44_ = member->obj3D_.GetScale();
            PlayEffect_02057fb4(effectManager, 0x11, memberParams);
        }
        task->isEffectPlayed_90_ = 1;
        func_ov017_021d24a8(task->casterIndex_95_);
    }
}
