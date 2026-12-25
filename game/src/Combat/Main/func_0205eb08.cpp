#include <globaldefs.h>

extern "C" void RestoreSoundHeapState_0203aa80(void* manager, int heapState);

struct Struct_02108760_4 {
    char unknown_0_[0xb8];
    int baseSetHeapState_b8_;
    char unknown_bc_[4];
    int extraSetBaseHeapState_c0_;
};

// USA: RestoreBaseSetSoundHeapState_0205eb08
extern "C" ARM void RestoreBaseSetSoundHeapState_0205eb08(struct Struct_02108760_4* manager) {
    RestoreSoundHeapState_0203aa80(manager, manager->baseSetHeapState_b8_);
    manager->extraSetBaseHeapState_c0_ = manager->baseSetHeapState_b8_;
}
