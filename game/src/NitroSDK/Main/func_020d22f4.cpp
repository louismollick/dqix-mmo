#include <globaldefs.h>
#include <NitroSDK/Interrupts.h>

struct Struct_020d22f4 {
    Struct_020d22f4* unknown_0_;
};

struct Struct_02112780_2 {
    Struct_020d22f4* pFreeHead_0_;
    unsigned long finishedBatchNumber_4_;
    unsigned char unknown_8_[8];
    Struct_020d22f4* pFreeTail_10_;
    int nextFinishedSlot_14_;
    unsigned char unknown_18_[4];
    int outstandingBatchCount_1c_;
};

extern Struct_02112780_2 gSoundCommandQueue_02112780;
extern Struct_020d22f4* const gSentSoundCommandBatches_021127a4[9];

extern "C" unsigned long func_020d2a20();
extern "C" void BusyWait_020c976c(unsigned long cycles);

// USA: func_020d22f4
extern "C" ARM void* func_020d22f4(unsigned long arg0) {
    int var0 = DisableIRQInterrupts();
    Struct_020d22f4* var1;
    Struct_020d22f4* var2;
    if (arg0 & 1) {
        if (gSoundCommandQueue_02112780.finishedBatchNumber_4_ == func_020d2a20()) {
            do {
                SetIRQInterruptState(var0);
                BusyWait_020c976c(100);
                var0 = DisableIRQInterrupts();
            } while (gSoundCommandQueue_02112780.finishedBatchNumber_4_ == func_020d2a20());
        }
    } else if (gSoundCommandQueue_02112780.finishedBatchNumber_4_ == func_020d2a20()) {
        SetIRQInterruptState(var0);
        return NULL;
    }
    var1 = gSentSoundCommandBatches_021127a4[gSoundCommandQueue_02112780.nextFinishedSlot_14_];
    if (++gSoundCommandQueue_02112780.nextFinishedSlot_14_ > 8)
        gSoundCommandQueue_02112780.nextFinishedSlot_14_ = 0;
    var2 = var1;
    if (var2->unknown_0_ != NULL) {
        do {
            var2 = var2->unknown_0_;
        } while (var2->unknown_0_ != NULL);
    }
    if (gSoundCommandQueue_02112780.pFreeTail_10_ != NULL)
        gSoundCommandQueue_02112780.pFreeTail_10_->unknown_0_ = var1;
    else
        gSoundCommandQueue_02112780.pFreeHead_0_ = var1;
    gSoundCommandQueue_02112780.pFreeTail_10_ = var2;
    gSoundCommandQueue_02112780.outstandingBatchCount_1c_--;
    gSoundCommandQueue_02112780.finishedBatchNumber_4_++;
    SetIRQInterruptState(var0);
    return var1;
}
