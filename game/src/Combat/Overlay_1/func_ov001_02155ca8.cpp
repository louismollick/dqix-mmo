#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void* GetWirelessLockTable_020e2ff8(void);
struct WirelessLockTable_0208ab34;
extern "C" int GetWirelessLockStatus_020e34bc(struct WirelessLockTable_0208ab34* lockTable, int lockId);
extern "C" void func_ov017_021bd5d0(void);
struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);
extern "C" void ReleaseWirelessLock_020e3428(void* lockTable, int lockId);
struct WirelessLock_0208ab34_2;
extern "C" void func_020e3468(struct WirelessLock_0208ab34_2* arg0, int arg1);
extern "C" void QueueWirelessLockRequest_020e3368(unsigned char* lockTable, unsigned char lockId);
struct Struct_ov001_02154de4;
extern "C" int StartEventScriptOrQueueLoads_ov001_02154de4(struct Struct_ov001_02154de4* eventTask);

struct Struct_ov001_02155ca8 {
    char unknown_0_[0xa];
    unsigned short state_a_;
    #if defined(jpn)
    char unknown_c_[0xf4 - 0xc];
#else
    char unknown1_c_[0xf8 - 0xc];
#endif
    unsigned int unknown_f8_0_ : 27;
    unsigned int unknown_fb_3_ : 5;
};

// USA: UpdateEventWirelessLockState_ov001_02155ca8
extern "C" ARM int UpdateEventWirelessLockState_ov001_02155ca8(struct Struct_ov001_02155ca8* eventTask) {
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    if (eventTask->unknown_f8_0_ & 0x10) {
        if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
            void* lockTable = GetWirelessLockTable_020e2ff8();
            int lockStatus = GetWirelessLockStatus_020e34bc((struct WirelessLockTable_0208ab34*)lockTable, 1);
            if (lockStatus == 1) {
                func_ov017_021bd5d0();
                DisablePlayerControl_020397cc((struct Struct_02018300_3*)gameState->GetUnknownGameObject(), 1);
                ReleaseWirelessLock_020e3428(lockTable, 1);
            } else {
                if ((unsigned int)(lockStatus - 3) > 2) {
                    return eventTask->state_a_;
                }
                func_020e3468((struct WirelessLock_0208ab34_2*)lockTable, 1);
                QueueWirelessLockRequest_020e3368((unsigned char*)lockTable, 1);
                return eventTask->state_a_;
            }
        }
    }
    return StartEventScriptOrQueueLoads_ov001_02154de4((struct Struct_ov001_02154de4*)eventTask);
}
