#include <globaldefs.h>
#include "std_library_functions.h"

struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0* windowManager, int isAll);

extern "C" void SetNextPlayerInfoPanelTextWindow_ov023_021e7cec(void* panel, int windowId, int x, int y);
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);

struct Struct_ov023_021e802c;
extern "C" void func_ov023_021e8cc0(struct Struct_ov023_021e802c* arg0);
extern "C" void func_ov023_021e8cdc(void* arg0);
extern "C" void func_ov023_021e8e34(void* arg0);
extern "C" void AppendPlayerInfoPanelDownTriangle_ov023_021e8ef8(void* playerInfoPanel);

struct TextWindowManager_0205d81c;
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c* windowManager, int windowId, int palette);

struct Struct_ov023_021e802c_2 {
    char unknown_0_[0x5d8];
    void* pText_5d8_;
};

// USA: func_ov023_021e802c
extern "C" ARM void func_ov023_021e802c(struct Struct_ov023_021e802c_2* arg0) {
 enum {Enum_ov023_021e802c_2400=0x960};
    CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)((char*)arg0 + 0x78), 1);
    SetNextPlayerInfoPanelTextWindow_ov023_021e7cec(arg0, 0xc, 0, 5);
    memset(arg0->pText_5d8_, 0, Enum_ov023_021e802c_2400);
    func_ov023_021e8cc0((struct Struct_ov023_021e802c*)arg0);
    OpenTextWindow_0205d304((char*)arg0 + 0x78, arg0->pText_5d8_, 0, 0, 0, 0, 0, 1);


    SetNextPlayerInfoPanelTextWindow_ov023_021e7cec(arg0, 0xd, 0, 0x10);
    memset(arg0->pText_5d8_, 0, Enum_ov023_021e802c_2400);
    func_ov023_021e8cdc(arg0);
    OpenTextWindow_0205d304((char*)arg0 + 0x78, arg0->pText_5d8_, 0, 0, 0, 0, 0, 1);


    SetNextPlayerInfoPanelTextWindow_ov023_021e7cec(arg0, 0xe, 0, 2);
    memset(arg0->pText_5d8_, 0, Enum_ov023_021e802c_2400);
    func_ov023_021e8e34(arg0);
    OpenTextWindow_0205d304((char*)arg0 + 0x78, arg0->pText_5d8_, 1, 0, 0, 1, 0, 0);


    SetNextPlayerInfoPanelTextWindow_ov023_021e7cec(arg0, 0xf, 0, 0xd);
    OpenTextWindow_0205d304((char*)arg0 + 0x78, arg0->pText_5d8_, 1, 0, 0, 1, 0, 0);


    SetNextPlayerInfoPanelTextWindow_ov023_021e7cec(arg0, 0x10, 0xf, 0xd);
    memset(arg0->pText_5d8_, 0, Enum_ov023_021e802c_2400);
    AppendPlayerInfoPanelDownTriangle_ov023_021e8ef8(arg0);
    OpenTextWindow_0205d304((char*)arg0 + 0x78, arg0->pText_5d8_, 1, 1, 0, 1, 0, 1);

    for (int var0 = 0; var0 < 5; var0++) {
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c*)((char*)arg0 + 0x78), (unsigned char)(var0 + 0xc), 0);
    }
}
