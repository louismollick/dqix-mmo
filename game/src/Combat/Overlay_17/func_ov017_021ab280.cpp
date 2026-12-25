#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov017_021ab280_2096 = 0x850, Enum_ov017_021ab280_1804 = 0x4fc, Enum_ov017_021ab280_1788 = 0x4ec };
#else
enum { Enum_ov017_021ab280_2096 = 0x830, Enum_ov017_021ab280_1804 = 0x70c, Enum_ov017_021ab280_1788 = 0x6fc };
#endif

#include "Combat/Main/CopyRecord0200fbb4.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" void* GetZone3D_02012fe4(void);

struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);

int fix32ReduceAngle0To2Pi(int angle);
int fix32sin(int angle);
int fix32cos(int angle);

struct Struct_ov009_0218aa28 { int unknown_0_; int unknown_4_; int unknown_8_; };
extern "C" int fix32_Atan2(int arg0, int arg1);

struct Struct_02033834_2;
extern "C" void SetFacing_02033834(struct Struct_02033834_2* object, int angle);
struct Struct_02033b68;
extern "C" void SetMotionIfDifferent_02033b68(struct Struct_02033b68* object, int motion);
struct Struct_02033b58;
extern "C" void SetMotionKeepingAnimation_02033b58(struct Struct_02033b58* object, unsigned char motion);
struct GameResources;
void SetBrightness(GameResources*, int, int);
int IsBrightnessTransitionActive(GameResources*);

extern "C" unsigned char GetOwnPartyOrder_02011494(char* gameState, void* outOwnPartyOrder);

extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void VectorizedMemset(void* arg0, int arg1, int arg2);
struct Vector3i;
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char* task, int isFullReset);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);

struct Struct_ov017_021ab280 {
    char unknown_0_[8];
    int positionX_8_, unknown_c_, unknown_10_;
    char unknown_14_[0x20 - 0x14];
    short facing_20_;
    char unknown_22_[0x30 - 0x22];
    unsigned short destinationZoneId_30_;
    char unknown_32_[0x38 - 0x32];
    struct Struct_ov009_0218aa28 arrivalPositions_38_[4];
    short arrivalFacing_68_;
    short unknown_6a_;
};

struct Struct_ov017_021ab280_2 {
    char unknown_0_[1];
    unsigned char isFinished_1_;
    char unknown_2_[8 - 2];
    int step_8_;
    int updateCount_c_;
    struct Struct_ov017_021ab280* pDoor_10_;
    struct Struct_ov009_0218aa28 targetPosition_14_;
};

