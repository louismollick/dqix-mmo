#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameStrings.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
extern "C" const char data_ov023_021fcdef[];
extern "C" const char data_ov023_021fcdfe[];
#endif

struct Struct_ov023_021db634;

struct Struct_ov023_021db634_2 {
    char unknown_0_[0x16];
    unsigned char flags_16_;
    unsigned char unknown_17_;
};

struct Struct_ov023_021db634_3 {
    int unknown_0_;
    Struct_ov023_021db634* pTextWindow_4_;
    char unknown_8_[0x12 - 8];
    short unknown_12_;
};

struct Struct_ov023_021db634_4
{
    unsigned char unknown_0_;
    unsigned char isShown_1_;
    short unknown_2_;
    const char* pPlaceCode_4_;
};

struct Struct_ov023_021db634_5
{
    short unknown_0_;
    short entryCount_2_;
    Struct_ov023_021db634_4* pEntries_4_;
};

struct Struct_ov023_021db634_6
{
    char unknown_0_[8];
    Struct_ov023_021db634_5* pGroups_8_;
    char unknown_c_[4];
};

struct Struct_ov023_021db634_7
{
    const char* unknown_0_;
    unsigned char kind_4_;
};

struct Struct_0201099c_3;
struct Zone3D_0201bb78;
struct Struct_ov023_021db45c;

struct Struct_ov023_021ff9e0 {
#if defined(jpn)
    struct Struct_0201099c_3* pStringList_14_;
    void* unknown_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
    void* pCharacterData_4_;
    int unknown_18_;
    void* unknown_1c_;
    Struct_ov023_021db634_6* pItemPlaces_24_;
    struct Struct_0201099c_3* pPlaceNameList_8_;
    int unknown_28_;

#else
    void* unknown_0_;
    void* pCharacterData_4_;
    struct Struct_0201099c_3* pPlaceNameList_8_;
    int unknown1_c_;
    int unknown1_10_;
    struct Struct_0201099c_3* pStringList_14_;
    int unknown1_18_;
    int unknown1_1c_;
    void* unknown_20_;
    Struct_ov023_021db634_6* pItemPlaces_24_;

#endif
};
extern "C" Struct_ov023_021ff9e0 data_ov023_021ff9e0;
extern "C" const short data_ov023_021fd5b8[3];

extern "C" Struct_ov023_021db634_2* FindLayoutGroup_ov023_021db4e4(Struct_ov023_021db634_3* layout, int groupId);
extern "C" void SetLayoutGroupText_ov023_021e23d0(void* layout, int groupId, int text, unsigned char fontSize, unsigned char colorIndex);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" unsigned int strlen(const char* arg0);
extern "C" void __clear(void* arg0, unsigned long arg1);
extern "C" void* memcpy(void* arg0, const void* arg1, unsigned int arg2);
extern "C" long ParseDecimal_02005a94(const char* string);
extern "C" void* GetZone3D_02012fe4();
extern "C" int HasVisitedZone_0201bb78(struct Zone3D_0201bb78* zone, unsigned int zoneId);
extern "C" void* func_0205ec34();
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" void GetAlchemyRecipeStates_020ac2d4(int, short* recipeIds, void* states, int count);
extern "C" int func_0206e384(unsigned char* arg0);
extern "C" int GetPartyTrickByListId_0206e3d4(int flagManager, int listId);
extern "C" unsigned int func_ov023_021db564(char* arg0);
extern "C" void func_ov023_021dbb20(struct Struct_ov023_021db634_7* arg0, struct Struct_ov023_021db634_7* arg1);
extern "C" int GetStoryChapter_0201079c(char* gameState);
extern "C" void MoveTextWindowToLayoutGroup_ov023_021db45c(void* layout, struct Struct_ov023_021db45c* textWindow, int groupId, short* outGroupX, short* outGroupY);
extern "C" void DrawLayoutElements_ov023_021e257c(Struct_ov023_021db634_3* layout);
extern "C" void SetLayoutGroupPosition_ov023_021db544(void* layout, void* groupId, int x, int y);

#define SHOW_ELEMENT(layout, id)                                           \
    {                                                                      \
        Struct_ov023_021db634_2* element = FindLayoutGroup_ov023_021db4e4(layout, id); \
        if (element != NULL)                                               \
            element->flags_16_ |= 1;                                          \
    }

#define HIDE_ELEMENT(layout, id)                                           \
    {                                                                      \
        Struct_ov023_021db634_2* element = FindLayoutGroup_ov023_021db4e4(layout, id); \
        if (element != NULL)                                               \
            element->flags_16_ &= ~1;                                         \
    }

