#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
enum { Enum_ov003_0215501c_486 = 0x1e2 };
enum { Enum_ov003_0215501c_476 = 0x1d8 };
#else
enum { Enum_ov003_0215501c_486 = 0x1e6 };
enum { Enum_ov003_0215501c_476 = 0x1dc };
#endif

struct MenuLayout_0207fdcc_2;
struct TextWindow_0207fdcc;
extern "C" TextWindow_0207fdcc* FindMenuLayoutWindow_02081da8(MenuLayout_0207fdcc_2* menuLayout, int windowId);

extern "C" int IsTextWindowOpen_0204c7e0(unsigned char* textWindow);

struct YesNoWindow_020e28dc;
extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc* yesNoWindow);

extern "C" void GetMenuLayoutTextPosition_020809c4(void* menuLayout, int windowId, int textId, short* outX, short* outY);

struct YesNoWindow_020e263c_2;
extern "C" void UpdateYesNoWindow_020e263c(struct YesNoWindow_020e263c_2* yesNoWindow, int ticks);

struct YesNoWindow_020e28f0;
extern "C" void SetYesNoWindowCursorPosition_020e28f0(struct YesNoWindow_020e28f0* yesNoWindow, short x, short y);


// USA: DrawAbbeyMenuCursorSprite_ov003_0215501c
extern "C" ARM void DrawAbbeyMenuCursorSprite_ov003_0215501c(unsigned char* abbeyView) {
    if (*(void**)(abbeyView + 8) == NULL) {
        return;
    }
    if (*(short*)(abbeyView + Enum_ov003_0215501c_486) < 0) {
        return;
    }
    TextWindow_0207fdcc* window = FindMenuLayoutWindow_02081da8(*(MenuLayout_0207fdcc_2**)(abbeyView + 0x18), *(short*)(abbeyView + Enum_ov003_0215501c_486));
    if (window == NULL) {
        return;
    }
    if (IsTextWindowOpen_0204c7e0((unsigned char*)window) == 0 || *(void**)(abbeyView + 0x1c) == NULL) {
        return;
    }
    if (IsYesNoWindowOpen_020e28dc(*(YesNoWindow_020e28dc**)(abbeyView + 0x1c)) != 0) {
        return;
    }
    short x, y;
    GetMenuLayoutTextPosition_020809c4(*(MenuLayout_0207fdcc_2**)(abbeyView + 0x18), *(short*)(abbeyView + Enum_ov003_0215501c_486), *(short*)*(void**)(abbeyView + 8), &x, &y);
    UpdateYesNoWindow_020e263c(*(YesNoWindow_020e263c_2**)(abbeyView + 0x1c), *(int*)(abbeyView + Enum_ov003_0215501c_476));
    x = x - 0x10;
    y = y - 3;
    SetYesNoWindowCursorPosition_020e28f0(*(YesNoWindow_020e28f0**)(abbeyView + 0x1c), x, y);
    ((OBJSpriteSet*)(abbeyView + 0x2c))->DrawAll();
}
