#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov005_02159274_3684 = 0xe60, Enum_ov005_02159274_2400 = 0x800, Enum_ov005_02159274_3812 = 0xee0 };
#define func_ov005_02157b74 func_ov005_0215916c
#else
enum { Enum_ov005_02159274_3684 = 0xe64, Enum_ov005_02159274_2400 = 0x960, Enum_ov005_02159274_3812 = 0xee4 };
#endif

#include <std_library_functions.h>
#include <GameState/GameState.h>

struct YesNoWindow_020e28dc;
struct YesNoWindow_020e263c_2;
struct SoundEffectManager_02108760;
struct TextWindowManager_0205d5d0;
struct ItemTable_0201099c_10;
struct Struct_020dd768;

struct Struct_ov005_02159274 {
    unsigned int category_0_0_ : 4;
    unsigned int unknown_0_4_ : 14;
    unsigned int isCursed_2_2_ : 1;
    unsigned int unknown_2_3_ : 13;
};

struct Struct_ov005_02159274_2 {
    short itemId_0_;
    signed char unknown_2_;
    unsigned char unknown_3_;
    void* unknown_4_;
    void* unknown_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    short unknown_18_;
};

struct Struct_ov005_02159274_3 {
    char unknown_0_[0xdf4];
    ItemTable_0201099c_10* pItemTable_df4_;
    char unknown_df8_[0xe10 - 0xdf8];
    char* pTextBuffer_e10_;
    char unknown_e14_[Enum_ov005_02159274_3684 - 0xe14];
    void* pYesNoWindow_e64_;
#if defined(jpn)
    char unknown1_e64_[0x2d08 - Enum_ov005_02159274_3684 - 4];
#else
    char unknown_e68_[0x2d90 - Enum_ov005_02159274_3684 - 4];
#endif
    Struct_ov005_02159274_2 itemSlots_2d90_[24];
    char unknown_3030_[0x3daa - 0x3030];
    unsigned char bagIconStep_3daa_;
    char unknown_3dab_[0x3dbb - 0x3dab];
    signed char selectionIndex_3dbb_;
    char unknown_3dbc_[0x3dcc - 0x3dbc];
    unsigned int flags_3dcc_;
    unsigned char unknown_3dd0_;
    unsigned char messageCode_3dd1_;
    char unknown_3dd2_[0x3ddc - 0x3dd2];
    unsigned char commandStep_3ddc_;
    unsigned char unknown_3ddd_;
    unsigned char unknown_3dde_;
    unsigned char itemCommand_3ddf_;
};

extern "C" char gSoundEffectManager_02108760[];

extern "C" int IsYesNoWindowOpen_020e28dc(YesNoWindow_020e28dc* yesNoWindow);
extern "C" void UpdateYesNoWindow_020e263c(YesNoWindow_020e263c_2* yesNoWindow, int ticks);
extern "C" void func_ov005_021589f4(void* arg0);
extern "C" void func_ov005_02159b74(void* arg0);
extern "C" int BuildEquipMenuMessage_ov005_02158b3c(void* equipMenuUI, void* textBuffer);
extern "C" int GetYesNoWindowChoice_020e2918(signed char*);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
struct YesNoWindow_020e25e8;
extern "C" void CloseYesNoWindow_020e25e8(YesNoWindow_020e25e8*);
extern "C" int IsYesNoWindowCancelPressed_020e2984(struct YesNoWindow_020e28dc* yesNoWindow);
extern "C" void* FindItemData_020dedd0(ItemTable_0201099c_10* itemTable, int itemId);
extern "C" int func_020dd768(Struct_020dd768* arg0);
extern "C" void func_ov005_02157b74(void* arg0, int arg1, int arg2);
struct EquipmentBag_0207c484;
extern "C" void RemoveEquipmentFromBag_0207c484(EquipmentBag_0207c484*, int, int, int);
extern "C" void FillEquipMenuItemGrid_ov005_021555c0(void* equipMenuUI);

