#include <globaldefs.h>

extern "C" void DestroyMovieDecoder_ov016_0218e7ec(void*);
extern "C" void FreeMovieDecoderMemory_ov016_0218e7b0(void* decoder);

// USA: DeleteMovieDecoder_ov016_0218e640
extern "C" ARM void DeleteMovieDecoder_ov016_0218e640(void* decoder) {
    if (decoder != NULL && decoder != NULL) {
        DestroyMovieDecoder_ov016_0218e7ec(decoder);
        FreeMovieDecoderMemory_ov016_0218e7b0(decoder);
    }
}
