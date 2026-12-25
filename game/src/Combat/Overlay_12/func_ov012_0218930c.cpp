#include <globaldefs.h>

#if defined(jpn)
#define data_ov012_0218af88 data_ov012_0218bd00
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif

struct TextWindowManager_0205d0e0_2;
extern "C" void* GetLastOpenedTextWindow_0205d888(struct TextWindowManager_0205d0e0_2* windowManager);
struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0* windowManager, int isAll);
extern "C" void ConfigureProfileMenuCursors_ov023_021e6e60(void* menu);
extern "C" void RebuildProfileWindowText_ov012_02185bf0(void* profileMenu, int windowId, int hasCursorMark);

struct Struct_ov012_0218af88 { unsigned char windowId_0_; unsigned char unknown_1_; };
extern struct Struct_ov012_0218af88 data_ov012_0218af88[];

// USA: CloseProfileChoiceWindows_ov012_0218930c
extern "C" ARM void CloseProfileChoiceWindows_ov012_0218930c(char* profileMenu, int isSingleClose) {
    void* window = GetLastOpenedTextWindow_0205d888((struct TextWindowManager_0205d0e0_2*)(profileMenu + LOW_REGION(0x90, 0xac)));
    if (window != 0 && isSingleClose == 0) {
        int i;
        for (i = 0; i < 5; i++) {
            unsigned char tableWindowId = data_ov012_0218af88[i].windowId_0_;
            unsigned char windowId = *((unsigned char*)window + 0xc4);
            if (tableWindowId == windowId) {
                CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)(profileMenu + LOW_REGION(0x90, 0xac)), 0);
                break;
            }
        }
    }
    CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)(profileMenu + LOW_REGION(0x90, 0xac)), 0);
    window = GetLastOpenedTextWindow_0205d888((struct TextWindowManager_0205d0e0_2*)(profileMenu + LOW_REGION(0x90, 0xac)));
    if (window == 0) return;
    profileMenu[LOW_REGION(0x1341, 0x1371)] = *((unsigned char*)window + 0xc4);
    ConfigureProfileMenuCursors_ov023_021e6e60(profileMenu);
    RebuildProfileWindowText_ov012_02185bf0(profileMenu, *(unsigned char*)(profileMenu + LOW_REGION(0x1341, 0x1371)), 0);
}
