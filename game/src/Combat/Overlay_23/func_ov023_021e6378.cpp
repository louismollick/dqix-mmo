#include <globaldefs.h>

struct TextWindowManager_0205d81c;
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c* windowManager, int windowId, int palette);

// USA: SetActiveBirthDateWindow_ov023_021e6378
extern "C" ARM void SetActiveBirthDateWindow_ov023_021e6378(void* profileMenu, int activeWindowId, int yearPalette, int monthPalette, unsigned char dayPalette) {
    *((unsigned char*)profileMenu + 0x1371) = (unsigned char)activeWindowId;
    SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c*)((char*)profileMenu + 0xac), 7, yearPalette);
    SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c*)((char*)profileMenu + 0xac), 8, monthPalette);
    SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c*)((char*)profileMenu + 0xac), 9, dayPalette);
}
