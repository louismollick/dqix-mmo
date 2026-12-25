#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov023_021e3030_1252 = 0x4e0, Enum_ov023_021e3030_1588 = 0x56c };
#else
enum { Enum_ov023_021e3030_1252 = 0x4e4, Enum_ov023_021e3030_1588 = 0x634 };
#endif

struct Struct_ov023_021e3030 {
    unsigned char unknown_0_[Enum_ov023_021e3030_1252];
    unsigned char step_4e4_;
    unsigned char unknown_4e5_;
    signed char state_4e6_;
    signed char previousState_4e7_;
    unsigned char unknown_4e8_[Enum_ov023_021e3030_1588 - Enum_ov023_021e3030_1252 - 4];
    unsigned short flags_634_;
    unsigned char isCloseStarted_636_;
};

extern "C" Struct_ov023_021e3030* StartRequestedEquipMenuClose_ov023_021e4e3c(Struct_ov023_021e3030* equipMenu);
extern "C" void LoadEquipMenu_ov023_021e33b4(void* equipMenu);
extern "C" void UpdateOpenEquipMenu_ov023_021e3db0(void* equipMenu);
extern "C" void CloseEquipMenu_ov023_021e3f34(void* equipMenu);

// USA: UpdateEquipMenu_ov023_021e3030
extern "C" ARM void UpdateEquipMenu_ov023_021e3030(Struct_ov023_021e3030* equipMenu) {
    StartRequestedEquipMenuClose_ov023_021e4e3c(equipMenu);
    switch (equipMenu->state_4e6_) {
    case 0:
        LoadEquipMenu_ov023_021e33b4(equipMenu);
        break;
    case 3:
        UpdateOpenEquipMenu_ov023_021e3db0(equipMenu);
        break;
    case 1:
        CloseEquipMenu_ov023_021e3f34(equipMenu);
        break;
    }
}
