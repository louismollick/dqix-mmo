#include <globaldefs.h>

struct TextWindowManager_0205d81c;

extern "C" struct TextWindow_0205d0e0* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);

#pragma optimize_for_size off
// USA: HasWindowCursorMark_ov002_0216197c
extern "C" ARM int HasWindowCursorMark_ov002_0216197c(int windowId, struct TextWindowManager_0205d81c* windowManager) {
    unsigned char* window = (unsigned char*)FindTextWindow_0205d81c(windowManager, windowId);
    if (window != NULL) {
        return (window[0xc5] & 0x40) != 0;
    }
    return 0;
}
