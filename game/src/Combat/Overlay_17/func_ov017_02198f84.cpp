#include <globaldefs.h>
#include "World/ZoneChest.h"
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct Struct_ov017_02198f84 {
    unsigned short zoneId_0_;
    unsigned char isZoneChangeRequested_2_;
    unsigned char unknown_3_[0xb - 0x3];
    signed char unknown_b_;
    unsigned char unknown_c_[0x10 - 0x0c];
    Vector3i position_10_;
    short rotationY_1c_;
    unsigned char unknown_1e_[0x3c - 0x1e];
    Vector3i unknown_3c_;
    Vector3i unknown_48_;
    Vector3i unknown_54_;
};

struct Struct_ov017_02198f84_2 {
    unsigned char unknown_0_[0x1c];
    unsigned short doorBMDJId_1c_;
    unsigned short doorEntryId_1e_;
    unsigned char unknown_20_[0x28 - 0x20];
    short doorFacing_28_;
    unsigned char unknown_2a_[0x34 - 0x2a];
};

struct Struct_ov017_02198f84_3 {
#if defined(jpn)
    unsigned char unknown_0_[0x34a8];
#else
    unsigned char unknown1_0_[0x36b8];
#endif
    unsigned char promptDoorCount_36b8_;
    unsigned char unknown_36b9_[3];
    Struct_020134e0::Struct_02018300* pPromptDoors_36bc_[0x10];
    struct Queue_0201bdac_2* pTaskQueue_36fc_;
#if defined(jpn)
    unsigned char unknown_34f0_[0x38f0 - 0x34f0];
#else
    unsigned char unknown_3700_[0x3b10 - 0x3700];
#endif
    struct Struct_ov017_021ab250* pDoorZoneChangeTask_3b10_;
    unsigned char unknown_3b14_[0x42ec - 0x3b14];
    unsigned short doorPushCount_42ec_;
};

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_0205ec34(void);
extern "C" int RunTrigger_020649b0(void* flagManager, int triggerType, void* triggerResult);
extern "C" void RunDeferredTriggerActions_0206f81c(void* triggerResult);
extern "C" void ResetDoorZoneChangeTask_ov017_021ab250(struct Struct_ov017_021ab250* task);
extern "C" Struct_ov017_02198f84* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" void func_ov017_021ab698(char* arg0, int arg1);
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);

// USA: OpenPromptDoors_ov017_02198f84
extern "C" ARM void OpenPromptDoors_ov017_02198f84(Struct_ov017_02198f84_3* gameResources) {
    Zone3D* zone = (Zone3D*)GetZone3D_02012fe4();
    for (int i = 0; i < gameResources->promptDoorCount_36b8_; i++) {
        Struct_020134e0::Struct_02018300* door = gameResources->pPromptDoors_36bc_[i];
        if (door == NULL) {
            continue;
        }
        int isPushCountReset = 0;
        void* flagManager = func_0205ec34();
        Struct_ov017_02198f84_2 triggerResult;
        triggerResult.doorFacing_28_ = door->facing_20_;
        triggerResult.doorEntryId_1e_ = door->typeData_2c_.unknown1_0_.unknown_1_;
        triggerResult.doorBMDJId_1c_ = door->typeData_2c_.unknown1_0_.unknown_0_;
        if (RunTrigger_020649b0(flagManager, 0x11, &triggerResult)) {
            RunDeferredTriggerActions_0206f81c(&triggerResult);
        }
        if (!(door->typeData_2c_.unknown1_0_.unknown_2_4_ & 4)) {
            OpenDoor_02018300(zone, door, 1, 1, 1);
            if ((door->typeData_2c_.unknown1_0_.unknown_2_4_ & 8) && door->typeData_2c_.unknown1_0_.unknown_4_ != 0) {
                ResetDoorZoneChangeTask_ov017_021ab250(gameResources->pDoorZoneChangeTask_3b10_);
                Struct_ov017_02198f84* zoneEntry = GetZoneEntry_0200fd0c(GameState::GetInstance());
                if (zoneEntry->isZoneChangeRequested_2_ != 0) {
                    door->typeData_2c_.unknown1_0_.unknown_4_ = zoneEntry->zoneId_0_;
                    door->typeData_2c_.unknown1_0_.unknown_c_[0] = zoneEntry->position_10_;
                    door->typeData_2c_.unknown1_0_.unknown_3c_ = zoneEntry->rotationY_1c_;
                    door->typeData_2c_.unknown1_0_.unknown_3e_ = zoneEntry->unknown_b_;
                    door->typeData_2c_.unknown1_0_.unknown_c_[1] = zoneEntry->unknown_3c_;
                    door->typeData_2c_.unknown1_0_.unknown_c_[2] = zoneEntry->unknown_48_;
                    door->typeData_2c_.unknown1_0_.unknown_c_[3] = zoneEntry->unknown_54_;
                    zoneEntry->isZoneChangeRequested_2_ = 0;
                }
                func_ov017_021ab698((char*)gameResources->pDoorZoneChangeTask_3b10_, (int)door);
                AppendToQueue_020469b4(gameResources->pTaskQueue_36fc_, (struct QueueNode_0201bdac*)gameResources->pDoorZoneChangeTask_3b10_);
            } else if (!(door->typeData_2c_.unknown1_0_.unknown_2_4_ & 8)) {
                isPushCountReset = 1;
            }
        } else {
            gameResources->doorPushCount_42ec_ = 0;
            door->typeData_2c_.unknown1_0_.unknown_2_4_ &= ~4;
        }
        if (isPushCountReset) {
            gameResources->doorPushCount_42ec_ = 0;
        }
    }
}
