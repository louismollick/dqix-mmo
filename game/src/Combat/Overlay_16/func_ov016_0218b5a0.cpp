#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

extern "C" unsigned int InitTextMenu_02029568(void*);

struct Struct_ov016_0218b5a0
{
    SafeAllocator allocator_0_;
    char movieMenu_14_[0x80];
    unsigned int isRepeating_94_;
};

// USA: InitMovieScene_ov016_0218b5a0
extern "C" ARM unsigned int InitMovieScene_ov016_0218b5a0(Struct_ov016_0218b5a0* scene) {
    scene->allocator_0_.ResetAllocatorPointer();
    InitTextMenu_02029568(scene->movieMenu_14_);
    scene->isRepeating_94_ = 1;
    return 1;
}
