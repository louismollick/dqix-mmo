#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void ResetTeleportTask_ov017_021acd7c(void* task);
extern "C" void OpenCommunicationErrorWindow_ov017_021adb50(char* task);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);
struct Struct_02000c9c_54;
extern "C" Struct_02000c9c_54* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" void VectorizedMemset(void* arg0, int arg1, unsigned int arg2);
struct Queue_02038598_5;
extern "C" int IsTypeInQueue_02046b60(struct Queue_02038598_5* queue, int type);
extern "C" void RemoveFromQueue_02046a8c(void* queue, void* node);
extern "C" int AddElapsedPlayTime_020ac4f8(int isMultiplayerTimeIncluded);
extern "C" void SendBattleRecords_ov017_021d1118(int recipientIndex, int sectionMask, int isForStoredRecords, int arg3);

struct Struct_ov017_0219577c_2 {
    unsigned short zoneId_0_;
    unsigned char isZoneChangeRequested_2_;
    unsigned char unknown_3_;
    unsigned char unknown_4_;
    unsigned char unknown_5_[2];
    unsigned char hasPosition_7_;
    unsigned char unknown_8_;
    unsigned char unknown_9_;
    unsigned char unknown_a_;
    signed char unknown_b_;
    unsigned char hasEntrySound_c_;
    unsigned char unknown_d_[3];
    Vector3i position_10_;
    short rotationY_1c_;
    short lastScriptedBattleId_1e_;
    int eventId_20_;
    int arrivalEventId_24_;
    int scriptedBattleId_28_;
    int battleZoneId_2c_;
    unsigned char unknown_30_[0x35];
    unsigned char isQuestersRestLevelApplied_65_;
    unsigned char isLadderActionReset_66_;
    unsigned char unknown_67_[5];
    short ladderFeatureId_6c_;
};

struct Struct_ov017_0219577c {
    unsigned char unknown_0_[2];
    unsigned char isQueued_2_;
#if defined(jpn)
    unsigned char unknown_3_[0x20c];
#else
    unsigned char unknown1_3_[0x27c];
#endif
    unsigned char isWatchersWingsUsed_27f_;
    unsigned char isReturningHome_280_;
    unsigned char isZoneEntryDeferred_281_;
    unsigned char isErrorWindowDeferred_282_;
};

// USA: QueueReturnHomeTask_ov017_0219577c
extern "C" ARM void QueueReturnHomeTask_ov017_0219577c(unsigned char isWatchersWingsUsed, int isZoneEntryImmediate, int isErrorWindowImmediate) {
#if defined(jpn)
 enum {Enum_ov017_0219577c_1788=0x4ec,Enum_ov017_0219577c_2848=0x900,Enum_ov017_0219577c_3236=0xa84,Enum_ov017_0219577c_1804=0x4fc,Enum_ov017_0219577c_2968=0x978};
#else
 enum {Enum_ov017_0219577c_1788=0x6fc,Enum_ov017_0219577c_2848=0xb20,Enum_ov017_0219577c_3236=0xca4,Enum_ov017_0219577c_1804=0x70c,Enum_ov017_0219577c_2968=0xb98};
#endif
    GameState* gameState = GameState::GetInstance();
    char* gameResources = (char*)GetGameResources();
    void* queue = *(void**)(gameResources + 0x3000 + Enum_ov017_0219577c_1788);
    GetZone3D_02012fe4();
    Struct_ov017_0219577c* task = *(Struct_ov017_0219577c**)(gameResources + 0x3000 + Enum_ov017_0219577c_2848);
    if (task->isQueued_2_) return;

    ResetTeleportTask_ov017_021acd7c(task);
    task->isReturningHome_280_ = 1;
    task->isWatchersWingsUsed_27f_ = isWatchersWingsUsed;
    task->isZoneEntryDeferred_281_ = isZoneEntryImmediate == 0;
    task->isErrorWindowDeferred_282_ = isErrorWindowImmediate == 0;
    if (isWatchersWingsUsed == 0 && isErrorWindowImmediate != 0) {
        OpenCommunicationErrorWindow_ov017_021adb50((char*)task);
    }
    AppendToQueue_020469b4((struct Queue_0201bdac_2*)queue, (struct QueueNode_0201bdac*)task);

    if (isZoneEntryImmediate) {
        Struct_ov017_0219577c_2* zoneEntry = (Struct_ov017_0219577c_2*)GetZoneEntry_0200fd0c(gameState);
        VectorizedMemset(zoneEntry, 0, 0x70);
        zoneEntry->unknown_4_ = 1;
        zoneEntry->unknown_8_ = 1;
        zoneEntry->unknown_9_ = 1;
        zoneEntry->unknown_b_ = -1;
        zoneEntry->eventId_20_ = -1;
        zoneEntry->arrivalEventId_24_ = -1;
        zoneEntry->scriptedBattleId_28_ = -1;
        zoneEntry->battleZoneId_2c_ = -1;
        zoneEntry->lastScriptedBattleId_1e_ = -1;
        zoneEntry->hasEntrySound_c_ = 0;
        zoneEntry->ladderFeatureId_6c_ = -1;
        zoneEntry->isZoneChangeRequested_2_ = 1;
        zoneEntry->zoneId_0_ = 0xc3b5;
        zoneEntry->hasPosition_7_ = 1;
        zoneEntry->rotationY_1c_ = 0;
        zoneEntry->position_10_.x = 0x48cc;
        zoneEntry->position_10_.y = 0x199;
        zoneEntry->position_10_.z = -0x733;
        zoneEntry->isLadderActionReset_66_ = 1;
        zoneEntry->isQuestersRestLevelApplied_65_ = 1;

        if (IsTypeInQueue_02046b60((struct Queue_02038598_5*)queue, 0x4e)) {
            RemoveFromQueue_02046a8c(queue, *(void**)(gameResources + 0x3000 + Enum_ov017_0219577c_3236));
        }
        if (IsTypeInQueue_02046b60((struct Queue_02038598_5*)queue, 3)) {
            RemoveFromQueue_02046a8c(queue, *(void**)(gameResources + 0x3000 + Enum_ov017_0219577c_1804));
        }
    }
    if (IsTypeInQueue_02046b60((struct Queue_02038598_5*)queue, 0x40)) {
        RemoveFromQueue_02046a8c(queue, *(void**)(gameResources + 0x3000 + Enum_ov017_0219577c_2968));
    }
    AddElapsedPlayTime_020ac4f8(1);
    if (isWatchersWingsUsed) {
        SendBattleRecords_ov017_021d1118(-1, 1, 1, 2);
    }
}
