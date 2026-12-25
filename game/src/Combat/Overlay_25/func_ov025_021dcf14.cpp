#include "Resource/ActionDataTables.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"
#include "NitroSDK/Matrix.h"

#if defined(jpn)
enum { Enum_ov025_021dcf14_3096 = 0xb94, Enum_ov025_021dcf14_3208 = 0xc04, Enum_ov025_021dcf14_2864 = 0xaac, Enum_ov025_021dcf14_2192 = 0x80c, Enum_ov025_021dcf14_680 = 0x224, Enum_ov025_021dcf14_3640 = 0xdb4, Enum_ov025_021dcf14_28536 = 0x7168, Enum_ov025_021dcf14_24576 = 0x7000, Enum_ov025_021dcf14_3852 = 0xfc, Enum_ov025_021dcf14_28235 = 0x703b, Enum_ov025_021dcf14_28236 = 0x703c, Enum_ov025_021dcf14_28237 = 0x703d, Enum_ov025_021dcf14_28238 = 0x703e, Enum_ov025_021dcf14_28240 = 0x7040, Enum_ov025_021dcf14_28270 = 0x705e, Enum_ov025_021dcf14_28400 = 0x70e0, Enum_ov025_021dcf14_28410 = 0x70ea, Enum_ov025_021dcf14_28412 = 0x70ec, Enum_ov025_021dcf14_28414 = 0x70ee, Enum_ov025_021dcf14_28415 = 0x70ef, Enum_ov025_021dcf14_28416 = 0x70f0, Enum_ov025_021dcf14_28417 = 0x70f1, Enum_ov025_021dcf14_28418 = 0x70f2, Enum_ov025_021dcf14_28420 = 0x70f4, Enum_ov025_021dcf14_28424 = 0x70f8, Enum_ov025_021dcf14_28436 = 0x7104, Enum_ov025_021dcf14_28548 = 0x7174, Enum_ov025_021dcf14_28556 = 0x717c, Enum_ov025_021dcf14_28568 = 0x7188, Enum_ov025_021dcf14_28570 = 0x718a, Enum_ov025_021dcf14_28576 = 0x7190, Enum_ov025_021dcf14_28602 = 0x71aa, Enum_ov025_021dcf14_28612 = 0x71b4, Enum_ov025_021dcf14_28616 = 0x71b8, Enum_ov025_021dcf14_28620 = 0x71bc, Enum_ov025_021dcf14_28624 = 0x71c0, Enum_ov025_021dcf14_30533 = 0x7935, Enum_ov025_021dcf14_30534 = 0x7936 };
#else
enum { Enum_ov025_021dcf14_3096 = 0xc18, Enum_ov025_021dcf14_3208 = 0xc88, Enum_ov025_021dcf14_2864 = 0xb30, Enum_ov025_021dcf14_2192 = 0x890, Enum_ov025_021dcf14_680 = 0x2a8, Enum_ov025_021dcf14_3640 = 0xe38, Enum_ov025_021dcf14_28536 = 0x6f78, Enum_ov025_021dcf14_24576 = 0x6000, Enum_ov025_021dcf14_3852 = 0xf0c, Enum_ov025_021dcf14_28235 = 0x6e4b, Enum_ov025_021dcf14_28236 = 0x6e4c, Enum_ov025_021dcf14_28237 = 0x6e4d, Enum_ov025_021dcf14_28238 = 0x6e4e, Enum_ov025_021dcf14_28240 = 0x6e50, Enum_ov025_021dcf14_28270 = 0x6e6e, Enum_ov025_021dcf14_28400 = 0x6ef0, Enum_ov025_021dcf14_28410 = 0x6efa, Enum_ov025_021dcf14_28412 = 0x6efc, Enum_ov025_021dcf14_28414 = 0x6efe, Enum_ov025_021dcf14_28415 = 0x6eff, Enum_ov025_021dcf14_28416 = 0x6f00, Enum_ov025_021dcf14_28417 = 0x6f01, Enum_ov025_021dcf14_28418 = 0x6f02, Enum_ov025_021dcf14_28420 = 0x6f04, Enum_ov025_021dcf14_28424 = 0x6f08, Enum_ov025_021dcf14_28436 = 0x6f14, Enum_ov025_021dcf14_28548 = 0x6f84, Enum_ov025_021dcf14_28556 = 0x6f8c, Enum_ov025_021dcf14_28568 = 0x6f98, Enum_ov025_021dcf14_28570 = 0x6f9a, Enum_ov025_021dcf14_28576 = 0x6fa0, Enum_ov025_021dcf14_28602 = 0x6fba, Enum_ov025_021dcf14_28612 = 0x6fc4, Enum_ov025_021dcf14_28616 = 0x6fc8, Enum_ov025_021dcf14_28620 = 0x6fcc, Enum_ov025_021dcf14_28624 = 0x6fd0, Enum_ov025_021dcf14_30533 = 0x7745, Enum_ov025_021dcf14_30534 = 0x7746 };
#endif

struct Struct_ov025_021dcf14 {
    char unknown_0_[4];
    int entryKind_4_;
    char unknown_8_[4];
    int entryIndex_c_;
    char unknown_10_[8];
    short redirectedTargetIndex_18_;
    short originalTargetIndex_1a_;
    unsigned short elapsedTime_1c_;
    unsigned short remainingDelay_1e_;
};

struct Struct_ov025_021dcf14_2 {
    char unknown_0_[0x20];
    unsigned short combatantIndex_20_;
    char unknown_22_[4];
    unsigned char resultCounts_26_[6];
};

struct Struct_ov025_021dcf14_3 {
    char unknown_0_[0xe];
    short combatantIndices_e_[3];
    unsigned char redirectKinds_14_[3];
    unsigned char indexCount_17_;
    unsigned char resultCounts_18_[3];
};

struct Struct_ov025_021dcf14_4 {
    char unknown_0_[0x18];
    unsigned int unknown_18_0_ : 12;
    unsigned int actionType_19_4_ : 4;
    unsigned int unknown_1a_0_ : 16;
};

struct Struct_ov025_021dcf14_5 {
    int motionType_0_;
    int delayMs_4_;
    short combatantIndex_8_;
    short durationMs_a_;
    union {
        Vector3fix goalPosition_c_;
        short goalAngle_c_;
    };
    void* pNext_18_;
};

struct Struct_ov025_021dcf14_6 {
    char unknown_0_[0x20];
    short effectId_20_;
    char unknown_22_[6];
    unsigned int effectPositionFlags_28_;
    char unknown_2c_[0x14];
};

struct EffectParams_02078398_2 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[0xf];
    unsigned char animationFlags_10_;
    unsigned char unknown_11_;
    short startDelay_12_;
    short parentObjectIndex_14_;
    short parentBoneIndex_16_;
    short lifetime_18_;
    short soundEffectIndex_1a_;
    short soundEffectTime_1c_;
    short unknown_1e_;
    int unknown_20_;
    int velocityY_24_;
    int velocityZ_28_;
    Vector3fix unknown_2c_;
    Vector3fix unknown_38_;
    Vector3fix unknown_44_;
};

struct SoundEffectManager_02108760;

