#include <globaldefs.h>

enum { Enum_02012084_29918 = 0x74de };

#include "std_library_functions.h"

// USA: ClearPitfallZoneIdAndPositions_02012084
extern "C" ARM void* ClearPitfallZoneIdAndPositions_02012084(unsigned char* gameState) {
    return memset(gameState + Enum_02012084_29918, 0, 0x20);
}
