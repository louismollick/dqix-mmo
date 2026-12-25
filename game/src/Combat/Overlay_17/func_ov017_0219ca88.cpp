#include <globaldefs.h>
#include "GameState/GameState.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Filesystem/BackgroundLoader.h"
#include "Resource/Brightness.h"
#include "Combat/Main/CopyRecord0200fbb4.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif


struct Struct_ov009_0218aa28 { int unknown_0_, unknown_4_, unknown_8_; };
struct Struct_02000c9c_56 { Vector3fix unknown_0_, unknown_c_; };
struct Queue_02046b38;
struct QueueNode_02046b38_2;
struct QueueNode_02015438;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct Struct_ov017_0219ca88_2 {
    int unknown_0_;
    Struct_02000c9c_56 corners_4_;
    int unknown_1c_;
    Vector3fix unknown_20_;
    Vector3fix unknown_2c_, unknown_38_, unknown_44_;
    short unknown_50_, angle_52_;
    int maxDistanceSq_54_;
    Vector3fix center_58_;
    unsigned char unknown_64_[8];
    int unknown_6c_;
};
#if defined(jpn)
enum { Enum_ov017_0219ca88_396 = 0x180 };
#else
enum { Enum_ov017_0219ca88_396 = 0x18c };
#endif
struct Struct_ov017_0219ca88_3 { unsigned char kind_0_, unknown_1_; unsigned short unknown_2_; unsigned char unknown_4_; Struct_ov017_0219ca88_2* pZoneExit_8_; int unknown_c_; unsigned short angleOffset_10_, unknown_12_; };
struct Struct_ov017_0219ca88 { unsigned int unknown_0_, unknown_4_, unknown_8_, zoneId_c_; unsigned char unknown_10_[0x24]; };

extern "C" Zone3D* GetZone3D_02012fe4();
extern "C" void* GetZoneEntry_0200fd0c(GameState*);
extern "C" void* func_020100bc(GameState*);
extern "C" void* func_0205ec34(void*);
extern "C" int IsNodeInQueue_02046b38(Queue_02046b38*, QueueNode_02046b38_2*);
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438**);
extern "C" int IsQueueEmpty_02046b08(void**);
extern "C" void func_ov017_0219bed0(void*);
extern "C" unsigned char GetGameMode_0200fb9c(char*);
extern "C" int GetTitleState_0201201c(void*);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" int IsPointInRotatedBoundingBox_020321e0(const Vector3fix*, Struct_02000c9c_56*, int, const Vector3fix*, int);
extern "C" void* SetZoneEntryFromExit_ov017_0219c6f4(void*);
extern "C" unsigned char IsControllable_02039820(void*);
extern "C" void ResetInteractionPrompt_ov017_0219a674(unsigned char*);
extern "C" short GetAbsoluteAngleToTarget_ov017_021a4754(Vector3fix*, int, Vector3fix*);
extern "C" void SubmitInteractionPrompt_ov017_0219b33c(GameResources*, Struct_ov017_0219ca88_3*);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char*, int);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2*, QueueNode_0201bdac*);
extern "C" int RunTrigger_020649b0(void*, int, void*);
extern "C" void RunDeferredTriggerActions_0206f81c(void*);

