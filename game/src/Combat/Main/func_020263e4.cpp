#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_020263e4 {
    char unknown1_0_[0x76c];
    SafeAllocator* pAllocator_76c_;
    void* pBaseCharacterData_770_;
    int characterDataSize_774_;
};

// USA: FreeTreasureMapInfoCharacterData_020263e4
extern "C" ARM void FreeTreasureMapInfoCharacterData_020263e4(struct Struct_020263e4* display) {
    if (display->pAllocator_76c_ != NULL && display->pBaseCharacterData_770_ != NULL) {
        display->pAllocator_76c_->Free(display->pBaseCharacterData_770_);
    }
    display->pAllocator_76c_ = NULL;
    display->pBaseCharacterData_770_ = NULL;
    display->characterDataSize_774_ = 0;
}
