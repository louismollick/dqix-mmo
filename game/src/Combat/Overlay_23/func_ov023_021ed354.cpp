#include <globaldefs.h>
#include "std_library_functions.h"

struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" ARM void func_02046608(void* arg0, int arg1, int arg2, void* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" ARM void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);

// USA: OpenAccoladeDescriptionWindow_ov023_021ed354
extern "C" ARM void OpenAccoladeDescriptionWindow_ov023_021ed354(char* display) {
    struct Struct_ov023_021ed354 { unsigned char isSubScreen_0_0_ : 4; unsigned char unknown_0_4_ : 4; };
    unsigned char isSubScreen = ((Struct_ov023_021ed354*)(display + 0xa0))->isSubScreen_0_0_;
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(display + 0xc4), isSubScreen, 3);

    *(unsigned short*)(display + 0x164) = 0x1e;
    *(unsigned short*)(display + 0x166) = 0xa;

    *(unsigned short*)(display + 0x168) = 0x1;
    *(unsigned short*)(display + 0x16a) = 0xd;

    *(unsigned short*)(display + 0x16c) = 0x7;

    *(unsigned short*)(display + 0x16e) = 0x8;

    *(unsigned short*)(display + 0x170) = 0xc;
    *(unsigned short*)(display + 0x172) = 0xc;

    *(unsigned char*)(display + 0x17b) = 0xc;
    *(unsigned char*)(display + 0x175) = 0x1;
    *(unsigned char*)(display + 0x179) = 0;
    *(unsigned char*)(display + 0x17a) = 0;

    void* messageWindow = (void*)GetMessageWindow_020421a0();
    memset(*(void**)(display + 0x1c), 0, 0x960);

    void* entries = *(void**)(display + 0x20);
    unsigned char entryIndex = *(unsigned char*)(display + 0x28);
    int descriptionText = *(int*)((char*)entries + entryIndex * 0x244 + 4);
    func_02046608(messageWindow, 1, descriptionText, *(void**)(display + 0x1c), 0xe3, 0, 1);

    OpenTextWindow_0205d304(display + 0xc4, *(void**)(display + 0x1c), 0, 0, 0, 0, 0, 1);

}
