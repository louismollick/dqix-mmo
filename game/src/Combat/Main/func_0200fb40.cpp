#if defined(jpn)
#define SUBSTRUCT_LAST_BYTE_OFFSET 0x7ca6
#else
#define SUBSTRUCT_LAST_BYTE_OFFSET 0x7f7a
#endif
#if defined(jpn)
#define SUBSTRUCT_ARRAY_OFFSET 0x7ca2
#else
#define SUBSTRUCT_ARRAY_OFFSET 0x7f76
#endif
#if defined(jpn)
#define SUBSTRUCT_BYTE1_OFFSET 0x7ca1
#else
#define SUBSTRUCT_BYTE1_OFFSET 0x7f75
#endif
#if defined(jpn)
#define SUBSTRUCT_BYTE0_OFFSET 0x7ca0
#else
#define SUBSTRUCT_BYTE0_OFFSET 0x7f74
#endif
#include <globaldefs.h>

// USA: ClearCallToArmsState_0200fb40
extern "C" ARM void ClearCallToArmsState_0200fb40(void* gameState) {
    char* gameStateBytes = (char*)gameState;
    unsigned char i;
    gameStateBytes[SUBSTRUCT_BYTE0_OFFSET] = 0;
    gameStateBytes[SUBSTRUCT_BYTE1_OFFSET] = 0;
    for (i = 0; i < 4; i++) {
        (gameStateBytes + i)[SUBSTRUCT_ARRAY_OFFSET] = 0;
    }
    gameStateBytes[SUBSTRUCT_LAST_BYTE_OFFSET] = 0;
}
