#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_ov002_02155960_2;
struct Struct_ov002_02155960_4;
extern "C" struct Struct_ov002_02155960_4* FindTextWindow_0205d81c(struct Struct_ov002_02155960_2* windowManager, int windowId);

struct Struct_ov002_0215624c_11;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct Struct_ov002_0215624c_11* windowManager, unsigned char isSubScreen, unsigned char bgIndex);

extern "C" void SetNextTextWindow_ov002_0215be00(void* menu, int windowId, int x, int y);
extern "C" void BuildActionDescriptionWindowText_ov002_0215eec0(void* menu, void* buffer, int arg2);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

struct Struct_ov002_0215ee04 { char unknown_0_[0xbd0]; void* pTextBuffer_bd0_; };

// USA: OpenActionDescriptionWindow_ov002_0215ee04
extern "C" ARM void OpenActionDescriptionWindow_ov002_0215ee04(char* menu) {
#if defined(jpn)
    SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11*)(menu + 0xe20), 0, 2);
    SetNextTextWindow_ov002_0215be00(menu, 0x13, 0x15, 1);

    memset(*(void**)(menu + 0x1000 + 0xa98), 0, 0x800);
    BuildActionDescriptionWindowText_ov002_0215eec0(menu, *(void**)(menu + 0x1000 + 0xa98), 0);

    OpenTextWindow_0205d304(menu + 0xe20, *(void**)(menu + 0x1000 + 0xa98), 0, 0, 0, 1, 0);
#else
    short var0 = 0x10;
    struct Struct_ov002_02155960_4* partyListWindow = FindTextWindow_0205d81c((struct Struct_ov002_02155960_2*)(menu + 0xec8), var0);
    if (partyListWindow) {
        var0 = *(short*)((char*)partyListWindow + 0xac) + *(short*)((char*)partyListWindow + 0xa8);
    }
    SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11*)(menu + 0xec8), 0, 2);
    SetNextTextWindow_ov002_0215be00(menu, 0x12, var0, 0x11);

    memset(((struct Struct_ov002_0215ee04*)(menu + 0x1000))->pTextBuffer_bd0_, 0, 0x960);
    BuildActionDescriptionWindowText_ov002_0215eec0(menu, ((struct Struct_ov002_0215ee04*)(menu + 0x1000))->pTextBuffer_bd0_, 0);

    OpenTextWindow_0205d304(menu + 0xec8, ((struct Struct_ov002_0215ee04*)(menu + 0x1000))->pTextBuffer_bd0_, 0, 0, 0, 0, 0, 0);
#endif
}
