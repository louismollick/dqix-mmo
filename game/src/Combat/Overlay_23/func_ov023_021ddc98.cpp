#include <globaldefs.h>
#include "NitroSDK/Cache.h"

struct Struct_ov023_021ddc98 {
#if defined(jpn)
    char unknown1_0_[0x6f8];
#else
    char unknown_0_[0x77c];
#endif

    signed char isSubScreen_77c_;
};

struct Struct_ov023_021ff9e0_10 {
#if defined(jpn)
    char unknown_0_[0x14];
    void* pCharacterData_4_;
    int unknown_18_;
    Struct_ov023_021ddc98* pItemInfoPanel_20_;

#else
    void* unknown1_0_;
    void* pCharacterData_4_;
    void* unknown_8_;
    int unknown_c_;
    int unknown_10_;
    void* unknown_14_;
    int unknown1_18_;
    int unknown_1c_;
    Struct_ov023_021ddc98* pItemInfoPanel_20_;

#endif
};
extern "C" Struct_ov023_021ff9e0_10 data_ov023_021ff9e0;

struct Struct_ov023_021ddc98_2 {
    char unknown_0_[0xa8];
    short width_a8_;
    short height_aa_;
    short tileX_ac_;
    short tileY_ae_;
};

extern "C" void LoadToSubBG0CharacterData(const void* src, unsigned int offset, unsigned int size);
extern "C" void LoadToMainBG1CharacterData(const void* src, unsigned int offset, unsigned int size);
extern "C" void LoadToMainBG2CharacterData(const void* src, unsigned int offset, unsigned int size);
extern "C" unsigned short* func_ov023_021db2b8(signed char arg0, int arg1);

#if defined(jpn)
extern "C" unsigned short* GetSubBG0ScreenBase();
extern "C" unsigned short* GetMainBG1ScreenBase();
extern "C" unsigned short* GetMainBG2ScreenBase();
#endif
// USA: LoadTextWindowToItemInfoPanelBG_ov023_021ddc98
extern "C" ARM unsigned int LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(Struct_ov023_021ddc98_2* textWindow, unsigned int characterDataOffset, unsigned short paletteIndex, int isMainBG1)
{
    unsigned int characterDataSize = 0;
    short width;
    signed char isSubScreen;
    short height;
    short tileX;
    unsigned int characterIndex;
    int tileY;
    unsigned short* screenBase;
    short i;
    unsigned short* screenEntry;
    short j;
    unsigned short entryValue;
    if (data_ov023_021ff9e0.pCharacterData_4_ != NULL && textWindow != NULL)
    {
        width = textWindow->width_a8_;
        isSubScreen = data_ov023_021ff9e0.pItemInfoPanel_20_->isSubScreen_77c_;
        height = textWindow->height_aa_;
        characterDataSize = (width * height) << 5;
        tileX = textWindow->tileX_ac_;
        tileY = textWindow->tileY_ae_;
        if (isSubScreen == 1)
        {
            CleanInvalidateCacheRange((const void*)(data_ov023_021ff9e0.pCharacterData_4_), characterDataSize);
            LoadToSubBG0CharacterData(data_ov023_021ff9e0.pCharacterData_4_, characterDataOffset, characterDataSize);
        }
        else
        {
            CleanInvalidateCacheRange((const void*)(data_ov023_021ff9e0.pCharacterData_4_), characterDataSize);
            if (isMainBG1)
                LoadToMainBG1CharacterData(data_ov023_021ff9e0.pCharacterData_4_, characterDataOffset, characterDataSize);
            else
                LoadToMainBG2CharacterData(data_ov023_021ff9e0.pCharacterData_4_, characterDataOffset, characterDataSize);
        }
        characterIndex = (characterDataOffset << 11) >> 16;
#if defined(jpn)
        if (isSubScreen == 1) screenBase = GetSubBG0ScreenBase();
        else if (isMainBG1) screenBase = GetMainBG1ScreenBase();
        else screenBase = GetMainBG2ScreenBase();
#else
        screenBase = func_ov023_021db2b8(isSubScreen, isMainBG1);
#endif

        if (screenBase != NULL)
        {
            for (i = 0; i < height; i++)
            {
                screenEntry = screenBase + (tileY << 5) + tileX;
                for (j = 0; j < width; j++)
                {
                    entryValue = characterIndex;
                    entryValue |= paletteIndex << 12;
                    CleanInvalidateCacheRange((const void*)(&entryValue), 2);
                    *screenEntry = entryValue;
                    characterIndex = (unsigned short)(characterIndex + 1);
                    screenEntry++;
                }
                tileY++;
            }
        }
    }
    return characterDataSize;
}
