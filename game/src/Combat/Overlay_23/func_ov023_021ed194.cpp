#include <globaldefs.h>
#include "std_library_functions.h"

struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
extern "C" void BuildAccoladeText_ov023_021ed254(void* display, void* buffer);
extern "C" ARM void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);


// USA: func_ov023_021ed194
extern "C" ARM void func_ov023_021ed194(char* arg0) {
 enum {Enum_ov023_021ed194_2400=0x960};
    struct Struct_ov023_021ed194 { unsigned char unknown_0_0_ : 4; unsigned char unknown_0_4_ : 4; };
    unsigned char var0 = ((struct Struct_ov023_021ed194*)(arg0 + 0xa0))->unknown_0_0_;
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(arg0 + 0xc4), var0, 3);

    *(unsigned short*)(arg0 + 0x164) = 0x14;

    *(unsigned short*)(arg0 + 0x166) = 3;
    *(unsigned short*)(arg0 + 0x168) = 6;

    *(unsigned short*)(arg0 + 0x16a) = 5;
    *(unsigned short*)(arg0 + 0x16c) = 0;
    *(unsigned short*)(arg0 + 0x16e) = 6;
    *(unsigned short*)(arg0 + 0x170) = 0xc;
    *(unsigned short*)(arg0 + 0x172) = 0xe;
    *(unsigned char*)(arg0 + 0x17b) = 0xc;
    *(unsigned char*)(arg0 + 0x175) = 0;
    *(unsigned char*)(arg0 + 0x179) = 1;
    *(unsigned char*)(arg0 + 0x17a) = 1;

    memset(*(void**)(arg0 + 0x1c), 0, Enum_ov023_021ed194_2400);

    BuildAccoladeText_ov023_021ed254(arg0, *(void**)(arg0 + 0x1c));

    OpenTextWindow_0205d304(arg0 + 0xc4, *(void**)(arg0 + 0x1c), 0, 0, 0, 0, 0, 1);

}
