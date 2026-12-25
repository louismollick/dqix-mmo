#include <globaldefs.h>

struct Struct_ov001_0215acb4 { int objectType_0_; int objectIndex_4_; int unknown_8_; int pObject_c_; };

// USA: ResetEventObjectSlot_ov001_0215acb4
extern "C" ARM void ResetEventObjectSlot_ov001_0215acb4(Struct_ov001_0215acb4* eventObjectSlot) {
    eventObjectSlot->objectType_0_ = -1;
    eventObjectSlot->objectIndex_4_ = -1;
    eventObjectSlot->unknown_8_ = 1;
    eventObjectSlot->pObject_c_ = 0;
}