extern "C" void* __clear(void* arg0, int arg1);
extern "C" void ResetBattleCamera_ov000_0216d370(void* camera, int resetRoll, int resetFieldOfView, int resetTurns);
extern "C" void AimBattleCameraAtCombatant_ov000_0216df00(void* camera, int combatantIndex, int isReframeForced, int partyTargetDrop, float partyDistanceScale);
struct BattleScene_ov000_02163a7c;
extern "C" void SetCombatantsOpaque_ov000_02163a7c(BattleScene_ov000_02163a7c*);
extern "C" void* GetCurrentBattleAction_ov000_02160f20(void* battleScene);
extern "C" void SetCameraOrbitFromArray_0202e694(void*, int*);
extern "C" void SetObjectsVisibleBySelector_ov000_021626a0(void* battleScene, int selector, int isVisible);
struct Vector3i;
extern "C" void PlaceAllCombatantsOnCells_ov000_02167f10(void* battleScene);
struct Struct_02033834;
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
extern "C" void ClearCombatantMotion_ov025_021de110(void* motion);
struct Struct_ov025_021dcf14_7;
struct Struct_ov025_021dcf14_8;
extern "C" void QueueCombatantMotion_ov025_021eee48(Struct_ov025_021dcf14_7*, Struct_ov025_021dcf14_8*);
struct Struct_02033fcc;
extern "C" void PauseMovementUpdate_02033fcc(Struct_02033fcc*);
struct Struct_02033fdc;
extern "C" void ResumeMovementUpdate_02033fdc(Struct_02033fdc*);
struct Struct_02010604;
extern "C" int SetMotion_02033b88(Struct_02010604*, int);
extern "C" struct Struct_ov025_021dcf14_4* FindActionData_02079e2c(char*, int);
struct BattleAction_ov000_0215440c;
extern "C" struct Struct_ov025_021dcf14_3* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c*, int);
struct BattleAction_ov000_0215440c_2;
extern "C" struct Struct_ov025_021dcf14_2* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2*, int);
struct Struct_ov025_021d8bfc;
extern "C" void func_ov025_021d8bfc(void*, Struct_ov025_021d8bfc*);
extern "C" int InsertBattleMessage_ov025_021ed444(void* messageQueue, int messageId, int targetIndex, int messageKind, int result, short actorIndex, unsigned short waitTime);
extern "C" void ShakeCamera_0202ea10(unsigned char*, int, int);
extern "C" void StartSlowMotion_ov000_02163440(void* battleScene, short slowMotionSpeed, unsigned short slowMotionTime, unsigned short slowMotionDelay);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void* GetTargetResult_ov000_0215fff4(void*, int, int);
extern "C" int HasActionResultFlag_ov000_0215fd90(void* result, int flagIndex);
extern "C" int IsCombatantShownIncapacitated_02048c68(unsigned char*);
extern "C" int IsCombatantOnBattlefield_02049ee8(unsigned char*);
extern "C" void func_0204a0c8(unsigned char*);
extern "C" int GetLatestTargetCombatantIndex_ov000_0215ffa0(void* entry);
struct Struct_ov025_021dce7c;
extern "C" int func_ov025_021dce7c(unsigned char*, Struct_ov025_021dce7c*, int);
extern "C" void* GetEffectManager_02057924(void);
extern "C" void InitEffectParams_02078484(struct EffectParams_02078398_2* params);
extern "C" void PlayEffect_02057fb4(void*, int, void*);
extern "C" void PlayExtraSoundEffect_0205ebfc(void*, int, int);
extern "C" void func_ov025_021eabd0(void* arg0, bool arg1);
extern "C" void QueueDefeatMessages_ov025_021ead5c(void* bactResources, bool isPartySide);

extern Vector3fix data_ov025_021eeed4;
extern char data_ov025_021ef460[];
struct Struct_ov025_021dbe10 {
    int unknown_0_;
    unsigned short stateTimer_4_;
    unsigned short reflectTimer_6_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
};
inline struct Struct_ov025_021dbe10& inline_ov025_021dcf14() {
    static struct Struct_ov025_021dbe10 s;
    return s;
}
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern Vector3fix data_ov025_021eeee0;
extern int data_ov025_021eeeec[];
extern int data_ov025_021eeef8[];

#define TIMER (inline_ov025_021dcf14().stateTimer_4_)

static inline void inline_ov025_021dcf14_2(unsigned char* arg0, int arg1, unsigned short arg2) {
    TIMER = arg2;
    arg0[Enum_ov025_021dcf14_28235] = arg1;
}

