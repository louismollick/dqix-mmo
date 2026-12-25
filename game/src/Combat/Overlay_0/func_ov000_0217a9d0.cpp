#include <globaldefs.h>

struct TextWindow_0205d0e0;
struct TextWindowManager_0205d81c;
extern "C" struct TextWindow_0205d0e0* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" void SetTextWindowPageNumberShown_02050400(unsigned char* textWindow, int isShown);

// USA: UpdateTextWindowPageNumberShown_ov000_0217a9d0
extern "C" ARM void UpdateTextWindowPageNumberShown_ov000_0217a9d0(int windowId, int itemCount, int itemsPerPage, struct TextWindowManager_0205d81c* windowManager) {
    struct TextWindow_0205d0e0* textWindow = FindTextWindow_0205d81c(windowManager, windowId);
    int isShown;
    if (textWindow == 0) return;
    isShown = 0;
    if (itemsPerPage < itemCount) isShown = 1;
    SetTextWindowPageNumberShown_02050400((unsigned char*)textWindow, isShown);
}
