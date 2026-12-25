#include <globaldefs.h>

extern "C" void FreeMovieMemory_ov016_0218bca8(void*);

// USA: FreeMovieDecoderMemory_ov016_0218e7b0
extern "C" ARM void FreeMovieDecoderMemory_ov016_0218e7b0(void* decoder) {
    FreeMovieMemory_ov016_0218bca8(decoder);
}
