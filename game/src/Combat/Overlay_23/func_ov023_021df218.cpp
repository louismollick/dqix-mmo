#include <globaldefs.h>
#include "NitroSDK/Cache.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
struct Struct_ov023_021db45c;

extern "C" void InitTextWindow_0204c684(void* textWindow);
extern "C" int func_ov023_021ddc34(void* arg0, short arg1, short arg2, short arg3, short arg4);
extern "C" void* memcpy(void* arg0, const void* arg1, unsigned int arg2);
extern "C" void* func_0205ec34();
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" int HasVocationSkillForEquipmentType_020dd19c(unsigned int vocation, int equipmentType);
extern "C" void SetLayoutGroupText_ov023_021e23d0(void* layout, int groupId, int text, int fontSize, int colorIndex);
extern "C" void MoveTextWindowToLayoutGroup_ov023_021db45c(void* layout, struct Struct_ov023_021db45c* textWindow, int groupId, short* outGroupX, short* outGroupY);
extern "C" void DrawLayoutElements_ov023_021e257c(void* layout);
extern "C" void* SetLayoutGroupPosition_ov023_021db544(void* layout, void* groupId, int x, int y);
extern "C" void* FindLayoutGroup_ov023_021db4e4(void* layout, int groupId);
extern "C" int LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(void* textWindow, int characterDataOffset, unsigned short paletteIndex, int isMainBG1);

struct Struct_ov023_021ff9e0_12 {
    int unknown_0_;
    char unknown_4_[0x10 - 4];
    int vocationPaletteIndex_10_;
    int unknown_14_;
};

extern "C" Struct_ov023_021ff9e0_12 data_ov023_021ff9e0;
extern "C" const unsigned char data_ov023_021fc90e[];
extern "C" const short data_ov023_021fc91c[];

struct Struct_ov023_021df218 {
    unsigned int unknown_0_0_ : 7;
    unsigned int equipmentType_0_7_ : 4;
    unsigned int unknown_1_3_ : 21;
    unsigned int vocationMask_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
};

struct Struct_ov023_021df218_2 {
    int unknown_0_;
    void* pTextWindow_4_;
    char unknown_8_[0x12 - 8];
    short unknown_12_;
};

struct Struct_ov023_021df218_3 {
    char unknown_0_[0x16];
    unsigned char flags_16_;
};

struct Struct_ov023_021df218_4 {
    char unknown_0_[0x4c];
    int* pItemData_4c_;
    char unknown_50_[0xcc - 0x50];
    Struct_ov023_021df218_2 layout_cc_;
    char unknown_e0_[0x6d8 - 0xe0];
    int characterDataOffset_6d8_;
};

// JPN: DrawItemInfoPanelVocations_ov023_021df218
extern "C" ARM void DrawItemInfoPanelVocations_ov023_021df218(Struct_ov023_021df218_4* panel)
{
    char textWindow[0xe0];
    unsigned char unlockedVocationFlags[16];
    short groupY;
    short groupX;
    int characterDataSize;

    InitTextWindow_0204c684(textWindow);
    if (!func_ov023_021ddc34(textWindow, 0, 0, 7, 0x10))
        return;

    {
        unsigned char var10;
        unsigned char vocation;
        unsigned char vocationIndex;
        int colorIndex;
        unsigned int bit = 1;
        struct Struct_ov023_021df218* equipData = (struct Struct_ov023_021df218*)panel->pItemData_4c_[0];

        if (equipData != NULL)
        {
            Struct_ov023_021df218_3* group = (Struct_ov023_021df218_3*)FindLayoutGroup_ov023_021db4e4(&panel->layout_cc_, 0x1b);
            if (group)
                group->flags_16_ |= 1;

            memcpy(unlockedVocationFlags, data_ov023_021fc90e, 0xd);

            {
                void* flagManager = func_0205ec34();
                for (var10 = 7; var10 < 0xd; var10++)
                {
                    if (func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x113f + var10))
                        unlockedVocationFlags[var10] = 1;
                }
            }

            vocation = 1;
            vocationIndex = 0;
            for (; vocation < 0xd; vocationIndex++, vocation++)
            {
                if (unlockedVocationFlags[vocation] != 0)
                {
                    colorIndex = 0xe;
                    if (equipData->equipmentType_0_7_ != 0)
                    {
                        if (HasVocationSkillForEquipmentType_020dd19c(vocation, equipData->equipmentType_0_7_ & 0xff) != 0)
                            colorIndex = 0xf;
                    }
                    else
                    {
                        if (equipData->vocationMask_4_0_ & ((unsigned short)(bit << vocationIndex)))
                            colorIndex = 0xf;
                    }
                    int var18 = vocationIndex;
                    SetLayoutGroupText_ov023_021e23d0(&panel->layout_cc_, data_ov023_021fc91c[vocationIndex], ((int)((StringList*)(data_ov023_021ff9e0.unknown_0_))->GetString((short)var18)), 0xa, colorIndex);
                }
            }

            MoveTextWindowToLayoutGroup_ov023_021db45c(&panel->layout_cc_, (struct Struct_ov023_021db45c*)textWindow, 0x1b, &groupX, &groupY);
            if (data_ov023_021ff9e0.unknown_14_ != 0)
            {
                panel->layout_cc_.pTextWindow_4_ = textWindow;
                panel->layout_cc_.unknown_12_ = 1;
                DrawLayoutElements_ov023_021e257c(&panel->layout_cc_);
            }
            SetLayoutGroupPosition_ov023_021db544(&panel->layout_cc_, (void*)0x1b, groupX, groupY);
            group = (Struct_ov023_021df218_3*)FindLayoutGroup_ov023_021db4e4(&panel->layout_cc_, 0x1b);
            if (group)
                group->flags_16_ &= ~1;
        }
    }

    characterDataSize = LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(textWindow, panel->characterDataOffset_6d8_, (unsigned short)data_ov023_021ff9e0.vocationPaletteIndex_10_, 0);
    panel->characterDataOffset_6d8_ = panel->characterDataOffset_6d8_ + characterDataSize;
}
#else

