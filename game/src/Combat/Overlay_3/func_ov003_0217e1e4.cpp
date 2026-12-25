#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
enum { Enum_ov003_0217e1e4_144 = 0x8c };
#else
enum { Enum_ov003_0217e1e4_144 = 0x90 };
#endif

struct TextWindow_0205d0e0 {
    char unknown_0_[0xa8];
    short width_a8_;
    short unknown_aa_;
    short tileX_ac_;
    short tileY_ae_;
};

struct TextWindowManager_0205d81c;
extern "C" struct TextWindow_0205d0e0* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);

struct MenuCursor_0205c4a8;
extern "C" void ChangeMenuCursorPage_0205c4a8(struct MenuCursor_0205c4a8* cursor, int pageStep);
struct MenuCursor_0205bb84;
extern "C" int GetMenuCursorIndex_0205bb84(struct MenuCursor_0205bb84* cursor);
struct MenuCursor_0205bcdc;
extern "C" void SetTouchMenuCursorIndex_0205bcdc(struct MenuCursor_0205bcdc* cursor, int index);
extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);

struct Struct_ov003_0217e1e4 {
    char unknown_0_[0x4];
    char unknown_4_[0x50];
    char unknown_54_[0x40];
};

struct Struct_ov003_0217e1e4_2 {
    char unknown_0_[Enum_ov003_0217e1e4_144];
    struct Struct_ov003_0217e1e4* pTextWindows_90_;
};

// USA: func_ov003_0217e1e4
extern "C" ARM int func_ov003_0217e1e4(struct Struct_ov003_0217e1e4_2* arg0) {
    int var0;
    int var1;
    if (g_touchInput.pressed_ == 0) {
        goto fail;
    }
    g_touchInput.GetTouchPoint(&var0, &var1);
    struct TextWindow_0205d0e0* var2 = FindTextWindow_0205d81c((struct TextWindowManager_0205d81c*)arg0->pTextWindows_90_, 0);
    if (var2 == NULL) {
        goto fail;
    }
    short var3 = var2->tileX_ac_;
    short var4 = var2->tileY_ae_;
    short var5 = var2->unknown_aa_;
    var3 += var2->width_a8_;
    var4 += var5;
    var4 <<= 3;
    if (var4 - 16 <= var1 && var1 < var4) {
        struct Struct_ov003_0217e1e4* var6 = arg0->pTextWindows_90_;
        short var7 = var2->tileX_ac_ << 3;
        if (var0 >= var7 && var0 < var7 + 16) {
            ChangeMenuCursorPage_0205c4a8((struct MenuCursor_0205c4a8*)var6->unknown_54_, -1);
        }
        var3 <<= 3;
        if (var3 - 16 <= var0 && var0 < var3) {
            ChangeMenuCursorPage_0205c4a8((struct MenuCursor_0205c4a8*)var6->unknown_54_, 1);
        }
        int var8 = GetMenuCursorIndex_0205bb84((struct MenuCursor_0205bb84*)var6->unknown_54_);
        SetTouchMenuCursorIndex_0205bcdc((struct MenuCursor_0205bcdc*)var6->unknown_4_, var8);
        SetMenuCursorIndex_0205bb04(var6->unknown_54_, var8);
    }
    return 1;
fail:
    return 0;
}
