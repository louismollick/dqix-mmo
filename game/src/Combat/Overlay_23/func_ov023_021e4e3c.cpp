#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov023_021e4e3c_1252 = 0x4e0, Enum_ov023_021e4e3c_1588 = 0x56c };
#else
enum { Enum_ov023_021e4e3c_1252 = 0x4e4, Enum_ov023_021e4e3c_1588 = 0x634 };
#endif

struct Struct_ov023_021e3030 {
    unsigned char unknown_0_[Enum_ov023_021e4e3c_1252];
    unsigned char step_4e4_;
    unsigned char unknown_4e5_;
    signed char state_4e6_;
    signed char previousState_4e7_;
    unsigned char unknown_4e8_[Enum_ov023_021e4e3c_1588 - Enum_ov023_021e4e3c_1252 - 4];
    unsigned short flags_634_;
    unsigned char isCloseStarted_636_;
};

// USA: StartRequestedEquipMenuClose_ov023_021e4e3c
extern "C" ARM Struct_ov023_021e3030* StartRequestedEquipMenuClose_ov023_021e4e3c(Struct_ov023_021e3030* equipMenu) {
    if (!(equipMenu->flags_634_ & 0x1000)) {
        return equipMenu;
    }
    if (equipMenu->flags_634_ & 0x2000) {
        return equipMenu;
    }
    if (equipMenu->isCloseStarted_636_ != 0) {
        return equipMenu;
    }
    equipMenu->previousState_4e7_ = equipMenu->state_4e6_;
    equipMenu->state_4e6_ = 1;
    equipMenu->step_4e4_ = 0;
    ++equipMenu->isCloseStarted_636_;
    return equipMenu;
}
