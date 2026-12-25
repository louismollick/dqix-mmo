#if defined(jpn)
enum { Enum_ov017_02197a64_108 = 0x8c };
#else
enum { Enum_ov017_02197a64_108 = 0x6c };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Graphics/Vector.h"
#include "Input/Input.h"

struct Struct_020968d0;

struct Struct_ov017_02197a64_2 {
    unsigned char unknown_0_[0x8];
    Vector3fix center_8_;
    unsigned char unknown_14_[0x20 - 0x14];
    short facing_20_;
    unsigned char unknown_22_[0x2e - 0x22];
    unsigned short unknown_2e_0_ : 4;
    unsigned short doorFlags_2e_4_ : 12;
    unsigned char unknown_30_[0x70 - 0x30];
    struct Struct_ov017_02197a64_2* pNext_70_;
};

struct Struct_ov017_02197a64_3 {
    unsigned char unknown_0_[0x44];
    Vector3fix position_44_;
    unsigned char unknown_50_[0x54 - 0x50];
    int rotationY_54_;
    unsigned char unknown_58_[0xbe - 0x58];
    unsigned char motion_be_;
};

struct Struct_ov017_02197a64_4 {
#if defined(jpn)
    unsigned char unknown_0_[0x4188];
#else
    unsigned char unknown1_0_[0x4438];
#endif
    Vector3fix inputDirection_4438_;
};

struct Struct_ov017_02197a64_5 {
#if defined(jpn)
    unsigned char unknown_0_[0x40cc];
#else
    unsigned char unknown1_0_[0x42ec];
#endif
    short doorPushCount_42ec_;
};

struct Struct_ov017_02197a64 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    unsigned char doorCount_4_;
    unsigned char unknown_5_[3];
    struct Struct_ov017_02197a64_2* pDoors_8_[2];
    short angleOffset_10_;
    short unknown_12_;
};

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* GetFirstZoneFeatureOfType_0201e838(unsigned char* zoneFeatures, unsigned int type);
extern "C" Struct_020968d0* GetArrowSprites_ov017_0218d268(void* gameResources);
extern "C" void ResetInteractionPrompt_ov017_0219a674(unsigned char* prompt);
extern "C" int IsInsideZoneFeature_02094b9c(void* feature, void* position);
extern "C" int ScaleLeaderSpeedByInputDirection_ov017_0218da48(void* gameResources, int angle, int speedScale, int dotThreshold, unsigned char isInputIgnored);
extern "C" int IsTouchDragged_020968d0(Struct_020968d0* arrowSprites, int* outDistance);
extern "C" void __clear(void* arg0, int arg1);
struct Struct_ov009_0218aa28;
extern "C" short GetAbsoluteAngleToTarget_ov017_021a4754(Vector3fix*, int, Vector3fix*);
extern "C" void SubmitInteractionPrompt_ov017_0219b33c(Struct_ov017_02197a64_5* gameResources, Struct_ov017_02197a64* candidate);
extern "C" void OpenPromptDoors_ov017_02198f84(Struct_ov017_02197a64_5* gameResources);

#define FACING_LIMIT ((int)(0.8f * 4096.0f))