// USA: DrawItemInfoPanelVocations_ov023_021df218

struct Struct_ov023_021db45c;

extern "C" void InitTextWindow_0204c684(void* textWindow);
extern "C" int func_ov023_021ddc34(void* arg0, short arg1, short arg2, short arg3, short arg4);
extern "C" void* memcpy(void* arg0, const void* arg1, unsigned int arg2);
extern "C" void* func_0205ec34();
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" int HasVocationSkillForEquipmentType_020dd19c(unsigned int vocation, int equipmentType);
extern "C" void SetLayoutGroupElementType_ov023_021e29b8(void* layout, int groupId, unsigned char type);
extern "C" void* SetLayoutGroupVocationIcon_ov023_021e2550(void* layout, int groupId, int vocation);
extern "C" void MoveTextWindowToLayoutGroup_ov023_021db45c(void* layout, struct Struct_ov023_021db45c* textWindow, int groupId, short* outGroupX, short* outGroupY);
extern "C" void DrawLayoutElements_ov023_021e257c(void* layout);
extern "C" void* SetLayoutGroupPosition_ov023_021db544(void* layout, void* groupId, int x, int y);
extern "C" void* FindLayoutGroup_ov023_021db4e4(void* layout, int groupId);
extern "C" int LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(void* textWindow, int characterDataOffset, unsigned short paletteIndex, int isMainBG1);
extern "C" unsigned short* func_ov023_021db2b8(signed char arg0, int arg1);
extern "C" void GetLayoutGroupFirstElementPosition_ov023_021e2bdc(void* layout, int groupId, short* outX, short* outY);

struct Struct_ov023_021ff9e0_12 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
    int unknown_c_;
    int vocationPaletteIndex_10_;
    int unknown_14_;
    int unknown_18_;
    int unknown_1c_;
    void* pItemInfoPanel_20_;
};

extern "C" Struct_ov023_021ff9e0_12 data_ov023_021ff9e0;
extern "C" const unsigned char data_ov023_021fd626[];
extern "C" const short data_ov023_021fd64c[];
extern "C" const short data_ov023_021fd634[];

struct Struct_ov023_021df218 {
    unsigned int unknown_0_0_ : 7;
    unsigned int equipmentType_0_7_ : 4;
    unsigned int unknown_1_3_ : 21;
    unsigned int vocationMask_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
};

struct Struct_ov023_021df218_2 {
    int unknown_0_;
    void* pTextWindow_4_;
    char unknown_8_[0x12 - 8];
    short unknown_12_;
};

struct Struct_ov023_021df218_3 {
    char unknown_0_[0x16];
    unsigned char flags_16_;
};

struct Struct_ov023_021df218_4 {
    char unknown_0_[0x4c];
    int* pItemData_4c_;
    char unknown_50_[0xcc - 0x50];
    Struct_ov023_021df218_2 layout_cc_;
    char unknown_e0_[0x75c - 0xe0];
    int characterDataOffset_75c_;
};

