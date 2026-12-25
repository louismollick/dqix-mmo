#include <globaldefs.h>

enum { Enum_ov003_02154eec_504 = 0x1f8 };
enum { Enum_ov003_02154eec_516 = 0x204 };

struct MenuLayout_0207fcb8;
extern "C" void ClearMenuLayoutBGScreenData_0207fcb8(MenuLayout_0207fcb8*);
struct YesNoWindow_020e28dc;
extern "C" unsigned int IsYesNoWindowOpen_020e28dc(YesNoWindow_020e28dc*);
struct YesNoWindow_020e2794_2;
extern "C" void DrawYesNoWindow_020e2794(YesNoWindow_020e2794_2*, void*);
struct MenuLayout_0207fd44_2;
extern "C" void FlushMenuLayoutBGScreenData_0207fd44(MenuLayout_0207fd44_2*);
extern "C" void DrawAccoladeDisplay_ov023_021eb4b8(void*);
struct MenuLayout_0207fd00;
extern "C" void DrawMenuLayoutWindows_0207fd00(MenuLayout_0207fd00*);
extern "C" void FillBGUnderMenuLayoutWindows_0207fe80(unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void DrawAbbeyMenuCursorSprite_ov003_0215501c(unsigned int);

// USA: DrawAbbeyMenu_ov003_02154eec
extern "C" ARM void DrawAbbeyMenu_ov003_02154eec(unsigned int abbey) {
    if (*(unsigned char*)((char*)abbey + Enum_ov003_02154eec_504) == 0) { return; }
    if (*(unsigned int*)((char*)abbey + Enum_ov003_02154eec_516) != 0) {
        DrawAccoladeDisplay_ov023_021eb4b8((void*)(*(unsigned int*)((char*)abbey + Enum_ov003_02154eec_516)));
    } else {
        unsigned int menuLayout = *(unsigned int*)((char*)abbey + 0x18);
        if (menuLayout != 0) {
            ClearMenuLayoutBGScreenData_0207fcb8((MenuLayout_0207fcb8*)menuLayout);
            DrawMenuLayoutWindows_0207fd00((MenuLayout_0207fd00*)menuLayout);
            FillBGUnderMenuLayoutWindows_0207fe80(menuLayout, 2, 1, 1);
            FlushMenuLayoutBGScreenData_0207fd44((MenuLayout_0207fd44_2*)menuLayout);
        }
    }
    if (*(unsigned int*)((char*)abbey + 0x1c) != 0 && IsYesNoWindowOpen_020e28dc((YesNoWindow_020e28dc*)(*(unsigned int*)((char*)abbey + 0x1c))) != 0) {
        DrawYesNoWindow_020e2794((YesNoWindow_020e2794_2*)(*(unsigned int*)((char*)abbey + 0x1c)), (void*)(abbey + 0x2c));
        return;
    }
    DrawAbbeyMenuCursorSprite_ov003_0215501c(abbey);
}
