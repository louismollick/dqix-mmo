#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_0215b8a0_2400 = 0x800 };
#else
enum { Enum_ov003_0215b8a0_2400 = 0x960 };
#endif

#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void*, void*, int, int, int, int, int);
#endif
#include "std_library_functions.h"

struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);

extern "C" void BuildChurchMemberListText_ov003_0215b964(void* church, void* buffer, int hasFrame);
#if !defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

// USA: OpenChurchMemberListWindow_ov003_0215b8a0
extern "C" ARM void OpenChurchMemberListWindow_ov003_0215b8a0(unsigned char* church) {
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(church + 0xf4), 0, 2);
    short memberCount = church[0x590];
    int height = (memberCount * (short)14 + 31) / 8;
    *(short*)(church + 0x100 + 0x94) = 14;
    *(short*)(church + 0x100 + 0x96) = height;
    *(short*)(church + 0x100 + 0x98) = 1;
    *(short*)(church + 0x100 + 0x9a) = 2;
    *(short*)(church + 0x100 + 0x9c) = 0xc;
    *(short*)(church + 0x100 + 0x9e) = 8;
    *(short*)(church + 0x100 + 0xa0) = 0xa;
    *(short*)(church + 0x100 + 0xa2) = 14;
    church[0x1a5] = 2;
    church[0x1a9] = 1;
    void* buffer = *(void**)(church + 0x7c);
    memset(buffer, 0, Enum_ov003_0215b8a0_2400);
    BuildChurchMemberListText_ov003_0215b964(church, *(void**)(church + 0x7c), 0);
#if defined(jpn)
    OpenTextWindow_0205d304(church + 0xf4, *(void**)(church + 0x7c), 0, 1, 0, 1, 0);
#else
    OpenTextWindow_0205d304(church + 0xf4, *(void**)(church + 0x7c), 0, 1, 0, 0, 0, 0);
#endif
}
