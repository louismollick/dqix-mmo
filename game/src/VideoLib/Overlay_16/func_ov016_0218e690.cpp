#include <globaldefs.h>

extern "C" int GetMovieFrameCount_ov016_0218ef24(void* decoder);

// USA: GetMovieFrameCount_ov016_0218e690
extern "C" ARM int GetMovieFrameCount_ov016_0218e690(void* decoder) {
    if (decoder == NULL) {
        return 0;
    }
    return GetMovieFrameCount_ov016_0218ef24(decoder);
}
