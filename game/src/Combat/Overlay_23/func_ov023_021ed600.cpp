#include <globaldefs.h>
#include "std_library_functions.h"
#include "Resource/StringList.h"

struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);

struct Struct_0201099c_3;

extern "C" int AppendText_02042058(char* buffer, const char* text);

#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

// USA: OpenAccoladesUnlockedWindow_ov023_021ed600
extern "C" ARM void OpenAccoladesUnlockedWindow_ov023_021ed600(char* display) {
    struct Struct_ov023_021ed600 { unsigned char isSubScreen_0_0_ : 4; unsigned char unknown_0_4_ : 4; };
    unsigned char isSubScreen = ((struct Struct_ov023_021ed600*)(display + 0xc0))->isSubScreen_0_0_;
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(display + 0xc4), isSubScreen, 3);

    *(unsigned short*)(display + 0x164) = 0x20;
    *(unsigned short*)(display + 0x166) = 0x9;
    *(unsigned short*)(display + 0x168) = 0;
    *(unsigned short*)(display + 0x16a) = 0xf;
    *(unsigned short*)(display + 0x16c) = 0xa;
    *(unsigned short*)(display + 0x16e) = 0xa;
    *(unsigned short*)(display + 0x170) = 0xc;
    *(unsigned short*)(display + 0x172) = 0x14;
    *(unsigned char*)(display + 0x17b) = 0xc;
    *(unsigned char*)(display + 0x175) = 2;
    unsigned char clearValue = 0;
    *(unsigned char*)(display + 0x179) = clearValue;
    *(unsigned char*)(display + 0x17a) = clearValue;

#if defined(jpn)
    memset(*(void**)(display + 0x1c), clearValue, 0x800);
#else
    memset(*(void**)(display + 0x1c), clearValue, 0x960);
#endif

    int message = ((int)((StringList*)((struct Struct_0201099c_3*)(display + 0x4)))->GetString(0x3e8));
    AppendText_02042058(*(char**)(display + 0x1c), (const char*)(long)message);

#if defined(jpn)
    OpenTextWindow_0205d304(display + 0xc4, *(void**)(display + 0x1c), 0, 0, 0, 1, 0);
#else
    OpenTextWindow_0205d304(display + 0xc4, *(void**)(display + 0x1c), 0, 0, 0, 0, 0, 1);
#endif
}