extern "C" ARM void DrawItemInfoPanelVocations_ov023_021df218(Struct_ov023_021df218_4* panel)
{
    char textWindow[0xe0];
    unsigned char unlockedVocationFlags[14];
    short groupY;
    short groupX;
    unsigned short screenEntry;
    short iconY;
    short iconX;
    int characterDataSize;
    int unequippableVocationMask;
    short tileX;
    unsigned short* var10;

    InitTextWindow_0204c684(textWindow);
    if (!func_ov023_021ddc34(textWindow, 0, 0, 7, 0x10))
        return;

    unequippableVocationMask = 0;
    {
        unsigned char vocation;
        unsigned char vocationIndex;
        int colorIndex;
        unsigned int bit = 1;
        struct Struct_ov023_021df218* equipData = (struct Struct_ov023_021df218*)panel->pItemData_4c_[0];

        if (equipData != NULL)
        {
            Struct_ov023_021df218_3* group = (Struct_ov023_021df218_3*)FindLayoutGroup_ov023_021db4e4(&panel->layout_cc_, 0x1b);
            if (group)
                group->flags_16_ |= 1;

            memcpy(unlockedVocationFlags, data_ov023_021fd626, 0xd);

            {
                void* flagManager = func_0205ec34();
                for (vocationIndex = 7; vocationIndex < 0xd; vocationIndex++)
                {
                    if (func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x113f + vocationIndex))
                        unlockedVocationFlags[vocationIndex] = 1;
                }
            }

            vocation = 1;
            vocationIndex = 0;
            for (; vocation < 0xd; vocationIndex++, vocation++)
            {
                if (unlockedVocationFlags[vocation] != 0)
                {
                    colorIndex = 0xe;
                    if (equipData->equipmentType_0_7_ != 0)
                    {
                        if (HasVocationSkillForEquipmentType_020dd19c(vocation, equipData->equipmentType_0_7_ & 0xff) != 0)
                            colorIndex = 0xf;
                    }
                    else
                    {
                        if (equipData->vocationMask_4_0_ & ((unsigned short)(bit << vocationIndex)))
                            colorIndex = 0xf;
                    }
                    if (colorIndex == 0xe)
                        unequippableVocationMask |= 1 << vocationIndex;
                    {
                        short var18 = data_ov023_021fd64c[vocationIndex];
                        SetLayoutGroupElementType_ov023_021e29b8(&panel->layout_cc_, var18, 3);
                        SetLayoutGroupVocationIcon_ov023_021e2550(&panel->layout_cc_, var18, vocation);
                    }
                }
            }

            MoveTextWindowToLayoutGroup_ov023_021db45c(&panel->layout_cc_, (struct Struct_ov023_021db45c*)textWindow, 0x1b, &groupX, &groupY);
            if (data_ov023_021ff9e0.unknown_4_ != 0)
            {
                panel->layout_cc_.pTextWindow_4_ = textWindow;
                panel->layout_cc_.unknown_12_ = 1;
                DrawLayoutElements_ov023_021e257c(&panel->layout_cc_);
            }
            SetLayoutGroupPosition_ov023_021db544(&panel->layout_cc_, (void*)0x1b, groupX, groupY);
            group = (Struct_ov023_021df218_3*)FindLayoutGroup_ov023_021db4e4(&panel->layout_cc_, 0x1b);
            if (group)
                group->flags_16_ &= ~1;
        }
    }

    characterDataSize = LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(textWindow, panel->characterDataOffset_75c_, (unsigned short)data_ov023_021ff9e0.vocationPaletteIndex_10_, 0);

    if (&panel->layout_cc_ != (Struct_ov023_021df218_2*)0)
    {
        var10 = func_ov023_021db2b8(*(signed char*)((char*)data_ov023_021ff9e0.pItemInfoPanel_20_ + 0x77c), 0);
        if (var10 != NULL)
        {
            int tileY;
            int j;
            int column;
            int k;
            int i;
            for (i = 0; i < 0xc; i++)
            {
                if (unequippableVocationMask & (1 << i))
                {
                    int entryOffset;

                    iconX = 0;
                    iconY = 0;
                    GetLayoutGroupFirstElementPosition_ov023_021e2bdc(&panel->layout_cc_, data_ov023_021fd634[i], &iconX, &iconY);
                    tileX = iconX >> 3;
                    tileY = iconY >> 3;
                    iconX = (short)tileX;
                    iconY = (short)tileY;

                    for (j = 0; j < 2; j++)
                    {
                        unsigned short* rowEntries = (unsigned short*)((char *)var10 + (tileY << 6));
                        column = tileX;
                        for (k = 0; k < 2; k++)
                        {
                            entryOffset = column << 1;
                            screenEntry = (short)(*(unsigned short*)((char*)rowEntries + entryOffset) & 0xfff);
                            screenEntry |= 0x1000;
                            CleanInvalidateCacheRange((const void*)(&screenEntry), 2);
                            *(unsigned short*)((char*)rowEntries + entryOffset) = screenEntry;
                            column = column + 1;
                        }
                        tileY = tileY + 1;
                    }
                }
            }
        }
    }

    panel->characterDataOffset_75c_ = panel->characterDataOffset_75c_ + characterDataSize;
}
#endif
