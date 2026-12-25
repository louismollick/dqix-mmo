#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void LoadToSubBG0CharacterData(int arg0, int arg1, unsigned int arg2);
extern "C" void LoadToSubBG1CharacterData(int arg0, int arg1, unsigned int arg2);
extern int gSubBG0ScreenBuffer_021065d8;
extern int gSubBG1ScreenBuffer_02105fd8;

// USA: ReserveFirstBGTile_0203b678
extern "C" ARM void ReserveFirstBGTile_0203b678(int* bgVRAMManager, int isSubScreen, int bgIndex) {
    char blankTile[0x20];
    bgVRAMManager[isSubScreen] = 0x20;
    *(int*)((char*)&bgVRAMManager[isSubScreen] + 0x20) = 1;
    memset(blankTile, 0, sizeof(blankTile));
    if (isSubScreen == 1) {
        switch (bgIndex) {
        case 0:
            memset(&gSubBG0ScreenBuffer_021065d8, 0, 0x1000);
            LoadToSubBG0CharacterData((int)blankTile, 0, 0x20);
            break;
        case 1:
            memset(&gSubBG1ScreenBuffer_02105fd8, 0, 0x600);
            LoadToSubBG1CharacterData((int)blankTile, 0, 0x20);
            break;
        }
    }
}
