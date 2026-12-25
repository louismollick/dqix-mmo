#include <globaldefs.h>
#if defined(jpn)
enum { Enum_020dc70c_3276 = 0xa6c };
#else
enum { Enum_020dc70c_3276 = 0xccc };
#endif
#include "GameState/GameState.h"
#include "NitroSDK/Cache.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" void* GetPartyMemberColorPalettes_020a6084(void);

extern "C" int LoadToMainObjStandardPalette(int arg0, int arg1, unsigned int arg2);
extern "C" void LoadToMainBGStandardPalette(int src, int dstOffset, unsigned int size);
extern "C" int LoadToSubObjStandardPalette(int arg0, int arg1, unsigned int arg2);
extern "C" void LoadToSubBGStandardPalette(int src, int dstOffset, unsigned int size);

// USA: LoadPartyMemberColor_020dc70c
extern "C" ARM void LoadPartyMemberColor_020dc70c(int partyMemberIndex, int sourceColorIndex, int isSubScreen, int isObj, unsigned short paletteIndex, unsigned short colorIndex, unsigned int size) {
    GameState* gameState = GameState::GetInstance();
    GameObject* member = gameState->GetPartyMemberByIndex(partyMemberIndex);
    if (member == NULL)
        return;
    int memberData = func_02053c6c((unsigned char*)member);
    if (memberData == 0)
        return;
    unsigned char colorSet = *(unsigned char*)(memberData + 0x56a);
    unsigned int colorSlot = (paletteIndex << 4) + colorIndex;
    unsigned int endOffset = size + (colorSlot << 1);
    if (endOffset > 0x200)
        return;
    unsigned int destinationOffset = colorSlot << 1;
    int palettes = (int)GetPartyMemberColorPalettes_020a6084();
    int source = palettes + (colorSet << 5) + (sourceColorIndex << 1);
    CleanInvalidateCacheRange((const void*)((void*)source), size);
    if (isSubScreen == 0) {
        if (isObj != 0)
            LoadToMainObjStandardPalette(source, destinationOffset, size);
        else
            LoadToMainBGStandardPalette(source, destinationOffset, size);
    } else {
        if (isObj != 0)
            LoadToSubObjStandardPalette(source, destinationOffset, size);
        else
            LoadToSubBGStandardPalette(source, destinationOffset, size);
    }
    *(int*)((unsigned char*)GameState::GetInstance() + 0x5000 + Enum_020dc70c_3276) &= ~2;
}
