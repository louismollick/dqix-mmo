#include <globaldefs.h>

struct TextWindowManager_0205d1e0;
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(struct TextWindowManager_0205d1e0* windowManager);
struct TextWindowManager_0205d228;
extern "C" void DrawTextWindows_0205d228(struct TextWindowManager_0205d228* windowManager);
extern "C" void FillBGUnderTextWindows_0205da88(void* windowManager, int fillBGIndex, int windowBGIndex, int screenEntry);
struct TextWindowManager_0205d274;
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(struct TextWindowManager_0205d274* windowManager);
extern "C" void func_ov003_0215c32c(void* arg0);
extern "C" void func_ov003_0215c464(void* arg0);
struct YesNoWindow_020e28dc;
extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc* yesNoWindow);
struct YesNoWindow_020e2794_2;
extern "C" void DrawYesNoWindow_020e2794(struct YesNoWindow_020e2794_2* yesNoWindow, void* spriteSet);

// USA: DrawChurchWindows_ov003_02159078
extern "C" ARM void DrawChurchWindows_ov003_02159078(void* church) {
    char* churchBytes = (char*)church;
    if (*(signed char*)(churchBytes + 0x588) == 0) return;
    if (*(unsigned char*)(churchBytes + 0x587) != 0) return;
    ClearTextWindowManagerBGScreenData_0205d1e0((struct TextWindowManager_0205d1e0*)(churchBytes + 0xf4));
    DrawTextWindows_0205d228((struct TextWindowManager_0205d228*)(churchBytes + 0xf4));
    FillBGUnderTextWindows_0205da88(churchBytes + 0xf4, 1, 2, 1);
    FlushTextWindowManagerBGScreenData_0205d274((struct TextWindowManager_0205d274*)(churchBytes + 0xf4));
    func_ov003_0215c32c(churchBytes);
    func_ov003_0215c464(churchBytes);
    if (*(void**)(churchBytes + 0x570) == NULL) return;
    if (!IsYesNoWindowOpen_020e28dc((struct YesNoWindow_020e28dc*)*(void**)(churchBytes + 0x570))) return;
    DrawYesNoWindow_020e2794((struct YesNoWindow_020e2794_2*)*(void**)(churchBytes + 0x570), churchBytes + 0x98);
}
