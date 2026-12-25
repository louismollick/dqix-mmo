#include <globaldefs.h>

extern "C" void* AllocateMovieMemory_ov016_0218bc8c(unsigned int);

// USA: AllocateMovieDecoderMemory_ov016_0218e7a4
extern "C" ARM void* AllocateMovieDecoderMemory_ov016_0218e7a4(unsigned int size) {
    return AllocateMovieMemory_ov016_0218bc8c(size);
}
