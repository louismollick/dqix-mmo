#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif
#include <globaldefs.h>
#include <std_library_functions.h>
#include <GameState/GameState.h>
#include <Combat/Main/BattleList.h>
#include <Resource/GameResources.h>
#include <Resource/CharacterCreationUI.h>
#include "Resource/StringList.h"

extern "C" void* GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" int* GetEquipMenu_ov017_021a193c(int* equipMenuTask);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" void InitNoun_020e46c4(void* noun);
extern "C" short func_ov005_0215a930(void* arg0, int arg1);
extern "C" void func_020dcf7c(int arg0, void* arg1);
extern "C" void func_02046608(void* arg0, unsigned char arg1, const char* arg2, char* arg3, int arg4, int arg5, unsigned char arg6);

struct Struct_ov005_02158b3c_6 {
    char unknown_0_[LOW_REGION(0x4f8, 0x4fc)];
    int memberIndex_4fc_;
};

struct Struct_ov005_02158b3c_7 {
    char unknown_0_[LOW_REGION(0x144, 0x150)];
    void* pPartyMemberData_150_;
};

struct Struct_ov005_02158b3c {
    char unknown_0_[0x18];
    short itemId_18_;
    char unknown_1a_[0x20 - 0x1a];
};

struct Struct_ov005_02158b3c_2 {
    char unknown_0_[0x10];
    void* pTargetNoun_10_;
    void* unknown_14_;
    void* pItemNoun_18_;
};

struct Struct_ov005_02158b3c_3 {
    void* pSingularText_0_;
    void* pPluralText_4_;
    void* unknown_8_;
};

struct Struct_ov005_02158b3c_4 {
    char pluralText_0_[0x80];
    char singularText_80_[0x80];
};

struct Struct_ov005_02153ba4 {
    short itemId_0_;
    signed char unknown_2_;
    unsigned char unknown_3_;
    void* unknown_4_;
    void* pItemSprite_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    short unknown_18_;
};

struct Struct_ov005_02158b3c_5 {
    char unknown_0_[0xdf8];
    Struct_0201099c_3 stringList_df8_;
    char unknown_e00_[LOW_REGION(0x2d08, 0x2d90) - 0xdf8 - sizeof(Struct_0201099c_3)];
    Struct_ov005_02153ba4 itemSlots_2d90_[24];
    char unknown_3030_[0x3dbb - 0x3030];
    signed char selectionIndex_3dbb_;
    unsigned char categoryIndex_3dbc_;
    char unknown_3dbd_[LOW_REGION(0x3d44, 0x3dcc) - LOW_REGION(0x3d35, 0x3dbd)];
    unsigned int flags_3dcc_;
    char unknown_3dd0_[LOW_REGION(0x3d49, 0x3dd1) - LOW_REGION(0x3d48, 0x3dd0)];
    unsigned char messageCode_3dd1_;
};

#if defined(jpn)
extern "C" void func_020de968(int arg0, char* arg1);
extern "C" void SetMessageString_02046574(void*, int, char*);
#endif

