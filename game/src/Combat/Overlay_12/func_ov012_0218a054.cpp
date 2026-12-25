#define R(j,u) (u)
#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void SetNextTextWindow_ov012_021893b4(void *profileMenu, int windowId, int x, int y);
extern "C" void func_ov012_0218a2b8(void *arg0, void *arg1, int arg2);
extern "C" void func_ov012_0218a1f4(void *arg0, void *arg1, int arg2);
extern "C" void func_ov012_0218a374(void *arg0, void *arg1, int arg2);
extern "C" void OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
struct TextWindowManager_0205d81c;
extern "C" void SetTextWindowPalette_0205deb4(TextWindowManager_0205d81c*, int, int);

// USA: func_ov012_0218a054
extern "C" ARM void func_ov012_0218a054(char *arg0) {
    SetNextTextWindow_ov012_021893b4(arg0, 0x10, R(0x18,0x17), 0x15);
    memset(*(void **)(arg0 + R(0x1344,0x1374)), 0, R(0x800,0x960));
    OpenTextWindow_0205d304(arg0 + R(0x90,0xac), *(void **)(arg0 + R(0x1344,0x1374)), 0, 0, 0, 1, 0, 0);

    SetNextTextWindow_ov012_021893b4(arg0, 8, R(0xd,0xa), 8);
    memset(*(void **)(arg0 + R(0x1344,0x1374)), 0, R(0x800,0x960));
    func_ov012_0218a2b8(arg0, *(void **)(arg0 + R(0x1344,0x1374)), 0);
    OpenTextWindow_0205d304(arg0 + R(0x90,0xac), *(void **)(arg0 + R(0x1344,0x1374)), 0, 1, 0, 1, 0, 0);

    SetNextTextWindow_ov012_021893b4(arg0, R(9,7), R(0x16,0x13), 8);
    memset(*(void **)(arg0 + R(0x1344,0x1374)), 0, R(0x800,0x960));
    func_ov012_0218a1f4(arg0, *(void **)(arg0 + R(0x1344,0x1374)), 0);
    OpenTextWindow_0205d304(arg0 + R(0x90,0xac), *(void **)(arg0 + R(0x1344,0x1374)), 0, 1, 0, 1, 0, 0);

    SetNextTextWindow_ov012_021893b4(arg0, *(unsigned char *)(arg0 + R(0x1341,0x1371)), 1, 8);
    memset(*(void **)(arg0 + R(0x1344,0x1374)), 0, R(0x800,0x960));
    func_ov012_0218a374(arg0, *(void **)(arg0 + R(0x1344,0x1374)), 0);
    OpenTextWindow_0205d304(arg0 + R(0x90,0xac), *(void **)(arg0 + R(0x1344,0x1374)), 0, 1, 0, 1, 0, 0);

    SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(arg0 + R(0x90,0xac)), 0x10, 0);
}
