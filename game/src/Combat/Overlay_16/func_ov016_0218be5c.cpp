#include <globaldefs.h>

extern char data_ov016_0219d0c0[];

#if defined(jpn)
static const int bankSelectionOffset = 0x34;
#else
static const int bankSelectionOffset = 0x18;
#endif

// USA: GetMovieBackBuffer_ov016_0218be5c
extern "C" ARM int GetMovieBackBuffer_ov016_0218be5c(void) {
    int shownBufferIndex = *(int*)(data_ov016_0219d0c0 + bankSelectionOffset);
    if (shownBufferIndex == 0) {
        return 0x6820000;
    }
    return 0x6800000;
}
