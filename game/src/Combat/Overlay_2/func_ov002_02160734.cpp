#include <globaldefs.h>
#include "std_library_functions.h"

struct TextWindowManager_0205de24_2;

extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
extern "C" void SetNextTextWindow_ov002_0215be00(void* menu, int windowId, int x, int y);
extern "C" void BuildPartyTricksWindowText_ov002_021607cc(void* menu, void* buffer, int hasFrame);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, int text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, int text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

// USA: OpenPartyTricksWindow_ov002_02160734
#if defined(jpn)
extern "C" ARM void OpenPartyTricksWindow_ov002_02160734(unsigned char* menu) {
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(menu + 0xe20), 0, 2);

    SetNextTextWindow_ov002_0215be00(menu, (*(int*)(menu + 0x1a80)) & 0xff, 1, 1);

    memset(*(void**)(menu + 0x1a98), 0, 0x800);

    BuildPartyTricksWindowText_ov002_021607cc(menu, *(void**)(menu + 0x1a98), 0);

    OpenTextWindow_0205d304(menu + 0xe20, *(int*)(menu + 0x1a98), 0, 0, 0, 1, 0);
}
#else
extern "C" ARM void OpenPartyTricksWindow_ov002_02160734(unsigned char* menu) {
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(menu + 0x2c8 + 0xc00), 0, 2);

    SetNextTextWindow_ov002_0215be00(menu, (*(int*)(menu + 0x1000 + 0xbb8)) & 0xff, 1, 1);

    memset(*(void**)(menu + 0x1000 + 0xbd0), 0, 0x960);

    BuildPartyTricksWindowText_ov002_021607cc(menu, *(void**)(menu + 0x1000 + 0xbd0), 0);

    OpenTextWindow_0205d304(menu + 0x2c8 + 0xc00, *(int*)(menu + 0x1000 + 0xbd0), 0, 0, 0, 1, 0, 0);
}
#endif
