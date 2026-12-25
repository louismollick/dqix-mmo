#include <globaldefs.h>

extern "C" void func_020d1e70(int arg0, int arg1);
extern "C" void QueueStopSoundSlotCommand_020d1de8(int slotIndex);
extern "C" void ReleaseSoundSlot_020bc79c(void*);

struct Struct_020bc2f0_2 {
    char unknown_0_[0x2c];
    unsigned char state_2c_;
    char unknown_2d_[0x3c - 0x2d];
    unsigned char slotIndex_3c_;
};

// USA: StopSoundSlotNow_020bc6fc
extern "C" ARM void StopSoundSlotNow_020bc6fc(struct Struct_020bc2f0_2* slot) {
    if (slot->state_2c_ == 2) {
        func_020d1e70(slot->slotIndex_3c_, 0xfffffd2d);
    }
    QueueStopSoundSlotCommand_020d1de8(slot->slotIndex_3c_);
    ReleaseSoundSlot_020bc79c(slot);
}
