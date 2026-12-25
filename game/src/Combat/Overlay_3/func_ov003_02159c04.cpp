#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov003_02159c04_2464 = 0x870 };
enum { Enum_ov003_02159c04_2478 = 0x7de };
#else
enum { Enum_ov003_02159c04_2464 = 0x9a0 };
enum { Enum_ov003_02159c04_2478 = 0x9ae };
#endif

extern "C" void* GetMessageWindow_020421a0(void);
struct TextWindowManager_0205d81c;
extern "C" void SetTextWindowPalette_0205deb4(TextWindowManager_0205d81c*, int, int);

struct TextWindowManager_0205dee8;
extern "C" void SetCursorTextWindow_0205dee8(struct TextWindowManager_0205dee8* windowManager, int windowId);

extern "C" int RunChurchServiceMenu_ov003_0215b7a4(void* church);

// USA: UpdateChurchServiceSelection_ov003_02159c04
extern "C" ARM void UpdateChurchServiceSelection_ov003_02159c04(void* church) {
    unsigned char* churchBytes = (unsigned char*)church;
    unsigned char* messageWindow = (unsigned char*)GetMessageWindow_020421a0();

    if (*(int*)(messageWindow + Enum_ov003_02159c04_2464) == 3) {
        *(unsigned char*)(messageWindow + 0x1000 + Enum_ov003_02159c04_2478) = 0;
    }

    unsigned char step = *(unsigned char*)(churchBytes + 0x580);

    if (step == 0) {
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 0, 0);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 1, 0);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 2, 0);
        SetCursorTextWindow_0205dee8((struct TextWindowManager_0205dee8*)(churchBytes + 0xf4), 1);
        *(unsigned char*)(churchBytes + 0x580) = *(unsigned char*)(churchBytes + 0x580) + 1;
    }

    if (step != 1) return;

    int option = RunChurchServiceMenu_ov003_0215b7a4(church);
    switch (option) {
    case -1:
        return;
    case 0:
        *(unsigned char*)(churchBytes + 0x588) = 3;
        break;
    case 1:
        *(unsigned char*)(churchBytes + 0x588) = 4;
        break;
    case 2:
        *(unsigned char*)(churchBytes + 0x588) = 5;
        break;
    case 3:
        *(unsigned char*)(churchBytes + 0x588) = 6;
        break;
    case 4:
        *(unsigned char*)(churchBytes + 0x588) = 7;
        break;
    case -2:
    case 5:
        *(unsigned char*)(churchBytes + 0x588) = 8;
        break;
    default:
        break;
    }
    *(unsigned char*)(churchBytes + 0x580) = 0;
}