static inline int inline_ov000_02169850(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

static inline struct Struct_ov025_021dcf14_6 inline_ov025_021dcf14_3(unsigned char* arg0) {
    return *(struct Struct_ov025_021dcf14_6*)(arg0 + Enum_ov025_021dcf14_28536);
}

// USA: UpdateRedirectSequence_ov025_021dcf14
extern "C" ARM int UpdateRedirectSequence_ov025_021dcf14(unsigned char* battleScene) {
    GameState* gameState = GameState::GetInstance();
    struct Struct_ov025_021dcf14* currentDeferredCall;
    GameObject* combatants[5];

    if (battleScene[Enum_ov025_021dcf14_28235] != 0) {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        struct Struct_ov025_021dcf14* deferredCall = (struct Struct_ov025_021dcf14*)(battleScene + Enum_ov025_021dcf14_28240);
        for (int i = 0; i < battleScene[Enum_ov025_021dcf14_28237]; i++, deferredCall++) {
            if (deltaTime < deferredCall->remainingDelay_1e_) {
                deferredCall->remainingDelay_1e_ -= deltaTime;
            } else {
                deferredCall->remainingDelay_1e_ = 0;
            }
            deferredCall->elapsedTime_1c_ += deltaTime;
        }
    }

    currentDeferredCall = (struct Struct_ov025_021dcf14*)(battleScene + Enum_ov025_021dcf14_28240) + battleScene[Enum_ov025_021dcf14_28236];
    __clear(combatants, sizeof(combatants));

    if (battleScene[Enum_ov025_021dcf14_28235] == 0) {
        return 0;
    }

    if (battleScene[Enum_ov025_021dcf14_28235] == 1) {
        ResetBattleCamera_ov000_0216d370(battleScene + Enum_ov025_021dcf14_3096, 1, 1, 1);
        AimBattleCameraAtCombatant_ov000_0216df00(battleScene + Enum_ov025_021dcf14_3096, currentDeferredCall->originalTargetIndex_1a_, 0, 0, 1.8f);
        SetCombatantsOpaque_ov000_02163a7c((BattleScene_ov000_02163a7c*)battleScene);
        void* action = GetCurrentBattleAction_ov000_02160f20(battleScene);
        if (*(unsigned short*)action == 0x11b || *(unsigned short*)action == 0x116) {
            Vector3fix orbit = *(Vector3fix*)(battleScene + Enum_ov025_021dcf14_3208);
            orbit.z = 0x847a;
            SetCameraOrbitFromArray_0202e694(battleScene + Enum_ov025_021dcf14_3096, (int*)&orbit);
        }
        SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 4, 0);
        for (int i = 0; i < *(short*)(battleScene + Enum_ov025_021dcf14_28410); i++) {
            GameObject* combatant = gameState->GetCombatantByIndex(((short*)(battleScene + Enum_ov025_021dcf14_28400))[i]);
            combatants[i] = combatant;
            if (combatant) {
                combatant->obj3D_.MakeVisible();
            }
        }

        GameObject* originalTarget = gameState->GetCombatantByIndex(currentDeferredCall->originalTargetIndex_1a_);
        if (originalTarget) {
            originalTarget->obj3D_.MakeVisible();
        }
        Vector3fix savedPosition;
        if (originalTarget) {
            savedPosition = originalTarget->obj3D_.position_;
        }
        PlaceAllCombatantsOnCells_ov000_02167f10(battleScene);
        if (originalTarget) {
            originalTarget->obj3D_.position_ = savedPosition;
            int radius = originalTarget->obj3D_.GetRadius();
            Vector3fix baseOffset;
            __clear(&baseOffset, sizeof(baseOffset));
            baseOffset.x = radius / 4;
            baseOffset.z = radius;
            if (*(short*)(battleScene + Enum_ov025_021dcf14_28410) >= 2) {
                if (*(short*)(battleScene + Enum_ov025_021dcf14_28410) == 4) {
                    baseOffset.x = radius + radius / 8;
                }
                baseOffset.x = (int)(4096.0f * (0.6f * (radius / 4096.0f)));
            }

            int maxRadius = 0;
            for (int i = 0; i < *(short*)(battleScene + Enum_ov025_021dcf14_28410); i++) {
                GameObject* combatant = combatants[i];
                if (combatant == NULL) {
                    continue;
                }
                Vector3fix combatantOffset = baseOffset;
                Vector3fix approachOffset = data_ov025_021eeed4;
                if (*(short*)(battleScene + Enum_ov025_021dcf14_28410) >= 3) {
                    if (*(short*)(battleScene + Enum_ov025_021dcf14_28410) == 4) {
                        if (i >= 2) {
                            combatantOffset.x = (int)(4096.0f * (0.2f * (radius / 4096.0f)));
                            combatantOffset.z = radius + maxRadius / 2;
                        }
                    } else if (i == 2) {
                        combatantOffset.x = 0;
                        combatantOffset.z = radius + maxRadius / 2;
                    }
                }
                if (maxRadius < combatant->obj3D_.GetRadius()) {
                    maxRadius = combatants[i]->obj3D_.GetRadius();
                }
                if (i % 2 != 0) {
                    combatantOffset.x = -combatantOffset.x;
                    approachOffset.x = -approachOffset.x;
                }
                Matrix4x3 offsetRotation = RotationMatrixY(originalTarget->obj3D_.rotation_.y);
                Mat4x3_ApplyToVector(&combatantOffset, &offsetRotation, &combatantOffset);
                Vector3fix goalPosition = combatants[i]->obj3D_.position_;
                Vector3fix originalTargetPosition = originalTarget->obj3D_.position_;
                Vector3fix_Add(&originalTargetPosition, &combatantOffset, &goalPosition);
                Matrix4x3 approachRotation = RotationMatrixY(originalTarget->obj3D_.rotation_.y);
                Mat4x3_ApplyToVector(&approachOffset, &approachRotation, &approachOffset);
                Vector3fix startPosition;
                Vector3fix_Add(&goalPosition, &approachOffset, &startPosition);
                Vector3fix direction;
                Vector3fix_Subtract(&goalPosition, &startPosition, &direction);
                Vector3fix_Normalize(&direction, &direction);
                int angle = fix32_Atan2(direction.x, direction.z);
                combatants[i]->obj3D_.position_ = startPosition;
                SetFacingInstantly_02033874((Struct_02033834*)combatants[i], angle);
                struct Struct_ov025_021dcf14_5 motion;
                ClearCombatantMotion_ov025_021de110(&motion);
                motion.motionType_0_ = 0;
                motion.combatantIndex_8_ = ((short*)(battleScene + Enum_ov025_021dcf14_28400))[i];
                motion.durationMs_a_ = 0x96;
                motion.goalPosition_c_ = goalPosition;
                QueueCombatantMotion_ov025_021eee48((Struct_ov025_021dcf14_7*)(battleScene + Enum_ov025_021dcf14_2864), (Struct_ov025_021dcf14_8*)&motion);
                combatants[i]->obj3D_.MaybeSetRegularAnimation(data_ov025_021ef460, 0);
                PauseMovementUpdate_02033fcc((Struct_02033fcc*)combatants[i]);
            }
        }

        int maxHeight = 0;
        for (int i = 0; i < *(short*)(battleScene + Enum_ov025_021dcf14_28410); i++) {
            GameObject* combatant = gameState->GetCombatantByIndex(((short*)(battleScene + Enum_ov025_021dcf14_28400))[i]);
            if (combatant && maxHeight < combatant->obj3D_.GetHeight()) {
                maxHeight = combatant->obj3D_.GetHeight();
            }
        }
        if (maxHeight >= 0x1800) {
            float zoomFactor = 1.0f + 0.8f * (maxHeight / 4096.0f - 1.5f) / 2.5f;
            if (zoomFactor >= 1.8f) {
                zoomFactor = 1.8f;
            }
            Vector3fix orbit = *(Vector3fix*)(battleScene + Enum_ov025_021dcf14_3208);
            orbit.z = (int)(4096.0f * (orbit.z / 4096.0f * zoomFactor));
            SetCameraOrbitFromArray_0202e694(battleScene + Enum_ov025_021dcf14_3096, (int*)&orbit);
        }
        inline_ov025_021dcf14_2(battleScene, 2, 0x9b);
    } else if (battleScene[Enum_ov025_021dcf14_28235] == 2) {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        if (deltaTime < TIMER) {
            TIMER -= deltaTime;
        } else {
            TIMER = 0;
            for (int i = 0; i < *(short*)(battleScene + Enum_ov025_021dcf14_28410); i++) {
                combatants[i] = gameState->GetCombatantByIndex(((short*)(battleScene + Enum_ov025_021dcf14_28400))[i]);
            }
            int maxHeight = 0;
            int i;
            for (i = 0; i < *(short*)(battleScene + Enum_ov025_021dcf14_28410); i++) {
                if (combatants[i] == NULL) {
                    continue;
                }
                if (maxHeight < combatants[i]->obj3D_.GetHeight()) {
                    maxHeight = combatants[i]->obj3D_.GetHeight();
                }
                int turnAngle = 0x1922;
                if (i % 2 != 0) {
                    turnAngle = -0x1922;
                }
                int yaw = combatants[i]->obj3D_.rotation_.y;
                SetFacingInstantly_02033874((Struct_02033834*)combatants[i], fix32ReduceAngle0To2Pi(yaw + turnAngle));
                SetMotion_02033b88((Struct_02010604*)combatants[i], 0);
            }
            float zoomFactor = 1.0f;
            if (maxHeight >= 0x1800) {
                zoomFactor = zoomFactor + 0.8f * (maxHeight / 4096.0f - 1.5f) / 2.5f;
                if (zoomFactor >= 1.8f) {
                    zoomFactor = 1.8f;
                }
            }
            Vector3fix orbit = *(Vector3fix*)(battleScene + Enum_ov025_021dcf14_3208);
            fix32_Divide((int)(4096.0f * (6.0f * zoomFactor)), orbit.z);
            TIMER = 0xc8;
            if (battleScene[Enum_ov025_021dcf14_28237] != 0) {
                battleScene[Enum_ov025_021dcf14_28235] = 6;
            } else {
                battleScene[Enum_ov025_021dcf14_28235] = 3;
            }
        }
        if (battleScene[Enum_ov025_021dcf14_28235] == 6) {
            void* action = GetCurrentBattleAction_ov000_02160f20(battleScene);
            struct Struct_ov025_021dcf14_4* actionData =
                FindActionData_02079e2c((char*)GetActionTables_020797dc(), *(short*)action);
            if (actionData && actionData->actionType_19_4_ == 2) {
                struct Struct_ov025_021dcf14_3* target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, currentDeferredCall->entryIndex_c_);
                if (target == NULL) {
                    return 0;
                }
                if (target == NULL) {
                    return 0;
                }
                if (target->redirectKinds_14_[2] != 1 && target->redirectKinds_14_[2] != 2) {
                    unsigned int firstResultTime = *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28556);
                    *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28616) = firstResultTime;
                    if (firstResultTime > 0x9b) {
                        TIMER = firstResultTime - 0x9b;
                    }
                }
            }
        }
    } else if (battleScene[Enum_ov025_021dcf14_28235] == 6) {
        if (*(unsigned short*)(battleScene + Enum_ov025_021dcf14_28270) != 0) {
            return 0;
        }
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        if (deltaTime < TIMER) {
            TIMER -= deltaTime;
        } else {
            GameObject* object = gameState->GetCombatantByIndex(currentDeferredCall->redirectedTargetIndex_18_);
            if (object) {
                ResumeMovementUpdate_02033fdc((Struct_02033fdc*)object);
            }
            void* action = GetCurrentBattleAction_ov000_02160f20(battleScene);
            struct Struct_ov025_021dcf14_2* actor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0);
            if (actor == NULL) {
                return 0;
            }
            if (actor == NULL) {
                return 0;
            }
            struct Struct_ov025_021dcf14_3* target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, currentDeferredCall->entryIndex_c_);
            if (target == NULL) {
                return 0;
            }
            if (target == NULL) {
                return 0;
            }
            int isCounterattack = 0;
            int isReflected = 0;
            if (target->redirectKinds_14_[2] == 3 || target->redirectKinds_14_[2] == 1) {
                if (target->redirectKinds_14_[2] == 1) {
                    isReflected = 1;
                } else {
                    isCounterattack = 1;
                }
                currentDeferredCall->entryKind_4_ = 2;
            }
            if (!isCounterattack && actor->resultCounts_26_[4] != 0) {
                battleScene[Enum_ov025_021dcf14_28238] = 6;
            }
            func_ov025_021d8bfc(battleScene, (Struct_ov025_021d8bfc*)currentDeferredCall);
            if (battleScene[Enum_ov025_021dcf14_30533] != target->combatantIndices_e_[1] || battleScene[Enum_ov025_021dcf14_30534] != target->combatantIndices_e_[0]) {
                int messageId = 0x7f;
                int isOriginalTargetPartyMember = 0;
                if (target->combatantIndices_e_[0] >= 0 && target->combatantIndices_e_[0] <= 3) {
                    isOriginalTargetPartyMember = 1;
                }
                if (isOriginalTargetPartyMember) {
                    messageId = 0x7e;
                }
                InsertBattleMessage_ov025_021ed444(battleScene + Enum_ov025_021dcf14_2192, messageId, target->combatantIndices_e_[0], 0, 0, target->combatantIndices_e_[1], 0);
                battleScene[Enum_ov025_021dcf14_30533] = target->combatantIndices_e_[1];
                battleScene[Enum_ov025_021dcf14_30534] = target->combatantIndices_e_[0];
            }
            if (isCounterattack || isReflected) {
                ShakeCamera_0202ea10((unsigned char*)(battleScene + Enum_ov025_021dcf14_3096), 0xcc, 0x1f4);
                StartSlowMotion_ov000_02163440(battleScene, 0x199, 0x1f4, 0x64);
                if (isReflected) {
                    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x43, 0);
                }
            }
            currentDeferredCall->entryKind_4_ = 1;
            if (battleScene[Enum_ov025_021dcf14_28237] <= ++battleScene[Enum_ov025_021dcf14_28236]) {
                TIMER = 0x64;
                if (isCounterattack) {
                    TIMER = 0x96;
                }
                battleScene[Enum_ov025_021dcf14_28235] = 3;
            } else {
                TIMER = 0x12c;
                if (*(unsigned short*)action == 1 || *(unsigned short*)action == 2 || *(unsigned short*)action == 0xdb) {
                    int i;
                    for (i = 0; i < 3; i++) {
                        int hasFlaggedResult = 0;
                        int j;
                        for (j = 0; j < target->resultCounts_18_[i]; j++) {
                            void* result = GetTargetResult_ov000_0215fff4(target, j, (unsigned char)i);
                            if (result && HasActionResultFlag_ov000_0215fd90(result, 0x2a)) {
                                hasFlaggedResult = 1;
                                TIMER = 0;
                                break;
                            }
                        }
                        if (hasFlaggedResult) {
                            break;
                        }
                    }
                }
            }
        }
    } else if (battleScene[Enum_ov025_021dcf14_28235] == 3) {
        if (battleScene[Enum_ov025_021dcf14_28237] > battleScene[Enum_ov025_021dcf14_28236]) {
            battleScene[Enum_ov025_021dcf14_28235] = 6;
        } else {
            unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
            if (deltaTime < TIMER) {
                TIMER -= deltaTime;
            } else {
                TIMER = 0;
            }
        }
    } else if (battleScene[Enum_ov025_021dcf14_28235] == 4) {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        if (deltaTime < TIMER) {
            TIMER -= deltaTime;
        } else {
            void* action = GetCurrentBattleAction_ov000_02160f20(battleScene);
            struct Struct_ov025_021dcf14_2* actor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0);
            if (actor == NULL) {
                return 0;
            }
            if (actor == NULL) {
                return 0;
            }
            struct Struct_ov025_021dcf14_3* entry = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, currentDeferredCall->entryIndex_c_);
            if (entry == NULL) {
                return 0;
            }
            if (entry == NULL) {
                return 0;
            }
            int isCounterattack = 0;
            int isReflected = 0;
            unsigned char isActorResultPending = 0;
            unsigned short actorCombatantIndex = 0;
            if (entry->redirectKinds_14_[2] == 3) {
                isCounterattack = 1;
            } else if (entry->redirectKinds_14_[2] == 1) {
                isReflected = 1;
            }
            int hasActorResult = 0;
            if (!isCounterattack && !isReflected) {
                int i;
                for (i = 0; i < 6; i++) {
                    if (actor->resultCounts_26_[i] != 0) {
                        hasActorResult = 1;
                        if (i == 4) {
                            actorCombatantIndex = actor->combatantIndex_20_;
                            isActorResultPending = 1;
                            battleScene[Enum_ov025_021dcf14_28238] = 4;
                        }
                    }
                }
            }
            if (!isCounterattack && !isActorResultPending && !isReflected) {
                for (int i = 0; i < *(short*)(battleScene + Enum_ov025_021dcf14_28410); i++) {
                    GameObject* combatant = gameState->GetCombatantByIndex(((short*)(battleScene + Enum_ov025_021dcf14_28400))[i]);
                    if (combatant && !IsCombatantShownIncapacitated_02048c68((unsigned char*)combatant)) {
                        combatants[i] = combatant;
                        if (!hasActorResult && combatants[i]) {
                            combatants[i]->obj3D_.MakeVisible();
                        }
                    }
                }
                for (int i = 0; i < *(short*)(battleScene + Enum_ov025_021dcf14_28410); i++) {
                    int yaw;
                    GameObject* combatant = combatants[i];
                    if (combatant == NULL) {
                        continue;
                    }
                    if (IsCombatantOnBattlefield_02049ee8((unsigned char*)combatant) == 0 || IsCombatantShownIncapacitated_02048c68((unsigned char*)combatant) != 0) {
                        combatant->obj3D_.TransitionInheritedAlpha(0, 0x12c);
                        int isPartyMember = 0;
                        if (combatant->obj3D_.unknown_4_ >= 0 && combatant->obj3D_.unknown_4_ <= 3) {
                            isPartyMember = 1;
                        }
                        if (isPartyMember || IsCombatantShownIncapacitated_02048c68((unsigned char*)combatant)) {
                            func_0204a0c8((unsigned char*)combatant);
                        }
                    } else {
                        Vector3fix stepOffset = data_ov025_021eeee0;
                        stepOffset.x = data_ov025_021eeeec[i];
                        yaw = combatant->obj3D_.rotation_.y;
                        Matrix4x3 rotation = RotationMatrixY(yaw);
                        Mat4x3_ApplyToVector(&stepOffset, &rotation, &stepOffset);
                        Vector3fix position = combatant->obj3D_.position_;
                        Vector3fix stepPosition;
                        Vector3fix_Add(&position, &stepOffset, &stepPosition);
                        struct Struct_ov025_021dcf14_5 motion;
                        ClearCombatantMotion_ov025_021de110(&motion);
                        motion.motionType_0_ = 1;
                        motion.combatantIndex_8_ = currentDeferredCall->redirectedTargetIndex_18_;
                        motion.durationMs_a_ = 0x64;
                        motion.goalAngle_c_ = fix32ReduceAngle0To2Pi(yaw + data_ov025_021eeef8[i]);
                        QueueCombatantMotion_ov025_021eee48((Struct_ov025_021dcf14_7*)(battleScene + Enum_ov025_021dcf14_2864), (Struct_ov025_021dcf14_8*)&motion);
                        ClearCombatantMotion_ov025_021de110(&motion);
                        motion.motionType_0_ = 0;
                        motion.combatantIndex_8_ = ((short*)(battleScene + Enum_ov025_021dcf14_28400))[i];
                        motion.durationMs_a_ = 0x12c;
                        motion.goalPosition_c_ = stepPosition;
                        QueueCombatantMotion_ov025_021eee48((Struct_ov025_021dcf14_7*)(battleScene + Enum_ov025_021dcf14_2864), (Struct_ov025_021dcf14_8*)&motion);
                        combatants[i]->obj3D_.MaybeSetRegularAnimation(data_ov025_021ef460, 0);
                        PauseMovementUpdate_02033fcc((Struct_02033fcc*)combatants[i]);
                    }
                }
                battleScene[Enum_ov025_021dcf14_28238] = 0;
                inline_ov025_021dcf14_2(battleScene, 5, 0x12c);
            } else {
                SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 4, 0);
                GameObject* focusedCombatant = NULL;
                int targetCombatantIndex = GetLatestTargetCombatantIndex_ov000_0215ffa0(entry);
                if (isCounterattack || isReflected) {
                    if (!func_ov025_021dce7c((unsigned char*)battleScene, (Struct_ov025_021dce7c*)action, targetCombatantIndex)) {
                        AimBattleCameraAtCombatant_ov000_0216df00(battleScene + Enum_ov025_021dcf14_3096, targetCombatantIndex, 0, 0, 1.8f);
                    }
                    focusedCombatant = gameState->GetCombatantByIndex(targetCombatantIndex);
                } else if (isActorResultPending) {
                    AimBattleCameraAtCombatant_ov000_0216df00(battleScene + Enum_ov025_021dcf14_3096, actorCombatantIndex, 0, 0, 1.8f);
                    focusedCombatant = gameState->GetCombatantByIndex(actorCombatantIndex);
                    currentDeferredCall->entryKind_4_ = 0;
                }
                focusedCombatant->obj3D_.MakeVisible();
                if (isReflected) {
                    int targetCombatantIndex = GetLatestTargetCombatantIndex_ov000_0215ffa0(entry);
                    struct Struct_ov025_021dcf14_6 resultDisplay = inline_ov025_021dcf14_3(battleScene);
                    void* effectManager = GetEffectManager_02057924();
                    struct EffectParams_02078398_2 params;
                    InitEffectParams_02078484(&params);
                    params.parentObjectIndex_14_ = targetCombatantIndex;
                    if (resultDisplay.effectPositionFlags_28_ & 1) {
                        params.unknown_2c_.y += focusedCombatant->obj3D_.GetHeight() / 2;
                    }
                    PlayEffect_02057fb4(effectManager, resultDisplay.effectId_20_, &params);
                    PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, *(short*)(battleScene + Enum_ov025_021dcf14_28570), 0);
                }
                if (!isReflected) {
                    if (isCounterattack) {
                        currentDeferredCall->entryKind_4_ = 3;
                    }
                    func_ov025_021d8bfc(battleScene, (Struct_ov025_021d8bfc*)currentDeferredCall);
                    currentDeferredCall->entryKind_4_ = 1;
                    if (battleScene[Enum_ov025_021dcf14_28237] <= ++battleScene[Enum_ov025_021dcf14_28236]) {
                        battleScene[Enum_ov025_021dcf14_28238] = 0;
                        inline_ov025_021dcf14_2(battleScene, 5, 1000);
                    }
                } else {
                    unsigned int firstResultTime = *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28556);
                    *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28616) = firstResultTime;
                    battleScene[Enum_ov025_021dcf14_28238] = 0;
                    inline_ov025_021dcf14_2(battleScene, 7, firstResultTime);
                }
            }
        }
    } else if (battleScene[Enum_ov025_021dcf14_28235] == 7) {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        if (deltaTime < TIMER) {
            TIMER -= deltaTime;
        } else {
            struct Struct_ov025_021dcf14_3* entry =
                GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)GetCurrentBattleAction_ov000_02160f20(battleScene), currentDeferredCall->entryIndex_c_);
            if (entry == NULL) {
                return 0;
            }
            if (entry == NULL) {
                return 0;
            }
            int targetCombatantIndex = GetLatestTargetCombatantIndex_ov000_0215ffa0(entry);
            func_ov025_021eabd0(battleScene + Enum_ov025_021dcf14_680, inline_ov000_02169850(targetCombatantIndex));
            func_ov025_021d8bfc(battleScene, (Struct_ov025_021d8bfc*)currentDeferredCall);
            QueueDefeatMessages_ov025_021ead5c(battleScene + Enum_ov025_021dcf14_680, inline_ov000_02169850(targetCombatantIndex));
            inline_ov025_021dcf14_2(battleScene, 5, 1000);
        }
    } else if (battleScene[Enum_ov025_021dcf14_28235] == 5) {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        if (deltaTime < TIMER) {
            TIMER -= deltaTime;
        } else {
            TIMER = 0;
            for (int i = 0; i < battleScene[Enum_ov025_021dcf14_28237]; i++) {
                GameObject* object = gameState->GetCombatantByIndex(((struct Struct_ov025_021dcf14*)(battleScene + Enum_ov025_021dcf14_28240))[i].redirectedTargetIndex_18_);
                if (object) {
                    ResumeMovementUpdate_02033fdc((Struct_02033fdc*)object);
                }
                ((struct Struct_ov025_021dcf14*)(battleScene + Enum_ov025_021dcf14_28240))[i].redirectedTargetIndex_18_ = -1;
                ((struct Struct_ov025_021dcf14*)(battleScene + Enum_ov025_021dcf14_28240))[i].originalTargetIndex_1a_ = -1;
            }
            battleScene[Enum_ov025_021dcf14_28237] = 0;
            battleScene[Enum_ov025_021dcf14_28235] = 0;
        }
    }
    return 0;
}

