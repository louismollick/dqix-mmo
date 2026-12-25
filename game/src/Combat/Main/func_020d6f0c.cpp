#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_020d6f0c {
    char unknown_0_[0xa28];
    SafeAllocator allocator_a28_;
};

// USA: DestroyCombatantSlotsAllocator_020d6f0c
extern "C" ARM void DestroyCombatantSlotsAllocator_020d6f0c(struct Struct_020d6f0c* combatantSlots) {
    if (combatantSlots->allocator_a28_.GetSignedAllocator() == NULL) return;
    combatantSlots->allocator_a28_.Destroy();
    combatantSlots->allocator_a28_.ResetAllocatorPointer();
}
