#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Combat/Main/BattleList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

extern "C" int func_02053c6c(unsigned char* arg0);
struct Struct_02052e2c;
extern "C" short* GetAppearance_02052e2c(Struct_02052e2c* gameObject);
struct ItemData_02015ef4_4 {
    int unknown_0_, unknown_4_, unknown_8_, unknown_c_;
    unsigned int unknown_10_0_ : 10;
    unsigned int femaleGraphicNumber_11_2_ : 10;
    unsigned int unknown_12_4_ : 8;
    unsigned int unknown_13_4_ : 4;
    short unknown_14_, unknown_16_, itemId_18_, unknown_1a_, unknown_1c_;
};
extern "C" unsigned short GetItemGraphicNumber_020de234(ItemData_02015ef4_4* item, int gender);
struct Struct_02072e94 {
    short itemIds_0_[10];
    unsigned char gender_14_0_ : 1;
    unsigned char unknown_14_1_ : 7;
    unsigned char hairColor_15_0_ : 4;
    unsigned char unknown_15_4_ : 4;
};
struct Struct_020e8834 { char extension_0_[8]; };
struct Struct_020e883c { char letters_0_[10]; };
extern Struct_020e8834 gCharacterModelExtension_020e8834;
extern Struct_020e883c gHairModelVariantLetterTable_020e883c;
extern char gCharacterTextureExtension_020f0d04[];
extern char gCharacterPartFileNameFormat_020f0d0a[];

// USA: FormatPartyMemberPartFileName_02072e94
extern "C" ARM int FormatPartyMemberPartFileName_02072e94(char* fileName, int memberIndex, int partIndex,
                                ItemData_02015ef4_4* itemData, void* equipment) {
    GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), memberIndex);
    unsigned char* memberData = (unsigned char*)func_02053c6c((unsigned char*)partyMemberBase);
    Struct_02072e94* appearance = (Struct_02072e94*)GetAppearance_02052e2c((Struct_02052e2c*)partyMemberBase);
    int gender = appearance->gender_14_0_;
    int graphicNumber = GetItemGraphicNumber_020de234(itemData, appearance->gender_14_0_);
    ItemData_02015ef4_4* helmetItemData = NULL;
    ItemData_02015ef4_4* bodyItemData = NULL;
    if (equipment != NULL) {
        bodyItemData = (ItemData_02015ef4_4*)equipment;
        helmetItemData = (ItemData_02015ef4_4*)((char*)equipment + 0xe0);
    }
    Struct_020e8834 fileExtension = gCharacterModelExtension_020e8834;
    char variantSuffix[2] = {};
    char emptySuffix[2] = {};
    if (partIndex == 4) {
        strcpy(fileExtension.extension_0_, gCharacterTextureExtension_020f0d04);
        variantSuffix[0] = 'a';
        variantSuffix[1] = 0;
        graphicNumber += appearance->hairColor_15_0_;
    }
    int helmetGraphicNumber = -1;
    if (helmetItemData != NULL && helmetItemData->itemId_18_ > -1) {
        helmetGraphicNumber = GetItemGraphicNumber_020de234(helmetItemData, gender);
    }
    if (partIndex == 3) {
        variantSuffix[0] = 'a';
        variantSuffix[1] = 0;
        if (helmetGraphicNumber >= 0) {
            unsigned int helmetGraphicGroup = helmetGraphicNumber / 100;
            if (helmetGraphicGroup < 10) {
                Struct_020e883c hairVariantLetters = gHairModelVariantLetterTable_020e883c;
                char hairVariantLetter = hairVariantLetters.letters_0_[helmetGraphicGroup];
                if (hairVariantLetter == 0) return 0;
                variantSuffix[0] = hairVariantLetter;
                if (helmetGraphicGroup == 3 && gender == 0 && appearance->itemIds_0_[3] == 9001) {
                    variantSuffix[0] = 'f';
                }
            } else {
                return 0;
            }
        }
    }
    if (partIndex == 5 && bodyItemData != NULL) {
        if (appearance->itemIds_0_[4] == 8010 || appearance->itemIds_0_[4] < 0) {
            graphicNumber = GetItemGraphicNumber_020de234(bodyItemData, gender);
        }
        strcpy(fileExtension.extension_0_, gCharacterTextureExtension_020f0d04);
    }
    if (partIndex == 6) strcpy(fileExtension.extension_0_, gCharacterTextureExtension_020f0d04);
    if (itemData->itemId_18_ == 1000) graphicNumber += memberData[0x56a];
    sprintf(fileName, gCharacterPartFileNameFormat_020f0d0a, (char)itemData->unknown_12_4_, graphicNumber, variantSuffix, emptySuffix, fileExtension.extension_0_);
    return 1;
}
