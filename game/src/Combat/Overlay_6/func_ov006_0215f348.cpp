#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov006_0215f348_20 = 0xc };
#else
enum { Enum_ov006_0215f348_20 = 0x14 };
#endif

extern "C" void SetMenuLayoutTextStringId_0208103c(void* menuLayout, int textId, int stringId);
extern "C" void OpenMenuLayoutWindow_020813ec(void*, int);

struct Struct_ov006_0215b7e8_2 {
    char unknown_0_[Enum_ov006_0215f348_20];
    void* pMenuLayout_14_;
    char unknown_18_[0x360 - Enum_ov006_0215f348_20 - 4];
    short mainMenuTextId_360_;
};

// USA: ShowKrakPotMainMenuDescription_ov006_0215f348
extern "C" ARM void ShowKrakPotMainMenuDescription_ov006_0215f348(struct Struct_ov006_0215b7e8_2* menu) {
    short stringId = -1;
    switch (menu->mainMenuTextId_360_) {
    case 2:
        stringId = 4;
        break;
    case 3:
        stringId = 7;
        break;
    case 4:
        break;
    }
    short textId = 5;
    for (unsigned char i = 0; i < 3; i++) {
        SetMenuLayoutTextStringId_0208103c(menu->pMenuLayout_14_, textId, stringId);
        textId = (short)(textId + 1);
        if (stringId >= 0) {
            stringId = (short)(stringId + 1);
        }
    }
    OpenMenuLayoutWindow_020813ec(menu->pMenuLayout_14_, 3);
}
