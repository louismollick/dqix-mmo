#include <globaldefs.h>
#if defined(jpn)
enum { Enum_0207fdf0_48 = 0x24 };
#else
enum { Enum_0207fdf0_48 = 0x30 };
#endif

extern "C" void CloseTextWindow_0204c804(void*);

struct TextWindow_0207fdf0 { char unknown_0_[0xc4]; unsigned char id_c4_; char unknown_c5_[0x1b]; };

struct MenuLayout_0207fdf0_2 {
    char unknown_0_[Enum_0207fdf0_48];
    TextWindow_0207fdf0* pWindows_30_;
    char unknown_34_[0x39 - 0x34];
    unsigned char windowCount_39_;
};

// USA: CloseMenuLayoutWindowsExcept_0207fdf0
extern "C" ARM void CloseMenuLayoutWindowsExcept_0207fdf0(MenuLayout_0207fdf0_2* menuLayout, int windowId) {
    unsigned char windowCount;
    unsigned char i;
    if (menuLayout->pWindows_30_ == NULL) return;
    windowCount = menuLayout->windowCount_39_;
    for (i = 0; i < windowCount; i++) {
        if (windowId != menuLayout->pWindows_30_[i].id_c4_) {
            CloseTextWindow_0204c804((void*)(&menuLayout->pWindows_30_[i]));
        }
    }
}
