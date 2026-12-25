#include <globaldefs.h>
#if defined(jpn)
enum { Enum_020ac3c8_260 = 0x2c4 };
enum { Enum_020ac3c8_29696 = 0x7000 };
#else
enum { Enum_020ac3c8_260 = 0x104 };
enum { Enum_020ac3c8_29696 = 0x7400 };
#endif

#include "GameState/GameState.h"
#include "std_library_functions.h"

// USA: AddEarnedAccolades_020ac3c8
extern "C" ARM int AddEarnedAccolades_020ac3c8(unsigned int* earnedBits, short* accoladeIds, int idCount) {
    char* recordsBase;
    int i;
    memset(earnedBits, 0, 0x3c);
    recordsBase = (char*)GameState::GetInstance() + Enum_020ac3c8_260;
    memcpy(earnedBits, recordsBase + Enum_020ac3c8_29696, 0x3c);
    for (i = 0; i < idCount; i++) {
        short accoladeId = accoladeIds[i];
        if (accoladeId > 0) {
            earnedBits[accoladeId / 32] |= (1 << (accoladeId % 32));
        }
    }
    memcpy(recordsBase + Enum_020ac3c8_29696, earnedBits, 0x3c);
    return 1;
}