// USA: UpdateZoneExits_ov017_0219ca88
extern "C" ARM void UpdateZoneExits_ov017_0219ca88(GameResources* gameResources) {
    GameState* gameState = GameState::GetInstance();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    Zone3D* zone = GetZone3D_02012fe4();
    unsigned char* zoneEntry = static_cast<unsigned char*>(GetZoneEntry_0200fd0c(gameState));
    BackgroundLoader::GetInstance();
    Vector3fix* leaderPosition;
    int isLeavingZone = 0;
    void* flagManager = func_0205ec34(func_020100bc(gameState));
    if (IsNodeInQueue_02046b38((Queue_02046b38*)gameResources->unknown_ptr_array_36fc[0], (QueueNode_02046b38_2*)gameResources->unknown_ptr_array_36fc[4])) return;
    if (GetQueueHeadType_02046b24((QueueNode_02015438**)gameResources->unknown_ptr_array_36fc[0]) == 4) return;
    if (GetQueueHeadType_02046b24((QueueNode_02015438**)gameResources->unknown_ptr_array_36fc[0]) == 10) return;
    if (TestFlags08(gameResources, 8)) {
        if (static_cast<unsigned char*>(gameResources->unknown_ptr_array_36fc[5])[3]) return;
        if (IsMainBrightnessTransitionActive(gameResources)) return;
        ClearFlags08(gameResources, 8);
    }
    if (IsNodeInQueue_02046b38((Queue_02046b38*)gameResources->unknown_ptr_array_36fc[0], (QueueNode_02046b38_2*)gameResources->unknown_ptr_array_371c[0])) return;
    if (IsQueueEmpty_02046b08((void**)gameResources->unknown_ptr_array_36fc[0]) && !IsBrightnessTransitionActive(gameResources) && ((unsigned char*)gameResources->unknown_42e3_)[6]) {
        if (zoneEntry[2]) zoneEntry[0xa] = 0;
        else func_ov017_0219bed0((void*)1);
        gameResources->unknown_42e3_[6] = 0;
    }
    int isExitCheckEnabled = 1;
    if (GetGameMode_0200fb9c((char*)gameState) != 6 && GetTitleState_0201201c(gameState) != 5) {
        if (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(currentLeader) + Enum_ov017_0219ca88_396) & 1) isExitCheckEnabled = 0;
        else if (zoneEntry[2]) isExitCheckEnabled = 0;
        if (isExitCheckEnabled) {
            leaderPosition = (Vector3fix*)&currentLeader->obj3D_.position_;
            Vector3fix position = *leaderPosition;
            for (int i = 0; i < ((Struct_020134e0*)zone->substruct_6c_)->exitCount_1c_; ++i) {
                GetProtagonistObjectIndex_020100a8(gameState);
                Struct_ov017_0219ca88_2* zoneExit = (Struct_ov017_0219ca88_2*)GetZoneExit_0201e548((Struct_020134e0*)(((Struct_020134e0*)zone->substruct_6c_)), i);
                if (IsPointInRotatedBoundingBox_020321e0(&position, &zoneExit->corners_4_, zoneExit->angle_52_, &zoneExit->center_58_, zoneExit->maxDistanceSq_54_)) {
                    SetZoneEntryFromExit_ov017_0219c6f4(zoneExit);
                    isLeavingZone = 1;
                }
                if (isLeavingZone && zoneExit->unknown_0_ == 1) {
                    isLeavingZone = 0;
                    if (!IsControllable_02039820(currentLeader)) continue;
                    Struct_ov017_0219ca88_3 prompt;
                    ResetInteractionPrompt_ov017_0219a674((unsigned char*)&prompt);
                    prompt.kind_0_ = 8;
                    prompt.pZoneExit_8_ = zoneExit;
                    prompt.angleOffset_10_ = GetAbsoluteAngleToTarget_ov017_021a4754(leaderPosition, (short)currentLeader->obj3D_.rotation_.y, &zoneExit->center_58_);
                    SubmitInteractionPrompt_ov017_0219b33c(gameResources, &prompt);
                }
                if (isLeavingZone) {
                    if (!static_cast<unsigned char*>(gameResources->unknown_ptr_array_36fc[5])[3]) break;
                    SetFlags08(gameResources, 8);
                    return;
                }
            }
        }
    }
    if (zoneEntry[2]) {
        zoneEntry[2] = 0;
        isLeavingZone = 1;
    }
    if (!isLeavingZone) return;
    SetZoneEntry_0200fcfc(gameState, zoneEntry);
    ResetZoneLoadTask_ov017_0219e310((unsigned char*)gameResources->unknown_ptr_array_36fc[4], 0);
    AppendToQueue_020469b4((Queue_0201bdac_2*)gameResources->unknown_ptr_array_36fc[0], (QueueNode_0201bdac*)gameResources->unknown_ptr_array_36fc[4]);
    if (!zoneEntry[0xa]) {
        Struct_ov017_0219ca88 triggerResult;
        triggerResult.zoneId_c_ = zone->currentZoneID_;
        if (RunTrigger_020649b0(flagManager, 6, &triggerResult)) RunDeferredTriggerActions_0206f81c(&triggerResult);
    }
}
