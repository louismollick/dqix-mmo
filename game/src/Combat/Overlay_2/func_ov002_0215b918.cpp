#include <globaldefs.h>

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0;

extern "C" struct TextWindow_0205d0e0* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" struct TextWindow_0205d0e0* GetNextTextWindowSlot_0205e00c(struct TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" void SetTextWindowPageNumberShown_02050400(unsigned char* textWindow, int isShown);
extern "C" void SetTextWindowPage_0205042c(unsigned char* textWindow, unsigned char page);
extern "C" void SetTextWindowPageCount_02050440(unsigned char* textWindow, int pageCount);

// USA: SetMenuWindowPageNumber_ov002_0215b918
extern "C" ARM void SetMenuWindowPageNumber_ov002_0215b918(unsigned char* menu, int windowId, int page, int pageCount) {
    struct TextWindowManager_0205d81c* windowManager = (struct TextWindowManager_0205d81c*)(menu + 0x2c8 + 0xc00);
    struct TextWindow_0205d0e0* window = FindTextWindow_0205d81c(windowManager, windowId);
    if (window == 0) {
        window = GetNextTextWindowSlot_0205e00c(windowManager, windowId);
        if (window == 0) return;
    }
    if (pageCount != 0) {
        SetTextWindowPageNumberShown_02050400((unsigned char*)window, 1);
        SetTextWindowPage_0205042c((unsigned char*)window, page & 0xff);
        SetTextWindowPageCount_02050440((unsigned char*)window, pageCount & 0xff);
    } else {
        SetTextWindowPageNumberShown_02050400((unsigned char*)window, 0);
        SetTextWindowPage_0205042c((unsigned char*)window, 0);
        SetTextWindowPageCount_02050440((unsigned char*)window, 0);
    }
}
