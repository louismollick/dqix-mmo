#include <globaldefs.h>

struct Struct_ov025_021eee48 { unsigned int unknown_0_[4]; };

struct Struct_ov025_021dcf14_8 {
    unsigned int motionType_0_;
    unsigned int delayMs_4_;
    struct Struct_ov025_021eee48 unknown_8_;
    struct Struct_ov025_021dcf14_8* pNext_18_;
};

struct Struct_ov025_021dcf14_7 {
    char unknown_0_[0xe0];
    struct Struct_ov025_021dcf14_8* pActiveMotions_e0_;
    struct Struct_ov025_021dcf14_8* pFreeMotions_e4_;
};

// USA: QueueCombatantMotion_ov025_021eee48
extern "C" ARM void QueueCombatantMotion_ov025_021eee48(struct Struct_ov025_021dcf14_7* queue, struct Struct_ov025_021dcf14_8* motion) {
    struct Struct_ov025_021dcf14_8* freeMotion = queue->pFreeMotions_e4_;
    if (freeMotion == NULL) {
        return;
    }
    struct Struct_ov025_021dcf14_8* nextFreeMotion = freeMotion->pNext_18_;
    freeMotion->motionType_0_ = motion->motionType_0_;
    freeMotion->delayMs_4_ = motion->delayMs_4_;
    freeMotion->unknown_8_ = motion->unknown_8_;
    freeMotion->pNext_18_ = motion->pNext_18_;
    queue->pFreeMotions_e4_ = nextFreeMotion;
    freeMotion->pNext_18_ = queue->pActiveMotions_e0_;
    queue->pActiveMotions_e0_ = freeMotion;
}
