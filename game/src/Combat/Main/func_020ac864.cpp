#include <globaldefs.h>

#if defined(jpn)
enum { Enum_020ac864_3272 = 0xa68, Enum_020ac864_25472 = 0x6120 };
#else
enum { Enum_020ac864_3272 = 0xcc8, Enum_020ac864_25472 = 0x6380 };
#endif

#include "GameState/GameState.h"
#include "std_library_functions.h"

extern "C" int ReadSaveMemory_02075910(int offset, void* destination, unsigned int length, int isAsync);
extern "C" int ComputeCRC32_01ff85b8(void* bytes, int length);

struct Struct_020ac864 {
    int checksum_0_;
    char unknown_4_[0x5c];
};

// USA: LoadWifiSaveBlock_020ac864
extern "C" ARM int LoadWifiSaveBlock_020ac864(int isSecondCopy) {
    GameState* gameState = GameState::GetInstance();
    unsigned char* gameStateBytes = (unsigned char*)gameState + 0x5000;
    gameStateBytes[Enum_020ac864_3272] = 0;
    int isLoaded = 1;
    int saveOffset = isSecondCopy ? 0x8024 : 0x24;
    struct Struct_020ac864 saveBlock;
    if (!ReadSaveMemory_02075910(saveOffset, &saveBlock, 0x60, 0)) {
        isLoaded = 0;
    }
    if (isLoaded) {
        if (ComputeCRC32_01ff85b8((char*)&saveBlock + 4, 0x5c) != saveBlock.checksum_0_) {
            ((unsigned char*)gameState + 0x5000)[Enum_020ac864_3272] = isSecondCopy ? 3 : 2;
            isLoaded = 0;
        } else {
            memcpy((char*)gameState + Enum_020ac864_25472, &saveBlock, 0x54);
        }
    }
    return isLoaded;
}
