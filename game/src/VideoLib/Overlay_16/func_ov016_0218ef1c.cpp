#include <globaldefs.h>

// USA: GetMovieFrameRate_ov016_0218ef1c
extern "C" ARM int GetMovieFrameRate_ov016_0218ef1c(void* decoder) {
    return *(int*)((char*)decoder + 0x18);
}
