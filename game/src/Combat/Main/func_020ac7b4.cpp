#include <globaldefs.h>

#if defined(jpn)
enum { Enum_020ac7b4_23752 = 0x5a68, Enum_020ac7b4_25472 = 0x6120 };
#else
enum { Enum_020ac7b4_23752 = 0x5cc8, Enum_020ac7b4_25472 = 0x6380 };
#endif

#include "GameState/GameState.h"
#include "std_library_functions.h"

extern "C" int ReadSaveMemory_02075910(int offset, void* destination, int length, int isAsync);
extern "C" int ComputeCRC32_01ff85b8(void* bytes, int length);
extern "C" void WriteSaveMemory_02075acc(int offset, void* source, int length, int isAsync);
struct Struct_02011544;
extern "C" void RequestErrorScreen_02011544(Struct_02011544* gameState);

struct Struct_020ac7b4 {
    int checksum_0_;
    char unknown_4_[0x5c];
};

// USA: WriteWifiSaveBlock_020ac7b4
extern "C" ARM int WriteWifiSaveBlock_020ac7b4(int isSecondCopy) {
    GameState* gameState = GameState::GetInstance();
    int testByte;
    if (!ReadSaveMemory_02075910(0, &testByte, 1, 0)) {
        *(unsigned char*)((char*)gameState + Enum_020ac7b4_23752) = 1;
        RequestErrorScreen_02011544((Struct_02011544*)gameState);
        return 0;
    }

    struct Struct_020ac7b4 saveBlock;
    memset(&saveBlock, 0, 0x60);
    memcpy(&saveBlock, (char*)gameState + Enum_020ac7b4_25472, 0x54);
    saveBlock.checksum_0_ = ComputeCRC32_01ff85b8((char*)&saveBlock + 4, 0x5c);
    WriteSaveMemory_02075acc(isSecondCopy ? 0x8024 : 0x24, &saveBlock, 0x60, 0);
    return 1;
}