// USA: ClearCombatantMotion_ov025_021de110
extern "C" ARM void ClearCombatantMotion_ov025_021de110(void* motion) {
    *(int*)((char*)motion + 0x0) = 0;
    *(int*)((char*)motion + 0x4) = 0;
    *(int*)((char*)motion + 0x18) = 0;
}

struct Struct_ov025_021de124 {
    unsigned short actionId_0_;
    char unknown_2_[7];
    unsigned char targetCount_9_;
};

struct Struct_ov025_021de124_2 {
    struct Struct_ov025_021de124* pAction_0_;
    int entryKind_4_;
    char unknown_8_[4];
    int entryIndex_c_;
    char unknown_10_[8];
    unsigned short elapsedTime_18_;
    unsigned short remainingDelay_1a_;
};

struct Struct_ov025_021de124_3 {
    char unknown_0_[0x2c];
    unsigned short effectTransformFlags_2c_;
    short unknown_2e_;
    short unknown_30_;
    char unknown_32_[6];
    unsigned char scaleMode_38_;
};

extern "C" void ResetBattleCamera_ov000_0216d370(void* camera, int resetRoll, int resetFieldOfView, int resetTurns);
extern "C" void AimBattleCameraAtCombatant_ov000_0216df00(void* camera, int combatantIndex, int isReframeForced, int partyTargetDrop, float partyDistanceScale);
extern "C" void AimBattleCameraAtObjects_ov000_0216dbf0(void* camera, int* objectIndices, int objectCount, int isHighView);
extern "C" void* GetCurrentBattleAction_ov000_02160f20(void* battleScene);
extern "C" void SetObjectsVisibleBySelector_ov000_021626a0(void* battleScene, int selector, int isVisible);
extern "C" void PlaceAllCombatantsOnCells_ov000_02167f10(void* battleScene);
extern "C" int InsertBattleMessage_ov025_021ed444(void* messageQueue, int messageId, int targetIndex, int messageKind, int result, short actorIndex, unsigned short waitTime);
extern "C" int func_ov025_021ed564(void* arg0, int arg1, int arg2, int arg3, int arg4, short arg5, unsigned short arg6);
extern "C" void StartSlowMotion_ov000_02163440(void* battleScene, short slowMotionSpeed, unsigned short slowMotionTime, unsigned short slowMotionDelay);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" int func_ov000_0215ff80(char*, int);
extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" int GetLatestTargetCombatantIndex_ov000_0215ffa0(void* entry);
extern "C" void func_ov025_021eabd0(void* arg0, bool arg1);
extern "C" void QueueDefeatMessages_ov025_021ead5c(void* bactResources, bool isPartySide);
extern "C" void func_ov025_021ed344(void* arg0, int arg1);
extern "C" int IsBattleMessageQueueIdle_ov025_021ed2f4(void* messageQueue);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void CloseMessageWindow_02043124(int window);
extern "C" void* GetEffectManager_02057924(void);
extern "C" void InitEffectParams_02078484(struct EffectParams_02078398_2* params);
extern "C" short GetDampedEnemySizeScale_ov000_0216352c(int combatantIndex, float threshold, float excessScale);
extern "C" int func_ov000_021635e4(int arg0, int arg1);

