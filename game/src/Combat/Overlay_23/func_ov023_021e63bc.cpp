#include <globaldefs.h>
#include "Resource/CharacterCreationUI.h"
#include "Input/Input.h"

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0 {
    unsigned char unknown_0_[0xac];
    short tileX_ac_, tileY_ae_;
};
extern "C" TextWindow_0205d0e0* FindTextWindow_0205d81c(TextWindowManager_0205d81c* windowManager, int windowId);

#if defined(jpn)
enum { Enum_ov023_021e63bc_4977 = 0x1341, Enum_ov023_021e63bc_172 = 0x90 };
#else
enum { Enum_ov023_021e63bc_4977 = 0x1371, Enum_ov023_021e63bc_172 = 0xac };
#endif
namespace {
struct Struct_ov023_021e63bc {
    unsigned char unknown_0_[Enum_ov023_021e63bc_172];
    Struct_ov023_021d9c7c windowManager_ac_;
    unsigned char unknown_168_[Enum_ov023_021e63bc_4977 - Enum_ov023_021e63bc_172 - sizeof(Struct_ov023_021d9c7c)];
    unsigned char activeWindowId_1371_;
};
}

// USA: GetTouchedArrowDirection_ov023_021e63bc
// JPN: func_ov023_021e6630
extern "C" ARM int GetTouchedArrowDirection_ov023_021e63bc(unsigned char* profileMenuBytes) {
    Struct_ov023_021e63bc* profileMenu = ((Struct_ov023_021e63bc*)(profileMenuBytes));
    int activeWindowId = profileMenu->activeWindowId_1371_;
    TextWindow_0205d0e0* textWindow = FindTextWindow_0205d81c(((TextWindowManager_0205d81c*)(&profileMenu->windowManager_ac_)), activeWindowId);
    int touchX = g_touchInput.prevX_;
    int arrowX = textWindow->tileX_ac_;
    int arrowY = textWindow->tileY_ae_;
    arrowX = (short)(arrowX << 3) + 0xa;
    arrowY = (short)(arrowY << 3) + 0x10;
    int touchY = g_touchInput.prevY_;
    if (arrowX <= touchX && touchX <= arrowX + 0x10 && arrowY <= touchY && touchY <= arrowY + 8)
        return 1;
    if (arrowX <= touchX && touchX <= arrowX + 0x10 && arrowY + 0xc <= touchY && touchY <= arrowY + 0x14)
        return -1;
    return 0;
}
