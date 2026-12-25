#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void SetNextTextWindow_ov002_0215be00(void* menu, int windowId, int x, int y);
extern "C" void BuildMainMenuWindowText_ov002_0215c178(void* arg0, char* arg1, int arg2);
#if defined(jpn)
enum { Enum_ov002_0215c0f8_3000 = 0xa80, Enum_ov002_0215c0f8_3024 = 0xa98, Enum_ov002_0215c0f8_2400 = 0x800, Enum_ov002_0215c0f8_3784 = 0xe20 };
#define FINAL_ARG_0215c0f8
extern "C" void OpenTextWindow_0205d304(void* windowManager, int text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
enum { Enum_ov002_0215c0f8_3000 = 0xbb8, Enum_ov002_0215c0f8_3024 = 0xbd0, Enum_ov002_0215c0f8_2400 = 0x960, Enum_ov002_0215c0f8_3784 = 0x2c8 + 0xc00 };
#define FINAL_ARG_0215c0f8 , 0
extern "C" void OpenTextWindow_0205d304(void* windowManager, int text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

// USA: OpenMainMenuWindow_ov002_0215c0f8
extern "C" ARM void OpenMainMenuWindow_ov002_0215c0f8(unsigned char* menu) {
    SetNextTextWindow_ov002_0215be00(menu, (*(int*)(menu + 0x1000 + Enum_ov002_0215c0f8_3000)) & 0xff, 1, 1);

    memset(*(void**)(menu + 0x1000 + Enum_ov002_0215c0f8_3024), 0, Enum_ov002_0215c0f8_2400);

    BuildMainMenuWindowText_ov002_0215c178(menu, (char*)*(void**)(menu + 0x1000 + Enum_ov002_0215c0f8_3024), 0);

    OpenTextWindow_0205d304(menu + Enum_ov002_0215c0f8_3784, *(int*)(menu + 0x1000 + Enum_ov002_0215c0f8_3024), 0, 1, 0, 1, 0 FINAL_ARG_0215c0f8);
}
