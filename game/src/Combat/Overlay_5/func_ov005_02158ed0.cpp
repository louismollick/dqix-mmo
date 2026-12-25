#include "Combat/TryApplyElemFields.h"
#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif
#include <globaldefs.h>
#include <std_library_functions.h>
#include "Input/Input.h"

struct TextWindowManager_0205d5d0;

struct Struct_ov005_021571d0 {
    char unknown_0_[0x30];
    int touchedIndex_30_;
    int inline_ov005_02158ed0() { return touchedIndex_30_; }
};

struct Struct_ov005_02158ed0 {
    int unknown_0_;
    Struct_ov005_021571d0 unknown_4_;
    char unknown_38_[0xb0 - 0x38];
    unsigned char unknown_b0_;
    Struct_ov005_021571d0* inline_ov005_02158ed0_2() { return &unknown_4_; }
};

struct Struct_ov005_02153954 {
    char unknown_0_[0xe10];
    unsigned short* unknown_e10_;
    char unknown_e14_[LOW_REGION(0xee0, 0xee4) - 0xe14];
    Struct_ov005_02158ed0 unknown_ee4_;
    char unknown_f98_[LOW_REGION(0x3d55, 0x3ddd) - LOW_REGION(0xf94, 0xf98)];
    unsigned char cursorChange_3ddd_;
    Struct_ov005_02158ed0* inline_ov005_02158e04() { return &unknown_ee4_; }
};

extern "C" void BuildEquipMenuItemCommandText_ov005_02159a30(Struct_ov005_02153954* equipMenuUI, unsigned short* buffer, int hasFrame);
// USA: RefreshEquipMenuItemCommandText_ov005_02158ed0
extern "C" ARM void RefreshEquipMenuItemCommandText_ov005_02158ed0(Struct_ov005_02153954* equipMenuUI) {
    unsigned char cursorChange = equipMenuUI->cursorChange_3ddd_;
    if (cursorChange == 0)
        return;
    int hasFrame = 0;
    if (cursorChange == 2 && g_touchInput.isRepeatValid_ && g_touchInput.currentReading_.isHeld) {
        if (equipMenuUI->inline_ov005_02158e04()->inline_ov005_02158ed0_2()->inline_ov005_02158ed0() < 0)
            return;
        hasFrame = 1;
    }
    memset(equipMenuUI->unknown_e10_, 0, LOW_REGION(0x800, 0x960));
    unsigned char cursorWindowId = equipMenuUI->unknown_ee4_.unknown_b0_;
    if (cursorWindowId == 1)
        BuildEquipMenuItemCommandText_ov005_02159a30(equipMenuUI, equipMenuUI->unknown_e10_, hasFrame);
#if defined(jpn)
    SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)&equipMenuUI->unknown_ee4_, cursorWindowId, (int)equipMenuUI->unknown_e10_, 1);
#else
    SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)&equipMenuUI->unknown_ee4_, cursorWindowId, (int)equipMenuUI->unknown_e10_, 1, 0);
#endif
}
