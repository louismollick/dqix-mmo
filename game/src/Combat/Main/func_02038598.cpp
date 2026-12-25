#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/ActorAction.h"
#include "Combat/Main/CopyRecord0200fbb4.h"
#include "World/ZoneObjectResourceLoading.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Input/Input.h"
#include "Resource/GameResources.h"
#include "NitroSDK/Memory.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define data_020efb44 data_020efa34
#define data_020efb4e data_020efa3e
#define data_020efb5a data_020efa4a
#endif

static inline fix32_t inline_02038598(fix32_t arg0, fix32_t arg1) {
    return ((long long)arg0 * arg1 + 0x800LL) >> 12;
}

struct Struct_02038598_6 {
    GameObject gameObject_0_;
#if defined(jpn)
    char unknown_13c_[0x1be - 0x13c];
#else
    char unknown1_13c_[0x1ca - 0x13c];
#endif
    signed char partyLeaderObjectIndex_1ca_;
    char unknown_1cb_[0x252 - 0x1cb];
    unsigned char isControllable_252_;
    unsigned char isControlRequested_253_;
    char unknown_254_[0x26c - 0x254];
    LadderAction_02037d10 ladderAction_26c_;
};
struct Struct_02038598_7 {
    char unknown_0_[2];
    short targetFacing_2_;
    short unknown_4_;
    short moveSpeed_6_;
    short maxMoveSpeed_8_;
    char unknown_a_[0xe0 - 0xb6];
    Struct_02038598 stateFlags_34_;
};
struct Struct_02038598_2 {
    unsigned short zoneId_0_;
    char unknown_2_[2];
    unsigned char unknown_4_;
    char unknown_5_[2];
    unsigned char hasPosition_7_;
    unsigned char unknown_8_;
    unsigned char unknown_9_;
    char unknown_a_;
    signed char unknown_b_;
    unsigned char hasEntrySound_c_;
    char unknown_d_[3];
    Vector3fix position_10_;
    short rotationY_1c_;
    short lastScriptedBattleId_1e_;
    int unknown_20_[4];
    Vector3fix unknown_30_;
    Vector3fix unknown_3c_;
    Vector3fix unknown_48_;
    Vector3fix unknown_54_;
    char unknown_60_[0xa];
    short ladderHeightRatio_6a_;
    short ladderFeatureId_6c_;
    char unknown_6e_[2];
};
struct Struct_02038598_3 {
    char unknown_0_[0x220];
    unsigned char touchStartX_220_;
    unsigned char touchStartY_221_;
    unsigned char touchX_222_;
    unsigned char touchY_223_;
};
struct Struct_02038500;
struct Struct_02033834_2;
struct Struct_02033834;
struct Struct_02018300_3;
struct Struct_02010604;
struct Struct_02033b58;
struct Struct_02033ec8;
struct GlobalFlags_02038598_4 { unsigned int bits_0_; };
struct Queue_02038598_5;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" Zone3D* GetZone3D_02012fe4();
extern "C" void RebuildFieldPartyOrder_ov017_02191108(void*, int, int, int, int);
extern "C" void* func_020d6c00();
extern "C" void SetFacing_02033834(Struct_02033834_2*, int);
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" int SetMotion_02033b88(Struct_02010604*, int);
extern "C" void SetMotionKeepingAnimation_02033b58(Struct_02033b58*, unsigned char);
extern "C" int func_02033ec8(Struct_02033ec8*);
extern "C" void func_02038500(Struct_02038500*, int, int, int);
extern "C" void func_02033e18(void*, int*, short);
extern "C" int GetArrowSprites_ov017_0218d268(void*);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5*, int);
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);
extern "C" void SetGlobalFlags_020466e4(unsigned int*, unsigned int);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char*, int);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2*, QueueNode_0201bdac*);
extern const char data_020efb44[];
extern const char data_020efb4e[];
extern const char data_020efb5a[];

