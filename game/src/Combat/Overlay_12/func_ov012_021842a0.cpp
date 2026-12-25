#include <globaldefs.h>

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0;
extern "C" TextWindow_0205d0e0* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);
struct TextWindow_0205e00c;
extern "C" TextWindow_0205e00c* GetNextTextWindowSlot_0205e00c(struct TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" void SetTextWindowPageNumberShown_02050400(unsigned char* textWindow, int isShown);
extern "C" void SetTextWindowPage_0205042c(unsigned char* textWindow, unsigned char page);
extern "C" void SetTextWindowPageCount_02050440(unsigned char* textWindow, int pageCount);

// USA: SetProfileWindowPageNumber_ov012_021842a0
extern "C" ARM void SetProfileWindowPageNumber_ov012_021842a0(void* profileMenu, int windowId, int page, int pageCount) {
    void* window = FindTextWindow_0205d81c((struct TextWindowManager_0205d81c*)((char*)profileMenu + 0xac), windowId);
    if (window == 0) {
        window = GetNextTextWindowSlot_0205e00c((struct TextWindowManager_0205d81c*)((char*)profileMenu + 0xac), windowId);
        if (window == 0) return;
    }
    if (pageCount != 0) {
        SetTextWindowPageNumberShown_02050400((unsigned char*)window, 1);
        SetTextWindowPage_0205042c((unsigned char*)window, (unsigned char)page);
        SetTextWindowPageCount_02050440((unsigned char*)window, (unsigned char)pageCount);
    } else {
        SetTextWindowPageNumberShown_02050400((unsigned char*)window, 0);
        SetTextWindowPage_0205042c((unsigned char*)window, 0);
        SetTextWindowPageCount_02050440((unsigned char*)window, 0);
    }
}
