#include <globaldefs.h>
#include "NitroSDK/Memory/SignedAllocator.h"

struct Struct_020bc2f0_2;
extern "C" void StopSoundSlotNow_020bc6fc(struct Struct_020bc2f0_2*);

struct Struct_020bc180_2;
extern "C" void StartVolumeFade_020c0204(struct Struct_020bc180_2*, int, int);

extern "C" void SetSoundSlotPriority_020bc870(SignedAllocatorHeader*, unsigned char);

struct Struct_020bc548 {
    char unknown_0_[0x2c];
    unsigned char state_2c_;
};

// USA: StopSoundSlot_020bc548
extern "C" ARM void StopSoundSlot_020bc548(struct Struct_020bc548* slot, int fadeDuration) {
    if (slot == 0 || slot->state_2c_ == 0) return;
    if (fadeDuration == 0) {
        StopSoundSlotNow_020bc6fc((struct Struct_020bc2f0_2*)slot);
        return;
    }
    StartVolumeFade_020c0204((struct Struct_020bc180_2*)((char*)slot + 0x1c), 0, fadeDuration);
    SetSoundSlotPriority_020bc870((SignedAllocatorHeader*)slot, 0);
    slot->state_2c_ = 2;
}
