#include <globaldefs.h>

extern "C" int GetMovieFrameRate_ov016_0218ef1c(void* decoder);

// USA: GetMovieFrameRate_ov016_0218e678
extern "C" ARM int GetMovieFrameRate_ov016_0218e678(void* decoder) {
    if (decoder == NULL) {
        return 0;
    }
    return GetMovieFrameRate_ov016_0218ef1c(decoder);
}
