#include <globaldefs.h>
#include "NitroSDK/Cache.h"

extern "C" void LoadToMainBG0CharacterData(int arg0, int arg1, unsigned int arg2);
extern "C" void LoadToMainBG1CharacterData(int arg0, int arg1, unsigned int arg2);
extern "C" void LoadToMainBG2CharacterData(int arg0, int arg1, unsigned int arg2);
extern "C" void LoadToMainBG3CharacterData(int arg0, int arg1, unsigned int arg2);
extern "C" void LoadToSubBG0CharacterData(int arg0, int arg1, unsigned int arg2);
extern "C" void LoadToSubBG1CharacterData(int arg0, int arg1, unsigned int arg2);
extern "C" void LoadToSubBG2CharacterData(int arg0, int arg1, unsigned int arg2);
extern "C" void LoadToSubBG3CharacterData(int arg0, int arg1, unsigned int arg2);

// USA: AppendBGCharacterData_0203b784
extern "C" ARM int AppendBGCharacterData_0203b784(int* bgVRAMManager, int isSubScreen, int bgIndex, int characterData, unsigned int size, unsigned int tileCount) {
    int* tileCounts = (int*)((char*)bgVRAMManager + 0x20);
    int offset = bgVRAMManager[isSubScreen];
    bgVRAMManager[isSubScreen] = offset + size;
    int firstTile = *(int*)((char*)&bgVRAMManager[isSubScreen] + 0x20);
    int previousTileCount = tileCounts[isSubScreen];
    tileCounts[isSubScreen] = previousTileCount + tileCount;
    CleanInvalidateCacheRange((const void*)((void*)characterData), size);
    switch (isSubScreen) {
    case 0:
        switch (bgIndex) {
        case 0: LoadToMainBG0CharacterData(characterData, offset, size); break;
        case 1: LoadToMainBG1CharacterData(characterData, offset, size); break;
        case 2: LoadToMainBG2CharacterData(characterData, offset, size); break;
        case 3: LoadToMainBG3CharacterData(characterData, offset, size); break;
        }
        break;
    case 1:
        switch (bgIndex) {
        case 0: LoadToSubBG0CharacterData(characterData, offset, size); break;
        case 1: LoadToSubBG1CharacterData(characterData, offset, size); break;
        case 2: LoadToSubBG2CharacterData(characterData, offset, size); break;
        case 3: LoadToSubBG3CharacterData(characterData, offset, size); break;
        }
        break;
    }
    return firstTile;
}
