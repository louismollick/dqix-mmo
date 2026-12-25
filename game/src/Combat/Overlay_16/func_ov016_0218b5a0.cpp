#include <globaldefs.h>
#include "Memory/SafeAllocator.h"


struct Struct_ov016_0218b5a0
{
    SafeAllocator allocator_0_;
};

// USA: InitMovieScene_ov016_0218b5a0
extern "C" ARM unsigned int InitMovieScene_ov016_0218b5a0(Struct_ov016_0218b5a0* scene) {
    scene->allocator_0_.ResetAllocatorPointer();
    return 1;
}
