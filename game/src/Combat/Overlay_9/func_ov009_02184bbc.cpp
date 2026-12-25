#include <globaldefs.h>
#define R(j,u) (u)


struct TextWindowManager_0205d1e0;
struct TextWindowManager_0205d228;
struct TextWindowManager_0205d274;

extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(TextWindowManager_0205d1e0*);
extern "C" void DrawTextWindows_0205d228(TextWindowManager_0205d228*);
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(TextWindowManager_0205d274*);

extern "C" void func_ov023_021da274(void* arg0);
extern "C" void func_ov023_021da770(void* arg0);
extern "C" void func_ov023_021da9b4(void* arg0);

// USA: DrawCompanionCreationMenu2D_ov009_02184bbc
extern "C" ARM void DrawCompanionCreationMenu2D_ov009_02184bbc(void* menu) {
    char* menuBytes = (char*)menu;
    signed char step = *(signed char*)(menuBytes + R(0xc1c, 0xc58));
    if (step == 0 || step == 0xc) {
        return;
    }

    func_ov023_021da274(menuBytes);
    func_ov023_021da770(menuBytes);
    func_ov023_021da9b4(menuBytes);

    if (*(signed char*)(menuBytes + R(0xc1c, 0xc58)) != 0xa) {
        ClearTextWindowManagerBGScreenData_0205d1e0((TextWindowManager_0205d1e0*)(menuBytes + R(0x1bc, 0x1f8)));
        DrawTextWindows_0205d228((TextWindowManager_0205d228*)(menuBytes + R(0x1bc, 0x1f8)));
        FlushTextWindowManagerBGScreenData_0205d274((TextWindowManager_0205d274*)(menuBytes + R(0x1bc, 0x1f8)));
    }

    ClearTextWindowManagerBGScreenData_0205d1e0((TextWindowManager_0205d1e0*)(menuBytes + R(0x278, 0x2b4)));
    DrawTextWindows_0205d228((TextWindowManager_0205d228*)(menuBytes + R(0x278, 0x2b4)));
    FlushTextWindowManagerBGScreenData_0205d274((TextWindowManager_0205d274*)(menuBytes + R(0x278, 0x2b4)));
}
