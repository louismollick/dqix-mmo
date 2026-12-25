#include <globaldefs.h>
#if defined(jpn)
enum { Enum_020444e0_56 = 4 };
#else
enum { Enum_020444e0_56 = 0x38 };
#endif

struct MessageWindow_020444e0 { char unknown_0_[Enum_020444e0_56]; void* unknown_38_; };

extern "C" int BeginCanvasStaging_020e1f1c(void* canvasWindow);
extern "C" void DrawMessageWindowContents_02066cf0(void* window, int isTextWindowPass);
extern "C" void StageCanvasToVRAM_020e23f4(void* canvasWindow);
extern "C" int FreeCanvasStaging_020e2478(int* canvasWindow);

// USA: DrawMessageWindow_020444e0
extern "C" ARM void DrawMessageWindow_020444e0(struct MessageWindow_020444e0* window) {
    void* canvasWindow = window->unknown_38_;
    if (canvasWindow != NULL) {
        if (BeginCanvasStaging_020e1f1c(canvasWindow) == 0) return;
        DrawMessageWindowContents_02066cf0(window, 0);
        StageCanvasToVRAM_020e23f4(window->unknown_38_);
        FreeCanvasStaging_020e2478((int*)window->unknown_38_);
    } else {
        DrawMessageWindowContents_02066cf0(window, 0);
    }
}
