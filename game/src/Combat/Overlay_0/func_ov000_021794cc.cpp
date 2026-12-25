#include <globaldefs.h>

#define REGION_OFFSET_0 0x5c
#define REGION_OFFSET_1 0x960

#include "std_library_functions.h"

struct TextWindow_0205d0e0 {
    char unknown_0_[0xC2];
    short palette_c2_;
};
struct TextWindowManager_0205d81c;

extern "C" void ShowPanelItemDescription_ov000_0217964c(void* battleUI, void* panel);
extern "C" void ConfigurePanelMenuCursors_ov000_0217ab8c(void* panel, int panelCount, int enemyTargetCount);
extern "C" int GetMenuCursorItemCount_0205bafc(void* cursor);
extern "C" int GetMessageWindow_020421a0();
extern "C" void BuildPanelItemListText_ov000_0217979c(void* battleUI, void* panel, void* buffer);
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
extern "C" struct TextWindow_0205d0e0* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" void PositionAttachedWindowPair_ov000_02176210(void* windowManager, int windowId, int attachedWindowId);

// USA: func_ov000_021794cc
extern "C" ARM void func_ov000_021794cc(char* arg0, void* arg1, int arg2, int arg3) {
    ShowPanelItemDescription_ov000_0217964c(arg0, arg1);

    int var0 = *(int*)((char*)arg1 + 0x44);
    int var1 = *(int*)((char*)arg1 + 0x48);
    ConfigurePanelMenuCursors_ov000_0217ab8c(arg1, arg2, arg3);

    char* var2 = arg0 + 0x188;
    *(short*)(var2 + 0xa0) = 0x12;
    *(short*)(var2 + 0xa2) = 9;
    *(short*)(var2 + 0xa4) = (var0 >> 3) + 0xe;
    *(short*)(var2 + 0xa6) = (var1 >> 3);
    *(short*)(var2 + 0xa8) = 0xc;
    *(short*)(var2 + 0xaa) = 8;
    *(short*)(var2 + 0xac) = 0xa;
    *(short*)(var2 + 0xae) = 0xc;
    *(unsigned char*)(var2 + 0xb1) = 0x11;

    int var3 = 0;
    if (GetMenuCursorItemCount_0205bafc(var2 + 0x54) > 4) var3 = 1;

    int var4 = GetMessageWindow_020421a0();
    void* var5 = *(void**)((char*)var4 + REGION_OFFSET_0);
    memset(var5, 0, REGION_OFFSET_1);
    BuildPanelItemListText_ov000_0217979c(arg0, arg1, var5);
    OpenTextWindow_0205d304(var2, var5, 0, 0, var3, 1, 0, 0);

    struct TextWindow_0205d0e0* var6 = FindTextWindow_0205d81c((struct TextWindowManager_0205d81c*)var2, 0x24);
    if (var6 != NULL) var6->palette_c2_ = 0;
    PositionAttachedWindowPair_ov000_02176210(arg0 + 0x188, 0x11, 0x24);
}
