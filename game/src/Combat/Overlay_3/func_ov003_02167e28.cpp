#include <globaldefs.h>
#include "Resource/GameStrings.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif
#if defined(jpn)
extern "C" int func_020d2ff0(const char*);
#endif

struct MenuLayout_02080f8c;
struct MenuLayout_02080fa8;
struct MenuLayout_02080cc0;

extern "C" void SetMenuLayoutTextString_02080f8c(struct MenuLayout_02080f8c* menuLayout, int textId, int text);
extern "C" void SetMenuLayoutTextAlignment_02080798(void* menuLayout, int textId, int alignment);
extern "C" void SetMenuLayoutTextStringId_0208103c(void* menuLayout, int textId, int stringId);
extern "C" void SetMenuLayoutTextValue_02080fa8(struct MenuLayout_02080fa8* menuLayout, int textId, int value);
extern "C" char* FindMenuLayoutTextStringIdString_02081010(void* menuLayout, int textId);
extern "C" int func_020420e8(const char* arg0, int arg1);
extern "C" void GetMenuLayoutTextOffset_02080828(void* menuLayout, int textId, short* outX, short* outY);
extern "C" void SetMenuLayoutTextOffset_02080854(void* menuLayout, int textId, int x, int y);
extern "C" int HideMenuLayoutText_02080b2c(void* menuLayout, int textId);
extern "C" int ShowMenuLayoutText_02080b40(void* menuLayout, int textId);
extern "C" void SetMenuLayoutTextColor_02080cc0(struct MenuLayout_02080cc0* menuLayout, int textId, int color);

struct Struct_ov003_02167e28 {
    char unknown_0_[0x10];
    void* pMenuLayout_10_;
};

// USA: FillMemberInfoPanelProfile_ov003_02167e28
extern "C" ARM void FillMemberInfoPanelProfile_ov003_02167e28(struct Struct_ov003_02167e28* memberInfoPanel, char* name, int gender, unsigned char vocation,
                                        unsigned char revocationCount, int level, int experience) {
    void* menuLayout = memberInfoPanel->pMenuLayout_10_;
#if !defined(jpn)
    SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c*)menuLayout, 3, ((int)GetGameString((eGameString)(0x3f3))));
    SetMenuLayoutTextAlignment_02080798(menuLayout, 3, 1);
#endif
    SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c*)menuLayout, 0, (int)name);
#if !defined(jpn)
    SetMenuLayoutTextAlignment_02080798(menuLayout, 0, 1);
#endif
    SetMenuLayoutTextStringId_0208103c(menuLayout, 1, (short)gender);
    SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8*)menuLayout, 5, level);
    SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8*)menuLayout, 6, experience);
    SetMenuLayoutTextStringId_0208103c(menuLayout, 2, (short)(vocation + 2));
#if defined(jpn)
    int vocationWidth = (func_020d2ff0(FindMenuLayoutTextStringIdString_02081010(menuLayout, 2)) >> 1) * 10;
#else
    int vocationWidth = func_020420e8(FindMenuLayoutTextStringIdString_02081010(menuLayout, 2), 0);
#endif
    short vocationX;
    short vocationY;
    GetMenuLayoutTextOffset_02080828(menuLayout, 2, &vocationX, &vocationY);
    vocationX = 0x40;
    vocationX -= vocationWidth >> 1;
    SetMenuLayoutTextOffset_02080854(menuLayout, 2, vocationX, vocationY);
    HideMenuLayoutText_02080b2c(menuLayout, 0x2c);
    if (revocationCount == 0) {
        return;
    }
    ShowMenuLayoutText_02080b40(menuLayout, 0x2c);
#if defined(jpn)
    SetMenuLayoutTextOffset_02080854(menuLayout, 0x2c, (short)(vocationX + vocationWidth + 1), (short)(vocationY + 2));
#else
    SetMenuLayoutTextOffset_02080854(menuLayout, 0x2c, (short)(vocationX + vocationWidth + 1), vocationY);
#endif
    SetMenuLayoutTextStringId_0208103c(menuLayout, 0x2c, (short)(revocationCount + 0x1c));
    int revocationColor = 5;
    if (revocationCount == 10) {
        revocationColor = 0xd;
    }
    SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0*)menuLayout, 0x2c, revocationColor);
}
