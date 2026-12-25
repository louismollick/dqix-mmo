#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_02054280 {
    short memberIndex_0_;
    SafeAllocator allocators_4_[10];
};

// USA: ResetPartyMemberSlot_02054280
extern "C" ARM void ResetPartyMemberSlot_02054280(struct Struct_02054280* slot) {
    int i;
    slot->memberIndex_0_ = -1;
    for (i = 0; i < 10; i++) {
        slot->allocators_4_[i].ResetAllocatorPointer();
    }
}
