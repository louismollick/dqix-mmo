#include <globaldefs.h>
#include "std_library_functions.h"

extern char gSubBG0ScreenBuffer_021065d8[];
extern char gSubBG1ScreenBuffer_02105fd8[];

// USA: FillBGScreenBuffer_0203b718
extern "C" ARM void FillBGScreenBuffer_0203b718(void* bgVRAMManager, int screen, int bg, int fillByte) {
    char* bgVRAMManagerBytes = (char*)bgVRAMManager;
    switch (screen) {
    case 0:
    case 1:
        switch (bg) {
        case 0:
            memset(gSubBG0ScreenBuffer_021065d8, fillByte, 0x1000);
            break;
        case 1:
            memset(gSubBG1ScreenBuffer_02105fd8, fillByte, 0x600);
            break;
        }
        break;
    }
    ((int*)(bgVRAMManagerBytes + 0x40))[bg + screen * 4] = 1;
}
