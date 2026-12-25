#include <globaldefs.h>

extern "C" unsigned char* GetFieldItemSpots_0208e0a8(unsigned char* arg0);

#if defined(jpn)
enum { Enum_020120d4_3290 = 0xa7a };
#else
enum { Enum_020120d4_3290 = 0xcda };
#endif

// USA: SetFieldItemSpotSetIndex_020120d4
extern "C" ARM void SetFieldItemSpotSetIndex_020120d4(unsigned char* gameState, unsigned char spotSetIndex) {
    unsigned char* gameStateBytes = gameState + 0x5000;
    gameStateBytes[Enum_020120d4_3290] = spotSetIndex;
    unsigned char* fieldItemSpots = GetFieldItemSpots_0208e0a8(gameStateBytes);
    fieldItemSpots[0xa] = 0;
}
