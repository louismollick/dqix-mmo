#include <globaldefs.h>

// USA: GetPitfallZoneIdAndPosition_020120a0
extern "C" ARM void* GetPitfallZoneIdAndPosition_020120a0(char* gameState, unsigned int diggerObjectIndex) {
    if (diggerObjectIndex < 4) {
#if defined(jpn)
        return gameState + 0x729e + diggerObjectIndex * 8;
#else
        return gameState + 0x74de + diggerObjectIndex * 8;
#endif
    }
    return NULL;
}
