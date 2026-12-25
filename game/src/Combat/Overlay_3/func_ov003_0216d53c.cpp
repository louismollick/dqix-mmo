#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_0216d53c_4800 = 0x1150 };
enum { Enum_ov003_0216d53c_1040 = 0x428 };
enum { Enum_ov003_0216d53c_3868 = 0xda0 };
#else
enum { Enum_ov003_0216d53c_4800 = 0x12c0 };
enum { Enum_ov003_0216d53c_1040 = 0x410 };
enum { Enum_ov003_0216d53c_3868 = 0xf1c };
#endif

extern "C" int GetMessageWindow_020421a0();
extern "C" void DrawMessageGlyphs_0204359c(void* window, int glyphCount);
extern "C" void UpdateMessageWindowGraphics_020439b0(void* window, int arg1);

struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(TextWindowManager_0205d2bc* windowManager);

extern "C" void func_ov003_02170280(void* arg0);
extern "C" void CopyInnWindowsToVRAM_ov003_0215ca68(void* inn);
extern "C" void func_ov003_02173f04(void* arg0);

struct Struct_ov003_0216d53c {
    char unknown_0_[4];
    short state_4_;
    short step_6_;
    char unknown_8_[Enum_ov003_0216d53c_4800 - 0x8];
    void* pWindowManager_12c0_;
};

// USA: CopyInnReceptionToVRAM_ov003_0216d53c
extern "C" ARM void CopyInnReceptionToVRAM_ov003_0216d53c(Struct_ov003_0216d53c* reception) {
    int messageWindow = GetMessageWindow_020421a0();
    DrawMessageGlyphs_0204359c((void*)messageWindow, 2);
    UpdateMessageWindowGraphics_020439b0((void*)messageWindow, 0);

    void* windowManager = reception->pWindowManager_12c0_;
    if (windowManager) {
        if (reception->step_6_ == 0 || reception->step_6_ == 1 || reception->state_4_ == 2) {
            CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc*)windowManager);
        }
    }

    if (reception->state_4_ == 4) {
        if (reception->step_6_ > 0) {
            func_ov003_02170280((char*)reception + Enum_ov003_0216d53c_1040);
            return;
        }
    }
    if (reception->state_4_ == 3) {
        if (reception->step_6_ == 1) {
            CopyInnWindowsToVRAM_ov003_0215ca68((char*)reception + 0x14);
        }
        return;
    }
    if (reception->state_4_ == 5 && reception->step_6_ == 6) {
        func_ov003_02173f04((char*)reception + Enum_ov003_0216d53c_3868);
    }
    return;
}