// USA: UpdateLadderAction_02038598
extern "C" ARM void UpdateLadderAction_02038598(Struct_02038598_6* object) {
    GameResources* gameResources;
    Zone3D* zone;
    Struct_02038598_7* objectView;
    struct LadderAction_02037d10* ladderAction;
    unsigned int* globalFlags;
    unsigned char climbDirection;
    Queue_02038598_5* queue;
    gameResources = GetGameResources();
    queue = (Queue_02038598_5*)gameResources->unknown_ptr_array_36fc[0];
    zone = GetZone3D_02012fe4();
    objectView = (Struct_02038598_7*)object->gameObject_0_.unk_ac;
    ladderAction = &object->ladderAction_26c_;
    globalFlags = (unsigned int*)func_020d6c00();

    if (object->gameObject_0_.obj3D_.unknown_4_ != object->partyLeaderObjectIndex_1ca_) return;
    if (ladderAction->isOnLadder_0_ == 0) return;

    unsigned char phase = ladderAction->phase_1_;

    if (phase == 0) {
        Struct_020134e0::Struct_02018300* entryFeature = (ladderAction->isEnteredAtTop_3_ == 0) ? ladderAction->pBottomFeature_58_ : ladderAction->pTopFeature_5c_;
        Vector3fix direction;
        Vector3fix_Subtract(&entryFeature->center_8_.unknown1_0_, &object->gameObject_0_.obj3D_.position_, &direction);
        Vector3fix_Normalize(&direction, &direction);
        int angle = fix32ReduceAngle0To2Pi(fix32_Atan2(direction.x, direction.z));
        SetFacing_02033834((struct Struct_02033834_2*)object, angle);
        DisablePlayerControl_020397cc((struct Struct_02018300_3*)object, 1);
        objectView->stateFlags_34_.isOnLadder_0_0_ = 1;
        object->gameObject_0_.obj3D_.EnableFlag(0x180);
        SetMotion_02033b88((struct Struct_02010604*)object, 0);
        ladderAction->shadowY_4c_ = ladderAction->pBottomFeature_58_->center_8_.unknown1_0_.y;
        ladderAction->shadowAlpha_50_ = zone->substruct_c_.unknown_30_;
        if (fix32abs(objectView->targetFacing_2_) - angle >= 0x333) goto Exit;
        QueueLadderActionPacket_ov017_021d3f00(ladderAction, 0, 0);
        ladderAction->phase_1_ = 1;
        ladderAction->fromPosition_24_.unknown1_0_ = object->gameObject_0_.obj3D_.position_;
        if (ladderAction->isEnteredAtTop_3_ == 0) {
            object->gameObject_0_.obj3D_.MaybeSetRegularAnimation(data_020efb44, 1);
            goto Exit;
        }
        if (ladderAction->isEnteredAtTop_3_ != 1) goto Exit;
        object->gameObject_0_.obj3D_.MaybeSetRegularAnimation(data_020efb44, 1);
        goto Exit;
    }

    if (phase == 1) {
        SetFacing_02033834((struct Struct_02033834_2*)object, ladderAction->facing_6_);
        DisablePlayerControl_020397cc((struct Struct_02018300_3*)object, 1);
        int normalizedAnimationTime = object->gameObject_0_.obj3D_.normalizedAnimationTime_;

        if (ladderAction->isEnteredAtTop_3_ == 0) {
            if (!object->gameObject_0_.obj3D_.HasAnimationStopped()) {
                object->gameObject_0_.obj3D_.AdvanceAnimations();
            }
            if (!object->gameObject_0_.obj3D_.HasAnimationStopped()) {
                object->gameObject_0_.obj3D_.AdvanceAnimations();
            }
        }

        if (ladderAction->isEnteredAtTop_3_ == 1) {
            int zoneShadowAlpha = zone->substruct_c_.unknown_30_;
            int alphaFade = (int)(((float)normalizedAnimationTime / 4096.0f) * (float)(unsigned int)zoneShadowAlpha);
            ladderAction->shadowAlpha_50_ = zoneShadowAlpha - (alphaFade << 2);
            if (ladderAction->shadowAlpha_50_ < 0) ladderAction->shadowAlpha_50_ = 0;
        }

        Vector3fix position;
        Vector3fix targetPosition;
        if (ladderAction->isEnteredAtTop_3_ == 0) {
            func_02038500((Struct_02038500*)&targetPosition, ladderAction->bottomCenter_c_.unknown_0_[0], ladderAction->bottomCenter_c_.unknown_0_[1] + 0x51, ladderAction->bottomCenter_c_.unknown_0_[2]);
        } else if (ladderAction->isEnteredAtTop_3_ == 1) {
            func_02038500((Struct_02038500*)&targetPosition, ladderAction->loweredTopCenter_18_.unknown_0_[0], ladderAction->loweredTopCenter_18_.unknown_0_[1] - 0xa3, ladderAction->loweredTopCenter_18_.unknown_0_[2]);
        }

        if (!object->gameObject_0_.obj3D_.HasAnimationStopped()) {
            int deltaZ = targetPosition.z - ladderAction->fromPosition_24_.unknown_0_[2];
            int deltaY = targetPosition.y - ladderAction->fromPosition_24_.unknown_0_[1];
            int deltaX = targetPosition.x - ladderAction->fromPosition_24_.unknown_0_[0];
            int offsetZ = inline_02038598(deltaZ, normalizedAnimationTime);
            int offsetY = inline_02038598(deltaY, normalizedAnimationTime);
            int offsetX = inline_02038598(deltaX, normalizedAnimationTime);
            func_02038500((Struct_02038500*)&position, ladderAction->fromPosition_24_.unknown_0_[0] + offsetX, ladderAction->fromPosition_24_.unknown_0_[1] + offsetY, ladderAction->fromPosition_24_.unknown_0_[2] + offsetZ);
            object->gameObject_0_.obj3D_.position_ = position;
        }

        if (object->gameObject_0_.obj3D_.HasAnimationStopped()) {
            func_02038500((Struct_02038500*)&position, targetPosition.x, targetPosition.y, targetPosition.z);
            object->gameObject_0_.obj3D_.position_ = position;
            ladderAction->phase_1_ = 2;
            object->gameObject_0_.obj3D_.MaybeSetRegularAnimation(data_020efb4e, 0);
            goto Exit;
        }

        QueueLadderActionPacket_ov017_021d3f00(ladderAction, 0, 0);
        goto Exit;
    }

    if (phase == 2) {
        ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)globalFlags, 0x400);
        SetFacingInstantly_02033874((struct Struct_02033834*)object, ladderAction->facing_6_);
        DisablePlayerControl_020397cc((struct Struct_02018300_3*)object, 1);

        Vector3fix position = object->gameObject_0_.obj3D_.position_;
        Vector3fix touchStart, drag;

        GameResources* gameResources = GetGameResources();
        Struct_02038598_3* arrowSprites = (Struct_02038598_3*)GetArrowSprites_ov017_0218d268(gameResources);

        climbDirection = 0;
        if (g_keyManager.IsDownHeld()) {
            climbDirection = 1;
        } else if (g_keyManager.IsUpHeld()) {
            climbDirection = 2;
        }

        if ((unsigned int)g_touchInput.timeHeld_ > 5) {
            fix32_t fixedTouchX = arrowSprites->touchX_222_ << 12;
            int touchStartX = arrowSprites->touchStartX_220_;
            int touchStartY = arrowSprites->touchStartY_221_;
            fix32_t fixedTouchY = arrowSprites->touchY_223_ << 12;
            drag.x = fixedTouchX;
            drag.y = fixedTouchY;
            drag.z = 0;
            touchStart.x = touchStartX << 12;
            touchStart.y = touchStartY << 12;
            touchStart.z = 0;
            Vector3fix_Subtract(&drag, &touchStart, &drag);
            if (Vector3fix_Length(&drag) >= 0x8000) {
                Vector3fix_Normalize(&drag, &drag);
                if (drag.x >= -1638 && drag.x <= 1638) {
                    if (drag.y >= 0)
                        climbDirection = 1;
                    else
                        climbDirection = 2;
                }
            }
        }

        int isClimbBlocked = 0;
        if (IsTypeInQueue_02046b60(queue, 4) ||
            IsTypeInQueue_02046b60(queue, 0x26) ||
            IsTypeInQueue_02046b60(queue, 1) ||
            IsTypeInQueue_02046b60(queue, 3) ||
            IsTypeInQueue_02046b60(queue, 0x3e)) {
            isClimbBlocked = 1;
            climbDirection = 0;
        }

        if (ladderAction->isClimbEnabled_53_ == 0) climbDirection = 0;

        if (climbDirection == 1) {
            position.y -= 0xf5;
        } else if (climbDirection == 2) {
            position.y += 0xf5;
        }

        int heightRatio = fix32_Divide(position.y - ladderAction->bottomCenter_c_.unknown_0_[1], ladderAction->loweredTopCenter_18_.unknown_0_[1] - ladderAction->bottomCenter_c_.unknown_0_[1]);
        func_02038500((Struct_02038500*)&position,
            ladderAction->bottomCenter_c_.unknown_0_[0] + inline_02038598(ladderAction->loweredTopCenter_18_.unknown_0_[0] - ladderAction->bottomCenter_c_.unknown_0_[0], heightRatio), position.y,
            ladderAction->bottomCenter_c_.unknown_0_[2] + inline_02038598(ladderAction->loweredTopCenter_18_.unknown_0_[2] - ladderAction->bottomCenter_c_.unknown_0_[2], heightRatio));
        object->gameObject_0_.obj3D_.position_ = position;

        int heightAboveBottom = object->gameObject_0_.obj3D_.MaybeGetShadowSource().y - ladderAction->shadowY_4c_;
        int fixedAlphaLoss = inline_02038598(heightAboveBottom, 0x14000);
        int alphaLoss = (int)((float)fixedAlphaLoss / 4096.0f);
        int zoneShadowAlpha = zone->substruct_c_.unknown_30_;
        ladderAction->shadowAlpha_50_ = zoneShadowAlpha - alphaLoss;
        if (ladderAction->shadowAlpha_50_ < 0) ladderAction->shadowAlpha_50_ = 0;

        if (ladderAction->pBottomFeature_58_->typeData_2c_.unknown5_0_.unknown_5_ & 2) {
            ladderAction->shadowAlpha_50_ = 0;
        }

        ladderAction->ticksSinceSend_4_ = (unsigned short)(ladderAction->ticksSinceSend_4_ + GameState::GetInstance()->GetTickCount());

        if (climbDirection == 1) {
            object->gameObject_0_.obj3D_.DisableFlag(0x1000);
            object->gameObject_0_.obj3D_.MaybeSetRegularAnimation(data_020efb4e, 0);
            if (ladderAction->lastClimbDirection_54_ != climbDirection || ladderAction->ticksSinceSend_4_ > 6) {
                QueueLadderActionPacket_ov017_021d3f00(ladderAction, climbDirection, 0);
                ladderAction->ticksSinceSend_4_ = 0;
            }
            if (ladderAction->pausedAnimationTime_48_ != 0) {
                object->gameObject_0_.obj3D_.SetCurrentAnimationTime(ladderAction->pausedAnimationTime_48_);
                ladderAction->pausedAnimationTime_48_ = 0;
            }
        } else if (climbDirection == 2) {
            object->gameObject_0_.obj3D_.DisableFlag(0x1000);
            object->gameObject_0_.obj3D_.MaybeSetRegularAnimation(data_020efb4e, 4);
            if (ladderAction->lastClimbDirection_54_ != climbDirection || ladderAction->ticksSinceSend_4_ > 6) {
                QueueLadderActionPacket_ov017_021d3f00(ladderAction, climbDirection, 0);
                ladderAction->ticksSinceSend_4_ = 0;
            }
            if (ladderAction->pausedAnimationTime_48_ != 0) {
                object->gameObject_0_.obj3D_.SetCurrentAnimationTime(ladderAction->pausedAnimationTime_48_);
                ladderAction->pausedAnimationTime_48_ = 0;
            }
        } else {
            object->gameObject_0_.obj3D_.EnableFlag(0x1000);
            ladderAction->pausedAnimationTime_48_ = object->gameObject_0_.obj3D_.animationTime_;
            if (ladderAction->lastClimbDirection_54_ != climbDirection || ladderAction->ticksSinceSend_4_ > 6) {
                QueueLadderActionPacket_ov017_021d3f00(ladderAction, climbDirection, 0);
                ladderAction->ticksSinceSend_4_ = 0;
            }
        }
        ladderAction->lastClimbDirection_54_ = (unsigned char)climbDirection;

        if (isClimbBlocked != 0) goto Exit;

        if (position.y < ladderAction->bottomCenter_c_.unknown_0_[1]) {
            SetGlobalFlags_020466e4(globalFlags, 0x400);
            Struct_020134e0::Struct_02018300* bottomFeature = ladderAction->pBottomFeature_58_;
            if (bottomFeature->typeData_2c_.unknown5_0_.unknown_5_ & 2) {
                ladderAction->pZoneChangeFeature_60_ = bottomFeature;
                ladderAction->phase_1_ = 6;
                goto Exit;
            }
            ladderAction->phase_1_ = 5;
            ladderAction->fromPosition_24_.unknown1_0_ = ladderAction->bottomExitPoint_30_.unknown1_0_;
            func_02033e18(object, ladderAction->bottomExitPoint_30_.unknown_0_, objectView->maxMoveSpeed_8_);
            SetMotion_02033b88((struct Struct_02010604*)object, 1);
            SetFacing_02033834((struct Struct_02033834_2*)object, ladderAction->bottomExitFacing_8_);
            QueueLadderActionPacket_ov017_021d3f00(ladderAction, 0, 0);
            goto Exit;
        }

        if (position.y <= ladderAction->loweredTopCenter_18_.unknown_0_[1]) goto Exit;

        SetGlobalFlags_020466e4(globalFlags, 0x400);
        Struct_020134e0::Struct_02018300* topFeature = ladderAction->pTopFeature_5c_;
        if (topFeature->typeData_2c_.unknown5_0_.unknown_5_ & 2) {
            ladderAction->pZoneChangeFeature_60_ = topFeature;
            ladderAction->phase_1_ = 6;
            goto Exit;
        }
        position.y = ladderAction->loweredTopCenter_18_.unknown_0_[1];
        object->gameObject_0_.obj3D_.position_ = position;
        ladderAction->fromPosition_24_.unknown1_0_ = position;
        object->gameObject_0_.obj3D_.MaybeSetRegularAnimation(data_020efb5a, 1);
        ladderAction->phase_1_ = 4;
        QueueLadderActionPacket_ov017_021d3f00(ladderAction, 0, 0);
        goto Exit;
    }

    if (phase == 4) {
        DisablePlayerControl_020397cc((struct Struct_02018300_3*)object, 1);
        int normalizedAnimationTime = object->gameObject_0_.obj3D_.normalizedAnimationTime_;
        if (normalizedAnimationTime != 0) {
            Vector3fix position;
            position = object->gameObject_0_.obj3D_.position_;
            position.y = ladderAction->fromPosition_24_.unknown_0_[1] + inline_02038598(ladderAction->topExitPoint_3c_.unknown_0_[1] - ladderAction->fromPosition_24_.unknown_0_[1], 0x199);
            object->gameObject_0_.obj3D_.position_ = position;
            ladderAction->fromPosition_24_.unknown1_0_ = position;

            int zoneShadowAlpha = zone->substruct_c_.unknown_30_;
            ladderAction->shadowAlpha_50_ = (int)((float)(unsigned int)zoneShadowAlpha *
                (((float)normalizedAnimationTime / 4096.0f) * ((float)normalizedAnimationTime / 4096.0f)));
            if (ladderAction->shadowAlpha_50_ < 0) ladderAction->shadowAlpha_50_ = 0;
        }

        if (object->gameObject_0_.obj3D_.HasAnimationStopped()) {
            ladderAction->phase_1_ = 5;
            ladderAction->fromPosition_24_.unknown1_0_ = ladderAction->topExitPoint_3c_.unknown1_0_;
            func_02033e18(object, ladderAction->topExitPoint_3c_.unknown_0_, objectView->maxMoveSpeed_8_);
            SetMotion_02033b88((struct Struct_02010604*)object, 1);
            SetFacing_02033834((struct Struct_02033834_2*)object, ladderAction->topExitFacing_a_);
            QueueLadderActionPacket_ov017_021d3f00(ladderAction, 0, 0);
            ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)globalFlags, 0x400);
        }
        goto Exit;
    }

    if (phase == 5) {
        DisablePlayerControl_020397cc((struct Struct_02018300_3*)object, 1);
        object->gameObject_0_.obj3D_.EnableFlag(0x80);
        SetMotionKeepingAnimation_02033b58((struct Struct_02033b58*)object, 1);
        if (!func_02033ec8((struct Struct_02033ec8*)object)) goto Exit;
        unsigned char isPartyOrderRebuildPending = ladderAction->isPartyOrderRebuildPending_52_;

        ResetLadderAction_02038508(ladderAction);
        object->isControlRequested_253_ = 1;
        objectView->stateFlags_34_.isOnLadder_0_0_ = 0;
        object->gameObject_0_.obj3D_.DisableFlag(0x1180);
        QueueLadderActionPacket_ov017_021d3f00(ladderAction, 0, 1);
        ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)globalFlags, 0x400);
        if (isPartyOrderRebuildPending == 0) goto Exit;

        object->isControllable_252_ = 1;
        RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
        GameObject* currentLeader = GameState::GetInstance()->GetUnknownGameObject();
        if (currentLeader == 0) goto Exit;
        currentLeader->obj3D_.TransitionInheritedAlpha(0x1f, 0x64);
        goto Exit;
    }

    if (phase == 6) {
        GameState* gameState = GameState::GetInstance();
        Struct_02038598_2* zoneEntry = (Struct_02038598_2*)GetZoneEntry_0200fd0c(gameState);
        GameResources* gameResources = GetGameResources();
        GetProtagonistObjectIndex_020100a8(gameState);
        VectorizedMemset(zoneEntry, 0, 0x70);
        zoneEntry->unknown_4_ = 1;
        zoneEntry->unknown_8_ = 1;
        zoneEntry->unknown_9_ = 1;
        zoneEntry->unknown_b_ = -1;
        zoneEntry->unknown_20_[0] = -1;
        zoneEntry->unknown_20_[1] = -1;
        zoneEntry->unknown_20_[2] = -1;
        zoneEntry->unknown_20_[3] = -1;
        zoneEntry->lastScriptedBattleId_1e_ = -1;
        zoneEntry->hasEntrySound_c_ = 0;
        zoneEntry->ladderFeatureId_6c_ = -1;

        zoneEntry->zoneId_0_ = ladderAction->pZoneChangeFeature_60_->typeData_2c_.unknown5_0_.unknown_6_;
        zoneEntry->position_10_ = ladderAction->pZoneChangeFeature_60_->typeData_2c_.unknown5_0_.unknown_c_;
        zoneEntry->rotationY_1c_ = ladderAction->pZoneChangeFeature_60_->typeData_2c_.unknown5_0_.unknown_3c_;
        zoneEntry->unknown_b_ = (unsigned char)ladderAction->pZoneChangeFeature_60_->typeData_2c_.unknown5_0_.unknown_3e_;
        zoneEntry->unknown_30_ = ladderAction->pZoneChangeFeature_60_->typeData_2c_.unknown5_0_.unknown_c_;
        zoneEntry->unknown_3c_ = ladderAction->pZoneChangeFeature_60_->typeData_2c_.unknown5_0_.unknown_18_;
        zoneEntry->unknown_48_ = ladderAction->pZoneChangeFeature_60_->typeData_2c_.unknown5_0_.unknown_24_;
        zoneEntry->unknown_54_ = ladderAction->pZoneChangeFeature_60_->typeData_2c_.unknown5_0_.unknown_30_;
        zoneEntry->hasEntrySound_c_ = 1;

        if (ladderAction->pZoneChangeFeature_60_->typeData_2c_.unknown5_0_.unknown_5_ & 4) {
            zoneEntry->ladderFeatureId_6c_ = (const short&)ladderAction->pZoneChangeFeature_60_->typeData_2c_.unknown5_0_.unknown_42_;
            zoneEntry->ladderHeightRatio_6a_ = ladderAction->pZoneChangeFeature_60_->typeData_2c_.unknown5_0_.unknown_40_;
        }
        if (zoneEntry->ladderFeatureId_6c_ == -1) {
            zoneEntry->ladderFeatureId_6c_ = 9999;
        }
        zoneEntry->hasPosition_7_ = 1;
        SetZoneEntry_0200fcfc(gameState, zoneEntry);

        ResetZoneLoadTask_ov017_0219e310((unsigned char*)gameResources->unknown_ptr_array_36fc[4], 0);
        AppendToQueue_020469b4((struct Queue_0201bdac_2*)gameResources->unknown_ptr_array_36fc[0],
            (struct QueueNode_0201bdac*)gameResources->unknown_ptr_array_36fc[4]);
        ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)globalFlags, 0x400);

        ResetLadderAction_02038508(ladderAction);
        object->isControlRequested_253_ = 1;
        objectView->moveSpeed_6_ = 0;
        objectView->stateFlags_34_.isOnLadder_0_0_ = 0;
        object->gameObject_0_.obj3D_.EnableFlag(0x1000);
        object->gameObject_0_.obj3D_.DisableFlag(0x180);
        goto Exit;
    }
    Exit:;
}
