#if defined(jpn)
enum { Enum_ov017_0219bd1c_1804 = 0x4fc, Enum_ov017_0219bd1c_1788 = 0x4ec };
#else
enum { Enum_ov017_0219bd1c_1804 = 0x70c, Enum_ov017_0219bd1c_1788 = 0x6fc };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

struct Struct_02000c9c_54;
extern "C" Struct_02000c9c_54* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" void RemoveFromQueue_02046a8c(void* queue, void* node);
extern "C" unsigned char func_ov017_0219bcac(unsigned char arg0);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char* task, int isFullReset);
struct Queue_020469f8;
struct QueueNode_020469f8_2;
extern "C" void PrependToQueue_020469f8(struct Queue_020469f8* queue, struct QueueNode_020469f8_2* node);
struct Queue_02046a3c_2;
struct QueueNode_02046a3c;
extern "C" void InsertAfterQueueHead_02046a3c(struct Queue_02046a3c_2* queue, struct QueueNode_02046a3c* node);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);

struct Struct_ov017_0219bd1c_2 {
    char unknown_0_[2];
    unsigned char isQueued_2_;
    unsigned char isRunning_3_;
};

struct Struct_ov017_0219bd1c {
    char unknown_0_[2];
    unsigned char isZoneChangeRequested_2_;
    char unknown_3_[0x6e - 3];
    unsigned char loadFlags_6e_;
};

// USA: QueueZoneReload_ov017_0219bd1c
extern "C" ARM void QueueZoneReload_ov017_0219bd1c(int isPrepended, unsigned char loadFlags, int isInsertedAfterHead, unsigned char isQuestersRestLevelApplied) {
    GameState* gameState = GameState::GetInstance();
    void* gameResources = GetGameResources();
    char* taskPointersBase = (char*)gameResources + 0x3000;
    struct Struct_ov017_0219bd1c* zoneEntry;
    void* queue = *(void**)(taskPointersBase + Enum_ov017_0219bd1c_1788);
    struct Struct_ov017_0219bd1c_2* zoneLoadTask = *(struct Struct_ov017_0219bd1c_2**)(taskPointersBase + Enum_ov017_0219bd1c_1804);
    zoneEntry = (struct Struct_ov017_0219bd1c*)GetZoneEntry_0200fd0c(gameState);
    if (zoneLoadTask->isRunning_3_) return;
    if (zoneLoadTask->isQueued_2_) {
        RemoveFromQueue_02046a8c(queue, zoneLoadTask);
    }
    func_ov017_0219bcac(isQuestersRestLevelApplied);
    zoneEntry->isZoneChangeRequested_2_ = 0;
    zoneEntry->loadFlags_6e_ = loadFlags;
    ResetZoneLoadTask_ov017_0219e310((unsigned char*)zoneLoadTask, 0);
    if (isPrepended) {
        PrependToQueue_020469f8((struct Queue_020469f8*)queue, (struct QueueNode_020469f8_2*)zoneLoadTask);
    } else if (isInsertedAfterHead) {
        InsertAfterQueueHead_02046a3c((struct Queue_02046a3c_2*)queue, (struct QueueNode_02046a3c*)zoneLoadTask);
    } else {
        AppendToQueue_020469b4((struct Queue_0201bdac_2*)queue, (struct QueueNode_0201bdac*)zoneLoadTask);
    }
    ClearFlags00((GameResources*)gameResources, 4);
}
