#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_02154fd0_504 = 0x1f4 };
enum { Enum_ov003_02154fd0_516 = 0x200 };
#else
enum { Enum_ov003_02154fd0_504 = 0x1f8 };
enum { Enum_ov003_02154fd0_516 = 0x204 };
#endif

extern "C" void CopyAccoladeDisplayToVRAM_ov023_021eb4f4(char* display);

struct MenuLayout_0207fd88;
extern "C" void CopyMenuLayoutBGScreenDataToVRAM_0207fd88(struct MenuLayout_0207fd88* menuLayout);

struct YesNoWindow_020e2834;
extern "C" void ApplyYesNoWindowTextColorsAndDisplayWindow_020e2834(struct YesNoWindow_020e2834* yesNoWindow);

// USA: CopyAbbeyMenuToVRAM_ov003_02154fd0
extern "C" ARM void CopyAbbeyMenuToVRAM_ov003_02154fd0(char* abbey) {
    if (*(unsigned char*)(abbey + Enum_ov003_02154fd0_504) == 0) return;
    char* display = *(char**)(abbey + Enum_ov003_02154fd0_516);
    if (display != 0) {
        CopyAccoladeDisplayToVRAM_ov023_021eb4f4(display);
    } else {
        struct MenuLayout_0207fd88* menuLayout = *(struct MenuLayout_0207fd88**)(abbey + 0x18);
        if (menuLayout != 0) {
            CopyMenuLayoutBGScreenDataToVRAM_0207fd88(menuLayout);
        }
    }
    struct YesNoWindow_020e2834* yesNoWindow = *(struct YesNoWindow_020e2834**)(abbey + 0x1c);
    if (yesNoWindow != 0) {
        ApplyYesNoWindowTextColorsAndDisplayWindow_020e2834(yesNoWindow);
    }
}
