#include <globaldefs.h>
#if defined(jpn)
#define func_ov005_0215916c func_ov005_0215a688
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif

#if defined(jpn)
#define func_ov005_02158e04 func_ov005_0215a36c
#endif

struct Struct_ov005_02158e04 {
    char unknown_0_[0xc5];
    unsigned char unknown_c5_;
};

struct Struct_ov005_02153954 {
    char unknown_0_[LOW_REGION(0xee0, 0xee4)];
    char unknown_ee4_[LOW_REGION(0x3d33, 0x3dbb) - LOW_REGION(0xee0, 0xee4)];
    signed char selectionIndex_3dbb_;
    char unknown_3dbc_[LOW_REGION(0x3d54, 0x3ddc) - LOW_REGION(0x3d34, 0x3dbc)];
    unsigned char itemCommandStep_3ddc_;
    unsigned char cursorChange_3ddd_;
    signed char cursorIndex_3dde_;
    unsigned char itemCommandState_3ddf_;

    char* inline_ov005_02158e04() { return unknown_ee4_; }
};

struct TextWindowManager_0205d81c;
extern "C" Struct_ov005_02158e04* GetCursorTextWindow_0205d8c4(TextWindowManager_0205d81c*);
extern "C" int IsTextWindowReady_0204c7cc(unsigned char*);
extern "C" void SetMenuCursorTouchedIndex_0205bc24(void* cursor, int index);
extern "C" unsigned char UpdateTextWindowManager_0205d0e0(void* windowManager, int ticks);
extern "C" void UpdateEquipMenuItemCommandSelection_ov005_02158f80(Struct_ov005_02153954* equipMenuUI);
extern "C" void func_ov005_0215916c(Struct_ov005_02153954* arg0);
extern "C" void func_ov005_02159208(Struct_ov005_02153954* arg0);
extern "C" void UpdateEquipMenuItemDiscard_ov005_02159274(Struct_ov005_02153954* equipMenuUI);
extern "C" void CloseEquipMenuItemCommand_ov005_02159850(Struct_ov005_02153954* equipMenuUI);
extern "C" void RefreshEquipMenuItemCommandText_ov005_02158ed0(Struct_ov005_02153954* equipMenuUI);

// USA: func_ov005_02158e04
extern "C" ARM void func_ov005_02158e04(Struct_ov005_02153954* arg0, int arg1) {
    Struct_ov005_02158e04* var0 = GetCursorTextWindow_0205d8c4((TextWindowManager_0205d81c*)arg0->unknown_ee4_);
    if (var0 != NULL && IsTextWindowReady_0204c7cc((unsigned char*)var0) && !(var0->unknown_c5_ & 2))
        SetMenuCursorTouchedIndex_0205bc24(arg0->inline_ov005_02158e04() + 4, -1);
    arg0->cursorChange_3ddd_ = UpdateTextWindowManager_0205d0e0(arg0->unknown_ee4_, arg1);
    switch (arg0->itemCommandState_3ddf_) {
    case 0:
        UpdateEquipMenuItemCommandSelection_ov005_02158f80(arg0);
        break;
    case 1:
        func_ov005_0215916c(arg0);
        break;
    case 2:
        func_ov005_02159208(arg0);
        break;
    case 3:
        UpdateEquipMenuItemDiscard_ov005_02159274(arg0);
        break;
    case 4:
        CloseEquipMenuItemCommand_ov005_02159850(arg0);
        break;
    }
    RefreshEquipMenuItemCommandText_ov005_02158ed0(arg0);
}