// USA: BuildEquipMenuMessage_ov005_02158b3c
extern "C" ARM int BuildEquipMenuMessage_ov005_02158b3c(void* equipMenuUI, void* textBuffer) {
    if (textBuffer == 0) return 0;
    Struct_ov005_02158b3c_2* messageWindow = (Struct_ov005_02158b3c_2*)GetMessageWindow_020421a0();
    ClearMessageParams_02046380(messageWindow);
    GameState* gameState = GameState::GetInstance();
#if defined(jpn)
    int memberIndex = ((Struct_ov005_02158b3c_6*)GetEquipMenu_ov017_021a193c((int*)GetGameResources()->unknown_ptr_array_36fc[3]))->memberIndex_4fc_;
#else
    Struct_ov005_02158b3c_6* equipMenu = (Struct_ov005_02158b3c_6*)GetEquipMenu_ov017_021a193c((int*)GetGameResources()->unknown_ptr_array_36fc[3]);
    int memberIndex = equipMenu->memberIndex_4fc_;
#endif
    Struct_ov005_02158b3c_7* member = (Struct_ov005_02158b3c_7*)GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (member == 0) return 0;

#if defined(jpn)
    SetMessageString_02046574(messageWindow, 1, *(char**)((char*)member + 0x134));
#else
    Struct_ov005_02158b3c_3 memberNoun;
    InitPartyMemberNoun_020e4bf4(&memberNoun, memberIndex);
    messageWindow->pTargetNoun_10_ = &memberNoun;
    Struct_ov005_02158b3c_4 itemNameBuffers;
    __clear(itemNameBuffers.singularText_80_, 0x80);
    __clear(itemNameBuffers.pluralText_0_, 0x80);
    Struct_ov005_02158b3c_3 itemNoun;
    InitNoun_020e46c4(&itemNoun);
    itemNoun.pSingularText_0_ = itemNameBuffers.singularText_80_;
    itemNoun.pPluralText_4_ = itemNameBuffers.pluralText_0_;

#endif
    Struct_ov005_02158b3c_5* menuUI = (Struct_ov005_02158b3c_5*)equipMenuUI;
    if (menuUI->flags_3dcc_ & 0x8000) {
        unsigned char equipmentSlot = func_ov005_0215a930(equipMenuUI, menuUI->categoryIndex_3dbc_);
        Struct_ov005_02158b3c* equippedItem = (Struct_ov005_02158b3c*)((char*)member->pPartyMemberData_150_ + 0x194) + equipmentSlot;
        if (equippedItem) {
            ClearMessageParams_02046380(messageWindow);
#if defined(jpn)
            char equippedItemName[0x40];
            __clear(equippedItemName, 0x40);
            func_020de968(equippedItem->itemId_18_, equippedItemName);
            SetMessageString_02046574(messageWindow, 0, equippedItemName);
#else
            func_020dcf7c(equippedItem->itemId_18_, &itemNoun);
            messageWindow->pItemNoun_18_ = &itemNoun;
#endif
        }
        menuUI->flags_3dcc_ &= ~0x8000;
    } else {
        signed char selectedCell = menuUI->selectionIndex_3dbb_;
        short itemId = menuUI->itemSlots_2d90_[selectedCell].itemId_0_;
#if defined(jpn)
        char itemName[0x40];
        __clear(itemName, 0x40);
        func_020de968(itemId, itemName);
        SetMessageString_02046574(messageWindow, 0, itemName);
#else
        func_020dcf7c(itemId, &itemNoun);
        messageWindow->pItemNoun_18_ = &itemNoun;
#endif
    }

    int wrapWidth = 0xe3;
    unsigned char messageCode = menuUI->messageCode_3dd1_;
    int stringId = -1;
    if (messageCode <= 7) wrapWidth = 0xb4;
    switch (messageCode) {
    case 0: break;
    case 2: stringId = 0x2711; break;
    case 3: stringId = 0x2712; break;
    case 1: stringId = 0x2713; break;
    case 4: stringId = 0x2714; break;
    case 5: stringId = 0x2715; break;
    case 6: stringId = 0x2716; break;
    case 7: stringId = 0x2717; break;
    case 8: stringId = 0x2af8; break;
    case 9: stringId = 0x2af9; break;
    case 10: stringId = 0x2afa; break;
    case 11: stringId = 0x2afb; break;
    case 12: stringId = 0x2afc; break;
    case 13: stringId = 0x2afd; break;
    case 14: stringId = 0x2afe; break;
    }

    if (stringId >= 0) {
        sprintf((char*)textBuffer, ((char*)((StringList*)(&menuUI->stringList_df8_))->GetString(stringId)));
    }
#if !defined(jpn)
    char wrappedText[0x800];
    __clear(wrappedText, 0x800);
    func_02046608(messageWindow, 10, (const char*)textBuffer, wrappedText, wrapWidth, 0, 0);
    sprintf((char*)textBuffer, wrappedText);

#endif
    if (stringId >= 0x2af8) {
        if (stringId <= 0x2afe) return 1;
    }
    return 0;
}
