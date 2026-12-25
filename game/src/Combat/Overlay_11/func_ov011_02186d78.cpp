#include <globaldefs.h>

extern "C" void* GetCurrentMenu_ov017_021b2164(void);

struct Menu_ov011_02186d78 {
    char unknown_0_[0x1cc];
    unsigned char isFinished_1cc_;
};

// USA: FinishCurrentMenu_ov011_02186d78
extern "C" ARM int FinishCurrentMenu_ov011_02186d78(void) {
    Menu_ov011_02186d78* menu = (Menu_ov011_02186d78*)GetCurrentMenu_ov017_021b2164();
    menu->isFinished_1cc_ = 1;
    return 1;
}