// USA: DrawItemInfoPanelPlaces_ov023_021db634
extern "C" ARM void DrawItemInfoPanelPlaces_ov023_021db634(Struct_ov023_021db634_3* layout, Struct_ov023_021db634* textWindow)
{
    const char* emptyText;
    const char* overflowText;
    const char* miniMedalText;
    const char* alchemyText;
    Struct_ov023_021db634_7 places[4];
    Struct_ov023_021db634_5* placeGroup;
    Struct_ov023_021db634_4* placeEntry;
    short entryCount;
    unsigned char rowCount;
    int lastRow;
    int i;
    int j;
    int row;
    unsigned char placeCount;
    int entryIndex;
    emptyText = ((StringList*)(data_ov023_021ff9e0.pStringList_14_))->GetString(0x1f);
    overflowText = ((StringList*)(data_ov023_021ff9e0.pStringList_14_))->GetString(0x1e);
#if defined(jpn)
    miniMedalText = data_ov023_021fcdef;
    alchemyText = data_ov023_021fcdfe;
#else
    miniMedalText = ((StringList*)(data_ov023_021ff9e0.pStringList_14_))->GetString(0x2a);
    alchemyText = GetGameString((eGameString)(0x56));
#endif

    SHOW_ELEMENT(layout, 0xf);
    SHOW_ELEMENT(layout, 0xa);
    SetLayoutGroupText_ov023_021e23d0(layout, 7, (int)emptyText, 10, 15);
    SetLayoutGroupText_ov023_021e23d0(layout, 8, (int)emptyText, 10, 15);
    SetLayoutGroupText_ov023_021e23d0(layout, 9, (int)emptyText, 10, 15);
    SetLayoutGroupText_ov023_021e23d0(layout, 0xa, (int)overflowText, 10, 15);
    memset(places, 0, sizeof(places));
    placeCount = 0;
    placeGroup = data_ov023_021ff9e0.pItemPlaces_24_->pGroups_8_;
    if (placeGroup != NULL)
    {
        entryIndex = 0;
        placeEntry = placeGroup->pEntries_4_;
        entryCount = placeGroup->entryCount_2_;
        for (; entryIndex < entryCount; entryIndex++, placeEntry++)
        {
            Struct_ov023_021db634_7 place;
            place.unknown_0_ = NULL;
            place.kind_4_ = 0;
            if (!placeEntry->isShown_1_)
                continue;
            const char* placeText = placeEntry->pPlaceCode_4_;
            if (placeText != NULL)
            {
            char codeLetter = placeText[0];
            if (codeLetter == 'f')
            {
                if (strlen(placeText) >= 5)
                {
                    char fieldDigits[4] = {0};
                    memcpy(fieldDigits, placeEntry->pPlaceCode_4_ + 2, 2);
                    short fieldNumber = ParseDecimal_02005a94(fieldDigits);
                    if (!HasVisitedZone_0201bb78((Zone3D_0201bb78*)GetZone3D_02012fe4(), (unsigned short)(fieldNumber + 20000)))
                        continue;
                    placeText = ((StringList*)(data_ov023_021ff9e0.pPlaceNameList_8_))->GetString((short)ParseDecimal_02005a94(placeEntry->pPlaceCode_4_ + 5));
                    place.kind_4_ = 2;
                }
            }
            else if (codeLetter == 'a')
            {
                short recipeId = ParseDecimal_02005a94(placeText + 1);
                void* flagManager = func_0205ec34();
                if (!func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x1198))
                    continue;
                struct
                {
                    short unknown_0_;
                    unsigned short unknown_2_0_ : 1;
                } recipeState;
                memset(&recipeState, 0, sizeof(recipeState));
                GetAlchemyRecipeStates_020ac2d4(0, &recipeId, &recipeState, 1);
                if (recipeState.unknown_0_ == 0 || !recipeState.unknown_2_0_)
                    continue;
                place.kind_4_ = 1;
                placeText = alchemyText;
            }
            else if (codeLetter == 'b')
            {
                void* trickFlagManager = func_0205ec34();
                int partyTrickMask = func_0206e384((unsigned char*)trickFlagManager);
                if (!((1 << (GetPartyTrickByListId_0206e3d4((int)trickFlagManager, 0x17) - 1)) & (partyTrickMask << 0x10)))
                    continue;
                place.kind_4_ = 3;
                placeText = miniMedalText;
            }
            else if (codeLetter >= 'A' && codeLetter <= 'Z')
            {
                void* zone = GetZone3D_02012fe4();
                unsigned short zoneId = func_ov023_021db564((char*)placeEntry->pPlaceCode_4_);
                if (zoneId == 0)
                    continue;
                if (!HasVisitedZone_0201bb78((Zone3D_0201bb78*)zone, zoneId))
                    continue;
                placeText = ((StringList*)(data_ov023_021ff9e0.pPlaceNameList_8_))->GetString((short)zoneId);
                place.kind_4_ = 4;
            }
            }
            if (placeText == NULL)
                continue;
            place.unknown_0_ = placeText;
            func_ov023_021dbb20(&places[placeCount], &place);
            placeCount++;
            if (placeCount == 4)
                break;
        }
    }
    if (GetStoryChapter_0201079c((char*)GameState::GetInstance()) == 1)
        placeCount = 0;
    rowCount = placeCount;
    if (placeCount == 4)
        rowCount = 3;
    lastRow = rowCount;
    lastRow -= 1;
    for (i = 0; i < lastRow; i++)
    {
        for (j = 0; j < lastRow - i; j++)
        {
            if (places[j].kind_4_ < places[j + 1].kind_4_)
            {
                Struct_ov023_021db634_7 swappedPlace = places[j];
                func_ov023_021dbb20(&places[j], &places[j + 1]);
                func_ov023_021dbb20(&places[j + 1], &swappedPlace);
            }
        }
    }
    for (row = 0; row < 3; row++)
    {
        if (row == placeCount)
            break;
        SetLayoutGroupText_ov023_021e23d0(layout, data_ov023_021fd5b8[row], (int)places[row].unknown_0_, 10, 15);
    }
    if (placeCount != 4)
        HIDE_ELEMENT(layout, 0xa);
    short groupX;
    short groupY;
    MoveTextWindowToLayoutGroup_ov023_021db45c(layout, (Struct_ov023_021db45c*)textWindow, 0xf, &groupX, &groupY);
    if (data_ov023_021ff9e0.pCharacterData_4_ != NULL)
    {
        layout->pTextWindow_4_ = textWindow;
        layout->unknown_12_ = 1;
        DrawLayoutElements_ov023_021e257c(layout);
    }
    SetLayoutGroupPosition_ov023_021db544(layout, (void*)0xf, groupX, groupY);
    HIDE_ELEMENT(layout, 0xf);
}
