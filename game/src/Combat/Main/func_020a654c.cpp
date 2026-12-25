#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_020a654c {
#if defined(jpn)
    char unknown_0_[0x34ec];
#else
    char unknown1_0_[0x36fc];
#endif
    void* pTaskQueue_36fc_;
};

struct Struct_020a654c_2 {
    char unknown_0_[3];
    unsigned char isRunning_3_;
};

struct Struct_020a654c_3 {
    int landingKind_0_;
    int zoneId_4_;
};

extern "C" void* GetZone3D_02012fe4();
extern "C" void func_0202ae18();
struct Struct_0200ffc0;
extern "C" void* GetShip_0200ffc0(Struct_0200ffc0*);
struct QueueNode_02015438;
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438**);
struct Queue_02046b1c;
extern "C" void* GetQueueHead_02046b1c(Queue_02046b1c*);
struct GameResources;
int IsBrightnessTransitionActive(GameResources*);
extern "C" void UpdateShip_020a75ec(void* ship);
extern "C" void UpdateGameObjectCollisionAtCurrentPosition_ov017_02193428(void*, void*);
extern "C" void func_020a7ce0(void* arg0);
extern "C" int func_020a7d74(void* arg0, int* arg1, int* arg2);
extern "C" int IsQueueEmpty_02046b08(void**);
extern "C" int func_ov017_021a93f0(void* arg0, int arg1, int arg2);

// USA: UpdateShipAndLanding_020a654c
extern "C" ARM void UpdateShipAndLanding_020a654c(struct Struct_020a654c* gameResources) {
    void* gameState = GameState::GetInstance();
    unsigned short* zone;
    void* taskQueue = gameResources->pTaskQueue_36fc_;
    zone = (unsigned short*)GetZone3D_02012fe4();
    func_0202ae18();
    void* ship = GetShip_0200ffc0((Struct_0200ffc0*)gameState);
    ((GameState*)gameState)->GetUnknownGameObject();
    int queueHeadType = GetQueueHeadType_02046b24((QueueNode_02015438**)taskQueue);
    void* queueHead = GetQueueHead_02046b1c((Queue_02046b1c*)taskQueue);
    if (ship == 0) {
        return;
    }
    if (queueHeadType == 10 && ((struct Struct_020a654c_2*)queueHead)->isRunning_3_ != 0) {
        return;
    }
    if (queueHeadType == 3) {
        if (IsBrightnessTransitionActive((GameResources*)gameResources) == 0) {
            return;
        }
    }
    UpdateShip_020a75ec(ship);
    if (TestFlags00((GameResources*)gameResources, 0x2020) == 0) {
        UpdateGameObjectCollisionAtCurrentPosition_ov017_02193428(ship, (void*)1);
    }
    if (*zone == 0x2710) {
        func_020a7ce0(ship);
    }
    if (TestFlags00((GameResources*)gameResources, 0x2020) != 0) {
        return;
    }
    struct Struct_020a654c_3 landing;
    landing.zoneId_4_ = 0;
    landing.landingKind_0_ = 0;
    if (func_020a7d74(ship, &landing.zoneId_4_, &landing.landingKind_0_) == 0) {
        return;
    }
    if (landing.landingKind_0_ != 0 && landing.landingKind_0_ == 1) {
        landing.zoneId_4_ = 0x76c;
    }
    if (landing.zoneId_4_ == 0) {
        return;
    }
    if (IsQueueEmpty_02046b08((void**)gameResources->pTaskQueue_36fc_) == 0) {
        return;
    }
    func_ov017_021a93f0(gameResources, landing.zoneId_4_, 0);
}