// USA: UpdateDoorInteraction_ov017_02197a64
extern "C" ARM void UpdateDoorInteraction_ov017_02197a64(Struct_ov017_02197a64_5* gameResources) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov017_02197a64_4* globalResources = (Struct_ov017_02197a64_4*)GetGameResources();
    void* zone = GetZone3D_02012fe4();
    Struct_ov017_02197a64_3* currentLeader = (Struct_ov017_02197a64_3*)gameState->GetUnknownGameObject();
    Vector3fix leaderPosition = currentLeader->position_44_;
    Struct_ov017_02197a64_2* door = (Struct_ov017_02197a64_2*)GetFirstZoneFeatureOfType_0201e838((unsigned char*)zone + Enum_ov017_02197a64_108, 2);
    Struct_020968d0* arrowSprites = GetArrowSprites_ov017_0218d268(globalResources);
    int isOpening = 0;
    Struct_ov017_02197a64 prompt;
    ResetInteractionPrompt_ov017_0219a674((unsigned char*)&prompt);
    int isPushCounted = 0;
    int isSpeedScaled = 0;

    while (door != NULL && prompt.doorCount_4_ < 2) {
        if (!(door->doorFlags_2e_4_ & 1) && !(door->doorFlags_2e_4_ & 4) && IsInsideZoneFeature_02094b9c(door, &leaderPosition)) {
            if (!isSpeedScaled) {
                isSpeedScaled = ScaleLeaderSpeedByInputDirection_ov017_0218da48(gameResources, door->facing_20_, FACING_LIMIT, FACING_LIMIT >> 3, 0);
            }
            Vector3fix doorDirection;
            int cosine = fix32cos(door->facing_20_);
            doorDirection.x = fix32sin(door->facing_20_);
            doorDirection.y = 0;
            doorDirection.z = cosine;
            Vector3fix_Normalize(&doorDirection, &doorDirection);
            Vector3fix leaderDirection;
            cosine = fix32cos(currentLeader->rotationY_54_);
            leaderDirection.x = fix32sin(currentLeader->rotationY_54_);
            leaderDirection.y = 0;
            leaderDirection.z = cosine;
            Vector3fix_Normalize(&leaderDirection, &leaderDirection);
            Vector3fix inputDirection = globalResources->inputDirection_4438_;
            int facingDot = Vector3fix_InnerProduct(&doorDirection, &leaderDirection);
            int inputDot = Vector3fix_InnerProduct(&doorDirection, &inputDirection);
            if ((inputDirection.x != 0 || inputDirection.z != 0) &&
                (IsTouchDragged_020968d0(arrowSprites, NULL) != 0 || g_keyManager.TestKeysHeld(0xf0) != 0)) {
                facingDot = inputDot;
            }
            if (door->doorFlags_2e_4_ & 0x10) {
                Vector3fix offsetFromDoor;
                Vector3fix_Subtract(&leaderPosition, &door->center_8_, &offsetFromDoor);
                offsetFromDoor.y = 0;
                Vector3fix_Normalize(&offsetFromDoor, &offsetFromDoor);
                if (Vector3fix_InnerProduct(&doorDirection, &offsetFromDoor) > 0) {
                    if (facingDot >= 0) {
                        door = door->pNext_70_;
                        continue;
                    }
                } else {
                    if (facingDot <= 0) {
                        door = door->pNext_70_;
                        continue;
                    }
                }
            } else {
                if (facingDot > 0) {
                    door = door->pNext_70_;
                    continue;
                }
            }
            prompt.pDoors_8_[prompt.doorCount_4_++] = door;
            if (gameResources->doorPushCount_42ec_ <= 2) {
                if (currentLeader->motion_be_ == 1 &&
                    (inputDot < 0x170 - FACING_LIMIT || inputDot > FACING_LIMIT - 0x170 ||
                     facingDot < 0x170 - FACING_LIMIT || facingDot > FACING_LIMIT - 0x170)) {
                    if (!isPushCounted) {
                        isPushCounted = 1;
                        gameResources->doorPushCount_42ec_++;
                    }
                } else {
                    gameResources->doorPushCount_42ec_ = 0;
                }
            } else if (gameResources->doorPushCount_42ec_ > 2) {
                if (!isPushCounted) isOpening = 1;
            }
        }
        door = door->pNext_70_;
    }

    if (prompt.doorCount_4_ != 0) {
        Vector3fix averageCenter;
        __clear(&averageCenter, sizeof(averageCenter));
        for (int i = 0; i < prompt.doorCount_4_; i++) {
            Vector3fix_Add(&averageCenter, &prompt.pDoors_8_[i]->center_8_, &averageCenter);
        }
        Vector3fixDivideScalar(&averageCenter, prompt.doorCount_4_ << 12, &averageCenter);
        prompt.angleOffset_10_ = GetAbsoluteAngleToTarget_ov017_021a4754(&currentLeader->position_44_, (short)currentLeader->rotationY_54_, &averageCenter);
        prompt.kind_0_ = 4;
        SubmitInteractionPrompt_ov017_0219b33c(gameResources, &prompt);
    }
    if (isOpening) {
        OpenPromptDoors_ov017_02198f84(gameResources);
    }
}
