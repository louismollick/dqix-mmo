#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void InitTextWindow_0204c684(void* textWindow);
int AllocateVRAMStagingMemory(unsigned int);

#if defined(jpn)
enum { Enum_02044c74_2509 = 0x7fe, Enum_02044c74_8 = 12 };
#else
enum { Enum_02044c74_2509 = 0x9cd, Enum_02044c74_8 = 8 };
#endif

// USA: InitMessageTextWindow_02044c74
extern "C" ARM void InitMessageTextWindow_02044c74(void* messageWindow, void* textWindow) {
    char* messageWindowBytes = (char*)messageWindow;
    char* textWindowBytes = (char*)textWindow;
    InitTextWindow_0204c684(textWindow);
    void* characterData = (void*)AllocateVRAMStagingMemory(0x4800);
    if (characterData) {
        unsigned char* flagBase = (unsigned char*)(messageWindowBytes + 0x1000);
        if (flagBase[Enum_02044c74_2509]) {
            flagBase[Enum_02044c74_2509] = 0;
            memset(characterData, 0, 0x4800);
        }
        *(short*)(textWindowBytes + 0xac) = 0;
        *(short*)(textWindowBytes + 0xae) = 6;
        *(short*)(textWindowBytes + 0xa8) = 0x20;
        *(short*)(textWindowBytes + 0xaa) = 0x12;
        *(void**)(textWindowBytes + 0x8) = characterData;
        *(int*)(textWindowBytes + 0xa4) = 0x4800;
        *(int*)(textWindowBytes + 0xa0) = 0;
        *(short*)(textWindowBytes + 0xc2) = 0;
        *(short*)(textWindowBytes + 0xb0) = 0;
        *(short*)(textWindowBytes + 0xb2) = 0;
        *(short*)(textWindowBytes + 0xb4) = Enum_02044c74_8;
        *(short*)(textWindowBytes + 0xb6) = Enum_02044c74_8;
        *(short*)(textWindowBytes + 0xb8) = Enum_02044c74_8;
        *(short*)(textWindowBytes + 0xba) = Enum_02044c74_8;
    }
}
