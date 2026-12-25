#include <globaldefs.h>

extern "C" void* AllocateMovieMemory_ov016_0218bc8c(unsigned int);

// USA: AllocateMovieFileReaderMemory_ov016_0218f4f0
extern "C" ARM void* AllocateMovieFileReaderMemory_ov016_0218f4f0(unsigned int size) {
    return AllocateMovieMemory_ov016_0218bc8c(size);
}