// USA: UpdateEquipMenuItemDiscard_ov005_02159274
extern "C" ARM void UpdateEquipMenuItemDiscard_ov005_02159274(Struct_ov005_02159274_3* equipMenuUI) {
    int choice = GameState::GetInstance()->GetTickCount();
    if (choice == 0)
        choice = 1;

    if (equipMenuUI->pYesNoWindow_e64_ != 0 && IsYesNoWindowOpen_020e28dc((YesNoWindow_020e28dc*)equipMenuUI->pYesNoWindow_e64_))
        UpdateYesNoWindow_020e263c((YesNoWindow_020e263c_2*)equipMenuUI->pYesNoWindow_e64_, choice);

    if (equipMenuUI->commandStep_3ddc_ == 0) {
        equipMenuUI->messageCode_3dd1_ = 8;
        func_ov005_021589f4(equipMenuUI);
        func_ov005_02159b74(equipMenuUI);
        equipMenuUI->commandStep_3ddc_++;
        return;
    }
    if (equipMenuUI->commandStep_3ddc_ == 1) {
        choice = GetYesNoWindowChoice_020e2918((signed char*)equipMenuUI->pYesNoWindow_e64_);
        if (choice >= 0) {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            CloseYesNoWindow_020e25e8((YesNoWindow_020e25e8*)equipMenuUI->pYesNoWindow_e64_);
        } else if (IsYesNoWindowCancelPressed_020e2984((struct YesNoWindow_020e28dc*)equipMenuUI->pYesNoWindow_e64_)) {
            CloseYesNoWindow_020e25e8((YesNoWindow_020e25e8*)equipMenuUI->pYesNoWindow_e64_);
            choice = -2;
        }
        if (choice == 0) {
            void* item;
            int isItemGone;
            int discardType;
            item = FindItemData_020dedd0(
                equipMenuUI->pItemTable_df4_,
                equipMenuUI->itemSlots_2d90_[equipMenuUI->selectionIndex_3dbb_].itemId_0_);
            discardType = func_020dd768((Struct_020dd768*)item);
            if (discardType == 1) {
                equipMenuUI->messageCode_3dd1_ = 0xa;
                memset(equipMenuUI->pTextBuffer_e10_, 0, Enum_ov005_02159274_2400);
                BuildEquipMenuMessage_ov005_02158b3c(equipMenuUI, equipMenuUI->pTextBuffer_e10_);
                if (equipMenuUI->selectionIndex_3dbb_ >= 0 && equipMenuUI->selectionIndex_3dbb_ < 8) {
                    if (((Struct_ov005_02159274*)((char*)item + 8))->isCursed_2_2_) {
                        equipMenuUI->messageCode_3dd1_ = 0xc;
                        memset(equipMenuUI->pTextBuffer_e10_, 0, Enum_ov005_02159274_2400);
                        BuildEquipMenuMessage_ov005_02158b3c(equipMenuUI, equipMenuUI->pTextBuffer_e10_);
                        SetTextWindowText_0205d5d0(
                            (TextWindowManager_0205d5d0*)((char*)equipMenuUI + Enum_ov005_02159274_3812), 0, (int)equipMenuUI->pTextBuffer_e10_, 1
#if !defined(jpn)
                            , 0
#endif
                        );
                        equipMenuUI->itemCommand_3ddf_ = 4;
                        equipMenuUI->commandStep_3ddc_ = 0;
                        return;
                    }
                    func_ov005_02157b74(equipMenuUI, 0xffff, 1);
                } else if (equipMenuUI->selectionIndex_3dbb_ >= 8 &&
                       equipMenuUI->selectionIndex_3dbb_ < 0x18) {
                    char* party = (char*)GetParty_02010828(GameState::GetInstance());
                    int category = ((Struct_ov005_02159274*)((char*)item + 8))->category_0_0_;
                    choice = *(short*)((char*)item + 0x18);
                    RemoveEquipmentFromBag_0207c484((EquipmentBag_0207c484*)(party + 0x1d4), choice, 1, category);
                    isItemGone = 1;
                    FillEquipMenuItemGrid_ov005_021555c0(equipMenuUI);
                    for (int i = 8; i < 0x18; i++) {
                        if (equipMenuUI->itemSlots_2d90_[i].itemId_0_ == choice) {
                            isItemGone = 0;
                            break;
                        }
                    }
                    if (isItemGone) {
                        equipMenuUI->flags_3dcc_ |= 0x40;
                        equipMenuUI->bagIconStep_3daa_ = 0;
                    }
                }
                SetTextWindowText_0205d5d0(
                    (TextWindowManager_0205d5d0*)((char*)equipMenuUI + Enum_ov005_02159274_3812), 0, (int)equipMenuUI->pTextBuffer_e10_, 1
#if !defined(jpn)
                            , 0
#endif
                        );
            } else if (discardType == 2) {
                equipMenuUI->messageCode_3dd1_ = 9;
                memset(equipMenuUI->pTextBuffer_e10_, 0, Enum_ov005_02159274_2400);
                BuildEquipMenuMessage_ov005_02158b3c(equipMenuUI, equipMenuUI->pTextBuffer_e10_);
                SetTextWindowText_0205d5d0(
                    (TextWindowManager_0205d5d0*)((char*)equipMenuUI + Enum_ov005_02159274_3812), 0, (int)equipMenuUI->pTextBuffer_e10_, 1
#if !defined(jpn)
                            , 0
#endif
                        );
                equipMenuUI->commandStep_3ddc_++;
                return;
            } else if (discardType == 4) {
                equipMenuUI->messageCode_3dd1_ = 0xb;
                memset(equipMenuUI->pTextBuffer_e10_, 0, Enum_ov005_02159274_2400);
                BuildEquipMenuMessage_ov005_02158b3c(equipMenuUI, equipMenuUI->pTextBuffer_e10_);
                SetTextWindowText_0205d5d0(
                    (TextWindowManager_0205d5d0*)((char*)equipMenuUI + Enum_ov005_02159274_3812), 0, (int)equipMenuUI->pTextBuffer_e10_, 1
#if !defined(jpn)
                            , 0
#endif
                        );
            }
            equipMenuUI->itemCommand_3ddf_ = 4;
            equipMenuUI->commandStep_3ddc_ = 0;
            return;
        }
        if (choice == -2 || choice == 1) {
            equipMenuUI->itemCommand_3ddf_ = 4;
            equipMenuUI->commandStep_3ddc_ = 0;
            return;
        }
        return;
    }
    if (equipMenuUI->commandStep_3ddc_ == 2) {
        func_ov005_02159b74(equipMenuUI);
        equipMenuUI->commandStep_3ddc_++;
        return;
    }
    if (equipMenuUI->commandStep_3ddc_ == 3) {
        choice = GetYesNoWindowChoice_020e2918((signed char*)equipMenuUI->pYesNoWindow_e64_);
        if (choice >= 0) {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            CloseYesNoWindow_020e25e8((YesNoWindow_020e25e8*)equipMenuUI->pYesNoWindow_e64_);
        } else if (IsYesNoWindowCancelPressed_020e2984((struct YesNoWindow_020e28dc*)equipMenuUI->pYesNoWindow_e64_)) {
            CloseYesNoWindow_020e25e8((YesNoWindow_020e25e8*)equipMenuUI->pYesNoWindow_e64_);
            choice = -2;
        }
        if (choice == 0) {
            void* confirmedItem;
            int isStackGone;
            equipMenuUI->messageCode_3dd1_ = 0xa;
            memset(equipMenuUI->pTextBuffer_e10_, 0, Enum_ov005_02159274_2400);
            BuildEquipMenuMessage_ov005_02158b3c(equipMenuUI, equipMenuUI->pTextBuffer_e10_);
            if (equipMenuUI->selectionIndex_3dbb_ >= 0 && equipMenuUI->selectionIndex_3dbb_ < 8) {
                confirmedItem = FindItemData_020dedd0(
                    equipMenuUI->pItemTable_df4_,
                    equipMenuUI->itemSlots_2d90_[equipMenuUI->selectionIndex_3dbb_].itemId_0_);
                if (((Struct_ov005_02159274*)((char*)confirmedItem + 8))->isCursed_2_2_) {
                    equipMenuUI->messageCode_3dd1_ = 0xc;
                    memset(equipMenuUI->pTextBuffer_e10_, 0, Enum_ov005_02159274_2400);
                    BuildEquipMenuMessage_ov005_02158b3c(equipMenuUI, equipMenuUI->pTextBuffer_e10_);
                    SetTextWindowText_0205d5d0(
                        (TextWindowManager_0205d5d0*)((char*)equipMenuUI + Enum_ov005_02159274_3812), 0, (int)equipMenuUI->pTextBuffer_e10_, 1
#if !defined(jpn)
                            , 0
#endif
                        );
                    equipMenuUI->itemCommand_3ddf_ = 4;
                    equipMenuUI->commandStep_3ddc_ = 0;
                    return;
                }
                func_ov005_02157b74(equipMenuUI, 0xffff, 1);
            } else if (equipMenuUI->selectionIndex_3dbb_ >= 8 && equipMenuUI->selectionIndex_3dbb_ < 0x18) {
                char* partyBytes = (char*)GetParty_02010828(GameState::GetInstance());
                confirmedItem = FindItemData_020dedd0(
                    equipMenuUI->pItemTable_df4_,
                    equipMenuUI->itemSlots_2d90_[equipMenuUI->selectionIndex_3dbb_].itemId_0_);
                choice = *(short*)((char*)confirmedItem + 0x18);
                RemoveEquipmentFromBag_0207c484((EquipmentBag_0207c484*)(partyBytes + 0x1d4), choice, 1, ((Struct_ov005_02159274*)((char*)confirmedItem + 8))->category_0_0_);
                isStackGone = 1;
                FillEquipMenuItemGrid_ov005_021555c0(equipMenuUI);
                for (int i = 8; i < 0x18; i++) {
                    if (equipMenuUI->itemSlots_2d90_[i].itemId_0_ == choice) {
                        isStackGone = 0;
                        break;
                    }
                }
                if (isStackGone) {
                    equipMenuUI->flags_3dcc_ |= 0x40;
                    equipMenuUI->bagIconStep_3daa_ = 0;
                }
            }
            SetTextWindowText_0205d5d0(
                (TextWindowManager_0205d5d0*)((char*)equipMenuUI + Enum_ov005_02159274_3812), 0, (int)equipMenuUI->pTextBuffer_e10_, 1
#if !defined(jpn)
                            , 0
#endif
                        );
            equipMenuUI->itemCommand_3ddf_ = 4;
            equipMenuUI->commandStep_3ddc_ = 0;
            return;
        }
        if (choice == -2 || choice == 1) {
            equipMenuUI->itemCommand_3ddf_ = 4;
            equipMenuUI->commandStep_3ddc_ = 0;
            return;
        }
        return;
    }
}
