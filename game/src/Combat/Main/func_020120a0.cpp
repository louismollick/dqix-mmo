#include <globaldefs.h>

// USA: GetPitfallZoneIdAndPosition_020120a0
extern "C" ARM void* GetPitfallZoneIdAndPosition_020120a0(char* gameState, unsigned int diggerObjectIndex) {
    if (diggerObjectIndex < 4) {
        return gameState + 0x74de + diggerObjectIndex * 8;
    }
    return NULL;
}
