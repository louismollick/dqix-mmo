#include <globaldefs.h>

// USA: GetMovieFrameCount_ov016_0218ef24
extern "C" ARM int GetMovieFrameCount_ov016_0218ef24(void* decoder) {
    return *(int*)((char*)decoder + 0xc);
}
