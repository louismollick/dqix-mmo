#include "globaldefs.h"
#include "World/Object3D.h"
#include "GameState/GameState.h"
#include "std_library_functions.h"
#include "Input/Input.h"

struct Struct_ov014_02184700 { char unknown_0_[0xc]; short monsterId_c_; };
struct Struct_ov014_02184700_2 { char unknown_0_[0x1c]; float facingAngle_1c_; };
struct Struct_ov014_02184700_3 {
    char unknown_0_[0xc];
    char monsterInfoTable_c_[0x10];
    char unknown_1c_[0x24];
    Object3D* pModelObject_40_;
    void* unknown_44_;
    Struct_ov014_02184700* pMonsterListItem_48_;
    char unknown_4c_[0x30];
    unsigned char state_7c_;
    char unknown_7d_[5];
    union {
        struct { unsigned char unknown_0_0_ : 1; unsigned char unknown_0_1_ : 7; } unknown_0_;
        unsigned char unknown1_0_;
    } stateFlags_82_;
    char unknown_83_[0xd];
    unsigned char isLButtonPressed_90_, isRButtonPressed_91_, isYButtonPressed_92_;
};
typedef void (Struct_ov014_02184700_3::*Type_02000c9c_9)();
extern "C" {
void func_ov014_02185c48(void*);
void* FindMonsterInfo_02097224(void*, short);
extern void* data_ov014_02189800[4];
extern Type_02000c9c_9 gNullMemberFunctionPointer_020e6d5c;
extern Type_02000c9c_9 data_ov014_021895a0[];
extern Type_02000c9c_9 data_ov014_021895b0[];
extern const char gStandAnimationName_ov014_021895c8[];
extern const char gRunAnimationName_ov014_021895ce[];
}

extern "C" ARM void UpdateMonsterPage_ov014_02184700(Struct_ov014_02184700_3* monsterPage) {
    func_ov014_02185c48(monsterPage);
    if (monsterPage->pModelObject_40_) {
        monsterPage->pModelObject_40_->AdvanceEffects();
        int defaultFacing = 0;
        if (monsterPage->pMonsterListItem_48_) {
            Struct_ov014_02184700_2* monsterInfo = (Struct_ov014_02184700_2*)FindMonsterInfo_02097224(monsterPage->monsterInfoTable_c_, monsterPage->pMonsterListItem_48_->monsterId_c_);
            if (monsterInfo) defaultFacing = (int)(4096.0f * monsterInfo->facingAngle_1c_);
        }
        Object3D* modelObject = monsterPage->pModelObject_40_;
        int wasTurningBack = monsterPage->stateFlags_82_.unknown_0_.unknown_0_0_;
        int turnAngle;
        int isTurningBack;
        Vector3fix newRotation;
        Vector3fix currentRotation;
        if (!modelObject) isTurningBack = 0;
        else {
            int isButtonTurning = 0;
            monsterPage->isLButtonPressed_90_ = 0;
            monsterPage->isRButtonPressed_91_ = 0;
            isTurningBack = wasTurningBack;
            turnAngle = 0;
            if (g_keyManager.TestKeysHeld(0x200) && g_keyManager.TestKeysHeld(0x100)) {
                if (!wasTurningBack) {
                    isTurningBack = 1;
                    monsterPage->isLButtonPressed_90_ = 1;
                    monsterPage->isRButtonPressed_91_ = 1;
                }
            } else if (g_keyManager.TestKeysHeld(0x200) && !g_keyManager.TestKeysReleased(0x100)) {
                isButtonTurning = 1;
                monsterPage->isLButtonPressed_90_ = 1;
                turnAngle = 0xcc;
            } else if (g_keyManager.TestKeysHeld(0x100) && !g_keyManager.TestKeysReleased(0x200)) {
                isButtonTurning = 1;
                monsterPage->isRButtonPressed_91_ = 1;
                turnAngle = -0xcc;
            }
            if (wasTurningBack) {
                currentRotation = modelObject->rotation_;
                int remainingAngle = defaultFacing - currentRotation.y;
                if (currentRotation.y >= defaultFacing + 0x3243) remainingAngle = defaultFacing + 0x6487 - currentRotation.y;
                turnAngle = remainingAngle / 5;
                if (!g_keyManager.TestKeysHeld(0x100) && !g_keyManager.TestKeysHeld(0x200) && currentRotation.y == defaultFacing) isTurningBack = 0;
            }
            if (isButtonTurning || wasTurningBack) {
                turnAngle *= GameState::GetInstance()->GetTickCount();
                newRotation = modelObject->rotation_;
                newRotation.y += turnAngle;
                if (wasTurningBack) {
                    if (newRotation.y < defaultFacing + 0xcc || newRotation.y > defaultFacing + 0x63bb) newRotation.y = defaultFacing;
                    if (!(monsterPage->isLButtonPressed_90_ && monsterPage->isRButtonPressed_91_ && newRotation.y != defaultFacing)) {
                        monsterPage->isLButtonPressed_90_ = 0;
                        monsterPage->isRButtonPressed_91_ = 0;
                    }
                }
                if (newRotation.y < 0) newRotation.y += 0x6487;
                if (newRotation.y >= 0x6487) newRotation.y -= 0x6487;
                modelObject->rotation_ = newRotation;
            }
        }
        monsterPage->stateFlags_82_.unknown1_0_ = (monsterPage->stateFlags_82_.unknown1_0_ & ~1) | (isTurningBack & 1);
        if (monsterPage->pModelObject_40_->HasAnimationStopped() || monsterPage->pModelObject_40_->HasAnimationReachedEnd()) {
            modelObject = monsterPage->pModelObject_40_;
            const char* animationName = (const char*)modelObject->activeAnimationRecord_;
            if (animationName && strcmp(gStandAnimationName_ov014_021895c8, animationName) && strcmp(gRunAnimationName_ov014_021895ce, animationName)) modelObject->MaybeSetRegularAnimation(gStandAnimationName_ov014_021895c8, 0);
        }
    }
    monsterPage->isYButtonPressed_92_ = 0;
    unsigned int initFlags = (unsigned int)data_ov014_02189800[1];
    if (!(initFlags & 1)) {
        data_ov014_021895a0[4] = gNullMemberFunctionPointer_020e6d5c;
        data_ov014_02189800[1] = (void*)(initFlags | 1);
    }
    if (data_ov014_021895b0[monsterPage->state_7c_]) (monsterPage->*data_ov014_021895b0[monsterPage->state_7c_])();
}