// USA: UpdateDoorZoneChangeTask_ov017_021ab280
extern "C" ARM int UpdateDoorZoneChangeTask_ov017_021ab280(struct Struct_ov017_021ab280_2* task) {
    GameState* gameState = GameState::GetInstance();
    func_0202ae18();
    unsigned char* gameResources = (unsigned char*)GetGameResources();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    void* zone = GetZone3D_02012fe4();

    int step = task->step_8_;
    if (step == 0) {
        DisablePlayerControl_020397cc((struct Struct_02018300_3*)currentLeader, 1);
        ((Object3D*)((unsigned char*)currentLeader))->EnableFlag(0x01000080);

        struct Struct_ov009_0218aa28 direction;
        struct Struct_ov009_0218aa28 leaderPosition = *(struct Struct_ov009_0218aa28*)((char*)currentLeader + 0x44);
        int doorAngle = fix32ReduceAngle0To2Pi(task->pDoor_10_->facing_20_ + (int)0xffffcdc3);
        direction.unknown_0_ = fix32sin(doorAngle);
        direction.unknown_4_ = 0;
        direction.unknown_8_ = fix32cos(doorAngle);
        Vector3fix_Normalize((const Vector3fix*)&direction, (Vector3fix*)&direction);
        Vector3fix_Add((const Vector3fix*)((struct Struct_ov009_0218aa28*)&task->pDoor_10_->positionX_8_), (const Vector3fix*)&direction, (Vector3fix*)&task->targetPosition_14_);
        Vector3fix_Subtract((const Vector3fix*)&task->targetPosition_14_, (const Vector3fix*)&leaderPosition, (Vector3fix*)&direction);
        Vector3fix_Normalize((const Vector3fix*)&direction, (Vector3fix*)&direction);
        int angle = fix32_Atan2(direction.unknown_0_, direction.unknown_8_);

        SetFacing_02033834((struct Struct_02033834_2*)currentLeader, angle);
        SetMotionIfDifferent_02033b68((struct Struct_02033b68*)currentLeader, 1);
        SetBrightness((GameResources*)gameResources, -16, 15);

        task->step_8_ = task->step_8_ + 1;
        task->updateCount_c_ = 0;
    } else if (step == 1) {
        int controlDelay = *((unsigned char*)zone + Enum_ov017_021ab280_2096);
        if (controlDelay <= 4) {
            task->step_8_ = step + 1;
            task->updateCount_c_ = 0;
            SetMotionKeepingAnimation_02033b58((struct Struct_02033b58*)currentLeader, 1);
        }
    } else if (step == 2) {
        struct Struct_ov009_0218aa28 direction;
        struct Struct_ov009_0218aa28 leaderPosition = *(struct Struct_ov009_0218aa28*)((char*)currentLeader + 0x44);
        Vector3fix_Subtract((const Vector3fix*)&task->targetPosition_14_, (const Vector3fix*)&leaderPosition, (Vector3fix*)&direction);
        Vector3fix_Length((const Vector3fix*)((int*)&direction));
        Vector3fix_Subtract((const Vector3fix*)&task->targetPosition_14_, (const Vector3fix*)&leaderPosition, (Vector3fix*)&direction);
        Vector3fix_Normalize((const Vector3fix*)&direction, (Vector3fix*)&direction);
        int angle = fix32_Atan2(direction.unknown_0_, direction.unknown_8_);

        SetFacing_02033834((struct Struct_02033834_2*)currentLeader, angle);
        SetMotionKeepingAnimation_02033b58((struct Struct_02033b58*)currentLeader, 1);
        *(unsigned short*)((char*)currentLeader + 0xb2) = 0xa3;

        if (IsBrightnessTransitionActive((GameResources*)gameResources) == 0) {
            task->step_8_ = 4;
            task->updateCount_c_ = 0;
        }
    } else if (step == 3) {
        struct Struct_ov009_0218aa28 direction;
        struct Struct_ov009_0218aa28 leaderPosition = *(struct Struct_ov009_0218aa28*)((char*)currentLeader + 0x44);
        Vector3fix_Subtract((const Vector3fix*)&task->targetPosition_14_, (const Vector3fix*)&leaderPosition, (Vector3fix*)&direction);
        Vector3fix_Normalize((const Vector3fix*)&direction, (Vector3fix*)&direction);
        int angle = fix32_Atan2(direction.unknown_0_, direction.unknown_8_);

        SetFacing_02033834((struct Struct_02033834_2*)currentLeader, angle);
        SetMotionKeepingAnimation_02033b58((struct Struct_02033b58*)currentLeader, 1);
        *(unsigned short*)((char*)currentLeader + 0xb2) = 0xa3;

        if (IsBrightnessTransitionActive((GameResources*)gameResources) == 0) {
            task->step_8_ = task->step_8_ + 1;
            task->updateCount_c_ = 0;
        }
    } else if (step == 4) {
        ((Object3D*)((unsigned char*)currentLeader))->DisableFlag(0x01000080);

        unsigned char ownPartyOrder[4];
        unsigned char memberCount = GetOwnPartyOrder_02011494((char*)gameState, ownPartyOrder);
        for (int i = 0; i < memberCount; i++) {
            GameObject* member = gameState->GetGameObjectByIndex(ownPartyOrder[i]);
            if (member != 0) {
                ((Object3D*)((unsigned char*)member))->DisableFlag(0x1000000);
            }
        }

        void* zoneEntry = GetZoneEntry_0200fd0c(gameState);
        GetProtagonistObjectIndex_020100a8(gameState);
        VectorizedMemset(zoneEntry, 0, 0x70);
        unsigned char* zoneEntryBytes = (unsigned char*)zoneEntry;
        unsigned char var22 = 1;
        zoneEntryBytes[4] = var22;
        zoneEntryBytes[8] = var22;
        zoneEntryBytes[9] = var22;
        int var23 = var22 - 2;
        *(signed char*)(zoneEntryBytes + 0xb) = var23;
        *(int*)(zoneEntryBytes + 0x20) = var23;
        *(int*)(zoneEntryBytes + 0x24) = var23;
        *(int*)(zoneEntryBytes + 0x28) = var23;
        *(int*)(zoneEntryBytes + 0x2c) = var23;
        *(short*)(zoneEntryBytes + 0x1e) = var23;
        zoneEntryBytes[0xc] = 0;
        *(short*)(zoneEntryBytes + 0x6c) = var23;

        *(unsigned short*)(zoneEntryBytes + 0) = task->pDoor_10_->destinationZoneId_30_;
        *(Vector3i*)((int*)(zoneEntryBytes + 0x10)) = *(Vector3i const*)((int*)&task->pDoor_10_->arrivalPositions_38_[0]);
        *(short*)(zoneEntryBytes + 0x1c) = task->pDoor_10_->arrivalFacing_68_;
        zoneEntryBytes[0xb] = (unsigned char)task->pDoor_10_->unknown_6a_;
        *(Vector3i*)((int*)(zoneEntryBytes + 0x30)) = *(Vector3i const*)((int*)&task->pDoor_10_->arrivalPositions_38_[0]);
        *(Vector3i*)((int*)(zoneEntryBytes + 0x3c)) = *(Vector3i const*)((int*)&task->pDoor_10_->arrivalPositions_38_[1]);
        *(Vector3i*)((int*)(zoneEntryBytes + 0x48)) = *(Vector3i const*)((int*)&task->pDoor_10_->arrivalPositions_38_[2]);
        *(Vector3i*)((int*)(zoneEntryBytes + 0x54)) = *(Vector3i const*)((int*)&task->pDoor_10_->arrivalPositions_38_[3]);

        zoneEntryBytes[0xc] = 1;
        zoneEntryBytes[7] = 1;
        SetZoneEntry_0200fcfc(gameState, zoneEntry);

        ResetZoneLoadTask_ov017_0219e310(*(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021ab280_1804), 0);
        AppendToQueue_020469b4(*(struct Queue_0201bdac_2**)(gameResources + 0x3000 + Enum_ov017_021ab280_1788),
                          *(struct QueueNode_0201bdac**)(gameResources + 0x3000 + Enum_ov017_021ab280_1804));

        task->isFinished_1_ = 1;
    }

    task->updateCount_c_ = task->updateCount_c_ + 1;
    return task->updateCount_c_;
}
