#if defined(jpn)
#define R(j,u) (j)
#define func_ov012_02189d68 func_ov012_0218a804
#define data_ov009_0218ac04 data_ov009_0218bb6c
#define data_ov013_02187d94 data_ov013_02188cd0
#define func_ov012_0218432c func_ov012_021853a0
#define func_ov012_0218adac func_ov012_0218bba0
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "std_library_functions.h"

struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);

extern "C" void BuildSkillPointAllocationMessageWindowText_ov013_02185900(void* allocationWindows, void* buffer);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

extern int data_ov013_02187d94;

// USA: OpenSkillPointAllocationMessageWindow_ov013_02185828
extern "C" ARM void OpenSkillPointAllocationMessageWindow_ov013_02185828(unsigned char* allocationWindows) {
    unsigned char cursorSpriteFlags = allocationWindows[R(0x644,0x6bc)];
    allocationWindows[R(0x644,0x6bc)] = cursorSpriteFlags & ~1;

    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(allocationWindows + R(0x34,0x38)), 0, 2);

    *(unsigned short*)(allocationWindows + R(0xd4,0xd8)) = 0x20;
    *(unsigned short*)(allocationWindows + R(0xd6,0xda)) = 9;
    *(unsigned short*)(allocationWindows + R(0xd8,0xdc)) = 0;
    *(unsigned short*)(allocationWindows + R(0xda,0xde)) = 0xf;
    *(unsigned short*)(allocationWindows + R(0xdc,0xe0)) = 0xc;
    *(unsigned short*)(allocationWindows + R(0xde,0xe2)) = 0xa;
    *(unsigned short*)(allocationWindows + R(0xe0,0xe4)) = 0xc;
    *(unsigned short*)(allocationWindows + R(0xe2,0xe6)) = 0x14;
    allocationWindows[R(0xe5,0xe9)] = 2;

    if (allocationWindows[R(0x5cc,0x640)] != 0) allocationWindows[R(0xe9,0xed)] = 0;
    else allocationWindows[R(0xe9,0xed)] = 1;

    allocationWindows[R(0x5c6,0x63a)] = 0;

    memset(*(void**)(allocationWindows + R(0x5e0,0x658)), 0, R(0x800,0x960));

    BuildSkillPointAllocationMessageWindowText_ov013_02185900(allocationWindows, *(void**)(allocationWindows + R(0x5e0,0x658)));

#if defined(jpn)
    OpenTextWindow_0205d304(allocationWindows + R(0x34,0x38), *(void**)(allocationWindows + R(0x5e0,0x658)), 0, 0, 0, 1, (int)&data_ov013_02187d94);
#else
    OpenTextWindow_0205d304(allocationWindows + R(0x34,0x38), *(void**)(allocationWindows + R(0x5e0,0x658)), 0, 0, 0, 1, (int)&data_ov013_02187d94, 1);
#endif
}
