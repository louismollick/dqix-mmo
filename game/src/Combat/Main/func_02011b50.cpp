#include <globaldefs.h>

enum { Enum_02011b50_988 = 0x3dc };

// USA: TestRealmOfTheMightyFlags_02011b50
extern "C" ARM int TestRealmOfTheMightyFlags_02011b50(void* gameState, int flagMask) {
    unsigned char* gameStateBytes = (unsigned char*)gameState;
    return ((gameStateBytes + 0x6000)[Enum_02011b50_988] & flagMask) != 0;
}
