#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_02166f80_804 = 0x20c };
#else
enum { Enum_ov003_02166f80_804 = 0x324 };
#endif

struct MenuLayout_0207fdcc_2;

struct TextWindow_0207fdcc {
    char unknown_0_[0xc5];
    unsigned char unknown_c5_;
};

extern "C" struct TextWindow_0207fdcc* FindMenuLayoutWindow_02081da8(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);

// USA: SetPattyMenuWindowCursorMark_ov003_02166f80
extern "C" ARM void SetPattyMenuWindowCursorMark_ov003_02166f80(void* pattyMenu, int windowId, int hasCursorMark) {
    struct MenuLayout_0207fdcc_2* menuLayout = *(struct MenuLayout_0207fdcc_2**)((char*)pattyMenu + Enum_ov003_02166f80_804);
    struct TextWindow_0207fdcc* window = FindMenuLayoutWindow_02081da8(menuLayout, windowId);
    if (window == NULL) {
        return;
    }
    if (hasCursorMark) {
        window->unknown_c5_ |= 0x40;
    } else {
        window->unknown_c5_ &= ~0x40;
    }
    OpenMenuLayoutWindow_020813ec(*(void**)((char*)pattyMenu + Enum_ov003_02166f80_804), windowId);
}
