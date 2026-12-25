#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov003_0216d468_704 = 0x150 };
enum { Enum_ov003_0216d468_1040 = 0x428 };
#else
enum { Enum_ov003_0216d468_704 = 0x2c0 };
enum { Enum_ov003_0216d468_1040 = 0x410 };
#endif


struct TextWindowManager_0205d1e0;
struct TextWindowManager_0205d228;
struct TextWindowManager_0205d274;
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(TextWindowManager_0205d1e0*);
extern "C" void DrawTextWindows_0205d228(TextWindowManager_0205d228*);
extern "C" void FillBGUnderTextWindows_0205da88(void*, int, int, int);
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(TextWindowManager_0205d274*);
extern "C" void func_ov003_0216d990(void* arg0);
#if defined(jpn)
extern "C" void DrawInnReceptionCursorSprite_ov003_0216dcf0(void* reception);
#else
extern "C" void func_ov004_0216dcf0(void* arg0);
#endif
extern "C" void DrawInnReceptionSaveIcon_ov003_0216ddfc(void* reception);
extern "C" void func_ov003_0217019c(void* arg0);
extern "C" void DrawInnWindows_ov003_0215ca1c(void* inn);
extern "C" void func_ov003_02173ea8(unsigned char* arg0);

// USA: DrawInnReception2D_ov003_0216d468
extern "C" ARM void DrawInnReception2D_ov003_0216d468(void* reception) {
    char* receptionBytes = (char*)reception;
    if (*(void**)(receptionBytes + 0x1000 + Enum_ov003_0216d468_704) != 0) {
        short step = *(short*)(receptionBytes + 6);
        if (step == 0 || step == 1 || *(short*)(receptionBytes + 4) == 2) {
            ClearTextWindowManagerBGScreenData_0205d1e0((TextWindowManager_0205d1e0*)*(void**)(receptionBytes + 0x1000 + Enum_ov003_0216d468_704));
            DrawTextWindows_0205d228((TextWindowManager_0205d228*)*(void**)(receptionBytes + 0x1000 + Enum_ov003_0216d468_704));
            FillBGUnderTextWindows_0205da88(*(void**)(receptionBytes + 0x1000 + Enum_ov003_0216d468_704), 2, 1, 1);
            FlushTextWindowManagerBGScreenData_0205d274((TextWindowManager_0205d274*)*(void**)(receptionBytes + 0x1000 + Enum_ov003_0216d468_704));
        }
    }
    func_ov003_0216d990(receptionBytes);
#if defined(jpn)
    DrawInnReceptionCursorSprite_ov003_0216dcf0(receptionBytes);
#else
    func_ov004_0216dcf0(receptionBytes);
#endif
    DrawInnReceptionSaveIcon_ov003_0216ddfc(receptionBytes);

    short state = *(short*)(receptionBytes + 4);
    if (state == 4) {
        func_ov003_0217019c(receptionBytes + Enum_ov003_0216d468_1040);
        return;
    }
    if (state == 3) {
        if (*(short*)(receptionBytes + 6) == 1) {
            DrawInnWindows_ov003_0215ca1c(receptionBytes + 0x14);
        }
        return;
    }
    if (state == 5 && *(short*)(receptionBytes + 6) == 6) {
#if defined(jpn)
        func_ov003_02173ea8((unsigned char*)(receptionBytes + 0xda0));
#else
        func_ov003_02173ea8((unsigned char*)(receptionBytes + 0x31c + 0xc00));
#endif
    }
}
