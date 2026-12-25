#include <globaldefs.h>

extern "C" void FreeMovieMemory_ov016_0218bca8(void*);

// USA: FreeMovieFileReaderMemory_ov016_0218f4fc
extern "C" ARM void FreeMovieFileReaderMemory_ov016_0218f4fc(void* reader) {
    FreeMovieMemory_ov016_0218bca8(reader);
}
