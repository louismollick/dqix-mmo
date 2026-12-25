#include <globaldefs.h>
#include <NitroSDK/Interrupts.h>
#include "NitroSDK/Cache.h"

struct Struct_01ff8300_3 {
    Struct_01ff8300_3* unknown_0_;
};

struct Struct_02112780_4 {
    Struct_01ff8300_3* unknown_0_;
    unsigned long unknown_4_;
    Struct_01ff8300_3* pPendingHead_8_;
    Struct_01ff8300_3* pPendingTail_c_;
    Struct_01ff8300_3* unknown_10_;
    int unknown_14_;
    int nextSendSlot_18_;
    int outstandingBatchCount_1c_;
    unsigned long nextBatchNumber_20_;
};

extern Struct_02112780_4 gSoundCommandQueue_02112780;
extern Struct_01ff8300_3* gSentSoundCommandBatches_021127a4[9];
extern unsigned char gSoundCommandPool_02112a60[0x1800];

int SendCommandToArm7(int command, int data, bool error);
extern "C" void SignalSoundCommandsToArm7_020d2880();
extern "C" void* func_020d22f4(unsigned long arg0);

// USA: SendSoundCommands_020d24c4
extern "C" ARM int SendSoundCommands_020d24c4(unsigned long flags) {
    int priorState = DisableIRQInterrupts();
    if (gSoundCommandQueue_02112780.pPendingHead_8_ == NULL) {
        SetIRQInterruptState(priorState);
        return true;
    }
    if (gSoundCommandQueue_02112780.outstandingBatchCount_1c_ >= 8) {
        if (!(flags & 1)) {
            SetIRQInterruptState(priorState);
            return false;
        }
        do {
            func_020d22f4(1);
        } while (gSoundCommandQueue_02112780.outstandingBatchCount_1c_ >= 8);
        if (gSoundCommandQueue_02112780.pPendingHead_8_ == NULL) {
            SetIRQInterruptState(priorState);
            return true;
        }
    }
    CleanInvalidateCacheRange((const void*)(gSoundCommandPool_02112a60), sizeof(gSoundCommandPool_02112a60));
    if (SendCommandToArm7(7, (int)gSoundCommandQueue_02112780.pPendingHead_8_, false) < 0) {
        if (!(flags & 1)) {
            SetIRQInterruptState(priorState);
            return false;
        }
        while (gSoundCommandQueue_02112780.outstandingBatchCount_1c_ >= 8 ||
               SendCommandToArm7(7, (int)gSoundCommandQueue_02112780.pPendingHead_8_, false) < 0) {
            SetIRQInterruptState(priorState);
            func_020d22f4(0);
            priorState = DisableIRQInterrupts();
            CleanInvalidateCacheRange((const void*)(gSoundCommandPool_02112a60), sizeof(gSoundCommandPool_02112a60));
            if (gSoundCommandQueue_02112780.pPendingHead_8_ == NULL) {
                SetIRQInterruptState(priorState);
                return true;
            }
        }
    }
    gSentSoundCommandBatches_021127a4[gSoundCommandQueue_02112780.nextSendSlot_18_] = gSoundCommandQueue_02112780.pPendingHead_8_;
    gSoundCommandQueue_02112780.nextSendSlot_18_++;
    if (gSoundCommandQueue_02112780.nextSendSlot_18_ > 8)
        gSoundCommandQueue_02112780.nextSendSlot_18_ = 0;
    gSoundCommandQueue_02112780.pPendingHead_8_ = NULL;
    gSoundCommandQueue_02112780.pPendingTail_c_ = NULL;
    gSoundCommandQueue_02112780.outstandingBatchCount_1c_++;
    gSoundCommandQueue_02112780.nextBatchNumber_20_++;
    SetIRQInterruptState(priorState);
    if (flags & 2)
        SignalSoundCommandsToArm7_020d2880();
    return true;
}
