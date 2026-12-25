#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov005_021567ac_1276 = 0x4f8 };
enum { Enum_ov005_021567ac_1588 = 0x56c, Enum_ov005_021567ac_6644 = 0x196c };
#else
enum { Enum_ov005_021567ac_1276 = 0x4fc };
enum { Enum_ov005_021567ac_1588 = 0x634, Enum_ov005_021567ac_6644 = 0x19f4 };
#endif

#include <GameState/GameState.h>
#include "Resource/GameResources.h"

struct SoundEffectManager_02108760;

struct Struct_ov005_02153ba4_2 {
    char unknown_0_[Enum_ov005_021567ac_1276];
    int memberIndex_4fc_;
    char unknown_500_[Enum_ov005_021567ac_1588 - Enum_ov005_021567ac_1276 - 4];
    unsigned short flags_634_;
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

struct Struct_ov005_02153954 {
    char unknown_0_[Enum_ov005_021567ac_6644];
    char unknown_19f4_[0x2d90 - 0x19f4];
    Struct_ov005_02153ba4 itemSlots_2d90_[24];
    char unknown_3030_[0x3d78 - 0x3030];
    short unknown_3d78_;
    char unknown_3d7a_[0x3db8 - 0x3d7a];
    unsigned char unknown_3db8_;
    unsigned char unknown_3db9_;
    unsigned char unknown_3dba_;
    signed char selectionIndex_3dbb_;
    unsigned char unknown_3dbc_;
    signed char unknown_3dbd_;
    unsigned char unknown_3dbe_;
    signed char unknown_3dbf_;
    signed char unknown_3dc0_;
    char unknown_3dc1_[0x3dcc - 0x3dc1];
    unsigned int flags_3dcc_;
    char unknown_3dd0_[0x3de0 - 0x3dd0];
    short unknown_3de0_;
};

extern int gSoundEffectManager_02108760;

extern "C" void SetEquipMenuMode_ov005_0215792c(Struct_ov005_02153954* equipMenuUI, unsigned char mode);
extern "C" Struct_ov005_02153ba4_2* GetEquipMenu_ov017_021a193c(int* equipMenuTask);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void PlaceEquipMenuSelectionFrame_ov005_021579ec(Struct_ov005_02153954* equipMenuUI, unsigned int mode, unsigned char selectionIndex);
extern "C" int CanChangeMemberEquipment_ov005_02157ae8(Struct_ov005_02153954* equipMenuUI, int memberIndex);
extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);
extern "C" int GetTouchedEquipmentBagCell_ov005_02155670(Struct_ov005_02153954* equipMenuUI, int touchX, int touchY);

// USA: func_ov005_021567ac
extern "C" ARM void func_ov005_021567ac(Struct_ov005_02153954* arg0, int arg1, int arg2) {
    GameState::GetInstance();
    Struct_ov005_02153ba4_2* var0 = GetEquipMenu_ov017_021a193c((int*)GetGameResources()->unknown_ptr_array_36fc[3]);
    if (!CanChangeMemberEquipment_ov005_02157ae8(arg0, var0->memberIndex_4fc_))
        return;
    arg0->unknown_3d78_ = GetTouchedEquipmentBagCell_ov005_02155670(arg0, arg1, arg2);
    if (arg0->unknown_3d78_ >= 8 && arg0->unknown_3d78_ < 24) {
        if (arg0->itemSlots_2d90_[arg0->unknown_3d78_].itemId_0_ == -1) {
            arg0->unknown_3d78_ = -1;
            arg0->unknown_3dc0_ = -1;
            return;
        }
        SetEquipMenuMode_ov005_0215792c(arg0, 4);
        arg0->selectionIndex_3dbb_ = arg0->unknown_3d78_;
        PlaceEquipMenuSelectionFrame_ov005_021579ec(arg0, arg0->unknown_3db8_, arg0->selectionIndex_3dbb_);
        SetMenuCursorIndex_0205bb04(arg0->unknown_19f4_, arg0->selectionIndex_3dbb_ - 8);
        arg0->unknown_3de0_ = (arg0->selectionIndex_3dbb_ - 8) + arg0->unknown_3dbd_ * 16;
        arg0->unknown_3dc0_ = 0;
        arg0->flags_3dcc_ |= 0x80;
        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 2, 0);
        var0->flags_634_ &= ~1;
        var0->flags_634_ &= ~0x80;
        arg0->flags_3dcc_ &= ~4;
        arg0->flags_3dcc_ &= ~8;
        return;
    }
    arg0->unknown_3d78_ = -1;
    arg0->unknown_3dc0_ = -1;
}