extern Vector3fix data_ov025_021eef04;
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

#undef TIMER
#define TIMER (inline_ov025_021dcf14().reflectTimer_6_)

static inline int inline_ov025_021de124(void* arg0) {
    return func_ov000_0215ff80((char*)arg0, 0) >= 0 && func_ov000_0215ff80((char*)arg0, 0) <= 3;
}

static inline int inline_ov025_021dfbfc(int arg0) {
    return arg0 >= 0xc0 && arg0 <= 0xc7;
}

// USA: UpdateReflectSequence_ov025_021de124
extern "C" ARM int UpdateReflectSequence_ov025_021de124(unsigned char* battleScene) {
    GameState* gameState = GameState::GetInstance();
    struct Struct_ov025_021de124* action;
    struct Struct_ov025_021de124_2* currentDeferredCall;

    if (battleScene[Enum_ov025_021dcf14_28414] != 0) {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        struct Struct_ov025_021de124_2* deferredCall = (struct Struct_ov025_021de124_2*)(battleScene + Enum_ov025_021dcf14_28424);
        for (int i = 0; i < battleScene[Enum_ov025_021dcf14_28416]; i++, deferredCall++) {
            if (deltaTime < deferredCall->remainingDelay_1a_) {
                deferredCall->remainingDelay_1a_ -= deltaTime;
            } else {
                deferredCall->remainingDelay_1a_ = 0;
            }
            deferredCall->elapsedTime_18_ += deltaTime;
        }
    }

    if (battleScene[Enum_ov025_021dcf14_28414] == 0) {
        return 0;
    }
    currentDeferredCall = (struct Struct_ov025_021de124_2*)(battleScene + Enum_ov025_021dcf14_28424) + battleScene[Enum_ov025_021dcf14_28415];

    if (battleScene[Enum_ov025_021dcf14_28414] == 1) {
        action = currentDeferredCall->pAction_0_;
        struct Struct_ov025_021dcf14_3* target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, currentDeferredCall->entryIndex_c_);
        int intervalCount = action->targetCount_9_ - 1;
        if (intervalCount <= 0) {
            intervalCount = 1;
        }
        *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28616) = *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28556);
        if (action->targetCount_9_ > 1) {
            if (*(unsigned int*)(battleScene + Enum_ov025_021dcf14_28556) > *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28548)) {
                *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28616) = *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28556) - *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28548);
            }
        }
        *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28620) = *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28548) / intervalCount;
        *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28612) = 0;
        if (*(unsigned int*)(battleScene + Enum_ov025_021dcf14_28620) > *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28616)) {
            *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28612) = *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28620) - *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28616);
        }
        if (!(battleScene[Enum_ov025_021dcf14_3640] != 0 && action->actionId_0_ != 0x246 && action->actionId_0_ != 0x30d)
            && !(action->actionId_0_ == 0x30f || action->actionId_0_ == 0x243)) {
            ResetBattleCamera_ov000_0216d370(battleScene + Enum_ov025_021dcf14_3096, 0, 1, 1);
            AimBattleCameraAtCombatant_ov000_0216df00(battleScene + Enum_ov025_021dcf14_3096, target->combatantIndices_e_[0], 0, 0, 1.8f);
            SetCombatantsOpaque_ov000_02163a7c((BattleScene_ov000_02163a7c*)battleScene);
            SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 4, 0);
            GameObject* combatant = gameState->GetCombatantByIndex(target->combatantIndices_e_[0]);
            if (combatant) {
                combatant->obj3D_.MakeVisible();
            }
        }
        battleScene[Enum_ov025_021dcf14_28414] = 2;
    } else if (battleScene[Enum_ov025_021dcf14_28414] == 2) {
        action = currentDeferredCall->pAction_0_;
        int entryIndex = currentDeferredCall->entryIndex_c_;
        int isReflected = 0;
        TIMER = 0;
        struct Struct_ov025_021dcf14_3* target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, entryIndex);
        for (int i = 1; i < target->indexCount_17_; i++) {
            if (target->redirectKinds_14_[i] == 1 || target->redirectKinds_14_[i] == 2) {
                isReflected = 1;
            }
        }
        int effectCombatantIndex = target->combatantIndices_e_[0];
        if (target->indexCount_17_ > 1) {
            if (target->redirectKinds_14_[1] == 8 || target->redirectKinds_14_[1] == 7 || target->redirectKinds_14_[1] == 6) {
                effectCombatantIndex = target->combatantIndices_e_[1];
            }
        }
        GameObject* effectCombatant = gameState->GetCombatantByIndex(effectCombatantIndex);
        if (effectCombatant && !isReflected) {
            void* effectManager = GetEffectManager_02057924();
            struct EffectParams_02078398_2 effectParams;
            InitEffectParams_02078484(&effectParams);
            effectParams.parentObjectIndex_14_ = effectCombatantIndex;
            if (*(unsigned int*)(battleScene + Enum_ov025_021dcf14_28576) & 1) {
                effectParams.unknown_2c_.y += effectCombatant->obj3D_.GetHeight() / 2;
            }
            PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, *(short*)(battleScene + Enum_ov025_021dcf14_28570), 0);
            PlayEffect_02057fb4(effectManager, *(short*)(battleScene + Enum_ov025_021dcf14_28568), &effectParams);
            TIMER = *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28616);
        }
        battleScene[Enum_ov025_021dcf14_28414] = 3;
    } else if (battleScene[Enum_ov025_021dcf14_28414] == 3) {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        if (deltaTime < TIMER) {
            TIMER -= deltaTime;
        } else {
            struct Struct_ov025_021de124* deferredAction = currentDeferredCall->pAction_0_;
            struct Struct_ov025_021dcf14_3* target;
            int isReflected = 0;
            int isCovered;
            int entryIndex = currentDeferredCall->entryIndex_c_;
            TIMER = 0;
            target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)deferredAction, entryIndex);
            int i = 1;
            isCovered = 0;
            for (; i < target->indexCount_17_; i++) {
                if (target->redirectKinds_14_[i] == 8 || target->redirectKinds_14_[i] == 7 || target->redirectKinds_14_[i] == 6) {
                    isCovered = 1;
                }
                if (target->redirectKinds_14_[i] == 1 || target->redirectKinds_14_[i] == 2) {
                    currentDeferredCall->entryKind_4_ = 2;
                    isReflected = 1;
                    break;
                }
            }
            func_ov025_021d8bfc(battleScene, (Struct_ov025_021d8bfc*)currentDeferredCall);
            if (isCovered) {
                int messageId = 0x7f;
                int isCoveringPartyMember = 0;
                if (target->combatantIndices_e_[1] >= 0 && target->combatantIndices_e_[1] <= 3) {
                    isCoveringPartyMember = 1;
                }
                if (isCoveringPartyMember) {
                    messageId = 0x7e;
                }
                unsigned short queuedMessageId = messageId;
                if (func_ov025_021ed564(battleScene + Enum_ov025_021dcf14_2192, queuedMessageId, target->combatantIndices_e_[0], 0, 0, target->combatantIndices_e_[1], 0) < 0) {
                    InsertBattleMessage_ov025_021ed444(battleScene + Enum_ov025_021dcf14_2192, queuedMessageId, target->combatantIndices_e_[0], 0, 0, target->combatantIndices_e_[1], 0);
                }
            }
            battleScene[Enum_ov025_021dcf14_28415]++;
            battleScene[Enum_ov025_021dcf14_28414] = 4;
            TIMER = *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28612);
            if (isReflected) {
                if (battleScene[Enum_ov025_021dcf14_3640] != 2) {
                    StartSlowMotion_ov000_02163440(battleScene, 0xcc, 0xc8, 0x64);
                }
                PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x43, 0);
                TIMER = *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28612) + 0x1f4;
            }
            if (deferredAction->targetCount_9_ <= battleScene[Enum_ov025_021dcf14_28415]) {
                battleScene[Enum_ov025_021dcf14_28417] = 1;
                bool isTargetPartyMember = inline_ov025_021de124(target);
                struct Struct_ov025_021de124* currentAction = (struct Struct_ov025_021de124*)GetCurrentBattleAction_ov000_02160f20(GetBattleScene_ov000_02160130());
                int sameSideTargetIndex = -1;
                for (int j = 0; j < currentAction->targetCount_9_; j++) {
                    struct Struct_ov025_021dcf14_3* candidateTarget = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)currentAction, j);
                    if (candidateTarget == 0) {
                        continue;
                    }
                    int candidateIndex = GetLatestTargetCombatantIndex_ov000_0215ffa0(candidateTarget);
                    if (isTargetPartyMember) {
                        int isCandidatePartyMember = candidateIndex >= 0 && candidateIndex <= 3;
                        if (isCandidatePartyMember) {
                            sameSideTargetIndex = candidateIndex;
                            break;
                        }
                    } else {
                        int isCandidatePartyMember = candidateIndex >= 0 && candidateIndex <= 3;
                        if (!isCandidatePartyMember) {
                            sameSideTargetIndex = candidateIndex;
                            break;
                        }
                    }
                }
                if (sameSideTargetIndex >= 0) {
                    func_ov025_021eabd0(battleScene + Enum_ov025_021dcf14_680, isTargetPartyMember);
                    QueueDefeatMessages_ov025_021ead5c(battleScene + Enum_ov025_021dcf14_680, isTargetPartyMember);
                    func_ov025_021ed344(battleScene + Enum_ov025_021dcf14_2192, 0);
                }
                TIMER = 0x5dc;
            }
        }
    } else if (battleScene[Enum_ov025_021dcf14_28414] == 4) {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        if (deltaTime < TIMER) {
            TIMER -= deltaTime;
        } else {
            TIMER = 0;
            if (IsBattleMessageQueueIdle_ov025_021ed2f4(battleScene + Enum_ov025_021dcf14_2192)) {
                if (battleScene[Enum_ov025_021dcf14_28416] > battleScene[Enum_ov025_021dcf14_28415]) {
                    battleScene[Enum_ov025_021dcf14_28414] = 2;
                }
                if (battleScene[Enum_ov025_021dcf14_28417] == 1) {
                    battleScene[Enum_ov025_021dcf14_28414] = 5;
                    battleScene[Enum_ov025_021dcf14_28417] = 0;
                    battleScene[Enum_ov025_021dcf14_28415] = 0;
                }
            }
        }
    } else if (battleScene[Enum_ov025_021dcf14_28414] == 5) {
        if (!IsBattleMessageQueueIdle_ov025_021ed2f4(battleScene + Enum_ov025_021dcf14_2192)) {
            return 1;
        }
        CloseMessageWindow_02043124(GetMessageWindow_020421a0());
        SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 4, 0);
        GameObject* reflectTarget = gameState->GetCombatantByIndex(*(short*)(battleScene + Enum_ov025_021dcf14_28412));
        if (reflectTarget) {
            reflectTarget->obj3D_.MakeVisible();
        }
        action = currentDeferredCall->pAction_0_;
        struct Struct_ov025_021dcf14_4* actionData =
            FindActionData_02079e2c((char*)GetActionTables_020797dc(), *(short*)action);
        int isSpell = 0;
        int isKazammle = 0;
        int isKaboomle = 0;
        if (actionData) {
            if (actionData->actionType_19_4_ == 2) {
                isSpell = 1;
            }
        }
        if (action->actionId_0_ == 0x246 || action->actionId_0_ == 0x30d) {
            isKazammle = 1;
        }
        if (action->actionId_0_ == 0x30f || action->actionId_0_ == 0x243) {
            isKaboomle = 1;
        }
        void* effectManager = GetEffectManager_02057924();
        struct EffectParams_02078398_2 effectParams;
        InitEffectParams_02078484(&effectParams);
        if (isKazammle || (battleScene[Enum_ov025_021dcf14_3640] != 3 && isSpell != 0 && isKaboomle == 0)) {
            ResetBattleCamera_ov000_0216d370(battleScene + Enum_ov025_021dcf14_3096, 1, 1, 1);
            if (!func_ov025_021dce7c((unsigned char*)battleScene, (Struct_ov025_021dce7c*)action, *(short*)(battleScene + Enum_ov025_021dcf14_28412))) {
                AimBattleCameraAtCombatant_ov000_0216df00(battleScene + Enum_ov025_021dcf14_3096, *(short*)(battleScene + Enum_ov025_021dcf14_28412), 0, 0, 1.8f);
            }
            effectParams.parentObjectIndex_14_ = *(short*)(battleScene + Enum_ov025_021dcf14_28412);
            if (*(unsigned int*)(battleScene + Enum_ov025_021dcf14_28576) & 1) {
                effectParams.unknown_2c_.y += reflectTarget->obj3D_.GetHeight() / 2;
            }
            struct Struct_ov025_021de124_3* resultDisplay;
            int reflectTargetIndex = *(short*)(battleScene + Enum_ov025_021dcf14_28412);
            int isReflectTargetEnemy = 0;
            if (reflectTargetIndex >= 0xc0) {
                isReflectTargetEnemy = reflectTargetIndex <= 0xc7;
            }
            if (isReflectTargetEnemy) {
                resultDisplay = (struct Struct_ov025_021de124_3*)(battleScene + Enum_ov025_021dcf14_28536);
                if (resultDisplay->effectTransformFlags_2c_ & 1) {
                    int scale = 0x1000;
                    switch (resultDisplay->scaleMode_38_) {
                    case 0:
                        scale = GetDampedEnemySizeScale_ov000_0216352c(reflectTargetIndex, resultDisplay->unknown_2e_ / 4096.0f, resultDisplay->unknown_30_ / 4096.0f);
                        break;
                    case 1:
                        scale = func_ov000_021635e4(reflectTargetIndex, (unsigned char)resultDisplay->unknown_2e_);
                        if (resultDisplay->unknown_30_ <= scale) {
                            scale = resultDisplay->unknown_30_;
                        }
                        break;
                    }
                    Vector3fix scaleVector;
                    scaleVector.x = scale;
                    scaleVector.y = scale;
                    scaleVector.z = scale;
                    effectParams.unknown_44_ = scaleVector;
                }
            }
            PlayEffect_02057fb4(effectManager, *(short*)(battleScene + Enum_ov025_021dcf14_28568), &effectParams);
            if (*(short*)(battleScene + Enum_ov025_021dcf14_28570) != -1) {
                PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, *(short*)(battleScene + Enum_ov025_021dcf14_28570), 0);
            } else if (*(unsigned short*)(battleScene + Enum_ov025_021dcf14_28420) != -1) {
                PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, *(unsigned short*)(battleScene + Enum_ov025_021dcf14_28420), 0);
            }
            TIMER = *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28616);
        } else if (battleScene[Enum_ov025_021dcf14_3640] == 3 || isSpell == 0 || isKaboomle != 0) {
            int reflectTargetIndex;
            ResetBattleCamera_ov000_0216d370(battleScene + Enum_ov025_021dcf14_3096, 1, 1, 1);
            reflectTargetIndex = *(short*)(battleScene + Enum_ov025_021dcf14_28412);
            if (isSpell) {
                AimBattleCameraAtObjects_ov000_0216dbf0(battleScene + Enum_ov025_021dcf14_3096, &reflectTargetIndex, 1, 1);
            } else {
                AimBattleCameraAtCombatant_ov000_0216df00(battleScene + Enum_ov025_021dcf14_3096, *(short*)(battleScene + Enum_ov025_021dcf14_28412), 0, 0, 1.8f);
            }
            SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 4, 0);
            GameObject* placedTarget = gameState->GetCombatantByIndex(reflectTargetIndex);
            if (placedTarget) {
                PlaceAllCombatantsOnCells_ov000_02167f10(battleScene);
                Vector3fix position = data_ov025_021eef04;
                placedTarget->obj3D_.position_ = position;
                placedTarget->obj3D_.MakeVisible();
            }
            PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, *(unsigned short*)(battleScene + Enum_ov025_021dcf14_28420), 0);
            effectParams.parentObjectIndex_14_ = reflectTargetIndex;
            PlayEffect_02057fb4(effectManager, *(unsigned short*)(battleScene + Enum_ov025_021dcf14_28418), &effectParams);
            TIMER = *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28624);
            if (TIMER == 0) {
                TIMER = 0x1f4;
            }
        }
        battleScene[Enum_ov025_021dcf14_28414] = 6;
    } else if (battleScene[Enum_ov025_021dcf14_28414] == 6) {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        if (deltaTime < TIMER) {
            TIMER -= deltaTime;
        } else {
            struct Struct_ov025_021de124* deferredAction;
            struct Struct_ov025_021dcf14_3* target;
            int reflectTargetIndex, isFirstReflection, i;
            i = 0;
            deferredAction = currentDeferredCall->pAction_0_;
            TIMER = i;
            reflectTargetIndex = -1;
            isFirstReflection = 1;
            for (; i < deferredAction->targetCount_9_; i++) {
                int rowOffset = i * 0x1c;
                target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)deferredAction, *(int*)(battleScene + rowOffset + Enum_ov025_021dcf14_28436));
                for (int j = 1; j < target->indexCount_17_; j++) {
                    if (target->redirectKinds_14_[j] == 1 || target->redirectKinds_14_[j] == 2) {
                        *(int*)(battleScene + Enum_ov025_021dcf14_24576 + rowOffset + Enum_ov025_021dcf14_3852) = 1;
                        if (reflectTargetIndex < 0) {
                            reflectTargetIndex = GetLatestTargetCombatantIndex_ov000_0215ffa0(target);
                        }
                        if (isFirstReflection) {
                            bool isReflectTargetPartyMember = inline_ov000_02169850(reflectTargetIndex);
                            func_ov025_021eabd0(battleScene + Enum_ov025_021dcf14_680, isReflectTargetPartyMember);
                            isFirstReflection = 0;
                        }
                        func_ov025_021d8bfc(battleScene, (Struct_ov025_021d8bfc*)(battleScene + Enum_ov025_021dcf14_28424 + rowOffset));
                    }
                }
            }
            bool isReflectTargetInParty = inline_ov000_02169850(reflectTargetIndex);
            QueueDefeatMessages_ov025_021ead5c(battleScene + Enum_ov025_021dcf14_680, isReflectTargetInParty);
            TIMER = *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28616);
            battleScene[Enum_ov025_021dcf14_28414] = 8;
        }
    } else if (battleScene[Enum_ov025_021dcf14_28414] == 8) {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        if (deltaTime < TIMER) {
            TIMER -= deltaTime;
        } else {
            TIMER = 0;
            for (int i = 0; i < 4; i++) {
                GameObject* combatant = gameState->GetCombatantByIndex(((short*)(battleScene + Enum_ov025_021dcf14_28602))[i]);
                if (combatant) {
                    ResumeMovementUpdate_02033fdc((Struct_02033fdc*)combatant);
                }
                ((short*)(battleScene + Enum_ov025_021dcf14_28602))[i] = -1;
            }
            GameObject* reflectTarget = gameState->GetCombatantByIndex(*(short*)(battleScene + Enum_ov025_021dcf14_28412));
            if (reflectTarget) {
                ResumeMovementUpdate_02033fdc((Struct_02033fdc*)reflectTarget);
            }
            battleScene[Enum_ov025_021dcf14_28417] = 0;
            battleScene[Enum_ov025_021dcf14_28415] = 0;
            battleScene[Enum_ov025_021dcf14_28414] = 0;
            *(unsigned short*)(battleScene + Enum_ov025_021dcf14_28418) = 0;
            *(unsigned short*)(battleScene + Enum_ov025_021dcf14_28420) = 0xffff;
            *(unsigned int*)(battleScene + Enum_ov025_021dcf14_28624) = 0;
        }
    }
    return 0;
}
