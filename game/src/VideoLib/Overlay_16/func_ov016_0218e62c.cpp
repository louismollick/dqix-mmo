#include <globaldefs.h>

extern "C" void FreeMovieFileReaderMemory_ov016_0218f4fc(void* reader);

// USA: FreeMovieFileReader_ov016_0218e62c
extern "C" ARM void* FreeMovieFileReader_ov016_0218e62c(void* reader) {
    FreeMovieFileReaderMemory_ov016_0218f4fc(reader);
    return reader;
}
