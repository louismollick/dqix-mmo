#include <globaldefs.h>
#include "std_library_functions.h"
#include "NitroSDK/Cache.h"

struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void*, char*, int, int, int, int, void*);
#define DRAW_TEXT(s,t) OpenTextWindow_0205d304(s,t,0,0,0,1,NULL)
enum { Enum_ov013_02185cc0_56=0x34, Enum_ov013_02185cc0_1600=0x5cc, Enum_ov013_02185cc0_1620=0x5dc, Enum_ov013_02185cc0_2400=0x800 };
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, char* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, void* margins, int font);
#define DRAW_TEXT(s,t) OpenTextWindow_0205d304(s,t,0,0,0,1,NULL,0)
enum { Enum_ov013_02185cc0_56=0x38, Enum_ov013_02185cc0_1600=0x640, Enum_ov013_02185cc0_1620=0x654, Enum_ov013_02185cc0_2400=0x960 };
#endif
extern "C" void BuildSkillPointAllocationStatusWindowText_ov013_02185e40(void* allocationWindows, char* buffer);

struct Struct_ov013_02185cc0_3 {
    char unknown_0_[8];
    unsigned short* pOAMEntries_8_;
};
extern "C" Struct_ov013_02185cc0_3* GetSpriteSetMetatile_ov013_02184338(void* spriteSet, unsigned int metatileIndex);
extern "C" void* GetWindowTile_020421b0(int tileIndex);
void CleanCacheRange(const void* start, unsigned int size);
extern "C" void LoadToSubObjVRAM(const void* src, unsigned int offset, unsigned int size);
extern "C" void LoadToMainObjVRAM(const void* src, unsigned int offset, unsigned int size);

extern const int gSubScreenVocationIconMetatile_ov013_02187d9c[2];
extern const int gMainScreenVocationIconMetatile_ov013_02187da4[2];

struct Struct_ov013_02185cc0 {
    char unknown_0_[0xa0];
    short nextWidth_a0_;
    short nextHeight_a2_;
    short nextX_a4_;
    short nextY_a6_;
    short unknown_a8_;
    short unknown_aa_;
    short unknown_ac_;
    short nextLineHeight_ae_;
    unsigned char unknown_b0_;
    unsigned char nextWindowId_b1_;
    unsigned char unknown_b2_;
    unsigned char unknown_b3_;
    unsigned char unknown_b4_;
    unsigned char unknown_b5_;
};

struct Struct_ov013_02185cc0_2 {
    char unknown_0_[0x18];
    void* pSpriteSet_18_;
    char unknown_1c_[Enum_ov013_02185cc0_56 - 0x1c];
    Struct_ov013_02185cc0 windowManager_38_;
    char unknown_ee_[Enum_ov013_02185cc0_1600 - Enum_ov013_02185cc0_56 - sizeof(Struct_ov013_02185cc0)];
    bool isInBattle_640_;
    char unknown_641_[Enum_ov013_02185cc0_1620 - Enum_ov013_02185cc0_1600 - 1];
    void* pCharacterData_654_;
    char* pTextBuffer_658_;
    char unknown_65c_[0x6a8 - 0x65c];
    unsigned char vocation_6a8_;
};

// USA: OpenSkillPointAllocationStatusWindow_ov013_02185cc0
extern "C" ARM void OpenSkillPointAllocationStatusWindow_ov013_02185cc0(Struct_ov013_02185cc0_2* allocationWindows) {
    bool isInBattle;
    void* spriteSet;
    void* characterData;
    unsigned char vocation;
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)&allocationWindows->windowManager_38_, 0, 2);
    allocationWindows->windowManager_38_.nextWidth_a0_ = 0xf;
    allocationWindows->windowManager_38_.nextHeight_a2_ = 0xb;
    allocationWindows->windowManager_38_.nextX_a4_ = 1;
    allocationWindows->windowManager_38_.nextY_a6_ = 0xd;
    allocationWindows->windowManager_38_.unknown_a8_ = 6;
    allocationWindows->windowManager_38_.unknown_aa_ = 5;
    allocationWindows->windowManager_38_.unknown_ac_ = 0xa;
    allocationWindows->windowManager_38_.nextLineHeight_ae_ = 0xd;
    allocationWindows->windowManager_38_.nextWindowId_b1_ = 4;
#if defined(jpn)
    if (allocationWindows->isInBattle_640_) {
        allocationWindows->windowManager_38_.unknown_b5_ = 0;
    } else {
        allocationWindows->windowManager_38_.unknown_b5_ = 1;
    }
#else
    allocationWindows->windowManager_38_.unknown_b5_ = allocationWindows->isInBattle_640_ ? 0 : 1;
#endif
    memset(allocationWindows->pTextBuffer_658_, 0, Enum_ov013_02185cc0_2400);
    BuildSkillPointAllocationStatusWindowText_ov013_02185e40(allocationWindows, allocationWindows->pTextBuffer_658_);
    DRAW_TEXT(&allocationWindows->windowManager_38_, allocationWindows->pTextBuffer_658_);
#if !defined(jpn)
    spriteSet = allocationWindows->pSpriteSet_18_;
    characterData = allocationWindows->pCharacterData_654_;
    vocation = allocationWindows->vocation_6a8_;
    isInBattle = allocationWindows->isInBattle_640_;
    if (spriteSet != NULL && characterData != NULL)
    {
        const int* iconMetatileTable = gMainScreenVocationIconMetatile_ov013_02187da4;
        if (isInBattle)
            iconMetatileTable = gSubScreenVocationIconMetatile_ov013_02187d9c;
        Struct_ov013_02185cc0_3* metatile = GetSpriteSetMetatile_ov013_02184338(spriteSet, (unsigned short)iconMetatileTable[0]);
        unsigned short* oamEntries;
        if (metatile != NULL && (oamEntries = metatile->pOAMEntries_8_) != NULL)
        {
            memcpy(characterData, GetWindowTile_020421b0((unsigned char)(vocation * 4 + 0x28)), 0x80);
            unsigned int vramOffset = (unsigned short)(oamEntries[2] & 0x3ff) << iconMetatileTable[1];
            CleanInvalidateCacheRange((const void*)(characterData), 0x80);
            if (isInBattle)
                LoadToSubObjVRAM(characterData, vramOffset, 0x80);
            else
                LoadToMainObjVRAM(characterData, vramOffset, 0x80);
            CleanCacheRange(characterData, 0x80);
        }
    }
#endif
}
