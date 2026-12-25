#include <globaldefs.h>

struct Struct_020d76b8_2 {
    char unknown_0_[0x26];
    unsigned short visibleMask_26_;
};

struct Struct_020d76b8 {
    char unknown_0_[0xa00];
    struct Struct_020d76b8_2 unknown_a00_;
};

// USA: MarkCombatantVisible_020d76b8
extern "C" ARM void MarkCombatantVisible_020d76b8(struct Struct_020d76b8* combatantSlots, int combatantIndex) {
    if (combatantIndex >= 0xc0) {
        combatantIndex -= 0xbc;
    }
    combatantSlots->unknown_a00_.visibleMask_26_ |= 1 << combatantIndex;
}
