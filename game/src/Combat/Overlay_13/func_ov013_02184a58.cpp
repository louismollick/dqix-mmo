#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct TextWindowManager_0205d1e0;
struct TextWindowManager_0205d228;
struct TextWindowManager_0205d274;

extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(TextWindowManager_0205d1e0*);
extern "C" void DrawTextWindows_0205d228(TextWindowManager_0205d228*);
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(TextWindowManager_0205d274*);
extern "C" void DrawChoiceList_0205c96c(void*, int);
extern "C" void FillBGUnderTextWindows_0205da88(void*, int, int, int);

extern "C" void DrawSkillPointAllocationCursorSprite_ov013_02186cac(void*);
extern "C" void DrawSkillPointAllocationVocationIcon_ov013_02186db4(void*);

// USA: DrawSkillPointAllocationWindows_ov013_02184a58
extern "C" ARM void DrawSkillPointAllocationWindows_ov013_02184a58(void* allocationWindows) {
    unsigned char* allocationWindowsBytes = (unsigned char*)allocationWindows;
    unsigned char state = allocationWindowsBytes[R(0x5c8, 0x63c)];
    switch (state) {
        case 0: case 5: case 6: return;
    }

    switch (state) {
        case 3: case 4:
            DrawChoiceList_0205c96c((void*)(allocationWindowsBytes + R(0x3d0, 0x3d4)), 0);
            break;
    }

    ClearTextWindowManagerBGScreenData_0205d1e0((TextWindowManager_0205d1e0*)(allocationWindowsBytes + R(0x34, 0x38)));
    DrawTextWindows_0205d228((TextWindowManager_0205d228*)(allocationWindowsBytes + R(0x34, 0x38)));

    if (allocationWindowsBytes[R(0x5cc, 0x640)]) {
        FillBGUnderTextWindows_0205da88((void*)(allocationWindowsBytes + R(0x34, 0x38)), 0, 2, 0);
    } else {
        FillBGUnderTextWindows_0205da88((void*)(allocationWindowsBytes + R(0x34, 0x38)), 1, 2, 1);
    }

    FlushTextWindowManagerBGScreenData_0205d274((TextWindowManager_0205d274*)(allocationWindowsBytes + R(0x34, 0x38)));
    DrawSkillPointAllocationCursorSprite_ov013_02186cac(allocationWindows);
#if !defined(jpn)
    DrawSkillPointAllocationVocationIcon_ov013_02186db4(allocationWindows);
#endif
}
